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

#include "lpp-handler.h"
#include "lpp-build.h"
#include "lpp-path.h"
#include "pos-method.h"

static void
lmf_lpp_update_sqn_tx(lmf_location_request_t *location_request, long ack)
{
    int rv;
    ogs_lpp_session_t *session = 0;
    ogs_lpp_pending_t *pending = 0;

    ogs_assert(location_request);
    ogs_assert(!location_request->lpp.user_plane);

    /* Check ACK value */
    if(ack < 0 || ack >= 256)
    {
        return;
    }

    /* Update LPP session*/
    session = &location_request->lpp.session;

    /* Acknowledgment of last LPP message */
    if(ack == session->sqn_tx)
    {
        CLEAR_LMF_LR_TIMER(location_request->lpp_cp);
        session->sqn_tx = (session->sqn_tx + 1) % 256;

        /* Send next LPP message if pending */
        if(ogs_list_count(&session->pending))
        {
            pending = ogs_lpp_find_pending_entry_by_sqn(session, session->sqn_tx);

            if(!pending)
            {
                ogs_warn("[%s] LPP ACK for SQN=%ld received. No entry found for SQN=%d in pending list (%d entries).",
                            location_request->supi, ack, session->sqn_tx, ogs_list_count(&session->pending));
                return;
            }

            /* Send pending LPP message to UE (@pending->message is used for retransmission) */
            rv = lpp_send_to_amf(location_request, pending->message, true);
            ogs_expect(rv == OGS_OK);
            ogs_assert(rv != OGS_ERROR);

            /* Remove pending entry from session list */
            pending->message = 0;
            ogs_lpp_remove_pending_entry(session, pending);
        }
    }
}

/*
 * lmf_lpp_verify_message - check LPP message header (reliable transport on control plane, transaction handling, ...)
 *
 * @message: received LPP message to be processed
 * @location_request: location request / LPP session where @message belongs to
 * @transaction: pointer that is initialized with the corresponding LPP transaction (if available)
 *
 * return: true on success (processing of @message shall be continued), false otherwise
 *
 * NOTE: If the UE initiates a new transaction, @transaction->type must be set afterwards manually!
 */
