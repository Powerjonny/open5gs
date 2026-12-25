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

#ifndef LMF_POS_METHOD_H
#define LMF_POS_METHOD_H

#include "context.h"

/*
 * Supported UE positioning methods (TS 38.305)
 */
typedef enum {
    POS_METHOD_WLAN,
    POS_METHOD_BT,
    POS_METHOD_SENSOR,
    POS_METHOD_NR_ECID,
    POS_METHOD_FUSION,
    POS_METHOD_MAX
} lmf_pos_method_t;

typedef enum {
    POS_MODE_UE_ASSISTED,
    POS_MODE_UE_BASED,
    POS_MODE_NETWORK_BASED,
    POS_MODE_FUSION,
    POS_MODE_MAX
} lmf_pos_mode_t;

typedef struct lmf_pos_method_entry_s
{
    const char *name;
    // needed capabilities and locinfo, and number of locinfo (e.g. for time series algorithms)
    OpenAPI_supported_gad_shapes_e result_shape;
    OpenAPI_location_qo_s_t qos;
    //TODO: values for QoS could also be interesting to make the decision easier for a certain method.
    OpenAPI_geographic_area_t* (*estimate)(lmf_location_request_t*);
    //TODO: second function pointer for processing assistance data requests
} lmf_pos_method_entry_t;

#define POS_METHOD_DESC_ENTRY_MAX 8
typedef struct lmf_pos_method_desc_s
{
    int num;
    lmf_pos_method_entry_t list[POS_METHOD_DESC_ENTRY_MAX];
} lmf_pos_method_desc_t;

/* Table management prototypes */
lmf_pos_method_desc_t* lmf_get_positioning_methods_by_id(lmf_pos_method_t, lmf_pos_mode_t);
const char* lmf_get_positioning_method_name(lmf_pos_method_t);
const char* lmf_get_positioning_mode_name(lmf_pos_mode_t);

/* -- HERE: ADDING PROTOTYPES OF POSITIONING METHODS DEFINED IN /methods -- */
OpenAPI_geographic_area_t* fp_nr_ecid(lmf_location_request_t*);

#endif /* LMF_POS_METHOD_H */
