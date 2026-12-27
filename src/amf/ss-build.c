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
#include "ss-build.h"

ogs_pkbuf_t* amf_ss_build_return_error(amf_ss_build_param_t *params)
{
    ogs_ss_message_t message;
    SS_Component_t component;
    ogs_pkbuf_t *pkbuf = NULL;

    ogs_assert(params);

    /* Initialize RELEASE COMPLETE message */
    memset(&message, 0, sizeof(message));
    message.header.protocol_discriminator = SS_PROTOCOL_DISCRIMINATOR;
    SET_TRANSACTION_IDENTIFIER(message.header.transaction_identifier, params->transaction_id, SS_TRANSACTION_IDENTIFIER_FLAG_OTHER);
    // the macro above extracts the old transaction ID value automatically ;-)
    message.header.message_type = SS_MESSAGE_TYPE_PS_RELEASE_COMPLETE;
    message.present = SS_MESSAGE_RELEASE_COMPLETE_PRESENT;

    /* Create ErrorReturn component */
    memset(&component, 0, sizeof(component));
    component.present = SS_Component_PR_returnError;
    component.choice.returnError = ogs_calloc(1, sizeof(struct SS_ReturnError));
    ogs_assert(component.choice.returnError);

    component.choice.returnError->invokeID = params->invoke_id;
    component.choice.returnError->errorCode.present = SS_MAP_ERROR_PR_localValue;
    component.choice.returnError->errorCode.choice.localValue = params->code;

    /* Adding ReturnError parameter if build callback is assigned */
    if(params->build)
    {
        component.choice.returnError->parameter = params->build(params->data);
        ogs_assert(component.choice.returnError->parameter);
    }

    /* ASN.1 DER encoding of ReturnError component */
    pkbuf = ogs_asn_encode_der(&asn_DEF_SS_Component, (void*)&component);
    ogs_assert(pkbuf);

    /* Adding component to RELEASE COMPLETE message */
    if(pkbuf->len > SS_COMPONENT_SIZE_MAX)
    {
        /* ExtendedFacility IE */
        ogs_assert(params->extended_facility);

        message.choice.complete.presencemask |= SS_RELEASE_COMPLETE_EXTENDED_FACILITY_PRESENT;
        message.choice.complete.extfacility.iei = SS_EXTENDED_FACILITY_IEI;
        message.choice.complete.extfacility.length = pkbuf->len;
        memcpy(message.choice.complete.extfacility.components, pkbuf->data, pkbuf->len);
    }

    else
    {
        /* Facility IE */
        message.choice.complete.presencemask |= SS_RELEASE_COMPLETE_FACILITY_PRESENT;
        message.choice.complete.facility.iei = SS_FACILITY_IEI;
        message.choice.complete.facility.length = pkbuf->len;
        memcpy(message.choice.complete.facility.components, pkbuf->data, pkbuf->len);
    }
    ogs_pkbuf_free(pkbuf);

    /* Encode SS message */
    return ogs_ss_encode(&message);
}

ogs_pkbuf_t* amf_ss_build_return_result(amf_ss_build_param_t *params)
{
    ogs_ss_message_t message;
    SS_Component_t component;
    ogs_pkbuf_t *pkbuf = NULL;

    ogs_assert(params);

    /* Initialize FACILITY message */
    memset(&message, 0, sizeof(message));
    message.header.protocol_discriminator = SS_PROTOCOL_DISCRIMINATOR;
    SET_TRANSACTION_IDENTIFIER(message.header.transaction_identifier, params->transaction_id, SS_TRANSACTION_IDENTIFIER_FLAG_OTHER);
    // the macro above extracts the old transaction ID value automatically ;-)
    message.header.message_type = SS_MESSAGE_TYPE_PS_FACILITY;
    message.present = SS_MESSAGE_FACILITY_PRESENT;

    /* Create ResultReturn component */
    memset(&component, 0, sizeof(component));
    component.present = SS_Component_PR_returnResultLast;
    component.choice.returnResultLast = ogs_calloc(1, sizeof(struct SS_ReturnResult));
    ogs_assert(component.choice.returnResultLast);

    component.choice.returnResultLast->invokeID = params->invoke_id;
    component.choice.returnResultLast->resultretres = ogs_calloc(1, sizeof(struct SS_ReturnResult__resultretres));
    ogs_assert(component.choice.returnResultLast->resultretres);
    component.choice.returnResultLast->resultretres->opCode.present = SS_MAP_OPERATION_PR_localValue;
    component.choice.returnResultLast->resultretres->opCode.choice.localValue = params->code;

    /* Adding parameter if build callback is assigned */
    if(params->build)
    {
        component.choice.returnResultLast->resultretres->returnparameter = params->build(params->data);
        ogs_assert(component.choice.returnResultLast->resultretres->returnparameter);
    }

    /* ASN.1 DER encoding of ReturnError component */
    pkbuf = ogs_asn_encode_der(&asn_DEF_SS_Component, (void*)&component);
    ogs_assert(pkbuf);

    /* Adding component to FACILITY message */
    if(pkbuf->len > SS_COMPONENT_SIZE_MAX)
    {
        /* ExtendedFacility IE */
        ogs_assert(params->extended_facility);

        message.choice.facility.presencemask |= SS_FACILITY_EXTENDED_FACILITY_PRESENT;
        message.choice.facility.extfacility.iei = SS_EXTENDED_FACILITY_IEI;
        message.choice.facility.extfacility.length = pkbuf->len;
        memcpy(message.choice.facility.extfacility.components, pkbuf->data, pkbuf->len);
    }

    else
    {
        /* Facility IE */
        message.choice.facility.facility.length = pkbuf->len;
        memcpy(message.choice.facility.facility.components, pkbuf->data, pkbuf->len);
    }
    ogs_pkbuf_free(pkbuf);

    /* Encode SS message */
    return ogs_ss_encode(&message);
}

