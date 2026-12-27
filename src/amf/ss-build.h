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

#ifndef AMF_SS_BUILD_H
#define AMF_SS_BUILD_H

#include "context.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * amf_ss_build_param - selection of target SS message (and its components) to be built
 *
 * @code: operation or error code
 * @invoke_id: Invoke ID for which the SS response message is generated.
 * @transaction_id: Transaction identifier for which the SS message is generated.
 * @extended_facility: true, if target UE supports the ExtendedFacility IE (TS 24.080, 3.8)
 * @problem: problem type (amf_ss_build_reject only!)
 * @build: callback function for an optional SS message component parameter
 * @data: addititional parameter for @build
 */
typedef struct amf_ss_build_param_s
{
    long code;
    long invoke_id;
    uint8_t transaction_id;
    bool extended_facility;
    SS_Reject__problem_PR problem;
    ANY_t* (*build)(void*);
    void *data;
} amf_ss_build_param_t;

/* Prototypes for SS message building */
ogs_pkbuf_t* amf_ss_build_return_error(amf_ss_build_param_t *params);
ogs_pkbuf_t* amf_ss_build_return_result(amf_ss_build_param_t *params);
ogs_pkbuf_t* amf_ss_build_reject(amf_ss_build_param_t *params);
ogs_pkbuf_t* amf_ss_build_release_complete(amf_ss_build_param_t *params);

/* Prototypes for SS component parameter building */
ANY_t* amf_ss_build_facility_not_supported(void *data);
ANY_t* amf_ss_build_lcs_molr_res(void *data);

#ifdef __cplusplus
}
#endif

#endif /* AMF_SS_BUILD_H */
