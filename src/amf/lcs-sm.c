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
#include "sbi-path.h"
#include "nlmf-build.h"
#include "lcs-path.h"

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
    char *gmlc_id = NULL;
    ogs_ss_message_t message;
    amf_ue_t *amf_ue;
    ogs_pkbuf_t *pkbuf = NULL;
    ogs_sbi_nf_instance_t *nf = NULL;
    amf_location_request_t *location_request = NULL;

    amf_lcs_build_param_t params;

    SS_Invoke_t *invoke = NULL;
    SS_LCS_MOLRArg_t *molr = NULL;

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
            if(rv != len)
            {
                ogs_error("LCS message was not fully decoded (%d/%d B)", rv, len);
                break;
            }

            /* Handle LCS message as part of Supplementary Services (SS) */
            memset(&params, 0, sizeof(params));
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

                    //TODO: Move the following code to a separate function, e.g. called amf_lcs_handle_invoke_component()
                    invoke = message.components[0].choice.invoke;
                    ogs_assert(invoke);

                    /* Continue depending on operation value */
                    if(invoke->opCode.present != SS_MAP_OPERATION_PR_localValue)
                    {
                        ogs_warn("[%s] REGISTER(invoke) message operation is currently not supported.", amf_ue->supi);

                        /* Send Reject message to UE */
                        params.code = SS_InvokeProblem_unrecognizedOperation;
                        params.invoke_id = invoke->invokeID;
                        params.transaction_id = message.header.transaction_identifier;
                        params.problem = SS_Reject__problem_PR_invokeProblem;

                        rv = amf_lcs_send_to_ue(amf_ue, amf_lcs_build_reject, &params);
                        ogs_expect(rv == OGS_OK);
                        ogs_assert(rv == OGS_OK);
                        break;
                    }

                    switch(invoke->opCode.choice.localValue)
                    {
                        /* Positioning initiation via MO-LR */
                        case SS_GSMMAPOperationLocalvalue_lcs_MOLR:
                            ogs_info("[%s] Received a MO-LR within a REGISTER(invoke) message (ID=%ld).", amf_ue->supi, invoke->invokeID);

                            /* Check if there is already a LR for this transaction ID */
                            if(amf_find_location_request_by_transaction_id(amf_ue->supi, message.header.transaction_identifier) != NULL)
                            {
                                ogs_error("[%s] MO-LR rejected due to duplicated transaction ID (%d).", amf_ue->supi, message.header.transaction_identifier);
                                break;
                            }

                            /* Wrap a pkbuf around the included invoke parameter */
                            if(!invoke->invokeparameter || !invoke->invokeparameter->size)
                            {
                                ogs_error("[%s] MO-LR does not contain any parameter(s).", amf_ue->supi);
                                //TODO: Send SS reject message with invoke problem mistyped parameter
                                break;
                            }

                            /* Allocate pkbuf structure */
                            pkbuf = ogs_pkbuf_alloc(NULL, invoke->invokeparameter->size);
                            if (!pkbuf) {
                                ogs_error("ogs_pkbuf_alloc() failed");

                                /* Send ReturnError message to UE */
                                params.code = SS_GSMMAPLocalErrorcode_systemFailure;
                                params.invoke_id = invoke->invokeID;
                                params.transaction_id = message.header.transaction_identifier;

                                rv = amf_lcs_send_to_ue(amf_ue, amf_lcs_build_return_error, &params);
                                ogs_expect(rv == OGS_OK);
                                ogs_assert(rv == OGS_OK);
                                break;
                            }
                            ogs_pkbuf_put(pkbuf, invoke->invokeparameter->size);
                            memcpy(pkbuf->data, invoke->invokeparameter->buf, invoke->invokeparameter->size);

                            /* Decoding included MOLRArg parameter */
                            molr = ogs_calloc(1, sizeof(SS_LCS_MOLRArg_t));
                            ogs_assert(molr);
                            rv = ogs_asn_decode_ber(&asn_DEF_SS_LCS_MOLRArg, (void*) molr, sizeof(SS_LCS_MOLRArg_t), pkbuf);
                            if(rv != OGS_OK)
                            {
                                ogs_error("[%s] Decoding of MO-LR parameter (%d B) failed.", amf_ue->supi, invoke->invokeparameter->size);
                                ogs_pkbuf_free(pkbuf);
                                ogs_free(molr);
                                molr = 0;

                                /* Send ReturnError message to UE */
                                params.code = SS_GSMMAPLocalErrorcode_systemFailure;
                                params.invoke_id = invoke->invokeID;
                                params.transaction_id = message.header.transaction_identifier;

                                rv = amf_lcs_send_to_ue(amf_ue, amf_lcs_build_return_error, &params);
                                ogs_expect(rv == OGS_OK);
                                ogs_assert(rv == OGS_OK);

                                break;
                            }

                            if(pkbuf->len)
                            {
                                ogs_warn("[%s] MO-LR parameter was not fully decoded (%d/%d B).", amf_ue->supi, invoke->invokeparameter->size - pkbuf->len, invoke->invokeparameter->size);
                            }
                            ogs_pkbuf_free(pkbuf);
                            pkbuf = NULL;

                            /* Process MO-LR and create a new LR if needed. */
                            switch(molr->molr_Type)
                            {
                                case SS_LCS_MOLRArg__molr_Type_locationEstimate:
                                    /*
                                     * TS 23.273, 6.2, step 2:
                                     *
                                     * If the UE is requesting its own location or that its own location is sent to
                                     * an LCS client or AF, this message carries LCS requested QoS information (...),
                                     * the requested maximum age of location, the requested type of location (...),
                                     * and optionally for a current location, a scheduled location time.
                                     */
                                    if(!molr->lcs_QoS || !molr->locationType)
                                    {
                                        ogs_error("[%s] LCS QoS and/or location type is missing in MO-LR.", amf_ue->supi);
                                        //TODO: SS reject with mistyped parameter
                                        break;
                                    }

                                    /*
                                     * [...] If the UE is requesting that its location be sent to an LCS client, the message
                                     * shall include the identity of the LCS client or the AF, and may include the address
                                     * of the address of the GMLC through which the LCS client or AF (via NEF) should be
                                     * accessed. In addition, a Service Type indicates which MO-LR service of the LCS client
                                     * is requested by the UE may be included. The message also may include a pseudonym
                                     * indicator to indicate a pseudonym should be assigned by the network and transferred
                                     * to the LCS client as the UE's identity.
                                     */
                                    if(molr->lcsClientExternalID)
                                    {
                                        //TODO: implement forwarding to an LCS client via GMLC
                                        ogs_error("[%s] Forwarding of the UE's location to an LCS client or AF is currently not implemented.", amf_ue->supi);
                                        //TODO: send error message back to UE (reject with mistyped parameter)
                                        break;
                                    }

                                    /*
                                     * [...] For a LCS 5GC-MO-LR requesting location transfer to an LCS Client or AF, the AMF
                                     * shall assign a GMLC address, i.e., VGMLC address, which is stored in the AMF. If a
                                     * VGMLC address is not available, the AMF may reject the location request.
                                     *
                                     * NOTE:
                                     * The specification is unclear at this point: In step 7 of TS 23.273, 6.2 (MO-LR procedure),
                                     * we need a VGMLC address. Steps 8 - 11 are skipped, when no forwarding to a LCS Client or AF
                                     * is desired. Therefore, GMLC interactions will take place. So, we assign a GMLC address here.
                                     * Furthermore, if a GMLC is not available, we generally reject the location request by sending
                                     * an ReturnError message back to the target UE with error cause "systemFailure".
                                     */
                                    ogs_list_for_each(&ogs_sbi_self()->nf_instance_list, nf) {
                                        ogs_assert(nf);

                                        if(nf->nf_type == OpenAPI_nf_type_GMLC && nf->nf_status == OpenAPI_nf_status_REGISTERED)
                                        {
                                            gmlc_id = ogs_strdup(NF_INSTANCE_ID(nf));;
                                            break;
                                        }
                                    }

                                    if(!gmlc_id)
                                    {
                                        ogs_error("[%s] No GMLC instance available. Rejecting received MO-LR.", amf_ue->supi);

                                        params.code = SS_GSMMAPLocalErrorcode_systemFailure;
                                        params.invoke_id = invoke->invokeID;
                                        params.transaction_id = message.header.transaction_identifier;

                                        rv = amf_lcs_send_to_ue(amf_ue, amf_lcs_build_return_error, &params);
                                        ogs_expect(rv == OGS_OK);
                                        ogs_assert(rv == OGS_OK);

                                        break;
                                    }

                                    /*
                                     * [...] The AMF verifies the subscription profile of the UE an decides if
                                     * the requested service is allowed or not by checking the Mobile Originated
                                     * data retrieved from UDM during the UE Registration Procedure.
                                     */
                                    if(!amf_ue->lcs_mo_data.basic_self_location
                                       || (molr->lcsClientExternalID && !amf_ue->lcs_mo_data.transfer_to_third_party))
                                    {
                                        ogs_error("[%s] Requested MO-LR service (own location%s is not allowed.",
                                            amf_ue->supi, (molr->lcsClientExternalID) ? ", transfer to LCS client)" : ")");
                                        //TODO: Send error message back to UE
                                        break;
                                    }


                                    /*
                                     * [...] If the requested type of location is "current or last known location" and the
                                     * requested maximum age of location information is available, the AMF verifies whether
                                     * it stores the previously obtained location estimate and related timestamp (if available)
                                     * of the target UE. If the AMF stores the location estimate and the related timestamp (...),
                                     * and the location estimate satisfies the requested accuracy and the maximum age of the
                                     * location, the AMF skips steps 3 - 6 (no DetermineLocation service of a LMF is used).
                                     */
                                    if(molr->locationType->locationEstimateType == SS_LCS_MOLRArg__locationType__locationEstimateType_currentOrLastKnownLocation &&
                                       molr->ageOfLocationInfo)
                                    {
                                        //TODO: Implement storing of last LR result of this UE and then check if we can skip LMF usage.
                                        ogs_warn("[%s] Storage of last UE location is currently missing. Determine new position instead.", amf_ue->supi);
                                    }

                                    /*
                                     * Check, if there is already a LR for this UE
                                     * using the received Invoke ID.
                                     */
                                    if(amf_find_location_request_by_invoke_id(amf_ue->supi, invoke->invokeID) != NULL)
                                    {
                                        ogs_error("[%s] MO-LR rejected due to duplicated Invoke ID.", amf_ue->supi);

                                        params.code = SS_InvokeProblem_duplicateInvokeID;
                                        params.invoke_id = invoke->invokeID;
                                        params.transaction_id = message.header.transaction_identifier;
                                        params.problem = SS_Reject__problem_PR_invokeProblem;

                                        rv = amf_lcs_send_to_ue(amf_ue, amf_lcs_build_reject, &params);
                                        ogs_expect(rv == OGS_OK);
                                        ogs_assert(rv == OGS_OK);

                                        break;
                                    }

                                    /*
                                     * Looking for a suitable LMF instance via NRF. Then:
                                     * Create a new location request and store the MO-LR data in its context.
                                     */
                                    ogs_list_for_each(&ogs_sbi_self()->nf_instance_list, nf) {
                                        ogs_assert(nf);

                                        if(nf->nf_type == OpenAPI_nf_type_LMF && nf->nf_status == OpenAPI_nf_status_REGISTERED)
                                        {
                                            location_request = amf_create_location_request(amf_ue->supi, nf, LOCATION_REQUEST_MOBILE_ORIGINATED, molr);
                                            break;
                                        }
                                    }

                                    if(!location_request)
                                    {
                                        ogs_error("[%s] No LMF for determining UE's current location found.", amf_ue->supi);

                                        params.code = SS_GSMMAPLocalErrorcode_systemFailure;
                                        params.invoke_id = invoke->invokeID;
                                        params.transaction_id = message.header.transaction_identifier;

                                        rv = amf_lcs_send_to_ue(amf_ue, amf_lcs_build_return_error, &params);
                                        ogs_expect(rv == OGS_OK);
                                        ogs_assert(rv == OGS_OK);

                                        break;
                                    }
                                    molr = 0; //address is stored in LR now.

                                    /* Store target GMLC NF ID */
                                    location_request->gmlc_id = gmlc_id;
                                    gmlc_id = 0; //address is stored in LR now.

                                    /* Store Transaction and Invoke ID of received message in LR data */
                                    location_request->molr.transaction_id = message.header.transaction_identifier;
                                    location_request->molr.invoke_id = invoke->invokeID;

                                    /* Invoke DetermineLocation service towards selected LMF */
                                    ogs_sbi_discovery_option_t *discovery_option = ogs_sbi_discovery_option_new();
                                    ogs_assert(discovery_option);
                                    ogs_sbi_discovery_option_set_target_nf_instance_id(discovery_option, location_request->lmf_id);

                                    rv = amf_ue_sbi_discover_and_send(OGS_SBI_SERVICE_TYPE_NLMF_LOC, discovery_option, amf_nlmf_build_determine_location_request, amf_ue, 0, (void*)location_request);
                                    ogs_expect(rv == OGS_OK);
                                    ogs_assert(rv != OGS_ERROR);
                                    break;

                                case SS_LCS_MOLRArg__molr_Type_assistanceData:
                                    ogs_warn("[%s] Requesting Assistance Data via MO-LR is currently not supported.", amf_ue->supi);
                                    break;

                                default:
                                    ogs_warn("[%s] MO-LR type (%.2lx) is not supported.", amf_ue->supi, molr->molr_Type);
                            }

                            /* Free decoded MOLRArg parameter */
                            if(molr)
                            {
                                ogs_asn_free(&asn_DEF_SS_LCS_MOLRArg, (void*) molr);
                                ogs_free(molr);
                                molr = 0;
                            }

                            if(gmlc_id)
                            {
                                ogs_free(gmlc_id);
                            }
                            break;

                        default:
                            ogs_warn("[%s] REGISTER(invoke) message (OPERATION=%ld) is currently not supported.", amf_ue->supi, invoke->opCode.choice.localValue);
                    }

                    break;

                case SS_MESSAGE_TYPE_PS_RELEASE_COMPLETE:
                    ogs_warn("[%s] RELEASE COMPLETE message is currently not handled.", amf_ue->supi);
                    //TODO: mark LR as released if present => remove it, if DetermineLocation response is received.
                    //TODO: If the REGISTER message had an error (not the component), we did not send an error message. Therefore it could be
                    //      that there is no LR for the Transaction ID. In this case, we give a warning as debug output.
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