ogs_pkbuf_t* amf_ss_build_reject(amf_ss_build_param_t *params)
{
    ogs_ss_message_t message;
    SS_Component_t component;
    ogs_pkbuf_t *pkbuf = NULL;

    ogs_assert(params);
    ogs_assert(params->problem);

    /* Initialize RELEASE COMPLETE message */
    memset(&message, 0, sizeof(message));
    message.header.protocol_discriminator = SS_PROTOCOL_DISCRIMINATOR;
    SET_TRANSACTION_IDENTIFIER(message.header.transaction_identifier, params->transaction_id, SS_TRANSACTION_IDENTIFIER_FLAG_OTHER);
    // the macro above extracts the old transaction ID value automatically ;-)
    message.header.message_type = SS_MESSAGE_TYPE_PS_RELEASE_COMPLETE;
    message.present = SS_MESSAGE_RELEASE_COMPLETE_PRESENT;

    /* Initialize Reject component */
    memset(&component, 0, sizeof(component));
    component.present = SS_Component_PR_reject;
    component.choice.reject = ogs_calloc(1, sizeof(struct SS_Reject));
    ogs_assert(component.choice.reject);

    /* Adding Invoke ID - if present */
    if(params->invoke_id >= min_val_SS_InvokeIdType && params->invoke_id <= max_val_SS_InvokeIdType)
    {
        component.choice.reject->invokeIDRej.present = SS_Reject__invokeIDRej_PR_derivable;
        component.choice.reject->invokeIDRej.choice.derivable = params->invoke_id;
    }
    else
    {
        component.choice.reject->invokeIDRej.present = SS_Reject__invokeIDRej_PR_not_derivable;
    }

    /* Assign problem cause value */
    component.choice.reject->problem.present = params->problem;
    switch(params->problem)
    {
        case SS_Reject__problem_PR_generalProblem:
            component.choice.reject->problem.choice.generalProblem = params->code;
            break;

        case SS_Reject__problem_PR_invokeProblem:
            component.choice.reject->problem.choice.invokeProblem = params->code;
            break;

        case SS_Reject__problem_PR_returnResultProblem:
            component.choice.reject->problem.choice.returnResultProblem = params->code;
            break;

        case SS_Reject__problem_PR_returnErrorProblem:
            component.choice.reject->problem.choice.returnErrorProblem = params->code;
            break;

        default:
            ogs_assert_if_reached();
    }

    /* ASN.1 DER encoding of ReturnError component */
    pkbuf = ogs_asn_encode_der(&asn_DEF_SS_Component, (void*)&component);
    ogs_assert(pkbuf);

    /* Adding component to RELEASE COMPLETE message */
    if(pkbuf->len > SS_COMPONENT_SIZE_MAX)
    {
        /* ExtendedFacility IE */
        ogs_assert(params->extended_facility);

        message.choice.complete.presencemask |= SS_RELEASE_COMPLETE_EXTENDED_FACILITY_PRESENT;
        message.choice.complete.extfacility.iei = SS_EXTENDED_FACILITY_IEI;
        message.choice.complete.extfacility.length = pkbuf->len;
        memcpy(message.choice.complete.extfacility.components, pkbuf->data, pkbuf->len);
    }

    else
    {
        message.choice.complete.presencemask |= SS_RELEASE_COMPLETE_FACILITY_PRESENT;
        message.choice.complete.facility.iei = SS_FACILITY_IEI;
        message.choice.complete.facility.length = pkbuf->len;
        memcpy(message.choice.complete.facility.components, pkbuf->data, pkbuf->len);
    }
    ogs_pkbuf_free(pkbuf);

    /* Encode SS message */
    return ogs_ss_encode(&message);
}

