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
#include "pos-method.h"

ogs_pkbuf_t*
lpp_build_request_capabilities_message(lmf_location_request_t *location_request, void *data)
{
    ogs_lpp_session_t *session;
    lmf_lpp_build_params_t *params = NULL;

	LPP_LPP_Message_t pdu;
	LPP_LPP_MessageBody_t *body = NULL;
	LPP_RequestCapabilities_t *cap = NULL;
	LPP_RequestCapabilities_r9_IEs_t *ie = NULL;

	LPP_CommonIEsRequestCapabilities_t *common = NULL;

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
    ogs_assert(pdu.lpp_MessageBody);
	body = pdu.lpp_MessageBody;
	body->present = LPP_LPP_MessageBody_PR_c1;
	body->choice.c1 = CALLOC(1, sizeof(struct LPP_LPP_MessageBody__c1));
    ogs_assert(body->choice.c1);
	body->choice.c1->present = LPP_LPP_MessageBody__c1_PR_requestCapabilities;
	body->choice.c1->choice.requestCapabilities = CALLOC(1, sizeof(LPP_RequestCapabilities_t));
    ogs_assert(body->choice.c1->choice.requestCapabilities);

	/* Initialize RequestCapabilities IE */
	cap = body->choice.c1->choice.requestCapabilities;
	cap->criticalExtensions.present = LPP_RequestCapabilities__criticalExtensions_PR_c1;
	cap->criticalExtensions.choice.c1 = CALLOC(1, sizeof(struct LPP_RequestCapabilities__criticalExtensions__c1));
    ogs_assert(cap->criticalExtensions.choice.c1);
	cap->criticalExtensions.choice.c1->present = LPP_RequestCapabilities__criticalExtensions__c1_PR_requestCapabilities_r9;
	cap->criticalExtensions.choice.c1->choice.requestCapabilities_r9 = CALLOC(1, sizeof(LPP_RequestCapabilities_r9_IEs_t));
    ogs_assert(cap->criticalExtensions.choice.c1->choice.requestCapabilities_r9);

	/* Initialize RequestCapabilities-r9 IE (WLAN, BT, NR-ECID) */
	ie = cap->criticalExtensions.choice.c1->choice.requestCapabilities_r9;
	ie->commonIEsRequestCapabilities = CALLOC(1, sizeof(LPP_CommonIEsRequestCapabilities_t));

	ie->ext1 = CALLOC(1, sizeof(struct LPP_RequestCapabilities_r9_IEs__ext1));
    ogs_assert(ie->ext1);
	ie->ext1->wlan_RequestCapabilities_r13 = CALLOC(1, sizeof(LPP_WLAN_RequestCapabilities_r13_t));
    ogs_assert(ie->ext1->wlan_RequestCapabilities_r13);
	ie->ext1->bt_RequestCapabilities_r13 = CALLOC(1, sizeof(LPP_BT_RequestCapabilities_r13_t));
    ogs_assert(ie->ext1->bt_RequestCapabilities_r13);

	ie->ext2 = CALLOC(1, sizeof(struct LPP_RequestCapabilities_r9_IEs__ext2));
    ogs_assert(ie->ext2);
	ie->ext2->nr_ECID_RequestCapabilities_r16 = CALLOC(1, sizeof(LPP_NR_ECID_RequestCapabilities_r16_t));
    ogs_assert(ie->ext2->nr_ECID_RequestCapabilities_r16);

	/* CommonRequestCapabilities IE */
	common = ie->commonIEsRequestCapabilities;
	common->ext1 = CALLOC(1, sizeof(struct LPP_CommonIEsRequestCapabilities__ext1));
    ogs_assert(common->ext1);
	common->ext1->lpp_message_segmentation_req_r14 = CALLOC(1, sizeof(BIT_STRING_t));
    ogs_assert(common->ext1->lpp_message_segmentation_req_r14);
	common->ext1->lpp_message_segmentation_req_r14->buf = CALLOC(1, sizeof(uint8_t));
    ogs_assert(common->ext1->lpp_message_segmentation_req_r14->buf);
	common->ext1->lpp_message_segmentation_req_r14->size = sizeof(uint8_t);
	common->ext1->lpp_message_segmentation_req_r14->bits_unused = 6; /* no support for LPP message segmentation */

	common->ext2 = CALLOC(1, sizeof(struct LPP_CommonIEsRequestCapabilities__ext2));
    ogs_assert(common->ext2);
	common->ext2->remoteUE_IndicationReq_r18 = CALLOC(1, sizeof(long));
    ogs_assert(common->ext2->remoteUE_IndicationReq_r18);

	return ogs_lpp_encode(&pdu);
}

