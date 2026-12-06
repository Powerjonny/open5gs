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
//#include "ngap-build.h"
//#include "ngap-handler.h"
//#include "ngap-path.h"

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
    ogs_pkbuf_t *pkbuf = NULL;

    SS_Invoke_t *invoke = NULL;
    SS_LCS_MOLRArg_t molr;

    ogs_assert(s);
    ogs_assert(e);

    amf_sm_debug(e);

    switch (e->h.id) {

        case OGS_FSM_ENTRY_SIG:
            break;

        case OGS_FSM_EXIT_SIG:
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
            if(rv != len)
            {
                ogs_error("LCS message was not fully decoded (%d/%d B)", rv, len);
                break;
            }

            /* Handle LCS message as part of Supplementary Services (SS) */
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
                        //TODO: Send a NAS error message back to UE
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
                        //TODO: Send a NAS error message back to UE
                        break;
                    }
                    invoke = message.components[0].choice.invoke;
                    ogs_assert(invoke);

                    /* Continue depending on operation value */
                    if(invoke->opCode.present != SS_MAP_OPERATION_PR_localValue)
                    {
                        ogs_warn("[%s] REGISTER(invoke) message operation is currently not supported.", amf_ue->supi);
                        //TODO: Send a NAS error message back to UE
                        break;
                    }

                    switch(invoke->opCode.choice.localValue)
                    {
                        /* Positioning initiation via MO-LR */
                        case SS_GSMMAPOperationLocalvalue_lcs_MOLR:
                            ogs_info("[%s] Received a MO-LR within a REGISTER(invoke) message (ID=%ld).", amf_ue->supi, invoke->invokeID);

                            /* Wrap a pkbuf around the included invoke parameter */
                            if(!invoke->invokeparameter || !invoke->invokeparameter->size)
                            {
                                ogs_error("[%s] MO-LR does not contain any parameter(s).", amf_ue->supi);
                                break;
                            }

                            /* Allocate pkbuf structure */
                            pkbuf = ogs_pkbuf_alloc(NULL, invoke->invokeparameter->size);
                            if (!pkbuf) {
                                ogs_error("ogs_pkbuf_alloc() failed");
                                break;
                            }
                            ogs_pkbuf_put(pkbuf, invoke->invokeparameter->size);
                            memcpy(pkbuf->data, invoke->invokeparameter->buf, invoke->invokeparameter->size);

                            /* Decoding included MOLRArg parameter */
                            rv = ogs_asn_decode_ber(&asn_DEF_SS_LCS_MOLRArg, (void*) &molr, sizeof(SS_LCS_MOLRArg_t), pkbuf);
                            if(rv != OGS_OK)
                            {
                                ogs_error("[%s] Decoding of MO-LR parameter (%d B) failed.", amf_ue->supi, invoke->invokeparameter->size);
                                ogs_pkbuf_free(pkbuf);
                                break;
                            }

                            if(pkbuf->len)
                            {
                                ogs_warn("[%s] MO-LR parameter was not fully decoded (%d/%d B).", amf_ue->supi, invoke->invokeparameter->size - pkbuf->len, invoke->invokeparameter->size);
                            }
                            ogs_pkbuf_free(pkbuf);
                            pkbuf = NULL;

                            /* TODO: Process MO-LR and create a new LR if needed. */
                            

                            break;

                        default:
                            ogs_warn("[%s] REGISTER(invoke) message (OPERATION=%ld) is currently not supported.", amf_ue->supi, invoke->opCode.choice.localValue);
                    }

                    break;

                case SS_MESSAGE_TYPE_PS_RELEASE_COMPLETE:
                    ogs_warn("[%s] RELEASE COMPLETE message is not handled in idle state.", amf_ue->supi);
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