ogs_pkbuf_t* amf_ss_build_release_complete(amf_ss_build_param_t *params)
{
    ogs_ss_message_t message;

    ogs_assert(params);

    /* Initialize RELEASE COMPLETE message */
    memset(&message, 0, sizeof(message));
    message.header.protocol_discriminator = SS_PROTOCOL_DISCRIMINATOR;
    SET_TRANSACTION_IDENTIFIER(message.header.transaction_identifier, params->transaction_id, SS_TRANSACTION_IDENTIFIER_FLAG_OTHER);
    message.header.message_type = SS_MESSAGE_TYPE_PS_RELEASE_COMPLETE;

    /* Encode SS message */
    return ogs_ss_encode(&message);
}

/* ---------------------------------------------------------------------------------------------------------------------- */

/*
 * TS 24.080, p. 42 (lcs-MOLRRes):
 *
 * FacilityNotSupported parameter is built, if the location estimate
 * does not match UE's MO-LR supported GAD shapes.
 */
ANY_t* amf_ss_build_facility_not_supported(void* data)
{
    SS_FacilityNotSupParam_t param;
    ANY_t *result = NULL;
    ogs_pkbuf_t *pkbuf = NULL;

    /* Allocate a new pkbuf structure */
    pkbuf = ogs_pkbuf_alloc(NULL, OGS_MAX_SDU_LEN);
    ogs_assert(pkbuf);
    ogs_pkbuf_put(pkbuf, OGS_MAX_SDU_LEN);

    /* Initialize FacilityNotSupported IE */
    memset(&param, 0, sizeof(param));
    param.shapeOfLocationEstimateNotSupported = ogs_calloc(1, sizeof(NULL_t));
    ogs_assert(param.shapeOfLocationEstimateNotSupported);

    /* If @data is not zero, we also initialize the second field */
    if(data)
    {
        param.neededLcsCapabilityNotSupportedInServingNode = ogs_calloc(1, sizeof(NULL_t));
        ogs_assert(param.neededLcsCapabilityNotSupportedInServingNode);
    }

    /* ASN.1 encoding of target parameter */
    pkbuf = ogs_asn_encode_der(&asn_DEF_SS_FacilityNotSupParam, (void*)&param);
    ogs_assert(pkbuf);

    /* Create result structure */
    result = ogs_calloc(1, sizeof(ANY_t));
    ogs_assert(result);
    result->buf = ogs_calloc(pkbuf->len, sizeof(uint8_t));
    memcpy(result->buf, pkbuf->data, pkbuf->len);
    result->size = pkbuf->len;

    ogs_pkbuf_free(pkbuf);

    return result;
}

ANY_t* amf_ss_build_lcs_molr_res(void *data)
{
    SS_LCS_MOLRRes_t param;
    ANY_t *result = NULL;
    ogs_pkbuf_t *pkbuf = NULL;
//    OpenAPI_location_data_ext_t *locationData = NULL;

    /* Allocate a new pkbuf structure */
    pkbuf = ogs_pkbuf_alloc(NULL, OGS_MAX_SDU_LEN);
    ogs_assert(pkbuf);
    ogs_pkbuf_put(pkbuf, OGS_MAX_SDU_LEN);

    /* Initialize FacilityNotSupported IE */
    memset(&param, 0, sizeof(param));

    /* If data is set, we initialize the corresponding fields */
    if(data)
    {
        //locationData = (OpenAPI_location_data_ext_t*) data;

        //TODO: Implement coding of GAD shape (TS 23.032)!
    }

    /* ASN.1 encoding of target parameter */
    pkbuf = ogs_asn_encode_der(&asn_DEF_SS_LCS_MOLRRes, (void*)&param);
    ogs_assert(pkbuf);

    /* Create result structure */
    result = ogs_calloc(1, sizeof(ANY_t));
    ogs_assert(result);
    result->buf = ogs_calloc(pkbuf->len, sizeof(uint8_t));
    memcpy(result->buf, pkbuf->data, pkbuf->len);
    result->size = pkbuf->len;

    ogs_pkbuf_free(pkbuf);

    return result;
}
