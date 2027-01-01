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
#include "pos-method.h"

/* Global positioning description table (TS 38.305, Table 4.3.1-1) */
static lmf_pos_method_desc_t pos_method_table[POS_METHOD_MAX][POS_MODE_MAX] = {
    /* WLAN positioning (TS 38.305, 8.5) */
    [POS_METHOD_WLAN][POS_MODE_UE_ASSISTED] = {},
    [POS_METHOD_WLAN][POS_MODE_UE_BASED] = {},

    /* Bluetooth positioning (TS 38.305, 8.6) */
    [POS_METHOD_BT][POS_MODE_UE_ASSISTED] = {},
    [POS_METHOD_BT][POS_MODE_UE_BASED] = {},

    /* NR E-CID positioning (TS 38.305, 8.9) */
    [POS_METHOD_NR_ECID][POS_MODE_UE_ASSISTED] = {.num = 1, .list = {
            {.name = "NR E-CID Fingerprinting", .method = (1 << POS_METHOD_NR_ECID), .other = {.num = 1, .result_shape = OpenAPI_supported_gad_shapes_POINT,
             .qos = {.response_time = OpenAPI_response_time_LOW_DELAY}, .estimate = fp_nr_ecid,
             .needed = ((1 << LMF_MEAS_TYPE_NR_ECID_SS_RSRP) | (1 << LMF_MEAS_TYPE_NR_ECID_CSI_RSRP))}},
    }},
    [POS_METHOD_NR_ECID][POS_MODE_NETWORK_BASED] = {},

    /* Combination of multiple approaches */
    [POS_METHOD_FUSION][POS_MODE_UE_ASSISTED] = {},
};

/*
 * lmf_find_positioning_methods_by_mode - lookup in positioning table for suitable methods depending on current mode
 *
 * @location_request: location request for which the positioning method is looked up
 * @capabilities: true, if bit masks in @location_request->....capabilities is preferred for lookup (UE based / UE assisted mode only)
 *
 * return: first positioning method that is matched in the internal table
 */
