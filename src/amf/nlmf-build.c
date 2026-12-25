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

#include "nlmf-build.h"

ogs_sbi_request_t*
amf_nlmf_build_determine_location_request(amf_ue_t *amf_ue, void *data)
{
    int i;
    const char *content_id[3] = {"n1-message-1", "n1-message-2", "n1-message-3"};

    ogs_sbi_message_t message;
    ogs_sbi_request_t *request = NULL;

    ogs_pkbuf_t *pkbuf[3] = {0};

	amf_location_request_t *location_request = NULL;

    OpenAPI_ue_up_positioning_capabilities_e cap1 = OpenAPI_ue_up_positioning_capabilities_LCS_UPP,
					     cap2 = OpenAPI_ue_up_positioning_capabilities_MULTIPLE_LCS_UPP;

    OpenAPI_input_data_t input;
    OpenAPI_ref_to_binary_data_t payload[3] = {0};

    ogs_assert(amf_ue);
	ogs_assert(data);

	location_request = amf_find_location_request_by_id(OGS_POINTER_TO_UINT(data));
    if(!location_request)
    {
        return NULL;
    }

    /*
     * Initialize message header with path: /nlmf-loc/v1/determine-location
     */
    memset(&message, 0, sizeof(message));
    message.h.method = (char *)OGS_SBI_HTTP_METHOD_POST;
    message.h.service.name = (char *)OGS_SBI_SERVICE_NAME_NLMF_LOC;
    message.h.api.version = (char *)OGS_SBI_API_V1;

    message.h.resource.component[0] = (char *)OGS_SBI_RESOURCE_NAME_DETERMINE_LOCATION;

    /*
     * Initialize JSON body via InputData IE
     */
    memset(&input, 0, sizeof(OpenAPI_input_data_t));
    message.InputData = &input;
    input.amf_id = NF_INSTANCE_ID(ogs_sbi_self()->nf_instance);
    input.supi = amf_ue->supi;
    input.ncgi = ogs_calloc(1, sizeof(struct OpenAPI_ncgi_s));
    ogs_assert(input.ncgi);
    input.ncgi->plmn_id = ogs_sbi_build_plmn_id(&amf_ue->nr_cgi.plmn_id);
    ogs_assert(input.ncgi->plmn_id);
    input.ncgi->nr_cell_id = ogs_uint64_to_string(amf_ue->nr_cgi.cell_id);
    ogs_assert(input.ncgi->nr_cell_id);

    /*
     * Continue request generation depending on LR type.
     */
    switch(location_request->type)
    {
        /* MO-LR */
        case LOCATION_REQUEST_MOBILE_ORIGINATED:
            ogs_assert(location_request->molr.arg);

            /* LCS QoS */
            if(location_request->molr.arg->lcs_QoS)
            {
                input.location_qo_s = CALLOC(1, sizeof(struct OpenAPI_location_qo_s_s));
                ogs_assert(input.location_qo_s);

                /* Horizontal accuracy */
                if(location_request->molr.arg->lcs_QoS->horizontal_accuracy)
                {
                    input.location_qo_s->is_h_accuracy = true;
                    //TODO: Set h-accuracy
                }

                /* Vertical accuracy */
                if(location_request->molr.arg->lcs_QoS->vertical_accuracy)
                {
                    input.location_qo_s->is_v_accuracy = true;
                    //TODO: Set v-accuracy
                }

                if(location_request->molr.arg->lcs_QoS->verticalCoordinateRequest)
                {
                    input.location_qo_s->is_vertical_requested = true;
                    //TODO: Set vertical_requested field
                }

                /* Response time */
                if(location_request->molr.arg->lcs_QoS->responseTime)
                {
                    switch(location_request->molr.arg->lcs_QoS->responseTime->responseTimeCategory)
                    {
                        case SS_LCS_MOLRArg__lcs_QoS__responseTime__responseTimeCategory_lowdelay:
                            input.location_qo_s->response_time = OpenAPI_response_time_LOW_DELAY;
                            break;

                        case SS_LCS_MOLRArg__lcs_QoS__responseTime__responseTimeCategory_delaytolerant:
                            input.location_qo_s->response_time = OpenAPI_response_time_DELAY_TOLERANT;
                            break;

                        default:
                            ogs_warn("[%s] LCS QoS value (%ld) for response time is ignored.", amf_ue->supi, location_request->molr.arg->lcs_QoS->responseTime->responseTimeCategory);
                            break;
                    }
                }

                /* Velocity request */
                if(location_request->molr.arg->lcs_QoS->velocityRequest)
                {
                    input.velocity_requested = OpenAPI_velocity_requested_VELOCITY_IS_REQUESTED;
                }
                else
                {
                    input.velocity_requested = OpenAPI_velocity_requested_VELOCITY_IS_NOT_REQUESTED;
                }

                /* LCS QoS class */
                if(location_request->molr.arg->lcs_QoS->lcs_qos_class)
                {
                    switch(*location_request->molr.arg->lcs_QoS->lcs_qos_class)
                    {
                        case SS_LCS_MOLRArg__lcs_QoS__lcs_qos_class_bestEffort:
                            input.location_qo_s->lcs_qos_class = OpenAPI_lcs_qos_class_BEST_EFFORT;
                            break;

                        case SS_LCS_MOLRArg__lcs_QoS__lcs_qos_class_assured:
                            input.location_qo_s->lcs_qos_class = OpenAPI_lcs_qos_class_ASSURED;
                            break;

                        default:
                            ogs_warn("[%s] LCS QoS class value (%ld) is ignored.", amf_ue->supi, *location_request->molr.arg->lcs_QoS->lcs_qos_class);
                            break;
                    }
                }
            }

            /* Supported GAD shapes */
            if(location_request->molr.arg->supportedGADShapes)
            {
                ogs_assert(location_request->molr.arg->supportedGADShapes->buf);
                input.supported_gad_shapes = OpenAPI_list_create();
                ogs_assert(input.supported_gad_shapes);

                /* Ellipsoid Point */
                if(location_request->molr.arg->supportedGADShapes->buf[0] & (1 << (7-SS_LCS_MOLRArg__supportedGADShapes_ellipsoidPoint)))
                {
                    OpenAPI_list_add(input.supported_gad_shapes, (void*)OpenAPI_supported_gad_shapes_POINT);
                }

                /* Ellipsoid Point with uncertainty circle */
                if(location_request->molr.arg->supportedGADShapes->buf[0] & (1 << (7-SS_LCS_MOLRArg__supportedGADShapes_ellipsoidPointWithUncertaintyCircle)))
                {
                    OpenAPI_list_add(input.supported_gad_shapes, (void*)OpenAPI_supported_gad_shapes_POINT_UNCERTAINTY_CIRCLE);
                }

                /* Ellipsoid Point with uncertainty ellipse */
                if(location_request->molr.arg->supportedGADShapes->buf[0] & (1 << (7-SS_LCS_MOLRArg__supportedGADShapes_ellipsoidPointWithUncertaintyEllipse)))
                {
                    OpenAPI_list_add(input.supported_gad_shapes, (void*)OpenAPI_supported_gad_shapes_POINT_UNCERTAINTY_ELLIPSE);
                }

                /* Polygon */
                if(location_request->molr.arg->supportedGADShapes->buf[0] & (1 << (7-SS_LCS_MOLRArg__supportedGADShapes_polygon)))
                {
                    OpenAPI_list_add(input.supported_gad_shapes, (void*)OpenAPI_supported_gad_shapes_POLYGON);
                }

                /* Ellipsoid Point with altitude */
                if(location_request->molr.arg->supportedGADShapes->buf[0] & (1 << (7-SS_LCS_MOLRArg__supportedGADShapes_ellipsoidPointWithAltitude)))
                {
                    OpenAPI_list_add(input.supported_gad_shapes, (void*)OpenAPI_supported_gad_shapes_POINT_ALTITUDE);
                }

                /* Ellipsoid Point with altitude and uncertainty ellipsoid */
                if(location_request->molr.arg->supportedGADShapes->buf[0] & (1 << (7-SS_LCS_MOLRArg__supportedGADShapes_ellipsoidPointWithAltitudeAndUncertaintyElipsoid)))
                {
                    OpenAPI_list_add(input.supported_gad_shapes, (void*)OpenAPI_supported_gad_shapes_POINT_ALTITUDE_UNCERTAINTY);
                }

                /* Ellipsoid Arc */
                if(location_request->molr.arg->supportedGADShapes->buf[0] & (1 << (7-SS_LCS_MOLRArg__supportedGADShapes_ellipsoidArc)))
                {
                    OpenAPI_list_add(input.supported_gad_shapes, (void*)OpenAPI_supported_gad_shapes_ELLIPSOID_ARC);
                }
            }

            /* LCS Service type ID */
            if(location_request->molr.arg->lcsServiceTypeID)
            {
                input.is_lcs_service_type = true;
                input.lcs_service_type = *location_request->molr.arg->lcsServiceTypeID;
            }

            /* UE Location Service Indicator (MO-LR only) */
            switch(location_request->molr.arg->molr_Type)
            {
                case SS_LCS_MOLRArg__molr_Type_locationEstimate:
                    input.ue_location_service_ind = OpenAPI_ue_location_service_ind_LOCATION_ESTIMATE;
                    break;

                case SS_LCS_MOLRArg__molr_Type_assistanceData:
                    input.ue_location_service_ind = OpenAPI_ue_location_service_ind_LOCATION_ASSISTANCE_DATA;
                    break;

                default:
                    break;
            }

            //TODO: Extend OpenAPI specification of AMF to get extendedFacilityInd field (support for ExtendedFacility IE in SS messages) for InputData IE.

            /* LPP message forwarding - if present */
            if(location_request->molr.arg->multiplePositioningProtocolPDUs
               && location_request->molr.arg->multiplePositioningProtocolPDUs->list.count)
            {
                /* Loop over available LPP messages of MO-LR */
                for(i = 0; i < location_request->molr.arg->multiplePositioningProtocolPDUs->list.count && i < 3; i++)
                {
                    /* Assign content ID */
                    memset(payload + i, 0, sizeof(OpenAPI_ref_to_binary_data_t));
                    payload[i].content_id = (char*) content_id[i];

                    /*
                     * TS 29.572, 6.1.6.2.2, NOTE 5:
                     *
                     * If 3 LPP messages are received, then first LPP message shall be encoded in lppMessage IE and additional 2 LPP messages
                     * shall be encoded in lppMessageExt IE.
                     */
                    if(i == 0)
                    {
                        input.lpp_message = payload + i;
                    }

                    else
                    {
                        /* Create list if it was not initialized */
                        if(!input.lpp_message_ext)
                        {
                            input.lpp_message_ext = OpenAPI_list_create();
                        }

                        OpenAPI_list_add(input.lpp_message_ext, (void*) (payload + i));

                    }

                    /* Wrap a pkbuf around the included LPP message(s) */
                    ogs_assert(location_request->molr.arg->multiplePositioningProtocolPDUs->list.array[i]->buf);
                    ogs_assert(location_request->molr.arg->multiplePositioningProtocolPDUs->list.array[i]->size);

                    pkbuf[i] = ogs_pkbuf_alloc(NULL, location_request->molr.arg->multiplePositioningProtocolPDUs->list.array[i]->size);
                    ogs_assert(pkbuf[i]);
                    ogs_pkbuf_put(pkbuf[i], location_request->molr.arg->multiplePositioningProtocolPDUs->list.array[i]->size);
                    memcpy(pkbuf[i]->data, location_request->molr.arg->multiplePositioningProtocolPDUs->list.array[i]->buf,
                                        location_request->molr.arg->multiplePositioningProtocolPDUs->list.array[i]->size);

                    /* Add created pkbuf to multipart HTTP message body */
                    message.part[message.num_of_part].content_type = (char*) OGS_SBI_CONTENT_LPP_TYPE;
                    message.part[message.num_of_part].content_id = (char*) content_id[i];
                    message.part[message.num_of_part].pkbuf = pkbuf[i];
                    message.num_of_part++;
                }
            }

            break;

        default:
            ogs_error("Location Request of type %d is currently not handled.", location_request->type);
            goto err;
    }

	/* UE positioning capabilities */
    if(amf_ue->gmm_capability.lte_positioning_protocol_capability)
    {
        input.ue_lcs_cap = CALLOC(1, sizeof(struct OpenAPI_ue_lcs_capability_s));
        ogs_assert(input.ue_lcs_cap);
        input.ue_lcs_cap->is_lpp_support = true;
        input.ue_lcs_cap->lpp_support = 1;
    }

    if(amf_ue->gmm_capability.lcs_upp)
    {
        input.ue_up_pos_caps = OpenAPI_list_create();
        ogs_assert(input.ue_up_pos_caps);
        OpenAPI_list_add(input.ue_up_pos_caps, (void*)cap1);
    }

    if(amf_ue->gmm_capability.mlcs_up)
    {
        if(!input.ue_up_pos_caps)
		{
            input.ue_up_pos_caps = OpenAPI_list_create();
            ogs_assert(input.ue_up_pos_caps);
		}
        OpenAPI_list_add(input.ue_up_pos_caps, (void*)cap2);
    }

	/* We use the LR ID as LCS Correlation identifier */
	input.correlation_id = ogs_msprintf("%d", location_request->id);
	ogs_assert(input.correlation_id);

    request = ogs_sbi_build_request(&message);
    ogs_expect(request);

	/*
	 * Free allocated memory
	 */
	if(input.ue_lcs_cap)
	{
		ogs_free(input.ue_lcs_cap);
		input.ue_lcs_cap = NULL;
	}

	if(input.ue_up_pos_caps)
	{
	    OpenAPI_list_free(input.ue_up_pos_caps);
		input.ue_up_pos_caps = NULL;
	}

	if(input.ncgi)
	{
		if(input.ncgi->plmn_id)
		{
			ogs_sbi_free_plmn_id(input.ncgi->plmn_id);
		}
		if(input.ncgi->nr_cell_id)
		{
			ogs_free(input.ncgi->nr_cell_id);
		}
		ogs_free(input.ncgi);
	}

	if(input.correlation_id)
	{
		ogs_free(input.correlation_id);
	}

    if(input.location_qo_s)
    {
        OpenAPI_location_qo_s_free(input.location_qo_s);
    }

    if(input.supported_gad_shapes)
    {
        OpenAPI_list_free(input.supported_gad_shapes);
    }

    /* Free allocated pkbufs */
    for(i = 0; i < 3; i++)
    {
        if(pkbuf[i])
        {
            ogs_pkbuf_free(pkbuf[i]);
        }
    }

    if(input.lpp_message_ext)
    {
        OpenAPI_list_free(input.lpp_message_ext);
    }

	return request;

err:
	/* Free allocated memory */
	if(input.ue_lcs_cap)
    {
        ogs_free(input.ue_lcs_cap);
        input.ue_lcs_cap = NULL;
    }

    if(input.ue_up_pos_caps)
    {
        OpenAPI_list_free(input.ue_up_pos_caps);
        input.ue_up_pos_caps = NULL;
    }

    if(input.ncgi)
    {
        if(input.ncgi->plmn_id)
        {
            ogs_sbi_free_plmn_id(input.ncgi->plmn_id);
        }
        if(input.ncgi->nr_cell_id)
        {
            ogs_free(input.ncgi->nr_cell_id);
        }
        ogs_free(input.ncgi);
    }

    if(input.correlation_id)
    {
        ogs_free(input.correlation_id);
    }

    if(input.location_qo_s)
    {
        OpenAPI_location_qo_s_free(input.location_qo_s);
    }

    if(input.supported_gad_shapes)
    {
        OpenAPI_list_free(input.supported_gad_shapes);
    }

    //TODO: Check, if this is correct.
    for(i = 0; i < 3; i++)
    {
        if(pkbuf[i])
        {
            ogs_pkbuf_free(pkbuf[i]);
        }
    }

    if(input.lpp_message_ext)
    {
        OpenAPI_list_free(input.lpp_message_ext);
    }

	return NULL;
}

