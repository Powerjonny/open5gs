/*
 * Copyright (C) 2026 by Nico Kalis <nico.kalis@uni-rostock.de>
 *
 * This file is part of Open5GS.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */
#include "context.h"
#include "namf-build.h"
#include "sbi-path.h"

#include "lpp-build.h"
#include "lpp-path.h"
#include "lpp-handler.h"
#include "pos-method.h"

/*
 * verifyLPPMessage - check LPP message header
 *
 * @message: received LPP message to be verified.
 * @is_cp: true, if @message was received via control plane.
 * @is_idle: true, if this state machine is in idle state.
 *
 * return: true, if verfication was successful, false otherwise.
 */
static bool
verifyLPPMessage(ogs_lpp_message_t *message, ogs_lpp_session_t *session, bool is_cp, bool is_idle)
{
    ogs_assert(message);
	ogs_assert(session);

    /*
     * User plane messages need always a message body
     * because acknowledgments are not needed.
     */
    if(!is_cp && (!message->lpp_MessageBody || !message->lpp_MessageBody->choice.c1))
    {
        ogs_error("Received a LPP message via user plane without message body.");
        return false;
    }

    /* Control Plane only: acknowledgement check */
    else if(is_cp && message->acknowledgement && message->acknowledgement->ackIndicator)
    {
		if(is_idle)
		{
			ogs_error("Received acknowledgement for LPP message in idle state.");
			return false;
		}

        /* Check received acknowledgment number */
        if(session->sqn_tx != *message->acknowledgement->ackIndicator)
        {
            ogs_error("Acknowledgment mismatch: %ld (received) != %ld (expected).", *message->acknowledgement->ackIndicator, session->sqn_tx);
            return false;
        }

		//TODO: If we are waiting for an acknowledge, we have to indicate here that we have received it now.

        /* If message is just an acknowledgement (no message body), so we return */
        if((!message->lpp_MessageBody || !message->lpp_MessageBody->choice.c1))
        {
            return true;
        }
    }

    /* Check, if acknowledgment is requested for control plane exchange */
    if(is_cp && (!message->acknowledgement || !message->acknowledgement->ackRequested))
    {
        ogs_warn("No acknowledgement requested for control plane usage. Ignoring...");
    }

    /* Check transaction */
    if(!message->transactionID)
    {
        /*
         * TS 37.355, 6.2:
         *
         * transactionID field of LPP-Message structure:
         *  This field is omitted if an lpp-MessageBody is not present (i.e. in an LPP message sent only to acknowledge a
         *  previously received message) or if it is not available to the transmitting entity (e.g., in an LPP-Error message triggered
         *  by a message that could not be parsed). If present, this field shall be ignored at a receiver in an LPP message for
         *  which the lpp-MessageBody is not present.
         */
        if(!is_idle &&
           message->lpp_MessageBody->choice.c1->present == LPP_LPP_MessageBody__c1_PR_error)
        {
            goto sqn;
        }

        ogs_error("Transaction ID is not included, but expected.");
        return false;
    }

	/* First transaction ever */
    if(session->transaction.transactionNumber < 0)
    {
        /* Therefore, the LMF must be the initiator! */
        if(message->transactionID->initiator != LPP_Initiator_locationServer)
        {
            ogs_error("No ongoing transaction, but new transaction was not initiated by the LMF.");
            return false;
        }
        session->transaction.initiator = LPP_Initiator_locationServer;
        session->transaction.transactionNumber = message->transactionID->transactionNumber;

        ogs_info("New transaction initiated by location server with ID=%ld.", session->transaction.transactionNumber);
    }

    else if(!session->transaction_completed)
    {
        /* There is an ongoing transaction. Check transaction values */
        if(session->transaction.transactionNumber != message->transactionID->transactionNumber ||
           session->transaction.initiator != message->transactionID->initiator)
        {
            ogs_error("Transaction ID mismatch: [%ld,%ld] expected, [%ld,%ld] received.", session->transaction.initiator, session->transaction.transactionNumber, message->transactionID->initiator, message->transactionID->transactionNumber);
            return false;
        }
    }

    else
    {
        /* A new transaction has been initiated. */
        if(is_cp && !is_idle)
        {
            ogs_error("A LPP message with a new transaction was received, but previous ACK was not received.");
            return false;
        }

        if(message->transactionID->initiator != LPP_Initiator_locationServer)
        {
            ogs_error("No ongoing transaction, but new transaction was not initiated by the LMF.");
            return false;
        }
        session->transaction.initiator = LPP_Initiator_locationServer;
        session->transaction.transactionNumber = message->transactionID->transactionNumber;

        ogs_info("New transaction initiated by location server with ID=%ld.", session->transaction.transactionNumber);
		session->transaction_completed = false;
    }

	/* If transaction end is indicated, we have to update the LPP session. */
	if(message->endTransaction)
	{
		session->transaction_completed = true;
	}

sqn:
    /* Sequence number check: Duplicate detection (CP only) */
    if(is_cp)
    {
        if(!message->sequenceNumber)
        {
            ogs_error("Sequence number is missing.");
            return false;
        }

        else if(*message->sequenceNumber == session->sqn_rx)
        {
            session->duplicate_detected = true;
            ogs_warn("Duplicated LPP message detected with SQN=%ld.", session->sqn_rx);
        }

        else
        {
            /* Store new sequence number */
            session->sqn_rx = *message->sequenceNumber;
        }
    }

    return true;
}