bool
lmf_lpp_verify_message(ogs_lpp_message_t *message, lmf_location_request_t *location_request, ogs_lpp_transaction_t **transaction)
{
    ogs_lpp_session_t *session = 0;
    lmf_lpp_build_params_t params;
    bool is_up = false;
    int rv;

    ogs_assert(message);
    ogs_assert(location_request);
    ogs_assert(transaction);

    *transaction = 0;
    memset(&params, 0, sizeof(lmf_lpp_build_params_t));

    /* Get current LPP session and used data plane from location request */
    session = &location_request->lpp.session;
    is_up = location_request->lpp.user_plane;

    /* Control Plane: Ensure reliable transport (TS 37.355, 4.3) */
    if(!is_up)
    {
        /* Acknowledgement only check */
        if(!message->lpp_MessageBody)
        {
            /* Update TX SQN of session if ACK is present */
            if(message->acknowledgement &&
               message->acknowledgement->ackIndicator)
            {
                lmf_lpp_update_sqn_tx(location_request, *message->acknowledgement->ackIndicator);
            }

            return false;
        }

        /* Sequence number check */
        if(message->sequenceNumber)
        {
            /* Duplicate Detection (TS 37.355, 4.3.2) */
            if(*message->sequenceNumber == session->sqn_rx)
            {
                ogs_warn("[%s] Duplicated LPP message (SQN=%ld) received.", location_request->supi, session->sqn_rx);

                if(message->acknowledgement && message->acknowledgement->ackRequested)
                {
                    rv = lmf_lpp_send_to_ue(lpp_build_acknowledgement_message, location_request, NULL, false);
                    ogs_expect(rv == OGS_OK);
                    ogs_assert(rv != OGS_ERROR);
                }

                return false;
            }

            /* Update RX sequence number of this session */
            session->sqn_rx = *message->sequenceNumber;
        }

        /* Looking for the corresponding LPP transaction */
        if(message->transactionID)
        {
            *transaction = ogs_lpp_find_transaction_by_id(session, message->transactionID->transactionNumber, message->transactionID->initiator);
            if(!transaction)
            {
                /* If we are the initiator, we return immediately */
                if(message->transactionID->initiator != LPP_TRANSACTION_INITIATOR_UE)
                {
                    ogs_error("[%s] LPP transaction (ID=%ld, LCS ID=%d) was already removed.", location_request->supi,
                                message->transactionID->transactionNumber, location_request->correlation_id);

                    /* Sending ACK to UE */
                    if(message->acknowledgement && message->acknowledgement->ackRequested)
                    {
                        rv = lmf_lpp_send_to_ue(lpp_build_acknowledgement_message, location_request, NULL, false);
                        ogs_expect(rv == OGS_OK);
                        ogs_assert(rv != OGS_ERROR);
                    }

                    goto err;
                }

                /* Otherwise, we create a new transaction that is initiated by the UE */
                *transaction = ogs_lpp_create_transaction(session, LPP_TRANSACTION_TYPE_MAX,
                    LPP_TRANSACTION_INITIATOR_UE, (uint8_t) message->transactionID->transactionNumber);
            }
        }

        return true;
    }

    /* User Plane: Reliable transport is ensured by lower layers. */
    else
    {
        /*
         * If there is no transaction ID included,
         * we send an error message with cause lppMessageHeaderError.
         */
        if(!message->transactionID)
        {
            params.code = LPP_CommonIEsError__errorCause_lppMessageHeaderError;
            rv = lmf_lpp_send_to_ue(lpp_build_error_message, location_request, &params, false);

            ogs_expect(rv == OGS_OK);
            ogs_assert(rv != OGS_ERROR);
        }

        /* We are looking for the corresponding transaction first. */
        *transaction = ogs_lpp_find_transaction_by_id(session, message->transactionID->transactionNumber, message->transactionID->initiator);
        if(*transaction == NULL)
        {
            /* If we are the initiator, we send an error to UE */
            if(message->transactionID->initiator != LPP_TRANSACTION_INITIATOR_UE)
            {
                ogs_error("[%s] LPP transaction (ID=%ld) was already removed.", location_request->supi, message->transactionID->transactionNumber);

                params.code = LPP_CommonIEsError__errorCause_lppMessageHeaderError;
                rv = lmf_lpp_send_to_ue(lpp_build_error_message, location_request, &params, false);

                ogs_expect(rv == OGS_OK);
                ogs_assert(rv != OGS_ERROR);

                goto err;
            }
        }

        /*
         * We send an Error message to the UE,
         * if there is no message body included.
         */
        if(!message->lpp_MessageBody)
        {
            /*
             * TS 37.355, 5.4.3:
             *
             * [I]f the LPP-TransactionID matches the LPP-TransactionID for a procedure that is still ongoing for the same
             * session and the message type is invalid for the current state of the procedure ...
             * ... abort the ongoing procedure[,] return an LPP Error message to the sender
             * and include the received transaction ID and type of error
             */
            ogs_error("[%s] LPP transaction (ID=%d) is aborted due to invalid message.", location_request->supi, (*transaction)->id);

            params.code = LPP_CommonIEsError__errorCause_lppMessageBodyError;
            params.transaction = *transaction;
            rv = lmf_lpp_send_to_ue(lpp_build_error_message, location_request, &params, false);

            ogs_expect(rv == OGS_OK);
            ogs_assert(rv != OGS_ERROR);

            /* Remove transaction */
            if(*transaction)
            {
                ogs_lpp_remove_transaction(session, *transaction);
                *transaction = 0;
            }

            goto err;
        }

        /* If there is no transaction, we create a new UE-initiated transaction */
        *transaction = ogs_lpp_create_transaction(session, LPP_TRANSACTION_TYPE_MAX,
                 LPP_TRANSACTION_INITIATOR_UE, (uint8_t) message->transactionID->transactionNumber);
    }

    return true;

err:
    /* Cancel current location request */
    location_request->lpp.terminate = true;

    return false;
}