ogs_sbi_request_t *amf_nlmf_build_up_config_request(amf_ue_t *amf_ue, void *data)
{
	ogs_sbi_message_t message;
	ogs_sbi_header_t header;
	ogs_sbi_server_t *server;
    ogs_sbi_request_t *request = NULL;
    amf_lcs_up_context_t *context = NULL;

	OpenAPI_up_config_t up_cfg;

	ogs_assert(amf_ue);
	ogs_assert(amf_ue->supi);
	ogs_assert(data);

	context = amf_find_lcs_up_context_by_id(OGS_POINTER_TO_UINT(data));
    ogs_assert(context);
	ogs_expect(context->ind == OpenAPI_lcs_up_connection_ind_TERMINATION || context->ind == OpenAPI_lcs_up_connection_ind_SETUP);

	/*
     * Initialize message header with path: /nlmf-loc/v1/configure-up
     */
    memset(&message, 0, sizeof(message));
    message.h.method = (char *)OGS_SBI_HTTP_METHOD_POST;
    message.h.service.name = (char *)OGS_SBI_SERVICE_NAME_NLMF_LOC;
    message.h.api.version = (char *)OGS_SBI_API_V1;

    message.h.resource.component[0] = (char *)OGS_SBI_RESOURCE_NAME_CONFIGURE_UP;

	/* Initialize JSON body with UpConfig IE */
	memset(&up_cfg, 0, sizeof(OpenAPI_up_config_t));
	message.UpConfig = &up_cfg;

	/* Build notification URI */
	memset(&header, 0, sizeof(header));
    header.service.name = (char *)OGS_SBI_SERVICE_NAME_NAMF_COMM;
    header.api.version = (char *)OGS_SBI_API_V1;
    header.resource.component[0] = (char *) "up-notify";
	server = ogs_sbi_server_first();
    if (!server) {
        ogs_error("No server");
        goto end;
    }

    up_cfg.up_notify_call_back_uri = ogs_sbi_server_uri(server, &header);
    if (!up_cfg.up_notify_call_back_uri) {
        ogs_error("No UP Notification URI...");
        goto end;
    }

	/* Initialize further IEs */
	up_cfg.supi = amf_ue->supi;
	up_cfg.notif_correlation_id = ogs_msprintf("%d", context->id);
	up_cfg.lcs_up_connection_ind = context->ind;

	up_cfg.ue_up_pos_caps = OpenAPI_list_create();
	if(amf_ue->gmm_capability.lcs_upp)
	{
		OpenAPI_list_add(up_cfg.ue_up_pos_caps, (void*)OpenAPI_ue_up_positioning_capabilities_LCS_UPP);
	}

	if(amf_ue->gmm_capability.mlcs_up)
	{
		OpenAPI_list_add(up_cfg.ue_up_pos_caps, (void*)OpenAPI_ue_up_positioning_capabilities_MULTIPLE_LCS_UPP);
	}

	if(!up_cfg.ue_up_pos_caps->count)
	{
		OpenAPI_list_free(up_cfg.ue_up_pos_caps);
		up_cfg.ue_up_pos_caps = 0;
	}

	/* Build request message */
	request = ogs_sbi_build_request(&message);
    ogs_expect(request);

end:
	/* Free allocated resources */
	if(up_cfg.ue_up_pos_caps)
	{
		OpenAPI_list_free(up_cfg.ue_up_pos_caps);
	}

	if(up_cfg.notif_correlation_id)
	{
		ogs_free(up_cfg.notif_correlation_id);
	}

	if(up_cfg.up_notify_call_back_uri)
	{
		ogs_free(up_cfg.up_notify_call_back_uri);
	}

	return request;
}


