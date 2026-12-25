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

    /* Sensor based positioning (TS 38.305, 8.8) */
    [POS_METHOD_SENSOR][POS_MODE_UE_ASSISTED] = {},
    [POS_METHOD_SENSOR][POS_MODE_UE_BASED] = {},

    /* NR E-CID positioning (TS 38.305, 8.9) */
    [POS_METHOD_NR_ECID][POS_MODE_UE_ASSISTED] = {.num = 1, .list = {
            {.name = "NR E-CID Fingerprinting", .result_shape = OpenAPI_supported_gad_shapes_POINT,
             .qos = {.response_time = OpenAPI_response_time_LOW_DELAY}, .estimate = fp_nr_ecid},
    }},
    [POS_METHOD_NR_ECID][POS_MODE_NETWORK_BASED] = {},

    /* Combination of multiple approaches */
    [POS_METHOD_FUSION][POS_MODE_UE_ASSISTED] = {},
    [POS_METHOD_FUSION][POS_MODE_FUSION] = {},
};

const char*
lmf_get_positioning_method_name(lmf_pos_method_t method)
{
    switch(method)
    {
        case POS_METHOD_WLAN:
            return "WLAN positioning";

        case POS_METHOD_BT:
            return "Bluetooth positioning";

        case POS_METHOD_SENSOR:
            return "Sensor based positioning";

        case POS_METHOD_NR_ECID:
            return "NR Enhanced Cell ID (NR-ECID) positioning";

        case POS_METHOD_FUSION:
            return "Combined method positioning";

        default:
            return "UNKNOWN";
    }
}

const char*
lmf_get_positioning_mode_name(lmf_pos_mode_t mode)
{
    switch(mode)
    {
        case POS_MODE_UE_ASSISTED:
            return "UE-assisted";

        case POS_MODE_UE_BASED:
            return "UE-based";

        case POS_MODE_NETWORK_BASED:
            return "Network-based";

        default:
            return "UNKNOWN";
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
