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
#include "pos-method.h"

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