ogs_sbi_request_t* amf_nlmf_build_up_subscribe_request(amf_ue_t *amf_ue, void *data)
{
	ogs_sbi_message_t message;
    ogs_sbi_header_t header;
    ogs_sbi_server_t *server;
    ogs_sbi_request_t *request = NULL;

    amf_lcs_up_context_t *context = NULL;

	OpenAPI_up_subscription_t subscription;

    ogs_assert(amf_ue);
    ogs_assert(amf_ue->supi);
    ogs_assert(data);

    context = amf_find_lcs_up_context_by_id(OGS_POINTER_TO_UINT(data));
    ogs_assert(context);

	/*
     * Initialize message header with path: /nlmf-loc/v1/up-subscriptions
     */
    memset(&message, 0, sizeof(message));
    message.h.method = (char *)OGS_SBI_HTTP_METHOD_POST;
    message.h.service.name = (char *)OGS_SBI_SERVICE_NAME_NLMF_LOC;
    message.h.api.version = (char *)OGS_SBI_API_V1;

    message.h.resource.component[0] = (char *)OGS_SBI_RESOURCE_NAME_UP_SUBSCRIPTIONS;

	/* Initialize JSON body with UpSubscribe IE */
    memset(&subscription, 0, sizeof(OpenAPI_up_subscription_t));
    message.UpSubscription = &subscription;

	/* Build notification URI */
    memset(&header, 0, sizeof(header));
    header.service.name = (char *)OGS_SBI_SERVICE_NAME_NAMF_COMM;
    header.api.version = (char *)OGS_SBI_API_V1;
    header.resource.component[0] = (char *) "up-notify";
    server = ogs_sbi_server_first();
    if (!server) {
        ogs_error("No server");
        goto end;
    }

    subscription.up_notify_call_back_uri = ogs_sbi_server_uri(server, &header);
    if (!subscription.up_notify_call_back_uri) {
        ogs_error("No UP Notification URI...");
        goto end;
    }

    /* Initialize further IEs */
    subscription.supi = amf_ue->supi;
    subscription.notif_correlation_id = ogs_msprintf("%d", context->id);

	/* Build request message */
    request = ogs_sbi_build_request(&message);
    ogs_expect(request);

end:
    /* Free allocated resources */
    if(subscription.notif_correlation_id)
    {
        ogs_free(subscription.notif_correlation_id);
    }

    if(subscription.up_notify_call_back_uri)
    {
        ogs_free(subscription.up_notify_call_back_uri);
    }

	return request;
}