lmf_pos_method_entry_t* lmf_find_positioning_method_by_mode(lmf_location_request_t *location_request, bool capabilities)
{
    int i, j;
    bool second = false;
    uint64_t *mask, *mask_entry, tmp;
    lmf_pos_method_entry_t *entry = NULL;

    OpenAPI_lnode_t *node = NULL;
    OpenAPI_supported_gad_shapes_e shape;

    ogs_assert(location_request);
    ogs_assert(location_request->mode < POS_MODE_MAX && location_request->mode >= 0);

again:
    for(i = 0, mask = 0; i < POS_METHOD_MAX; i++, mask = 0)
    {
        /* Skip entry, if no positioning methods are registered */
        if(!pos_method_table[i][location_request->mode].num)
        {
            continue;
        }

        /* Check if method is supported */
        switch(location_request->mode)
        {
            case POS_MODE_UE_BASED:
                if(!capabilities)
                {
                    ogs_assert(location_request->lpp.assistance_data.mask_method);
                    mask = &location_request->lpp.assistance_data.mask_method;
                }
                else
                {
                    /* This is a fallback, if we switched from UE assisted to UE based mode. */
                    ogs_assert(location_request->lpp.capabilities.ue_based.mask_method);
                    mask = &location_request->lpp.capabilities.ue_based.mask_method;
                }
                break;

            case POS_MODE_UE_ASSISTED:
                if(!capabilities)
                {
                    ogs_assert(location_request->lpp.loc_information.mask_method);
                    mask = &location_request->lpp.loc_information.mask_method;
                }
                else
                {
                    ogs_assert(location_request->lpp.capabilities.ue_assisted.mask_method);
                    mask = &location_request->lpp.capabilities.ue_assisted.mask_method;
                }
                break;

            case POS_MODE_NETWORK_BASED:
                ogs_error("[%s] Network based positioning is currently not supported.", location_request->supi);
                OGS_GNUC_FALLTHROUGH;

            default:
                ogs_assert_if_reached();
        }

        tmp = (1 << i);
        if((*mask & tmp) == 0)
        {
            continue;
        }

        /* Loop over each entry */
        for(j = 0, shape = 0; j < pos_method_table[i][location_request->mode].num; j++, shape = 0)
        {
            entry = pos_method_table[i][location_request->mode].list + j;

            /* Check if measurements / assistance data match */
            switch(location_request->mode)
            {
                case POS_MODE_UE_BASED:
                    if(!capabilities)
                    {
                        ogs_assert(location_request->lpp.assistance_data.mask_data);
                        mask = &location_request->lpp.assistance_data.mask_data;
                    }
                    else
                    {
                        /* This is our fallback if UE assisted mode does not work */
                        ogs_assert(location_request->lpp.capabilities.ue_based.mask_data);
                        mask = &location_request->lpp.capabilities.ue_based.mask_data;
                    }
                    mask_entry = &entry->ue_based.requested;
                    break;

                case POS_MODE_UE_ASSISTED:
                    if(!capabilities)
                    {
                        ogs_assert(location_request->lpp.loc_information.mask_meas);
                        mask = &location_request->lpp.loc_information.mask_meas;
                    }
                    else
                    {
                        ogs_assert(location_request->lpp.capabilities.ue_assisted.mask_meas);
                        mask = &location_request->lpp.capabilities.ue_assisted.mask_meas;
                    }
                    mask_entry = &entry->other.needed;
                    break;

                case POS_MODE_NETWORK_BASED:
                    ogs_error("[%s] Network based positioning is currently not supported.", location_request->supi);
                    OGS_GNUC_FALLTHROUGH;

                default:
                    ogs_assert_if_reached();
            }

            /*
             * For UE based mode: We need a method that provides exactly the
             * data of the assistance data request.
             */
            if(location_request->mode == POS_MODE_UE_BASED)
            {
                /* First try: We are looking for a method that provides all requested assistance data. */
                if(!second)
                {
                    if(*mask != *mask_entry)
                    {
                        continue;
                    }
                }

                /* Second try: We are looking for a method that provides some of the requested assistance data */
                else
                {
                    if((*mask & *mask_entry) != *mask_entry)
                    {
                        continue;
                    }
                }
            }

            /* For UE assisted mode: We need all data that is required by the current method */
            else
            {
                if((*mask & *mask_entry) != *mask_entry)
                {
                    continue;
                }

                /*
                 * If GAD shape and LCS QoS are also available for the
                 * location estimate, we will check against them.
                 */
                if(location_request->qos)
                {
                    /* Horizontal accuracy check */
                    if(entry->other.qos.is_h_accuracy &&
                       location_request->qos->is_h_accuracy &&
                       entry->other.qos.h_accuracy > location_request->qos->h_accuracy)
                    {
                        continue;
                    }

                    /* Vertical accuracy check */
                    if(entry->other.qos.is_v_accuracy &&
                       location_request->qos->is_v_accuracy &&
                       entry->other.qos.v_accuracy > location_request->qos->v_accuracy)
                    {
                        continue;
                    }

                    /* Response time */
                    if(entry->other.qos.response_time && location_request->qos->response_time &&
                       entry->other.qos.response_time != location_request->qos->response_time)
                    {
                        continue;
                    }
                }

                /* Supported GAD shape */
                if(location_request->gad_shapes)
                {
                    ogs_assert(entry->other.result_shape);

                    OpenAPI_list_for_each(location_request->gad_shapes, node) {
                        ogs_assert(node);

                        if(entry->other.result_shape == (OpenAPI_supported_gad_shapes_e) node->data)
                        {
                            shape = (OpenAPI_supported_gad_shapes_e) node->data;
                            break;
                        }
                    }

                    if(!shape)
                    {
                        continue;
                    }
                }
            }

            return entry;
        }
    }

    /*
     * If we are in UE based mode and we do not find a method that
     * provides exactly the required assistance data, we are looking
     * again and try to find a method that supports some of the
     * requested assistance data.
     */
    if(!second && location_request->mode == POS_MODE_UE_BASED)
    {
        second = true;
        goto again;
    }

    return NULL;
}

const char*
lmf_get_positioning_method_name(lmf_pos_method_t method)
{
    switch(method)
    {
        case POS_METHOD_WLAN:
            return "WLAN positioning";

        case POS_METHOD_BT:
            return "Bluetooth positioning";

        case POS_METHOD_NR_ECID:
            return "NR Enhanced Cell ID (NR-ECID) positioning";

        case POS_METHOD_FUSION:
            return "Combined positioning method";

        default:
            return "unknown";
    }
}

const char*
lmf_get_positioning_mode_name(lmf_pos_mode_t mode)
{
    switch(mode)
    {
        case POS_MODE_UE_ASSISTED:
            return "UE assisted";

        case POS_MODE_UE_BASED:
            return "UE based";

        case POS_MODE_NETWORK_BASED:
            return "network based";

        default:
            return "unknown";
    }
}


lmf_pos_method_desc_t*
lmf_get_positioning_methods_by_id(lmf_pos_method_t method, lmf_pos_mode_t mode)
{
    /* Return if passed parameter are invalid */
    if(method < 0 || method >= POS_METHOD_MAX ||
       mode < 0 || mode >= POS_MODE_MAX)
    {
        return NULL;
    }

    return &pos_method_table[method][mode];
}

//lmf_get_positioning_method_by_mode => + uint64_t bit mask where the possible method IDs are coded.
