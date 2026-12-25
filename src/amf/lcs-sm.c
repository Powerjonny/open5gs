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
#include "lcs-handler.h"

void lcs_state_initial(ogs_fsm_t *s, amf_event_t *e)
{
    ogs_assert(s);

    amf_sm_debug(e);

    OGS_FSM_TRAN(s, &lcs_state_idle);
}

void lcs_state_final(ogs_fsm_t *s, amf_event_t *e)
{
    ogs_assert(s);

    amf_sm_debug(e);
}

/* Waiting for a REGISTER message to initiate a LCS session */
void lcs_state_idle(ogs_fsm_t *s, amf_event_t *e)
{
    int rv, len;
    ogs_ss_message_t message;
    amf_ue_t *amf_ue;

    ogs_assert(s);
    ogs_assert(e);

    amf_sm_debug(e);

    switch (e->h.id) {

        case OGS_FSM_ENTRY_SIG:
            break;

        case OGS_FSM_EXIT_SIG:
            break;

        case AMF_EVENT_LCS_UE_POSITION:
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

        case AMF_EVENT_LCS_MESSAGE:
            ogs_assert(e->pkbuf);
            ogs_assert(e->amf_ue_id);

            /* Get AMF UE reference */
            amf_ue = amf_ue_find_by_id(e->amf_ue_id);
            ogs_assert(amf_ue);

            ogs_info("Encoded LCS message received (%d B).", e->pkbuf->len);

            /* Decoding of LCS message */
            len = e->pkbuf->len;
            rv = ogs_ss_decode(&message, e->pkbuf);
            ogs_pkbuf_free(e->pkbuf);
            e->pkbuf = NULL;

            if(rv != len)
            {
                ogs_error("LCS message was not fully decoded (%d/%d B)", rv, len);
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
                    ogs_warn("[%s] FACILITY message is not handled in idle state.", amf_ue->supi);
                    break;

                case SS_MESSAGE_TYPE_PS_REGISTER:
                    if(message.present != SS_MESSAGE_REGISTER_UE_TO_NETWORK_PRESENT ||
                       !message.num_components)
                    {
                        ogs_error("[%s] REGISTER message is invalid.", amf_ue->supi);
                        break;
                    }

                    /* Check SS version support */
                    if((message.choice.register_ue.presencemask & SS_REGISTER_UE_TO_NETWORK_SS_VERSION_PRESENT) == 0)
                    {
                        ogs_warn("[%s] REGISTER message does not contain a SS version indicator.", amf_ue->supi);
                    }

                    /* Handle included component: We assume currently 1 invoke component */
                    if(message.components[0].present != SS_Component_PR_invoke)
                    {
                        ogs_warn("[%s] Only REGISTER message with an invoke components is currently handled.", amf_ue->supi);
                        break;
                    }

                    /* Handle included Invoke component */
                    rv = amf_lcs_handle_invoke_component(amf_ue, message.components[0].choice.invoke, message.header.transaction_identifier);
                    if(rv == OGS_OK)
                    {
                        //TODO: SS-Transaktion zum UE-Kontext hinzufügen (Liste mit TID, aktuelle Invoke ID, OP-Code der Invoke-Komponente
                        //TODO: Funktion zur Suche eines LR via Transaktions-ID entfernen, genauso die Suchfunktion für die LR via Invoke-ID
                        //TODO: Stattdessen: Eine Suchfunktion, um auf Basis einer TID die aktuelle SS-Transaktion zu finden und ggf. einen Abgleich mit der letzten Invoke ID zu machen.
                        //TODO: Wenn doppelte Invoke ID, dann Reject mit duplicated Invoke ID an UE senden!
                    }

                    break;

                case SS_MESSAGE_TYPE_PS_RELEASE_COMPLETE:
                    ogs_warn("[%s] RELEASE COMPLETE message is currently not handled.", amf_ue->supi);
                    //TODO: mark LR as released if present => remove it, if DetermineLocation response is received.
                    //TODO: If the REGISTER message had an error (not the component), we did not send an error message. Therefore it could be
                    //      that there is no LR for the Transaction ID. In this case, we give a warning as debug output. => TS 24.010, 3.7.3a): If a RELEASE COMPLETE message is received specifying a transaction identifier that is not recognised as
                    //      relating to a call independent SS transaction that is in progress then the message shall be ignored. 
                    //TODO: implement a internal list in AMF context that stores ongoing SS transactions (just transaction ID, and procedure type (e.g. MO-LR))
                    break;

                default:
                    ogs_warn("[%s] Unknown LCS message received (%.2x).", amf_ue->supi, message.header.message_type);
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
    }
}

/* Waiting for a FACILITY message to continue the LCS session */
void lcs_state_operational(ogs_fsm_t *s, amf_event_t *e)
{
//    int r;

//    ogs_pkbuf_t *pkbuf = NULL;


    ogs_assert(s);
    ogs_assert(e);

    amf_sm_debug(e);

    switch (e->h.id) {

        case OGS_FSM_ENTRY_SIG:
            break;

        case OGS_FSM_EXIT_SIG:
            //TODO: Clear LCS session timer
            break;

        case AMF_EVENT_LCS_UE_POSITION:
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

        case AMF_EVENT_LCS_MESSAGE:
            break;

        case AMF_EVENT_LCS_TIMER:
            switch (e->h.timer_id) {
                case AMF_TIMER_LCS_SESSION:
                   //TODO: Send RELEASE COMPLETE to UE, clear timer and go back to IDLE state
                   break;

                default:
                    ogs_error("Unknown timer event %s", amf_timer_get_name(e->h.timer_id));
                    break;
            }
            break;

        default:
            ogs_error("Unknown event %s", amf_event_get_name(e));
            break;

    }
}