ogs_pkbuf_t*
lpp_build_request_location_information_message(lmf_location_request_t *location_request, void *data)
{
    ogs_lpp_message_t pdu;
    ogs_lpp_session_t *session;
    lmf_lpp_build_params_t *params = NULL;
    lmf_pos_method_entry_t *method = NULL;
    uint64_t mask = 0;

    ogs_assert(location_request);
    ogs_assert(location_request->method);
    ogs_assert(location_request->mode != POS_MODE_UE_BASED);
    ogs_assert(data);

    LPP_LPP_MessageBody_t *body = NULL;
    LPP_RequestLocationInformation_t *loc = NULL;
    LPP_RequestLocationInformation_r9_IEs_t *ie = NULL;

    /* Get build parameter */
    params = (lmf_lpp_build_params_t*) data;
    ogs_assert(params->transaction);

    session = &location_request->lpp.session;
    method = location_request->method;
    ogs_assert(method->method && method->other.needed);

    /* Initialize message header */
    memset(&pdu, 0, sizeof(ogs_lpp_message_t));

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
    ogs_assert(pdu.lpp_MessageBody);
    body = pdu.lpp_MessageBody;
    body->present = LPP_LPP_MessageBody_PR_c1;
    body->choice.c1 = CALLOC(1, sizeof(struct LPP_LPP_MessageBody__c1));
    ogs_assert(body->choice.c1);
    body->choice.c1->present = LPP_LPP_MessageBody__c1_PR_requestLocationInformation;
    body->choice.c1->choice.requestLocationInformation = CALLOC(1, sizeof(LPP_RequestLocationInformation_t));
    ogs_assert(body->choice.c1->choice.requestLocationInformation);

    /* Initialize RequestLocationInformation IE */
    loc = body->choice.c1->choice.requestLocationInformation;
    loc->criticalExtensions.present = LPP_RequestLocationInformation__criticalExtensions_PR_c1;
    loc->criticalExtensions.choice.c1 = CALLOC(1, sizeof(struct LPP_RequestLocationInformation__criticalExtensions__c1));
    ogs_assert(loc->criticalExtensions.choice.c1);
    loc->criticalExtensions.choice.c1->present = LPP_RequestLocationInformation__criticalExtensions__c1_PR_requestLocationInformation_r9;
    loc->criticalExtensions.choice.c1->choice.requestLocationInformation_r9 = CALLOC(1, sizeof(LPP_RequestLocationInformation_r9_IEs_t));
    ogs_assert(loc->criticalExtensions.choice.c1->choice.requestLocationInformation_r9);

    /* Initialize requested measurements depending on the requirements of the assigned positioning method */
    ie = loc->criticalExtensions.choice.c1->choice.requestLocationInformation_r9;

    /* Extension slot 1: WLAN, BT */
    if((method->method & ((1 << POS_METHOD_WLAN) | (1 << POS_METHOD_BT))) != 0)
    {
        ie->ext1 = CALLOC(1, sizeof(struct LPP_RequestLocationInformation_r9_IEs__ext1));
        ogs_assert(ie->ext1);

        /* WLAN location information */
        if((method->method & (1 << POS_METHOD_WLAN)) != 0)
        {
            ie->ext1->wlan_RequestLocationInformation_r13 = CALLOC(1, sizeof(LPP_WLAN_RequestLocationInformation_r13_t));
            ogs_assert(ie->ext1->wlan_RequestLocationInformation_r13);

            mask = ((1 << LMF_MEAS_TYPE_WLAN_BSSID) | (1 << LMF_MEAS_TYPE_WLAN_RSSI) | (1 << LMF_MEAS_TYPE_WLAN_RTT));
            ogs_assert((mask & method->other.needed) != 0);

            /* Check if RSSI and/or RTT measurements are also requested */
            if((method->other.needed & ((1 << LMF_MEAS_TYPE_WLAN_RSSI) | (1 << LMF_MEAS_TYPE_WLAN_RTT))) != 0)
            {
                ie->ext1->wlan_RequestLocationInformation_r13->requestedMeasurements_r13.buf = CALLOC(1, sizeof(uint8_t));
                ogs_assert(ie->ext1->wlan_RequestLocationInformation_r13->requestedMeasurements_r13.buf);
                ie->ext1->wlan_RequestLocationInformation_r13->requestedMeasurements_r13.size = sizeof(uint8_t);
                ie->ext1->wlan_RequestLocationInformation_r13->requestedMeasurements_r13.bits_unused = 6;

                if((method->other.needed & (1 << LMF_MEAS_TYPE_WLAN_RSSI)) != 0)
                {
                    ie->ext1->wlan_RequestLocationInformation_r13->requestedMeasurements_r13.buf[0] |= (1 << (7 - LPP_WLAN_RequestLocationInformation_r13__requestedMeasurements_r13_rssi));
                }

                if((method->other.needed & (1 << LMF_MEAS_TYPE_WLAN_RTT)) != 0)
                {
                    ie->ext1->wlan_RequestLocationInformation_r13->requestedMeasurements_r13.buf[0] |= (1 << (7 - LPP_WLAN_RequestLocationInformation_r13__requestedMeasurements_r13_rtt));
                }
            }
        }

        /* Bluetooth location information */
        if((method->method & (1 << POS_METHOD_BT)) != 0)
        {
            ie->ext1->bt_RequestLocationInformation_r13 = CALLOC(1, sizeof(LPP_BT_RequestLocationInformation_r13_t));
            ogs_assert(ie->ext1->bt_RequestLocationInformation_r13);

            mask = ((1 << LMF_MEAS_TYPE_BT_ADDR) | (1 << LMF_MEAS_TYPE_BT_RSSI) | (1 << LMF_MEAS_TYPE_BT_AOD));
            ogs_assert((mask & method->other.needed) != 0);

            /* Check if RSSI/AoD measurements are also requested */
            if((method->other.needed & ((1 << LMF_MEAS_TYPE_BT_RSSI) | (1 << LMF_MEAS_TYPE_BT_AOD))) != 0)
            {
                ie->ext1->bt_RequestLocationInformation_r13->requestedMeasurements_r13.buf = CALLOC(1, sizeof(uint8_t));
                ogs_assert(ie->ext1->bt_RequestLocationInformation_r13->requestedMeasurements_r13.buf);
                ie->ext1->bt_RequestLocationInformation_r13->requestedMeasurements_r13.size = sizeof(uint8_t);
                ie->ext1->bt_RequestLocationInformation_r13->requestedMeasurements_r13.bits_unused = 6;

                if((method->other.needed & (1 << LMF_MEAS_TYPE_BT_RSSI)) != 0)
                {
                    ie->ext1->bt_RequestLocationInformation_r13->requestedMeasurements_r13.buf[0] |= (1 << (7 - LPP_BT_RequestLocationInformation_r13__requestedMeasurements_r13_rssi));
                }

                if((method->other.needed & (1 << LMF_MEAS_TYPE_BT_AOD)) != 0)
                {
                    ie->ext1->bt_RequestLocationInformation_r13->requestedMeasurements_r13.buf[0] |= (1 << (7 - LPP_BT_RequestLocationInformation_r13__requestedMeasurements_r13_aod_v1800));
                }
            }
        }

        /* Extension slot 2: NR E-CID location information */
        if((method->method & (1 << POS_METHOD_NR_ECID)) != 0)
        {
            ie->ext2 = CALLOC(1, sizeof(struct LPP_RequestLocationInformation_r9_IEs__ext2));
            ogs_assert(ie->ext2);

            ie->ext2->nr_ECID_RequestLocationInformation_r16 = CALLOC(1, sizeof(LPP_NR_ECID_RequestLocationInformation_r16_t));
            ogs_assert(ie->ext2->nr_ECID_RequestLocationInformation_r16);

            mask = ((1 << LMF_MEAS_TYPE_NR_ECID_SS_RSRP) | (1 << LMF_MEAS_TYPE_NR_ECID_SS_RSRQ) |
                    (1 << LMF_MEAS_TYPE_NR_ECID_CSI_RSRP) | (1 << LMF_MEAS_TYPE_NR_ECID_CSI_RSRQ));
            ogs_assert((mask & method->other.needed) != 0);

            ie->ext2->nr_ECID_RequestLocationInformation_r16->requestedMeasurements_r16.buf = CALLOC(1, sizeof(uint8_t));
            ogs_assert(ie->ext2->nr_ECID_RequestLocationInformation_r16->requestedMeasurements_r16.buf);
            ie->ext2->nr_ECID_RequestLocationInformation_r16->requestedMeasurements_r16.size = 1;
            ie->ext2->nr_ECID_RequestLocationInformation_r16->requestedMeasurements_r16.bits_unused = 4;

            /* SS-RSRP */
            if((method->other.needed & (1 << LMF_MEAS_TYPE_NR_ECID_SS_RSRP)) != 0)
            {
                ie->ext2->nr_ECID_RequestLocationInformation_r16->requestedMeasurements_r16.buf[0] |= (1 << (7 - LPP_NR_ECID_RequestLocationInformation_r16__requestedMeasurements_r16_ssrsrpReq));
            }

            /* SS-RSRQ */
            if((method->other.needed & (1 << LMF_MEAS_TYPE_NR_ECID_SS_RSRQ)) != 0)
            {
                ie->ext2->nr_ECID_RequestLocationInformation_r16->requestedMeasurements_r16.buf[0] |= (1 << (7 - LPP_NR_ECID_RequestLocationInformation_r16__requestedMeasurements_r16_ssrsrqReq));
            }

            /* CSI-RSRP */
            if((method->other.needed & (1 << LMF_MEAS_TYPE_NR_ECID_CSI_RSRP)) != 0)
            {
                ie->ext2->nr_ECID_RequestLocationInformation_r16->requestedMeasurements_r16.buf[0] |= (1 << (7 - LPP_NR_ECID_RequestLocationInformation_r16__requestedMeasurements_r16_csirsrpReq));
            }

            /* CSI-RSRQ */
            if((method->other.needed & (1 << LMF_MEAS_TYPE_NR_ECID_CSI_RSRQ)) != 0)
            {
                ie->ext2->nr_ECID_RequestLocationInformation_r16->requestedMeasurements_r16.buf[0] |= (1 << (7 - LPP_NR_ECID_RequestLocationInformation_r16__requestedMeasurements_r16_csirsrqReq));
            }
        }
    }

    return ogs_lpp_encode(&pdu);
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

