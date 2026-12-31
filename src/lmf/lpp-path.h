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

#ifndef LMF_LPP_PATH_H
#define LMF_LPP_PATH_H

#include "context.h"

#ifdef __cplusplus
extern "C" {
#endif

int lpp_send_to_amf(lmf_location_request_t *request, ogs_pkbuf_t *pkbuf, bool retransmit);
int lmf_lpp_send_to_ue(ogs_pkbuf_t* (*build)(lmf_location_request_t*, ogs_lpp_transaction_t*, void*),
            lmf_location_request_t *location_request, ogs_lpp_transaction_t *transaction, void *data, bool retransmit);

#ifdef __cplusplus
}
#endif

#endif /* LMF_UPP_PATH_H */
