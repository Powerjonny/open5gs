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
#include "sbi-path.h"
#include "nlmf-build.h"
#include "ss-handler.h"
#include "ss-path.h"

/*
 * amf_ss_handle_invoke_component - process an invoke component of a received SS message
 *
 * @amf_ue: target UE context
 * @invoke: invoke component reference
 * @transaction: target SS transaction where @invoke belongs to
 *
 * return: OGS_OK on success, OGS_ERROR otherwise (RELEASE COMPLETE must be sent to UE)
 */
int
amf_ss_handle_invoke_component(amf_ue_t *amf_ue, SS_Invoke_t *invoke, amf_ss_transaction_t *transaction)
{
    int rv;
    char *gmlc_id = NULL;
    ogs_sbi_nf_instance_t *nf = NULL;
    ogs_sbi_discovery_option_t *discovery_option = NULL;
    ogs_pkbuf_t *pkbuf = NULL;
    amf_location_request_t *location_request = NULL;

    amf_ss_build_param_t params;

    SS_LCS_MOLRArg_t *molr = NULL;

    ogs_assert(amf_ue);
    ogs_assert(invoke);
    ogs_assert(transaction);

    memset(&params, 0, sizeof(params));

    /* Check for a duplicated Invoke ID */
    if(invoke->invokeID == transaction->invoke_id)
    {
        ogs_warn("[%s] Duplicated Invoke ID (%ld) detected. Reject SS message.", amf_ue->supi, invoke->invokeID);

        /* Send Reject message to UE */
        params.code = SS_InvokeProblem_duplicateInvokeID;
        params.invoke_id = invoke->invokeID;
        params.transaction_id = transaction->transaction_id;
        params.problem = SS_Reject__problem_PR_invokeProblem;
        params.extended_facility = amf_ue->gmm_capability.ef5l;

        rv = amf_ss_send_to_ue(amf_ue, amf_ss_build_reject, &params);
        ogs_expect(rv == OGS_OK);
        ogs_assert(rv == OGS_OK);

        return OGS_ERROR;
    }

    /* Continue depending on operation value */
    if(invoke->opCode.present != SS_MAP_OPERATION_PR_localValue)
    {
        ogs_warn("[%s] Operation code of Invoke component is unrecognized. Reject SS message.", amf_ue->supi);

        /* Send Reject message to UE */
        params.code = SS_InvokeProblem_unrecognizedOperation;
        params.invoke_id = invoke->invokeID;
        params.transaction_id = transaction->transaction_id;
        params.problem = SS_Reject__problem_PR_invokeProblem;
        params.extended_facility = amf_ue->gmm_capability.ef5l;

        rv = amf_ss_send_to_ue(amf_ue, amf_ss_build_reject, &params);
        ogs_expect(rv == OGS_OK);
        ogs_assert(rv == OGS_OK);

        return OGS_ERROR;
    }

    switch(invoke->opCode.choice.localValue)
    {
        /* Positioning initiation via MO-LR */
        case SS_GSMMAPOperationLocalvalue_lcs_MOLR:
            ogs_info("[%s] Received a MO-LR within an Invoke component (ID=%ld).", amf_ue->supi, invoke->invokeID);

            /* Wrap a pkbuf around the included invoke parameter */
            if(!invoke->invokeparameter || !invoke->invokeparameter->size)
            {
                ogs_error("[%s] MO-LR does not contain any parameter(s).", amf_ue->supi);

                /* Send Reject message to UE */
                params.code = SS_InvokeProblem_mistypedParameter;
                params.invoke_id = invoke->invokeID;
                params.transaction_id = transaction->transaction_id;
                params.problem = SS_Reject__problem_PR_invokeProblem;
                params.extended_facility = amf_ue->gmm_capability.ef5l;

                rv = amf_ss_send_to_ue(amf_ue, amf_ss_build_reject, &params);
                ogs_expect(rv == OGS_OK);
                ogs_assert(rv == OGS_OK);

                return OGS_ERROR;
            }

            /* Allocate pkbuf structure */
            pkbuf = ogs_pkbuf_alloc(NULL, invoke->invokeparameter->size);
            if (!pkbuf) {
                ogs_error("ogs_pkbuf_alloc() failed");

                /* Send ReturnError message to UE */
                params.code = SS_GSMMAPLocalErrorcode_systemFailure;
                params.invoke_id = invoke->invokeID;
                params.transaction_id = transaction->transaction_id;
                params.extended_facility = amf_ue->gmm_capability.ef5l;

                rv = amf_ss_send_to_ue(amf_ue, amf_ss_build_return_error, &params);
                ogs_expect(rv == OGS_OK);
                ogs_assert(rv == OGS_OK);

                goto err;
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

                /* Send ReturnError message to UE */
                params.code = SS_GSMMAPLocalErrorcode_systemFailure;
                params.invoke_id = invoke->invokeID;
                params.transaction_id = transaction->transaction_id;
                params.extended_facility = amf_ue->gmm_capability.ef5l;

                rv = amf_ss_send_to_ue(amf_ue, amf_ss_build_return_error, &params);
                ogs_expect(rv == OGS_OK);
                ogs_assert(rv == OGS_OK);

                goto err;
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

                        /*
                         * TS 24.080, 4.1:
                         *
                         * When an optional element is missing in an invoke component or in an inner data structure
                         * while it is required by the context, an error component is returned; the associated type
                         * of error is "DataMissing".
                         */
                        params.code = SS_GSMMAPLocalErrorcode_dataMissing;
                        params.invoke_id = invoke->invokeID;
                        params.transaction_id = transaction->transaction_id;
                        params.extended_facility = amf_ue->gmm_capability.ef5l;

                        rv = amf_ss_send_to_ue(amf_ue, amf_ss_build_return_error, &params);
                        ogs_expect(rv == OGS_OK);
                        ogs_assert(rv == OGS_OK);

                        goto err;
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
                        ogs_warn("[%s] Forwarding of the UE's location to an LCS client or AF is currently not implemented.", amf_ue->supi);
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
                        params.transaction_id = transaction->transaction_id;
                        params.extended_facility = amf_ue->gmm_capability.ef5l;

                        rv = amf_ss_send_to_ue(amf_ue, amf_ss_build_return_error, &params);
                        ogs_expect(rv == OGS_OK);
                        ogs_assert(rv == OGS_OK);

                        goto err;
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

                        /*
                         * TS 24.080, 4.3.2.7:
                         *
                         * [ss-SubscriptionViolation] is returned by the network when it is requested to perform
                         * an operation on a supplementary service, transgressing the subscription restrictions.
                         */
                        params.code = SS_GSMMAPLocalErrorcode_ss_SubscriptionViolation;
                        params.invoke_id = invoke->invokeID;
                        params.transaction_id = transaction->transaction_id;
                        params.extended_facility = amf_ue->gmm_capability.ef5l;

                        rv = amf_ss_send_to_ue(amf_ue, amf_ss_build_return_error, &params);
                        ogs_expect(rv == OGS_OK);
                        ogs_assert(rv == OGS_OK);


                        goto err;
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
                        params.transaction_id = transaction->transaction_id;
                        params.extended_facility = amf_ue->gmm_capability.ef5l;

                        rv = amf_ss_send_to_ue(amf_ue, amf_ss_build_return_error, &params);
                        ogs_expect(rv == OGS_OK);
                        ogs_assert(rv == OGS_OK);

                        goto err;
                    }
                    molr = 0; //address is stored in LR now.

                    /* Store target GMLC NF ID */
                    location_request->gmlc_id = gmlc_id;
                    gmlc_id = 0; //address is stored in LR now.

                    /* Store/Overwrite location request ID in SS transaction */
                    if(transaction->data)
                    {
                        ogs_warn("[%s] Location request ID will be overwritten in SS transaction (ID=%d).",
                                                                    amf_ue->supi, transaction->transaction_id);
                    }
                    transaction->data = OGS_UINT_TO_POINTER(location_request->id);

                    /* Invoke DetermineLocation service towards selected LMF */
                    discovery_option = ogs_sbi_discovery_option_new();
                    ogs_assert(discovery_option);
                    ogs_sbi_discovery_option_set_target_nf_instance_id(discovery_option, location_request->lmf_id);

                    rv = amf_ue_sbi_discover_and_send(OGS_SBI_SERVICE_TYPE_NLMF_LOC, discovery_option, amf_nlmf_build_determine_location_request, amf_ue, 0, OGS_UINT_TO_POINTER(location_request->id));
                    ogs_expect(rv == OGS_OK);
                    ogs_assert(rv != OGS_ERROR);

                    break;

                case SS_LCS_MOLRArg__molr_Type_assistanceData:
                    ogs_warn("[%s] Requesting Assistance Data via MO-LR is currently not supported.", amf_ue->supi);
                    break;

                default:
                    ogs_warn("[%s] MO-LR type (%.2lx) is not supported.", amf_ue->supi, molr->molr_Type);
            }

            /* Free allocated resources */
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

            if(pkbuf)
            {
                ogs_pkbuf_free(pkbuf);
            }

            break;

        default:
            ogs_warn("[%s] REGISTER(invoke) message (OPERATION=%ld) is currently not supported.", amf_ue->supi, invoke->opCode.choice.localValue);
            goto err;
    }

    /* Store/Overwrite Invoke ID and operation code in SS transaction */
    transaction->invoke_id = invoke->invokeID;
    transaction->operation_code = invoke->opCode.choice.localValue;

    return OGS_OK;

err:
    /* Free allocated resources */
    if(molr)
    {
        ogs_asn_free(&asn_DEF_SS_LCS_MOLRArg, (void*) molr);
        ogs_free(molr);
    }

    if(gmlc_id)
    {
        ogs_free(gmlc_id);
    }

    if(pkbuf)
    {
        ogs_pkbuf_free(pkbuf);
    }

    return OGS_ERROR;
}
