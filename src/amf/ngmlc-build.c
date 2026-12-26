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

#include "ngmlc-build.h"

ogs_sbi_request_t* amf_ngmlc_build_location_update_request(amf_ue_t *amf_ue, void *data)
{
    int age = 0;
    ogs_sbi_message_t message;
    ogs_sbi_request_t *request = NULL;

    OpenAPI_loc_update_data_t loc_update_data;
    OpenAPI_location_request_type_e type = 0;
    OpenAPI_lcs_qos_class_e qos = 0;
    OpenAPI_geographic_area_t *estimate = NULL;
    OpenAPI_civic_address_t *civic_address = NULL;
    OpenAPI_accuracy_fulfilment_indicator_e acc = 0;
    char *timestamp = NULL;

    amf_location_request_t *location_request = NULL;

    ogs_assert(amf_ue);
    ogs_assert(data);

    /* Get corresponding location request */
    location_request = amf_find_location_request_by_id(OGS_POINTER_TO_UINT(data));
    ogs_assert(location_request);

    /*
     * Initialize message header with path: /ngmlc-loc/v1/location-update
     */
    memset(&message, 0, sizeof(message));
    message.h.method = (char *)OGS_SBI_HTTP_METHOD_POST;
    message.h.service.name = (char *)OGS_SBI_SERVICE_NAME_NGMLC_LOC;
    message.h.api.version = (char *)OGS_SBI_API_V1;

    message.h.resource.component[0] = (char *)OGS_SBI_RESOURCE_NAME_LOCATION_UPDATE;

    /*
     * Initialize JSON body via LocUpdateData IE
     */
    memset(&loc_update_data, 0, sizeof(OpenAPI_loc_update_data_t));
    message.LocationUpdateData = &loc_update_data;

    /* Include further IEs */
    loc_update_data.supi = (char*) amf_ue->supi;

    switch(location_request->type)
    {
        case LOCATION_REQUEST_MOBILE_ORIGINATED:
            ogs_assert(location_request->molr.arg);

            /* Pseudonym Indicator */
            if(location_request->molr.arg->pseudonymIndicator)
            {
                loc_update_data.pseudonym_indicator = OpenAPI_pseudonym_indicator_PSEUDONYM_REQUESTED;
            }

            /* Age of location estimate [min] (default: 0) */
            if(location_request->result.locDataExt->is_age_of_location_estimate)
            {
                age = location_request->result.locDataExt->age_of_location_estimate;
            }

            /* Accuracy indicator */
            if(location_request->result.locDataExt->accuracy_fulfilment_indicator)
            {
                acc = location_request->result.locDataExt->accuracy_fulfilment_indicator;
            }
            else
            {
                /* If this IE was not included by LMF, we assume that the accuracy was not reached. */
                acc = OpenAPI_accuracy_fulfilment_indicator_REQUESTED_ACCURACY_NOT_FULFILLED;
            }

            /* Timestamp of location estimate */
            if(location_request->result.locDataExt->timestamp_of_location_estimate)
            {
                timestamp = location_request->result.locDataExt->timestamp_of_location_estimate;
            }

            /* Civic address */
            if(location_request->result.locDataExt->civic_address)
            {
                civic_address = OpenAPI_civic_address_copy(civic_address, location_request->result.locDataExt->civic_address);
            }

            /* LCS QoS class */
            ogs_assert(location_request->molr.arg->lcs_QoS && location_request->molr.arg->lcs_QoS->lcs_qos_class);
            switch(*location_request->molr.arg->lcs_QoS->lcs_qos_class)
            {
                case SS_LCS_MOLRArg__lcs_QoS__lcs_qos_class_assured:
                    qos = OpenAPI_lcs_qos_class_ASSURED;
                    break;

                case SS_LCS_MOLRArg__lcs_QoS__lcs_qos_class_bestEffort:
                default:
                    qos = OpenAPI_lcs_qos_class_BEST_EFFORT;
                    break;
            }

            /* External LCS client address if present */
            if(location_request->molr.arg->lcsClientExternalID &&
                location_request->molr.arg->lcsClientExternalID->externalAddress)
            {
                ogs_assert(location_request->molr.arg->lcsClientExternalID->externalAddress->buf);
                ogs_assert(location_request->molr.arg->lcsClientExternalID->externalAddress->size);

                loc_update_data.external_client_identification = ogs_calloc(
                            location_request->molr.arg->lcsClientExternalID->externalAddress->size + 1, sizeof(char));
                ogs_assert(loc_update_data.external_client_identification);
                memcpy(loc_update_data.external_client_identification, location_request->molr.arg->lcsClientExternalID->externalAddress->buf,
                                                                       location_request->molr.arg->lcsClientExternalID->externalAddress->size);
            }

            /* H-GMLC number */
            if(location_request->molr.arg->mlc_Number)
            {
                ogs_assert(location_request->molr.arg->mlc_Number->buf);
                ogs_assert(location_request->molr.arg->mlc_Number->size);

                loc_update_data.gmlc_number = ogs_calloc(location_request->molr.arg->mlc_Number->size+1, sizeof(char));
                ogs_assert(loc_update_data.gmlc_number);
                memcpy(loc_update_data.gmlc_number, location_request->molr.arg->mlc_Number->buf, location_request->molr.arg->mlc_Number->size);
            }

            /* LCS service type */
            if(location_request->molr.arg->lcsServiceTypeID)
            {
                loc_update_data.is_lcs_service_type = true;
                loc_update_data.lcs_service_type = *location_request->molr.arg->lcsServiceTypeID;
            }

            /* Location estimate and location request type */
            estimate = location_request->result.locDataExt->location_estimate;
            type = OpenAPI_location_request_type_MO_LR;
            break;

        case LOCATION_REQUEST_NETWORK_INDUCED:
            type = OpenAPI_location_request_type_NI_LR;
            estimate = location_request->result.locData->location_estimate;
            if(location_request->result.locData->is_age_of_location_estimate)
            {
                age = location_request->result.locData->age_of_location_estimate;
            }

            /* Accuracy indicator */
            if(location_request->result.locData->accuracy_fulfilment_indicator)
            {
                acc = location_request->result.locData->accuracy_fulfilment_indicator;
            }
            else
            {
                /* If this IE was not included by LMF, we assume that the accuracy was not reached. */
                acc = OpenAPI_accuracy_fulfilment_indicator_REQUESTED_ACCURACY_NOT_FULFILLED;
            }

            /* Timestamp of location estimate */
            if(location_request->result.locData->timestamp_of_location_estimate)
            {
                timestamp = location_request->result.locData->timestamp_of_location_estimate;
            }

            /* Civic address */
            if(location_request->result.locData->civic_address)
            {
                civic_address = OpenAPI_civic_address_copy(civic_address, location_request->result.locData->civic_address);
            }

            //TODO LCS QoS class
            qos = OpenAPI_lcs_qos_class_BEST_EFFORT;
            break;

        case LOCATION_REQUEST_MOBILE_TERMINATED:
            type = OpenAPI_location_request_type_MT_LR;
            estimate = location_request->result.locData->location_estimate;
            if(location_request->result.locData->is_age_of_location_estimate)
            {
                age = location_request->result.locData->age_of_location_estimate;
            }

            /* Accuracy indicator */
            if(location_request->result.locData->accuracy_fulfilment_indicator)
            {
                acc = location_request->result.locData->accuracy_fulfilment_indicator;
            }
            else
            {
                /* If this IE was not included by LMF, we assume that the accuracy was not reached. */
                acc = OpenAPI_accuracy_fulfilment_indicator_REQUESTED_ACCURACY_NOT_FULFILLED;
            }

            /* Timestamp of location estimate */
            if(location_request->result.locData->timestamp_of_location_estimate)
            {
                timestamp = location_request->result.locData->timestamp_of_location_estimate;
            }

            /* Civic address */
            if(location_request->result.locData->civic_address)
            {
                civic_address = OpenAPI_civic_address_copy(civic_address, location_request->result.locData->civic_address);
            }

            //TODO: LCS Qos class
            qos = OpenAPI_lcs_qos_class_BEST_EFFORT;
            break;

        default:
            ogs_error("[%s] Unknown location request type detected.", amf_ue->supi);
            return NULL;
    }
    ogs_assert(estimate);
    ogs_assert(type);
    ogs_assert(acc);
    ogs_assert(qos);

    /* Location request type (mandatory) */
    loc_update_data.location_request_type = type;

    /* Location estimate (mandatory) */
    loc_update_data.location_estimate = OpenAPI_geographic_area_copy(loc_update_data.location_estimate, estimate);

    /* Age of location estimate (mandatory) */
    loc_update_data.age_of_location_estimate = age;

    /* Accuracy Fulfilment Indicator (mandatory) */
    loc_update_data.accuracy_fulfilment_indicator = acc;

    /* Timestamp of location estimate (optional) */
    if(timestamp)
    {
        loc_update_data.timestamp_of_location_estimate = timestamp;
    }

    /* LCS QoS class */
    loc_update_data.lcs_qos_class = qos;

    request = ogs_sbi_build_request(&message);
    ogs_expect(request);

    /* Free allocated resources */
    if(loc_update_data.location_estimate)
    {
        OpenAPI_geographic_area_free(loc_update_data.location_estimate);
    }

    if(loc_update_data.gmlc_number)
    {
        ogs_free(loc_update_data.gmlc_number);
    }

    if(civic_address)
    {
        OpenAPI_civic_address_free(civic_address);
    }

    if(loc_update_data.external_client_identification)
    {
        ogs_free(loc_update_data.external_client_identification);
    }

    return request;
}
