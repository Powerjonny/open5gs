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

void lpp_state_initial(ogs_fsm_t *s, lmf_event_t *e)
{
    ogs_assert(s);

    OGS_FSM_TRAN(s, &lpp_state_operational);
}

void lpp_state_final(ogs_fsm_t *s, lmf_event_t *e)
{
    ogs_assert(s);

	lmf_sm_debug(e);
}

void lpp_state_operational(ogs_fsm_t *s, lmf_event_t *e)
{
	int rv, i, len = 0;
	bool is_cp = false;
	lmf_location_request_t *location_request = NULL;
    lmf_pos_method_entry_t *method = NULL;
    lmf_lpp_build_params_t params;

	ogs_lpp_message_t message, lpp_molr[3];
    ogs_lpp_transaction_t *transaction = NULL;

	ogs_assert(s);
    ogs_assert(e);

    lmf_sm_debug(e);

    location_request = lmf_location_request_find_by_id(e->lr_id);
    ogs_assert(location_request);

    memset(&params, 0, sizeof(params));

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
                len = location_request->lpp_messages[i]->len;

                /* ASN.1 UPER decoding of received LPP message */
                rv = ogs_lpp_decode(lpp_molr + i, location_request->lpp_messages[i]);
                ogs_pkbuf_free(location_request->lpp_messages[i]);
                location_request->lpp_messages[i] = 0;

                if(rv != OGS_OK)
                {
                    ogs_warn("[%s] LPP message %d of MO-LR (%d B) could not be decoded.", location_request->supi, i+1, len);
                    continue;
                }

                else if(!lpp_molr[i].lpp_MessageBody || lpp_molr[i].lpp_MessageBody->present != LPP_LPP_MessageBody_PR_c1)
                {
                    ogs_warn("[%s] LPP message %d of MO-LR (%d B) has an invalid message body.", location_request->supi, i+1, len);
                    ogs_lpp_free(lpp_molr + i);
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
                            ogs_error("[%s] LPP RequestAssistanceData message found (MO-LR, location estimate).", location_request->supi);
                            break;
                        }
                        //TODO: handle request, create a new LPP transaction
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
                    //TODO: TS 37.355, 5.4.3: if the message type is an LPP RequestAssistanceData or RequestLocationInformation and some or all of the
                    //      requested information is not supported:
                    //      2> return any information that can be provided in a normal response, which includes indications on other
                    //          information that is not supported.
                    location_request->lpp.terminate = true;
                    return;
                }

                method = lmf_find_positioning_method_by_mode(location_request, false);

                /* If there is no suitable method, we can not satisfy the MO-LR. */
                if(!method)
                {
                    //TODO: generate empty provide assistance data message (see if branch above) + set @location_request->assistance_data to prevent sending an error to AMF!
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

                        goto req_cap;
                    }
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

                    else
                    {
                        /* Create new LPP transaction */
                        location_request->method = method;
                        transaction = ogs_lpp_create_transaction(&location_request->lpp.session, LPP_TRANSACTION_LOCATION_INFORMATION, LPP_TRANSACTION_INITIATOR_LMF, 0);
                        ogs_assert(transaction);

                        /* Build and send the RequestLocationInformation message to UE */
                        params.transaction = transaction;
                        rv = lmf_lpp_send_to_ue(lpp_build_request_location_information_message, location_request, &params, true);
                        ogs_expect(rv == OGS_OK);
                        ogs_assert(rv != OGS_ERROR);
                        return;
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

            /* If we are here, we terminate this state machine */
            location_request->lpp.terminate = true;

            break;

		case LMF_EVENT_LPP_REQUEST_CAPABILITIES:
req_cap:
            /* Create new LPP transaction */
            transaction = ogs_lpp_create_transaction(&location_request->lpp.session, LPP_TRANSACTION_CAPABILITIES, LPP_TRANSACTION_INITIATOR_LMF, 0);
            ogs_assert(transaction);

            ogs_info("[%s] New LPP transaction opened (%s, ID=%d)", location_request->supi, ogs_lpp_transaction_type_to_string(transaction->type), transaction->id);

			/* Build and send the RequestCapabilities message to UE */
            params.transaction = transaction;
            rv = lmf_lpp_send_to_ue(lpp_build_request_capabilities_message, location_request, &params, true);
    	    ogs_expect(rv == OGS_OK);
        	ogs_assert(rv != OGS_ERROR);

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

			/* Check LPP message header depending */
			if(!lmf_lpp_verify_message(&message, location_request, &transaction))
			{
				ogs_lpp_free(&message);
				break;
			}

			/* Next steps depend on the LPP message type */
			switch(message.lpp_MessageBody->choice.c1->present)
            {
				case LPP_LPP_MessageBody__c1_PR_provideCapabilities:
                    ogs_assert(transaction && transaction->type == LPP_TRANSACTION_CAPABILITIES
                                           && transaction->initiator == LPP_TRANSACTION_INITIATOR_LMF);
					lmf_lpp_handle_provide_capabilities_message(&message, location_request);

                    /* If there supported capabilities, we are looking for a suitable method */
                    if(location_request->lpp.capabilities.ue_assisted.mask_method &&
                        location_request->lpp.capabilities.ue_assisted.mask_meas)
                    {
                        /* Find suitable positioning methods in internal table */
                        method = lmf_find_positioning_method_by_mode(location_request, true);
                    }

                    /* Remove LPP transaction */
                    ogs_info("[%s] LPP transaction closed (%s, ID=%d)", location_request->supi, ogs_lpp_transaction_type_to_string(transaction->type), transaction->id);
                    ogs_lpp_remove_transaction(&location_request->lpp.session, transaction);

                    /* If we do not find a positioning method, we cancel the current location request. */
                    if(!method)
                    {
                        ogs_warn("[%s] Can not satisfy the location request (LCS ID=%d, missing capabilities).",
                                                        location_request->supi, location_request->correlation_id);

                        /* Control Plane: Send ACK to UE if desired */
                        if(is_cp && message.acknowledgement && message.acknowledgement->ackRequested)
                        {
                            rv = lmf_lpp_send_to_ue(lpp_build_acknowledgement_message, location_request, NULL, false);
                            ogs_expect(rv == OGS_OK);
                            ogs_assert(rv != OGS_ERROR);
                        }

                        location_request->lpp.terminate = true;
                        break;
                    }

                    /* Create new LPP transaction */
                    location_request->method = method;
                    transaction = ogs_lpp_create_transaction(&location_request->lpp.session, LPP_TRANSACTION_LOCATION_INFORMATION, LPP_TRANSACTION_INITIATOR_LMF, 0);
                    ogs_assert(transaction);
                    ogs_info("[%s] New LPP transaction opened (%s, ID=%d)", location_request->supi, ogs_lpp_transaction_type_to_string(transaction->type), transaction->id);

                    /* Build and send the RequestLocationInformation message to UE */
                    params.transaction = transaction;
                    if(message.acknowledgement && message.acknowledgement->ackRequested)
                    {
                        params.ack = true; // we do not have worry about the current data plane. ACK is only included on control plane. ;-)
                    }
                    rv = lmf_lpp_send_to_ue(lpp_build_request_location_information_message, location_request, &params, true);
                    ogs_expect(rv == OGS_OK);
                    ogs_assert(rv != OGS_ERROR);

					break;

				case LPP_LPP_MessageBody__c1_PR_requestAssistanceData:
                    /* RequestAssistanceData messages always open a new transaction (TS 37.355, 5.2) */
                    ogs_assert(!transaction);

                    /* If there is no transaction ID, we send an error message to UE */
                    if(!message.transactionID)
                    {
                        params.code = LPP_CommonIEsError__errorCause_lppMessageHeaderError;

                        /* If an ACK is requested, we will include it in the error message */
                        if(message.acknowledgement && message.acknowledgement->ackRequested)
                        {
                            params.ack = true;
                        }

                        rv = lmf_lpp_send_to_ue(lpp_build_error_message, location_request, &params, true);
                        ogs_expect(rv == OGS_OK);
                        ogs_assert(rv != OGS_ERROR);

                        break;
                    }

                    /* Create a new LPP transaction */
                    transaction = ogs_lpp_create_transaction(&location_request->lpp.session, LPP_TRANSACTION_ASSISTANCE_DATA,
                                LPP_TRANSACTION_INITIATOR_UE, message.transactionID->transactionNumber);
                    ogs_assert(transaction);
                    ogs_info("[%s] New LPP transaction opened (%s, ID=%d)", location_request->supi, ogs_lpp_transaction_type_to_string(transaction->type), transaction->id);

					//TODO: Handle Request Assistance Data message, look up a suitable method to provide assistance data (temporarily switch positioning mode of location request!)
                    // If no data can be provided, send an empty ProvideAssistanceData message to UE (TS 37.355, 5.4.3)
					break;

				case LPP_LPP_MessageBody__c1_PR_provideLocationInformation:
					ogs_assert(transaction && transaction->type == LPP_TRANSACTION_LOCATION_INFORMATION
                                           && transaction->initiator == LPP_TRANSACTION_INITIATOR_LMF);
                    ogs_assert(location_request->method);
                    ogs_assert(location_request->mode != POS_MODE_UE_BASED);

                    /* Handle ProvideLocation Information message */
                    lmf_lpp_handle_provide_location_information_message(&message, location_request);

                    /* Remove LPP transaction */
                    ogs_info("[%s] LPP transaction closed (%s, ID=%d)", location_request->supi, ogs_lpp_transaction_type_to_string(transaction->type), transaction->id);
                    ogs_lpp_remove_transaction(&location_request->lpp.session, transaction);

                    /* Sending ACK to UE if requested */
                    if(message.acknowledgement && message.acknowledgement->ackRequested)
                    {
                        rv = lmf_lpp_send_to_ue(lpp_build_acknowledgement_message, location_request, NULL, false);
                        ogs_expect(rv == OGS_OK);
                        ogs_assert(rv != OGS_ERROR);
                    }

                    /* Do the received location information match the previously assigned positioning method's requirements? */
                    if((location_request->method->method & location_request->lpp.loc_information.mask_method) != location_request->method->method ||
                       (location_request->method->other.needed & location_request->lpp.loc_information.mask_meas) != location_request->method->other.needed)
                    {
                        ogs_warn("[%s] Can not satisfy the location request (LCS ID=%d, missing location information).",
                                                        location_request->supi, location_request->correlation_id);
                        location_request->lpp.terminate = true;
                        break;
                    }
                    ogs_assert(location_request->lpp.loc_information.req);

                    /* Execute the target positioning method */
                    ogs_info("[%s] Execute positioning method (%s, LCS ID=%d, mode=%s, method=%s)",
                        location_request->supi, (location_request->is_molr) ? "MO-LR" : "", location_request->correlation_id, lmf_get_positioning_mode_name(location_request->mode),
                        lmf_get_positioning_method_name(method->method));
                    location_request->location = method->other.estimate(location_request);

                    location_request->lpp.terminate = true;
					break;

				case LPP_LPP_MessageBody__c1_PR_abort:
                    ogs_assert(transaction);

                    ogs_info("[%s] LPP transaction aborted (%s, ID=%d)", location_request->supi, ogs_lpp_transaction_type_to_string(transaction->type), transaction->id);
                    ogs_lpp_remove_transaction(&location_request->lpp.session, transaction);
                    break;

                case LPP_LPP_MessageBody__c1_PR_error:
                    ogs_warn("LPP Error message is currently not handled.");
                    break;

				default:
					ogs_warn("[%s] Unknown LPP message type received (%d).", location_request->supi, message.lpp_MessageBody->choice.c1->present);
					break;
			}

            /* Free received LPP message */
			ogs_lpp_free(&message);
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
                	    ogs_info("[%s] Retransmission %d/%d of LPP message (SQN=%d)",
                            location_request->supi, location_request->lpp_cp.retry_count, lmf_timer_cfg(LMF_TIMER_LPP)->max_count, location_request->lpp.session.sqn_tx);
                    	rv = lmf_lpp_send_to_ue(NULL, location_request, NULL, true);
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
