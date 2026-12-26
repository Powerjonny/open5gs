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

#include "ngmlc-handler.h"

int gmlc_ngmlc_handle_location_update(
        ogs_sbi_stream_t *stream, ogs_sbi_message_t *recvmsg)
{
    int status;
    char *err_msg = NULL;
    char *cause_msg = NULL;

    ogs_sbi_message_t sendmsg;
    ogs_sbi_response_t *response = NULL;

    OpenAPI_loc_update_data_t *loc_update_data;

    ogs_assert(stream);
    ogs_assert(recvmsg);

    loc_update_data = recvmsg->LocationUpdateData;
    if(!loc_update_data)
    {
        err_msg = (char*) "LocUpdateData IE is missing";
        status = OGS_SBI_HTTP_STATUS_BAD_REQUEST;
        goto err;
    }

    /* Continue depending on location request type */
    memset(&sendmsg, 0, sizeof(sendmsg));
    switch(loc_update_data->location_request_type)
    {
        /* Mobile Originated Location Request (MO-LR) */
        case OpenAPI_location_request_type_MO_LR:
            /*
             * TS 23.273, 6.2, step 12:
             *
             * If the VGMLC receives Ngmlc_Location_LocationUpdate Request
             * from the AMF and it is not required to send to any LCS Client
             * or AF, the VGMLC may record charging information for the UE
             * and response the Ngmlc_Location_LocationUpdate Request to the AMF.
             */
            if(!loc_update_data->external_client_identification)
            {
                ogs_info("[%s] Location estimate of MO-LR received (without LCS Client address). Send acknowledgement to NF.", (loc_update_data->supi) ? loc_update_data->supi : "UE");
            }
            else
            {
                //TODO: Implement forwarding to an LCS client
                ogs_error("[%s] Forwarding of a location estimate (MO-LR) to an LCS client is currently not implemented.", (loc_update_data->supi) ? loc_update_data->supi : "UE");
                err_msg = (char*) "Forwarding to a LCS client is not implemented";
                status = OGS_SBI_HTTP_STATUS_INTERNAL_SERVER_ERROR;
                goto err;
            }
            break;

        case OpenAPI_location_request_type_MT_LR:
        case OpenAPI_location_request_type_NI_LR:
            //TODO: Implementation is currently open.
        default:
            err_msg = (char*) "Location Request type is currently not supported";
            status = OGS_SBI_HTTP_STATUS_FORBIDDEN;
            goto err;
    }

    /* Send SBI response to target NF */
  	response = ogs_sbi_build_response(&sendmsg, OGS_SBI_HTTP_STATUS_NO_CONTENT);
    ogs_assert(response);
    ogs_assert(true == ogs_sbi_server_send_response(stream, response));

    return OGS_OK;

err:
    /* Reject LocationUpdate request by sending an error to target NF */
    ogs_assert(true ==
        ogs_sbi_server_send_error(stream, status, recvmsg, err_msg, NULL, cause_msg));
    return OGS_ERROR;
}
