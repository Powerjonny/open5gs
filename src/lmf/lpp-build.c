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

#include "lpp-build.h"

ogs_pkbuf_t*
lpp_build_request_capabilities_full(lmf_location_request_t *location_request, void *data)
{
    ogs_lpp_session_t *session;
    lmf_lpp_build_params_t *params = NULL;

	LPP_LPP_Message_t pdu;
	LPP_LPP_MessageBody_t *body = NULL;
	LPP_RequestCapabilities_t *cap = NULL;
	LPP_RequestCapabilities_r9_IEs_t *ie = NULL;

	LPP_CommonIEsRequestCapabilities_t *common = NULL;
	LPP_A_GNSS_RequestCapabilities_t *gnss = NULL;

	ogs_assert(location_request);
    ogs_assert(data);

    params = (lmf_lpp_build_params_t*) data;
    ogs_assert(params->transaction);

	ogs_debug("RequestCapabilities");

    session = &location_request->lpp.session;

	/* Initialize message header */
	memset(&pdu, 0, sizeof(LPP_LPP_Message_t));

	pdu.transactionID = CALLOC(1, sizeof(LPP_LPP_TransactionID_t));
    ogs_assert(pdu.transactionID);
	pdu.transactionID->initiator = params->transaction->initiator;
	pdu.transactionID->transactionNumber = params->transaction->id;

	/* For control plane only: Assign sequence number and acknowledgment indicator */
	if(!location_request->lpp.user_plane)
	{
		pdu.sequenceNumber = CALLOC(1, sizeof(LPP_SequenceNumber_t));
        ogs_assert(pdu.sequenceNumber);
		*pdu.sequenceNumber = (session->sqn_tx + ogs_list_count(&session->pending) + 1) % 256; //to prevent overflow
		pdu.acknowledgement = CALLOC(1, sizeof(LPP_Acknowledgement_t));
        ogs_assert(pdu.acknowledgement);
		pdu.acknowledgement->ackRequested = 1;

        /* If desired, we ACK a previous LPP messages */
        if(params->ack)
        {
            pdu.acknowledgement->ackIndicator = CALLOC(1, sizeof(LPP_SequenceNumber_t));
            ogs_assert(pdu.acknowledgement->ackIndicator);
            *pdu.acknowledgement->ackIndicator = session->sqn_rx;
        }
	}

	/* Initialize message body */
	pdu.lpp_MessageBody = CALLOC(1, sizeof(LPP_LPP_MessageBody_t));
	body = pdu.lpp_MessageBody;
	body->present = LPP_LPP_MessageBody_PR_c1;
	body->choice.c1 = CALLOC(1, sizeof(struct LPP_LPP_MessageBody__c1));
	body->choice.c1->present = LPP_LPP_MessageBody__c1_PR_requestCapabilities;
	body->choice.c1->choice.requestCapabilities = CALLOC(1, sizeof(LPP_RequestCapabilities_t));

	/* Initialize RequestCapabilities IE */
	cap = body->choice.c1->choice.requestCapabilities;
	cap->criticalExtensions.present = LPP_RequestCapabilities__criticalExtensions_PR_c1;
	cap->criticalExtensions.choice.c1 = CALLOC(1, sizeof(struct LPP_RequestCapabilities__criticalExtensions__c1));
	cap->criticalExtensions.choice.c1->present = LPP_RequestCapabilities__criticalExtensions__c1_PR_requestCapabilities_r9;
	cap->criticalExtensions.choice.c1->choice.requestCapabilities_r9 = CALLOC(1, sizeof(LPP_RequestCapabilities_r9_IEs_t));

	/* Initialize RequestCapabilities-r9 IE */
	ie = cap->criticalExtensions.choice.c1->choice.requestCapabilities_r9;
	ie->commonIEsRequestCapabilities = CALLOC(1, sizeof(LPP_CommonIEsRequestCapabilities_t));
	ie->a_gnss_RequestCapabilities = CALLOC(1, sizeof(LPP_A_GNSS_RequestCapabilities_t));
	ie->otdoa_RequestCapabilities = CALLOC(1, sizeof(LPP_OTDOA_RequestCapabilities_t));
	ie->ecid_RequestCapabilities = CALLOC(1, sizeof(LPP_ECID_RequestCapabilities_t));
	/* ie->epdu_RequestCapabilities = CALLOC(1, sizeof(LPP_EPDU_Sequence_t));  this is for external use */

	ie->ext1 = CALLOC(1, sizeof(struct LPP_RequestCapabilities_r9_IEs__ext1));
	ie->ext1->sensor_RequestCapabilities_r13 = CALLOC(1, sizeof(LPP_Sensor_RequestCapabilities_r13_t));
	ie->ext1->tbs_RequestCapabilities_r13 = CALLOC(1, sizeof(LPP_TBS_RequestCapabilities_r13_t));
	ie->ext1->wlan_RequestCapabilities_r13 = CALLOC(1, sizeof(LPP_WLAN_RequestCapabilities_r13_t));
	ie->ext1->bt_RequestCapabilities_r13 = CALLOC(1, sizeof(LPP_BT_RequestCapabilities_r13_t));

	ie->ext2 = CALLOC(1, sizeof(struct LPP_RequestCapabilities_r9_IEs__ext2));
	ie->ext2->nr_ECID_RequestCapabilities_r16 = CALLOC(1, sizeof(LPP_NR_ECID_RequestCapabilities_r16_t));
	ie->ext2->nr_Multi_RTT_RequestCapabilities_r16 = CALLOC(1, sizeof(LPP_NR_Multi_RTT_RequestCapabilities_r16_t));
	ie->ext2->nr_DL_AoD_RequestCapabilities_r16 = CALLOC(1, sizeof(LPP_NR_DL_AoD_RequestCapabilities_r16_t));
	ie->ext2->nr_DL_TDOA_RequestCapabilities_r16 = CALLOC(1, sizeof(LPP_NR_DL_TDOA_RequestCapabilities_r16_t));
	ie->ext2->nr_UL_RequestCapabilities_r16 = CALLOC(1, sizeof(LPP_NR_UL_RequestCapabilities_r16_t));

	/* CommonRequestCapabilities IE */
	common = ie->commonIEsRequestCapabilities;
	common->ext1 = CALLOC(1, sizeof(struct LPP_CommonIEsRequestCapabilities__ext1));
	common->ext1->lpp_message_segmentation_req_r14 = CALLOC(1, sizeof(BIT_STRING_t));
	common->ext1->lpp_message_segmentation_req_r14->buf = CALLOC(1, sizeof(uint8_t));
	common->ext1->lpp_message_segmentation_req_r14->size = sizeof(uint8_t);
	common->ext1->lpp_message_segmentation_req_r14->bits_unused = 6; /* no support for LPP message segmentation */

	common->ext2 = CALLOC(1, sizeof(struct LPP_CommonIEsRequestCapabilities__ext2));
	common->ext2->remoteUE_IndicationReq_r18 = CALLOC(1, sizeof(long));

	/* A-GNSS-RequestCapabilities IE */
	gnss = ie->a_gnss_RequestCapabilities;
	gnss->gnss_SupportListReq = 1;
	gnss->assistanceDataSupportListReq = 1;
	gnss->locationVelocityTypesReq = 1;

	return ogs_lpp_encode(&pdu);
}