void lpp_state_initial(ogs_fsm_t *s, lmf_event_t *e)
{
    ogs_assert(s);

    OGS_FSM_TRAN(s, &lpp_state_idle);
}

void lpp_state_final(ogs_fsm_t *s, lmf_event_t *e)
{
    ogs_assert(s);

	lmf_sm_debug(e);
}

void lpp_state_idle(ogs_fsm_t *s, lmf_event_t *e)
{
	int rv, i;
	bool is_cp = false, is_ack = false; //@is_ack: true, if the LPP response message is just an acknowledgement...
	lmf_location_request_t *location_request = NULL;
    lmf_lcs_up_context_t *up_context = NULL;
    lmf_pos_method_entry_t *method = NULL;

	ogs_lpp_message_t message, lpp_molr[3];

	ogs_assert(s);
    ogs_assert(e);

    lmf_sm_debug(e);

    location_request = lmf_location_request_find_by_id(e->lr_id);
    ogs_assert(location_request);

    switch (e->h.id) {
	    case OGS_FSM_ENTRY_SIG:
            break;

        case LMF_EVENT_LPP_MOLR:
            /* This event requires at least one LPP message to be processed. */
            ogs_assert(location_request->num_lpp_messages);

            /* Process each included LPP message */
            for(i = 0; i < location_request->num_lpp_messages; i++)
            {
                memset(lpp_molr + i, 0, sizeof(ogs_lpp_message_t));

                /* ASN.1 UPER decoding of received LPP message */
                rv = ogs_lpp_decode(lpp_molr + i, location_request->lpp_messages[i]);
                ogs_pkbuf_free(location_request->lpp_messages[i]);
                location_request->lpp_messages[i] = 0;

                if(rv != OGS_OK)
                {
                    ogs_warn("[%s] LPP message %d of MO-LR (%d B) could not be decoded.", location_request->supi, i+1, location_request->lpp_messages[i]->len);
                    continue;
                }

                /* Verify LPP message contents */
                switch(lpp_molr[i].lpp_MessageBody->choice.c1->present)
                {
                    case LPP_LPP_MessageBody__c1_PR_provideCapabilities:
                        if(location_request->mode == POS_MODE_UE_BASED)
                        {
                            ogs_warn("[%s] LPP ProvideCapabilities message skipped (MO-LR, assistance data).", location_request->supi);
                            break;
                        }

                        lmf_lpp_handle_provide_capabilities_message(lpp_molr + i, location_request);
                        break;

                    case LPP_LPP_MessageBody__c1_PR_provideLocationInformation:
                        if(location_request->mode == POS_MODE_UE_BASED)
                        {
                            ogs_warn("[%s] LPP ProvideLocationInformation message skipped (MO-LR, assistance data).", location_request->supi);
                            break;
                        }
                        lmf_lpp_handle_provide_location_information_message(lpp_molr + i, location_request);
                        break;

                    case LPP_LPP_MessageBody__c1_PR_requestAssistanceData:
                        if(location_request->mode != POS_MODE_UE_BASED)
                        {
                            ogs_warn("[%s] LPP RequestAssistanceData message found (MO-LR, location estimate).", location_request->supi);
                        }
                        //TODO
                        break;

                    default:
                        ogs_warn("[%s] LPP message type (%d) is not handled.", location_request->supi, lpp_molr[i].lpp_MessageBody->choice.c1->present);
                }

                /* Free decoded LPP message */
                ogs_lpp_free(lpp_molr + i);
            }

            /* Try to determine a suitable positioning method */
            if(location_request->mode == POS_MODE_UE_BASED)
            {
                /* If no assistance data were received, we can not satisfy the MO-LR. */
                if(!location_request->lpp.assistance_data.mask_method ||
                   !location_request->lpp.assistance_data.mask_data)
                {
                    location_request->lpp.terminate = true;
                    return;
                }

                method = lmf_find_positioning_method_by_mode(location_request, false);

                /* If there is no suitable method, we can not satisfy the MO-LR. */
                if(!method)
                {
                    location_request->lpp.terminate = true;
                    return;
                }

                /* Execute the selected positioning method */
                ogs_info("[%s] Execute positioning method (MO-LR, LCS ID=%d, mode=%s, method=%s)",
                        location_request->supi, location_request->correlation_id, lmf_get_positioning_mode_name(location_request->mode),
                        lmf_get_positioning_method_name(method->method));
                location_request->assistance_data = method->ue_based.provide(location_request);
            }

            else
            {
                /* Capabilties and location information have been received */
                if(location_request->lpp.capabilities.ue_assisted.mask_method &&
                   location_request->lpp.capabilities.ue_assisted.mask_meas &&
                   location_request->lpp.loc_information.mask_method &&
                   location_request->lpp.loc_information.mask_meas)
                {
                    /* Find suitable positioning methods in internal table using location information first */
                    method = lmf_find_positioning_method_by_mode(location_request, false);

                    /* If there is no suitable method, try to find a method by the provided capabilities. */
                    if(!method)
                    {
                        method = lmf_find_positioning_method_by_mode(location_request, true);

                        /* If there is no match, we can not satisfy the MO-LR */
                        if(!method)
                        {
                            ogs_warn("[%s] Can not satisfy the MO-LR. Cancel location request (LCS ID=%d).",
                                                        location_request->supi, location_request->correlation_id);
                            location_request->lpp.terminate = true;
                            return;
                        }
                    }

                    goto req_cap;
                }

                /* Location information only */
                else if(location_request->lpp.loc_information.mask_method &&
                        location_request->lpp.loc_information.mask_meas)
                {
                    /* Find a suitable positioning method in internal table */
                    method = lmf_find_positioning_method_by_mode(location_request, false);

                    /* If there is no suitable method, we request capabilities. */
                    if(!method)
                    {
                        goto req_cap;
                    }
                }

                /* Capabilities only */
                else if(location_request->lpp.capabilities.ue_assisted.mask_method &&
                        location_request->lpp.capabilities.ue_assisted.mask_meas)
                {
                    /* Find suitable positioning methods in internal table */
                    method = lmf_find_positioning_method_by_mode(location_request, true);

                    /* If there is no suitable method, we can not satisfy the MO-LR. */
                    if(!method)
                    {
                        ogs_warn("[%s] Can not satisfy the MO-LR. Cancel location request (LCS ID=%d).",
                                                        location_request->supi, location_request->correlation_id);
                    }

                    //TODO: build request location information based on selected positioning method @needed field
                    //TODO: then, we transit to waiting state.
                    else
                    {
                        
                    }
                }

                /* Otherwise: We can not determine the UE's location */
                else
                {
                    ogs_warn("[%s] Can not satisfy the MO-LR. Cancel location request (LCS ID=%d).",
                                                        location_request->supi, location_request->correlation_id);
                    location_request->lpp.terminate = true;
                    return;
                }

                /* Execute the selected positioning method */
                ogs_info("[%s] Execute positioning method (MO-LR, LCS ID=%d, mode=%s, method=%s)",
                        location_request->supi, location_request->correlation_id, lmf_get_positioning_mode_name(location_request->mode),
                        lmf_get_positioning_method_name(method->method));
                location_request->location = method->other.estimate(location_request);
            }

            /* If we are here, we can terminate this state machine */
            location_request->lpp.terminate = true;

            break;

		case LMF_EVENT_LPP_REQUEST_CAPABILITIES:
req_cap:
			/* Resetting timer for LPP over CP */
	        CLEAR_LMF_LR_TIMER(location_request->lpp_cp);

			/* We store the encoded LPP message if we have to retransmit it. */
        	location_request->lpp_cp.pkbuf = lpp_build_request_capabilities_full(&location_request->lpp.session, !location_request->lpp.user_plane);
	        ogs_assert(location_request->lpp_cp.pkbuf);

			/* Send LPP message to UE depending on selected data plane */
			if(!location_request->lpp.user_plane)
			{
	        	rv = lpp_send_to_amf(location_request, location_request->lpp_cp.pkbuf, LMF_TIMER_LPP);
				location_request->lpp.session.sqn_tx++;
			}
			else
			{
                up_context = lmf_find_lcs_up_context_by_supi(location_request->supi);
                ogs_assert(up_context);
				rv = lpp_send_to_ue(up_context, location_request->lpp_cp.pkbuf, location_request->correlation_id);
				ogs_pkbuf_free(location_request->lpp_cp.pkbuf); //we do not have to retransmit due to user plane usage!
				location_request->lpp_cp.pkbuf = 0;
			}
    	    ogs_expect(rv == OGS_OK);
        	ogs_assert(rv != OGS_ERROR);

			/* State transition: IDLE => WAITING */
			OGS_FSM_TRAN(s, &lpp_state_waiting);

            break;

    	case OGS_FSM_EXIT_SIG:
        	break;

		case LMF_EVENT_LPP_MESSAGE_CP:
			is_cp = true;
            OGS_GNUC_FALLTHROUGH;

		case LMF_EVENT_LPP_MESSAGE_UP:
			ogs_assert(e->message);
			ogs_info("LPP message received via %s (%d B).", (is_cp) ? "control plane" : "user plane", e->message->len);

			/* Decoding of LPP message */
			rv = ogs_lpp_decode(&message, e->message);
			if(rv != OGS_OK)
			{
				break;
			}

			ogs_pkbuf_free(e->message);
			e->message = 0;

			/* Check LPP message header depending on the current data plane */
			if(!verifyLPPMessage(&message, &location_request->lpp.session, is_cp, true))
			{
				ogs_lpp_free(&message);
				break;
			}

			/* Break, if message is just an acknowledgement that is not possible in idle state */
            if(is_cp && !message.lpp_MessageBody)
            {
                ogs_error("[%s] LPP acknowledgement received in IDLE state.", location_request->supi);
				ogs_lpp_free(&message);
				break;
            }

            /* Duplicate detected, acknowledge and end. */
            if(is_cp && location_request->lpp.session.duplicate_detected)
            {
                location_request->lpp.session.duplicate_detected = false;
                goto end;
            }

			/* Next steps depend on the LPP message type */
			switch(message.lpp_MessageBody->choice.c1->present)
            {
				case LPP_LPP_MessageBody__c1_PR_provideCapabilities:
					lmf_lpp_handle_provide_capabilities_message(&message, location_request);
					break;

				case LPP_LPP_MessageBody__c1_PR_requestAssistanceData:
					ogs_warn("LPP RequestAssistanceData message is currently not handled.");
					break;

				case LPP_LPP_MessageBody__c1_PR_provideLocationInformation:
					ogs_warn("LPP ProvideLocationInformation message is currently not handled.");
					break;

				case LPP_LPP_MessageBody__c1_PR_abort:
                    ogs_warn("LPP Abort message is currently not handled.");
                    break;

                case LPP_LPP_MessageBody__c1_PR_error:
                    ogs_warn("LPP Error message is currently not handled.");
                    break;

				default:
					ogs_warn("[%s] Unknown LPP message type received (%d).", location_request->supi, message.lpp_MessageBody->choice.c1->present);
					break;
			}
end:
			ogs_lpp_free(&message);

			/* If we are on control plane and do not have a response message, we generate an acknowledgement only */
            if(is_cp && !e->message)
            {
                /*
                 * Generate ACK LPP message and send it to the UE. Here, we do not have to retransmit,
                 * because an acknowledge is not acknowledged. :-)
                 */
                e->message = lpp_build_acknowledgement_message(&location_request->lpp.session);
                ogs_assert(e->message);
				is_ack = true;
            }

			/* Send LPP response message to target UE */
            if(e->message)
            {
                if(is_cp)
                {
					/* Store encoded LPP response message in LR if it is not just an acknowledgement. */
					if(!is_ack)
					{
						location_request->lpp_cp.pkbuf = e->message;
						e->message = 0;

						rv = lpp_send_to_amf(location_request, location_request->lpp_cp.pkbuf, LMF_TIMER_LPP);
						location_request->lpp.session.sqn_tx++;

						OGS_FSM_TRAN(s, &lpp_state_waiting);
					}

					else
					{
						/* Just an acknowledgement. Do not set the retransmission timer. */
						rv = lpp_send_to_amf(location_request, e->message, 0);
						ogs_info("[%s] Send ACK to target UE (SQN = %ld).", location_request->supi, location_request->lpp.session.sqn_rx);
					}
				}

				else
				{
                    up_context = lmf_find_lcs_up_context_by_supi(location_request->supi);
                    ogs_assert(up_context);
					rv = lpp_send_to_ue(up_context, e->message, location_request->correlation_id);

					/* If transaction is not marked as completed, we go back to waiting state. */
					if(!location_request->lpp.session.transaction_completed)
					{
						OGS_FSM_TRAN(s, &lpp_state_waiting);
					}
				}

				ogs_expect(rv == OGS_OK);
                ogs_assert(rv != OGS_ERROR);
			}

			break;

		/* This timer expires only when a LPP message was sent over control plane */
		case LMF_EVENT_LPP_TIMER:
	        switch (e->h.timer_id) {
    	        case LMF_TIMER_LPP:
 	               if (location_request->lpp_cp.retry_count >=
    	                lmf_timer_cfg(LMF_TIMER_LPP)->max_count) {
        	            ogs_warn("[%s] Retransmission of LPP message via control plane failed. "
            	            "Stop retransmission", location_request->supi);

                	    CLEAR_LMF_LR_TIMER(location_request->lpp_cp);

    	                /*
        	             * TS 37.355, 4.3.4.1:
            	         *
                	     * When an LPP message which requires acknowledgement is sent and not acknowledged,
						 * it is resent by the sender following a timeout period up to three times.
               		     */
                    	 location_request->lpp.terminate = true; //the caller frees everything (because ogs_fsm_dispatch checks state transition. So we can not remove everythi>
	                } else {
                        /* Retransmission of the last LPP message */
                        location_request->lpp_cp.retry_count++;
                    	ogs_assert(location_request->lpp_cp.pkbuf);
                	    ogs_info("[%s] Retransmission %d/%d of LPP message (SQN=%ld)", location_request->supi, location_request->lpp_cp.retry_count, lmf_timer_cfg(LMF_TIMER_LPP)->max_count, location_request->lpp.session.sqn_tx);
                    	rv = lpp_send_to_amf(location_request, location_request->lpp_cp.pkbuf, LMF_TIMER_LPP);
                    	ogs_expect(rv == OGS_OK);
                    	ogs_assert(rv != OGS_ERROR);
                	}
                	break;

	            default:
    	            ogs_error("Unknown timer event %s", lmf_timer_get_name(e->h.timer_id));
        	        break;
        	}
        	break;

		default:
			ogs_error("Unknown event %s", lmf_event_get_name(e));
			break;
	}

	/* Free received LPP message if present */
	if(e->message)
	{
		ogs_pkbuf_free(e->message);
		e->message = 0;
	}
}

