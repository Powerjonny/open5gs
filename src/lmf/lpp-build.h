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

#ifndef LMF_LPP_BUILD_H
#define LMF_LPP_BUILD_H

#include "context.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct lmf_lpp_build_params_s {
    long code;
    ogs_lpp_transaction_t *transaction;
    bool ack;
} lmf_lpp_build_params_t;

ogs_pkbuf_t* lpp_build_request_capabilities_message(lmf_location_request_t*, void*);
ogs_pkbuf_t* lpp_build_request_location_information_message(lmf_location_request_t*, void*);
ogs_pkbuf_t* lpp_build_acknowledgement_message(lmf_location_request_t*, void*);
ogs_pkbuf_t* lpp_build_error_message(lmf_location_request_t*, void*);

#ifdef __cplusplus
}
#endif

#endif /* LMF_LPP_BUILD_H */
