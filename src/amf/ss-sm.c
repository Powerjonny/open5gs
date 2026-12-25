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
#include "ss-handler.h"
#include "ss-build.h"
#include "ss-path.h"

void ss_state_initial(ogs_fsm_t *s, amf_event_t *e)
{
    ogs_assert(s);

    amf_sm_debug(e);

    OGS_FSM_TRAN(s, &ss_state_operational);
}

void ss_state_final(ogs_fsm_t *s, amf_event_t *e)
{
    ogs_assert(s);

    amf_sm_debug(e);
}

void ss_state_operational(ogs_fsm_t *s, amf_event_t *e)
{
    int rv, len;
    ogs_ss_message_t message;
    amf_ue_t *amf_ue = NULL;
    amf_ss_transaction_t *transaction = NULL;
    amf_ss_build_param_t params;

    ogs_assert(s);
    ogs_assert(e);

    amf_sm_debug(e);

    switch (e->h.id) {

        case OGS_FSM_ENTRY_SIG:
            break;

        case OGS_FSM_EXIT_SIG:
            break;

        case AMF_EVENT_SS_TIMER:
            switch (e->h.timer_id) {
                case AMF_TIMER_SS_INACTIVITY:
                    ogs_assert(e->amf_ue_id);
                    ogs_assert(e->ss_transaction_id);

                    /* Get AMF UE and SS transaction */
                    amf_ue = amf_ue_find_by_id(e->amf_ue_id);
                    ogs_assert(amf_ue);

                    transaction = amf_find_ss_transaction_by_id(e->ss_transaction_id);
                    ogs_assert(transaction);

                    memset(&params, 0, sizeof(params));

                    /* 1st expiration: Send RELEASE COMPLETE to UE */
                    if(transaction->inactivity.count == 0)
                    {
                        /* Send RELEASE COMPLETE message to UE */
                        params.transaction_id = transaction->transaction_id;

                        rv = amf_ss_send_to_ue(amf_ue, amf_ss_build_release_complete, &params);
                        ogs_expect(rv == OGS_OK);
                        ogs_assert(rv == OGS_OK);

                        /* Restart inactivity timer */
                        ogs_timer_start(transaction->inactivity.timer, amf_timer_cfg(e->h.timer_id)->duration);
                        transaction->inactivity.count++;
                    }

                    /* Afterwards: Remove SS transaction */
                    else
                    {
                        ogs_warn("[%s] Inactivity timer for SS transaction (ID=%d) expired twice. Remove SS transaction.",
                                                                                            amf_ue->supi, transaction->transaction_id);

                        amf_remove_ss_transaction(transaction);
                    }
                    break;

                default:
                    ogs_error("Unknown timer event %s", amf_timer_get_name(e->h.timer_id));
                    break;
            }
            break;

        case AMF_EVENT_SS_UE_POSITION:
            /*
             * TS 24.080, p. 42 (lcs-MOLRRes):
             *
             * The locationEstimate and the add-locationEstimate parameters shall not be sent if
             * the supportedGADShapes parameter has been received in LCS-MOLRArg
             * and the shape encoded in locationEstimate or add-LocationEstimate is not marked
             * as supported in supportedGADShapes. In such a case LCS-MOLRArg
             * shall be rejected with error FacilityNotSupported with additional indication
             * shapeOfLocationEstimateNotSupported.
             */
            break;

        case AMF_EVENT_SS_MESSAGE:
            ogs_assert(e->pkbuf);
            ogs_assert(e->amf_ue_id);

            /* Get AMF UE reference */
            amf_ue = amf_ue_find_by_id(e->amf_ue_id);
            ogs_assert(amf_ue);

            ogs_info("Encoded SS message received (%d B).", e->pkbuf->len);

            /* Decoding of SS message */
            len = e->pkbuf->len;
            rv = ogs_ss_decode(&message, e->pkbuf);
            ogs_pkbuf_free(e->pkbuf);
            e->pkbuf = NULL;

            if(rv != len)
            {
                ogs_error("SS message was not fully decoded (%d/%d B)", rv, len);
                break;
            }

            /*
             * Handle LCS message as part of Supplementary Services (SS):
             *
             * TS 24.010, 2.2.5.1:
             *
             * The MS or the network starts the transaction by transferring a REGISTER message across the radio interface.
             * This transaction is identified by the transaction identifier associated with the REGISTER message, and the
             * Invoke identifier present in the component part of the Facility information element. Following the REGISTER
             * message one or more FACILITY messages may be transmitted, all of them related by the use of the same transaction
             * identifier. If the transaction is no longer used, it shall be released by sending a RELEASE COMPLETE message.
             */
            switch(message.header.message_type)
            {
                case SS_MESSAGE_TYPE_PS_FACILITY:
                    /* Handle included component: We assume currently 1 invoke component */
                    if(!message.num_components || message.components[0].present != SS_Component_PR_invoke)
                    {
                        ogs_warn("[%s] Only FACILITY message with an invoke components is currently handled.", amf_ue->supi);
                        break;
                    }

                    /* Looking for the target transaction to which the FACILITY message is assigned */
                    transaction = amf_find_ss_transaction_by_supi_tid(amf_ue->supi, message.header.transaction_identifier);
                    if(!transaction)
                    {
                        ogs_warn("[%s] SS transaction (ID=%d) not found. Ignoring FACILITY message.", amf_ue->supi, (message.header.transaction_identifier & 0b111));
                        break;
                    }

                    /* Break, if we are waiting for RELEASE COMPLETE message from UE side */
                    if(transaction->inactivity.count > 0)
                    {
                        ogs_warn("[%s] RELEASE COMPLETE for SS transaction (%d) was already sent. Ignoring FACILITY message.",
                                                                               transaction->supi, transaction->transaction_id);
                        break;
                    }

                    /* Stop SS transaction inactivity timer */
                    CLEAR_SS_TRANSACTION_TIMER(transaction->inactivity);

                    /* Handle included Invoke component */
                    rv = amf_ss_handle_invoke_component(amf_ue, message.components[0].choice.invoke, transaction);
                    if(rv != OGS_OK)
                    {
                        ogs_warn("[%s] FACILITY(invoke) message of SS transaction (ID=%d) could not be handled.", amf_ue->supi, transaction->transaction_id);

                        /*
                         * Set timer counter to 1 to skip retransmission of RELEASE COMPLETE message
                         * because RELEASE COMPLETE with error was already sent to UE (@rv != OGS_OK).
                         */
                        transaction->inactivity.count = 1;
                    }

                    /* Restart SS transaction inactivity timer */
                    ogs_timer_start(transaction->inactivity.timer, amf_timer_cfg(AMF_TIMER_SS_INACTIVITY)->duration);
                    break;

                case SS_MESSAGE_TYPE_PS_REGISTER:
                    /* Check SS version support */
                    if((message.choice.register_ue.presencemask & SS_REGISTER_UE_TO_NETWORK_SS_VERSION_PRESENT) == 0)
                    {
                        ogs_warn("[%s] REGISTER message does not contain a SS version indicator.", amf_ue->supi);
                    }

                    /* Handle included component: We assume currently 1 invoke component */
                    if(!message.num_components || message.components[0].present != SS_Component_PR_invoke)
                    {
                        ogs_warn("[%s] Received REGISTER message does not contain an invoke component.", amf_ue->supi);
                        break;
                    }

                    /* Create a new SS transaction */
                    transaction = amf_create_ss_transaction(amf_ue->supi, message.header.transaction_identifier);
                    if(!transaction)
                    {
                        ogs_warn("[%s] SS transaction (ID=%d) already exists. Ignoring received REGISTER message.",
                                            amf_ue->supi, (0b111 & message.header.transaction_identifier));
                        break;
                    }

                    /* Handle included Invoke component */
                    rv = amf_ss_handle_invoke_component(amf_ue, message.components[0].choice.invoke, transaction);
                    if(rv != OGS_OK)
                    {
                        /* Start inactivity timer (because RELEASE COMPLETE with error was already sent to UE) */
                        transaction->inactivity.count = 1;
                        ogs_timer_start(transaction->inactivity.timer, amf_timer_cfg(AMF_TIMER_SS_INACTIVITY)->duration);
                        break;
                    }

                    ogs_info("[%s] SS transaction (ID=%d, OP=%ld) successfully opened.", transaction->supi,
                                                                    transaction->transaction_id, transaction->operation_code);
                    break;

                case SS_MESSAGE_TYPE_PS_RELEASE_COMPLETE:
                    /* Looking for the target transaction that shall be released */
                    transaction = amf_find_ss_transaction_by_supi_tid(amf_ue->supi, message.header.transaction_identifier);
                    if(!transaction)
                    {
                        ogs_warn("[%s] SS transaction (ID=%d) not found. Ignoring RELEASE COMPLETE message.", amf_ue->supi, (message.header.transaction_identifier & 0b111));
                        break;
                    }

                    /* Removing corresponding SS transaction */
                    ogs_info("[%s] RELEASE COMPLETE message received. SS transaction (ID=%d) will be closed.", amf_ue->supi, transaction->transaction_id);
                    amf_remove_ss_transaction(transaction);
                    break;

                default:
                    ogs_warn("[%s] Unknown SS message received (%.2x).", amf_ue->supi, message.header.message_type);
            }

            /* Free message contents */
            ogs_ss_free(&message);
            break;

        default:
            ogs_error("Unknown event %s", amf_event_get_name(e));
            break;

    }

    /* Free allocated resources */
    if(e->pkbuf)
    {
        ogs_pkbuf_free(e->pkbuf);
        e->pkbuf = 0;
    }
}
