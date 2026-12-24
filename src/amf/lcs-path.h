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

#ifndef AMF_LCS_PATH_H
#define AMF_LCS_PATH_H

#include "context.h"
#include "lcs-build.h"

#ifdef __cplusplus
extern "C" {
#endif

int amf_lcs_send_to_ue(amf_ue_t *amf_ue, ogs_pkbuf_t* (*build)(amf_lcs_build_param_t*), amf_lcs_build_param_t*);

#ifdef __cplusplus
}
#endif

#endif /* AMF_LCS_PATH_H */