ogs_pkbuf_t*
lpp_build_request_location_information_message(lmf_location_request_t *location_request, void *data)
{
    //TODO
    return NULL;
}

ogs_pkbuf_t*
lpp_build_acknowledgement_message(lmf_location_request_t *location_request, void *data)
{
    ogs_lpp_message_t pdu;
    ogs_lpp_session_t *session = 0;

    ogs_assert(location_request);

    session = &location_request->lpp.session;

    /* TS 37.355, 6.2: ACK messages only contain the acknowledgement field in message header. */
    memset(&pdu, 0, sizeof(pdu));
    pdu.acknowledgement = CALLOC(1, sizeof(LPP_Acknowledgement_t));
    ogs_assert(pdu.acknowledgement);
    pdu.acknowledgement->ackIndicator = CALLOC(1, sizeof(LPP_SequenceNumber_t));
    ogs_assert(pdu.acknowledgement->ackIndicator);

    /* Assign the last received sequence number */
    *pdu.acknowledgement->ackIndicator = session->sqn_rx;

    /* ASN.1 UPER encoding of LPP message */
    return ogs_lpp_encode(&pdu);
}


/*
 * lpp_build_error_message - create a LPP Error message depending on a given cause value.
 *
 * @session: current LPP session
 * @result: target encoded LPP message structure
 * @cause: cause value that triggers this function call (see: LPP_CommonIEsError__errorCause).
 * @is_cp: true, if this message was triggered by a message received via control plane.
 *
 * return: encoded LPP Error message on success, NULL otherwise.
 */