void
lmf_lpp_handle_provide_capabilities_message(ogs_lpp_message_t *message, lmf_location_request_t *location_request)
{
    uint64_t mask_method = 0, mask_meas = 0;
    LPP_ProvideCapabilities_r9_IEs_t *capabilities = NULL;
    bool mode_list[POS_METHOD_MAX][POS_MODE_MAX];
    ogs_list_t list;
    uint8_t num_methods = 0;

	ogs_assert(message);
	ogs_assert(location_request);

	/*
	 * Checking of LPP message body flags
	 */
	if(!message->lpp_MessageBody->choice.c1->choice.provideCapabilities ||
	   !message->lpp_MessageBody->choice.c1->choice.provideCapabilities->criticalExtensions.choice.c1 ||
	   message->lpp_MessageBody->choice.c1->choice.provideCapabilities->criticalExtensions.present != LPP_ProvideCapabilities__criticalExtensions_PR_c1 ||
	   message->lpp_MessageBody->choice.c1->choice.provideCapabilities->criticalExtensions.choice.c1->present != LPP_ProvideCapabilities__criticalExtensions__c1_PR_provideCapabilities_r9 ||
	   !message->lpp_MessageBody->choice.c1->choice.provideCapabilities->criticalExtensions.choice.c1->choice.provideCapabilities_r9)
	{
		ogs_debug("[%s] ProvidedCapabilities IE is not included/invalid.", location_request->supi);
        return;
	}
	capabilities = message->lpp_MessageBody->choice.c1->choice.provideCapabilities->criticalExtensions.choice.c1->choice.provideCapabilities_r9;

    /*
     * Convert provided capabilities to bit mask(s)
     */
    ogs_list_init(&list);
    memset(mode_list, 0, sizeof(mode_list));
    if(capabilities->ext1)
    {
        /* WLAN positioning capabilities */
        if(capabilities->ext1->wlan_ProvideCapabilities_r13)
        {
            mask_method |= (1 << POS_METHOD_WLAN);
            num_methods++;

            /*
             * TS 37.355, 6.5.6.4:
             *
             * A zero-value in all bit positions in the [wlan-MeasSupported field] means
             * only the basic WLAN positioning method is supported by the target device
             * which is reporting of the WLAN identity.
             */
            mask_meas |= (1 << LMF_MEAS_TYPE_WLAN_BSSID);

            ogs_assert(capabilities->ext1->wlan_ProvideCapabilities_r13->wlan_Modes_r13.buf &&
                       capabilities->ext1->wlan_ProvideCapabilities_r13->wlan_Modes_r13.size);

            /* Supported positioning modes */
            if((capabilities->ext1->wlan_ProvideCapabilities_r13->wlan_Modes_r13.buf[0] &
                (1 << (7 - LPP_WLAN_ProvideCapabilities_r13__wlan_Modes_r13_ue_assisted))))
            {
                mode_list[POS_METHOD_WLAN][POS_MODE_UE_ASSISTED] = true;
            }

            if((capabilities->ext1->wlan_ProvideCapabilities_r13->wlan_Modes_r13.buf[0] &
                (1 << (7 - LPP_WLAN_ProvideCapabilities_r13__wlan_Modes_r13_ue_based))))
            {
                mode_list[POS_METHOD_WLAN][POS_MODE_UE_BASED] = true;
            }

            /* Supported measurements */
            ogs_assert(capabilities->ext1->wlan_ProvideCapabilities_r13->wlan_MeasSupported_r13.buf &&
                       capabilities->ext1->wlan_ProvideCapabilities_r13->wlan_MeasSupported_r13.size);

            if((capabilities->ext1->wlan_ProvideCapabilities_r13->wlan_MeasSupported_r13.buf[0] &
                (1 << (7 - LPP_WLAN_ProvideCapabilities_r13__wlan_MeasSupported_r13_rssi_r13))))
            {
                mask_meas |= (1 << LMF_MEAS_TYPE_WLAN_RSSI);
            }

            if((capabilities->ext1->wlan_ProvideCapabilities_r13->wlan_MeasSupported_r13.buf[0] &
                (1 << (7 - LPP_WLAN_ProvideCapabilities_r13__wlan_MeasSupported_r13_rtt_r13))))
            {
                mask_meas |= (1 << LMF_MEAS_TYPE_WLAN_RTT);
            }
        }

        /* Bluetooth positioning capabilities */
        if(capabilities->ext1->bt_ProvideCapabilities_r13)
        {
            mask_method |= (1 << POS_METHOD_BT);
            num_methods++;

            /*
             * TS 37.355, 6.5.7.4:
             *
             * A zero value in all bit positions in the [bt-MeasSupported field] means
             * only the basic Bluetooth positioning method is supported by the target device
             * which is reporting of the Bluetooth beacon identity.
             */
            mask_meas |= (1 << LMF_MEAS_TYPE_BT_ADDR);

            /* Supported positioning modes */
            ogs_assert(capabilities->ext1->bt_ProvideCapabilities_r13->bt_Modes_r13.buf &&
                       capabilities->ext1->bt_ProvideCapabilities_r13->bt_Modes_r13.size);

            if((capabilities->ext1->bt_ProvideCapabilities_r13->bt_Modes_r13.buf[0] &
                (1 << (7 - LPP_BT_ProvideCapabilities_r13__bt_Modes_r13_ue_assisted))))
            {
                mode_list[POS_METHOD_BT][POS_MODE_UE_ASSISTED] = true;
            }

            if((capabilities->ext1->bt_ProvideCapabilities_r13->bt_Modes_r13.buf[0] &
                (1 << (7 - LPP_BT_ProvideCapabilities_r13__bt_Modes_r13_ue_based_v1810))))
            {
                mode_list[POS_METHOD_BT][POS_MODE_UE_BASED] = true;
            }

            /* Supported measurements */
            ogs_assert(capabilities->ext1->bt_ProvideCapabilities_r13->bt_MeasSupported_r13.buf &&
                       capabilities->ext1->bt_ProvideCapabilities_r13->bt_MeasSupported_r13.size);

            if((capabilities->ext1->bt_ProvideCapabilities_r13->bt_MeasSupported_r13.buf[0] &
                (1 << (7 - LPP_BT_ProvideCapabilities_r13__bt_MeasSupported_r13_rssi_r13))))
            {
                mask_meas |= (LMF_MEAS_TYPE_BT_RSSI);
            }

            if((capabilities->ext1->bt_ProvideCapabilities_r13->bt_MeasSupported_r13.buf[0] &
                (1 << (7 - LPP_BT_ProvideCapabilities_r13__bt_MeasSupported_r13_aod_v1800))))
            {
                mask_meas |= (LMF_MEAS_TYPE_BT_AOD);
            }
        }
    }

    if(capabilities->ext2)
    {
        /* NR E-CID positioning */
        if(capabilities->ext2->nr_ECID_ProvideCapabilities_r16)
        {
            mask_method |= (1 << POS_METHOD_NR_ECID);
            num_methods++;

            /* Supported measurements */
            ogs_assert(capabilities->ext2->nr_ECID_ProvideCapabilities_r16->nr_ECID_MeasSupported_r16.buf &&
                       capabilities->ext2->nr_ECID_ProvideCapabilities_r16->nr_ECID_MeasSupported_r16.size);

            if((capabilities->ext2->nr_ECID_ProvideCapabilities_r16->nr_ECID_MeasSupported_r16.buf[0] &
                (1 << (7 - LPP_NR_ECID_ProvideCapabilities_r16__nr_ECID_MeasSupported_r16_ssrsrpSup))))
            {
                mask_meas |= (1 << LMF_MEAS_TYPE_NR_ECID_SS_RSRP);
            }

            if((capabilities->ext2->nr_ECID_ProvideCapabilities_r16->nr_ECID_MeasSupported_r16.buf[0] &
                (1 << (7 - LPP_NR_ECID_ProvideCapabilities_r16__nr_ECID_MeasSupported_r16_ssrsrqSup))))
            {
                mask_meas |= (1 << LMF_MEAS_TYPE_NR_ECID_SS_RSRQ);
            }

            if((capabilities->ext2->nr_ECID_ProvideCapabilities_r16->nr_ECID_MeasSupported_r16.buf[0] &
                (1 << (7 - LPP_NR_ECID_ProvideCapabilities_r16__nr_ECID_MeasSupported_r16_csirsrpSup))))
            {
                mask_meas |= (1 << LMF_MEAS_TYPE_NR_ECID_CSI_RSRP);
            }

            if((capabilities->ext2->nr_ECID_ProvideCapabilities_r16->nr_ECID_MeasSupported_r16.buf[0] &
                (1 << (7 - LPP_NR_ECID_ProvideCapabilities_r16__nr_ECID_MeasSupported_r16_csirsrqSup))))
            {
                mask_meas |= (1 << LMF_MEAS_TYPE_NR_ECID_CSI_RSRQ);
            }
        }
    }

    /* If more than 1 method matches, fusion approaches are also possible. */
    if(num_methods > 1)
    {
        mask_method |= (1 << POS_METHOD_FUSION);
    }
}

void
lmf_lpp_handle_provide_location_information_message(ogs_lpp_message_t *message, lmf_location_request_t *location_request)
{
    ogs_assert(message);
    ogs_assert(location_request);

    
}
