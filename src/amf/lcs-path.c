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
#include "lcs-path.h"
#include "nas-path.h"

int amf_lcs_send_to_ue(amf_ue_t *amf_ue, ogs_pkbuf_t* (*build)(amf_lcs_build_param_t*), amf_lcs_build_param_t *params)
{
    int r;
    ogs_pkbuf_t *gmmbuf = NULL;
    ran_ue_t *ran_ue = NULL;

    ogs_assert(amf_ue);
    ogs_assert(build);
    ogs_assert(params);

    /* Looking for a corresponding RAN UE context */
    ran_ue = ran_ue_find_by_id(amf_ue->ran_ue_id);
    if (!ran_ue) {
        ogs_error("[%s] RAN UE context not found.", amf_ue->supi);
        return OGS_ERROR;
    }

    /* Build and include LCS message in NAS, @pkbuf is freed implicitly */
    gmmbuf = gmm_build_dl_nas_transport_positioning(amf_ue, OGS_NAS_PAYLOAD_CONTAINER_LCS, build(params), NULL, 0);
    ogs_assert(gmmbuf);

    /* Send encoded NAS message to target UE via RAN */
    r = nas_5gs_send_to_downlink_nas_transport(ran_ue, amf_ue, gmmbuf);
    ogs_expect(r == OGS_OK);
    ogs_assert(r == OGS_OK);

    return OGS_OK;
}