void lpp_state_waiting(ogs_fsm_t *s, lmf_event_t *e)
{
    int rv;
    bool is_cp = false, is_ack = false;
    lmf_location_request_t *location_request = NULL;
    lmf_lcs_up_context_t *up_context = NULL;
	ogs_lpp_message_t message;

    ogs_assert(s);
    ogs_assert(e);

    lmf_sm_debug(e);

    location_request = lmf_location_request_find_by_id(e->lr_id);
    ogs_assert(location_request);

	switch (e->h.id) {
        case OGS_FSM_ENTRY_SIG:
			break;

		case OGS_FSM_EXIT_SIG:
            break;

		case LMF_EVENT_LPP_MESSAGE_CP:
            is_cp = true;
            OGS_GNUC_FALLTHROUGH;

        case LMF_EVENT_LPP_MESSAGE_UP:
            ogs_assert(e->message);
            ogs_debug("LPP message received via %s (%d B).", (is_cp) ? "control plane" : "user plane", e->message->len);

			/* Stop timer to prevent retransmission of last LPP message */
			CLEAR_LMF_LR_TIMER(location_request->lpp_cp);

			/* Decoding of LPP message */
            rv = ogs_lpp_decode(&message, e->message);
            if(rv != OGS_OK)
            {
                break;
            }

            ogs_pkbuf_free(e->message);
            e->message = 0;

            /* Check LPP message header depending on the current data plane */
            if(!verifyLPPMessage(&message, &location_request->lpp.session, is_cp, false))
            {
                ogs_lpp_free(&message);
				break;
            }

            /* Break, if message is just an acknowledgement */
            if(is_cp && !message.lpp_MessageBody)
            {
                OGS_FSM_TRAN(s, &lpp_state_idle);
                ogs_lpp_free(&message);
				break;
            }

            /* Duplicate detected, acknowledge and end. */
            if(is_cp && location_request->lpp.session.duplicate_detected)
            {
                location_request->lpp.session.duplicate_detected = false;
                goto end;
            }

			/* Next steps depend on the LPP message type */
            switch(message.lpp_MessageBody->choice.c1->present)
            {
                case LPP_LPP_MessageBody__c1_PR_provideCapabilities:
					lmf_lpp_handle_provide_capabilities_message(&message, location_request);
                    break;

                case LPP_LPP_MessageBody__c1_PR_requestAssistanceData:
                    ogs_warn("LPP RequestAssistanceData message is currently not handled.");
                    break;

                case LPP_LPP_MessageBody__c1_PR_provideLocationInformation:
                    ogs_warn("LPP ProvideLocationInformation message is currently not handled.");
                    break;

                case LPP_LPP_MessageBody__c1_PR_abort:
                    ogs_warn("LPP Abort message is currently not handled.");
                    break;

                case LPP_LPP_MessageBody__c1_PR_error:
                    ogs_warn("LPP Error message is currently not handled.");
                    break;

                default:
                    ogs_warn("[%s] Unknown LPP message type received (%d).", location_request->supi, message.lpp_MessageBody->choice.c1->present);
                    break;
            }

end:
			ogs_lpp_free(&message);

			/* If we are on control plane and do not have a response message, we generate an acknowledgement only */
            if(is_cp && !e->message)
            {
                /*
                 * Generate ACK LPP message and send it to the UE. Here, we do not have to retransmit,
                 * because an acknowledge is not acknowledged. :-)
                 */
                e->message = lpp_build_acknowledgement_message(&location_request->lpp.session);
                ogs_assert(e->message);
                is_ack = true;

				/* Go back to idle state afterwards */
				OGS_FSM_TRAN(s, &lpp_state_idle);
            }

            /* Send LPP response message to target UE */
            if(e->message)
            {
                if(is_cp)
                {
                    /* Store encoded LPP response message in LR if it is not just an acknowledgement. */
                    if(!is_ack)
                    {
                        location_request->lpp_cp.pkbuf = e->message;
                        e->message = 0;

                        rv = lpp_send_to_amf(location_request, location_request->lpp_cp.pkbuf, LMF_TIMER_LPP);
                    }

                    else
                    {
                        /* Just an acknowledgement. Do not set the retransmission timer. */
                        rv = lpp_send_to_amf(location_request, e->message, 0);
						ogs_info("[%s] Send ACK to target UE (SQN = %ld).", location_request->supi, location_request->lpp.session.sqn_rx);
                    }
                }

                else
                {
                    up_context = lmf_find_lcs_up_context_by_supi(location_request->supi);
                    ogs_assert(up_context);
					rv = lpp_send_to_ue(up_context, e->message, location_request->correlation_id);

					/* If transaction is marked as completed, we go back to idle state. */
                    if(location_request->lpp.session.transaction_completed)
                    {
                        OGS_FSM_TRAN(s, &lpp_state_idle);
                    }
                }

				ogs_expect(rv == OGS_OK);
                ogs_assert(rv != OGS_ERROR);
            }

			else
			{
				OGS_FSM_TRAN(s, &lpp_state_idle);
			}

            break;

		/* This timer expires only when a LPP message was sent over control plane */
		case LMF_EVENT_LPP_TIMER:
            switch (e->h.timer_id) {
                case LMF_TIMER_LPP:
                   if (location_request->lpp_cp.retry_count >=
                        lmf_timer_cfg(LMF_TIMER_LPP)->max_count) {
                        ogs_warn("[%s] Retransmission of LPP message via control plane failed. "
                            "Stop retransmission", location_request->supi);

                        CLEAR_LMF_LR_TIMER(location_request->lpp_cp);

                        /*
                         * TS 37.355, 4.3.4.1:
                         *
                         * When an LPP message which requires acknowledgement is sent and not acknowledged,
                         * it is resent by the sender following a timeout period up to three times.
                         */
                         location_request->lpp.terminate = true; //the caller frees everything (because ogs_fsm_dispatch checks state transition. So we can n>
                    } else {
                       /* Retransmission of the last LPP message */
                        location_request->lpp_cp.retry_count++;
                        ogs_assert(location_request->lpp_cp.pkbuf);
                        ogs_info("[%s] Retransmission %d/%d of LPP message (SQN=%ld)", location_request->supi, location_request->lpp_cp.retry_count, lmf_timer_cfg(LMF_TIMER_LPP)->max_count, location_request->lpp.session.sqn_tx);
                        rv = lpp_send_to_amf(location_request, location_request->lpp_cp.pkbuf, LMF_TIMER_LPP);
                        ogs_expect(rv == OGS_OK);
                        ogs_assert(rv != OGS_ERROR);
                    }
                    break;

                default:
                    ogs_error("Unknown timer event %s", lmf_timer_get_name(e->h.timer_id));
                    break;
            }
            break;

		default:
			ogs_error("Unknown event %s", lmf_event_get_name(e));
            break;
	}

	/* Free received encoded LPP message if present */
    if(e->message)
    {
        ogs_pkbuf_free(e->message);
        e->message = 0;
    }
}