ogs_pkbuf_t*
lpp_build_error_message(lmf_location_request_t *location_request, void *data)
{
    ogs_lpp_message_t pdu;
    ogs_lpp_session_t *session = NULL;
    lmf_lpp_build_params_t *params = NULL;
    long cause = 0;

    LPP_Error_t *error = NULL;

    ogs_assert(location_request);
    ogs_assert(data);

    /* Get build parameter */
    params = (lmf_lpp_build_params_t*) data;

    /* Initialize LPP message */
    memset(&pdu, 0, sizeof(ogs_lpp_message_t));
    cause = params->code;
    session = &location_request->lpp.session;

    /* Adding LPP transaction parameters if present */
    if(params->transaction)
    {
        pdu.transactionID = CALLOC(1, sizeof(LPP_LPP_TransactionID_t));
        ogs_assert(pdu.transactionID);
        pdu.transactionID->initiator = params->transaction->initiator;
        pdu.transactionID->transactionNumber = params->transaction->id;
    }

    /* Control Plane: Adding sequence number and acknowledgment */
    if(!location_request->lpp.user_plane)
    {
        pdu.sequenceNumber = CALLOC(1, sizeof(LPP_SequenceNumber_t));
        ogs_assert(pdu.sequenceNumber);
        *pdu.sequenceNumber = (session->sqn_tx + ogs_list_count(&session->pending) + 1) % 256; //to prevent overflow
        pdu.acknowledgement = CALLOC(1, sizeof(LPP_Acknowledgement_t));
        ogs_assert(pdu.acknowledgement);
        pdu.acknowledgement->ackRequested = 1;
    }

    /* Adding message body IE */
    pdu.lpp_MessageBody = CALLOC(1, sizeof(LPP_LPP_MessageBody_t));
    ogs_assert(pdu.lpp_MessageBody);
    pdu.lpp_MessageBody->choice.c1 = CALLOC(1, sizeof(struct LPP_LPP_MessageBody__c1));
    ogs_assert(pdu.lpp_MessageBody->choice.c1);
    pdu.lpp_MessageBody->choice.c1->choice.error = CALLOC(1, sizeof(LPP_Error_t));
    ogs_assert(pdu.lpp_MessageBody->choice.c1->choice.error);
    pdu.lpp_MessageBody->choice.c1->choice.error->choice.error_r9 = CALLOC(1, sizeof(LPP_Error_r9_IEs_t));
    ogs_assert(pdu.lpp_MessageBody->choice.c1->choice.error->choice.error_r9);
    pdu.lpp_MessageBody->choice.c1->choice.error->choice.error_r9->commonIEsError = CALLOC(1, sizeof(LPP_CommonIEsError_t));
    ogs_assert(pdu.lpp_MessageBody->choice.c1->choice.error->choice.error_r9->commonIEsError);

    pdu.lpp_MessageBody->present = LPP_LPP_MessageBody_PR_c1;
    pdu.lpp_MessageBody->choice.c1->present = LPP_LPP_MessageBody__c1_PR_error;
    error = pdu.lpp_MessageBody->choice.c1->choice.error;

    /* Assign cause value to error IE */
    error->present = LPP_Error_PR_error_r9;
    error->choice.error_r9->commonIEsError->errorCause = cause;

    return ogs_lpp_encode(&pdu);
}

