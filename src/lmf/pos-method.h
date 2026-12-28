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
 * Measurement values that can be provided by UE/RAN
 *
 * These values are used in a bitmask to select a
 * suitable positioning method from our internal table.
 */
typedef enum {
    /*
     * Measurement values from UE via LPP (TS 37.355):
     * They are important for UE assisted mode.
     */
    LMF_MEAS_TYPE_WLAN_BSSID = 0,
    LMF_MEAS_TYPE_WLAN_RSSI,
    LMF_MEAS_TYPE_WLAN_RTT,

    LMF_MEAS_TYPE_BT_ADDR,
    LMF_MEAS_TYPE_BT_RSSI,
    LMF_MEAS_TYPE_BT_AOD,

    LMF_MEAS_TYPE_NR_ECID_SS_RSRP,
    LMF_MEAS_TYPE_NR_ECID_SS_RSRQ,
    LMF_MEAS_TYPE_NR_ECID_CSI_RSRP,
    LMF_MEAS_TYPE_NR_ECID_CSI_RSRQ,

    /* -- Adding more here -- */

    /*
     * Measurement values RAN via NRPPa (TS 38.455):
     * They are important for network based mode.
     */

    /* -- Adding more here -- */

    LMF_MEAS_TYPE_MAX
} lmf_meas_type_t;

typedef struct lmf_pos_method_entry_s
{
    ogs_lnode_t lnode;

    const char *name;           /* user-defined name of this positioning method */
    lmf_pos_method_t method;    /* positioning method (value is unknown when this entry is taken from table) */

    union {
        /* UE based mode */
        struct {
            uint64_t requested;                         /* bitmask to indicate the requested assistance data type(s) */
            void (*provide)(lmf_location_request_t*);   /* callback to provide the requested assistance data */
        } ue_based;

        /* UE assisted / network based mode */
        struct {
            uint64_t needed;                                /* bitmask to indicate the required measurement types */
            uint32_t num;                                   /* max. number of needed measurements of used measurement type(s) */
            OpenAPI_supported_gad_shapes_e result_shape;    /* GAD shape of estimated location */
            OpenAPI_location_qo_s_t qos;                    /* QoS that are complied with */

            OpenAPI_geographic_area_t* (*estimate)(lmf_location_request_t*);    /* positioning algorithm callback */
        } other;
    };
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
void lmf_find_positioning_methods_by_mode(lmf_location_request_t*, bool, ogs_list_t*);

/* -- HERE: ADDING PROTOTYPES OF POSITIONING METHODS DEFINED IN /methods -- */
OpenAPI_geographic_area_t* fp_nr_ecid(lmf_location_request_t*);

#endif /* LMF_POS_METHOD_H */
