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

#include "nlmf-handler.h"

int amf_nlmf_loc_handle_determine_location_response(
        ogs_sbi_message_t *recvmsg, amf_location_request_t *location_request)
{
    ogs_assert(recvmsg);
    ogs_assert(location_request);

    /*
     * Processing depends on LR type (TS 29.572, 5.2.2.2):
     *
     * a) MO-LR => LocationDataExt IE is expected.
     * b) otherwise => LocationData IE is expected.
     */
    if(location_request->type == LOCATION_REQUEST_MOBILE_ORIGINATED)
    {
        if(!recvmsg->LocationData)
        {
            ogs_error("[%s] LocationDataExt IE is missing in DetermineLocation response.", location_request->supi);
            return OGS_ERROR;
        }

        /* Check for locationEstimate field (mandatory, TS 29.572, 6.1.6.2.3) */
        if(!recvmsg->LocationData->location_estimate)
        {
            ogs_error("[%s] Location estimate is missing in DetermineLocation response.", location_request->supi);
            return OGS_ERROR;
        }

        /* Assign LocationDataExt IE to location request */
        location_request->result.locDataExt = recvmsg->LocationData;
        recvmsg->LocationData = 0;
    }

    else
    {
        //TODO: Implementation is open.
        return OGS_ERROR;
    }

    return OGS_OK;
}
