/*
 * Copyright (C) 2026 by Nico Kalis <nico.kalis@uni-rostock>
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
#include "namf-build.h"
#include "context.h"
#include "sbi-path.h"

int lmf_nlmf_handle_determine_location(
        ogs_sbi_stream_t *stream, ogs_sbi_message_t *recvmsg)
{
    int status, rv;
	lmf_event_t *e = NULL;
    lmf_location_request_t *location_request = NULL;
	lmf_lcs_up_server_t *lcsup_server = NULL;
    lmf_lcs_up_context_t *up_context = NULL;
	ogs_pkbuf_t *pkbuf = NULL;
    OpenAPI_input_data_t *input_data = NULL;
    OpenAPI_ref_to_binary_data_t *payload = NULL;
	OpenAPI_lnode_t *node;
    char *err_msg = NULL;
    char *cause_msg = NULL;

    ogs_assert(stream);
    ogs_assert(recvmsg);

    /* Get InputData IE from message */
    input_data = recvmsg->InputData;
    if (!input_data) {
        err_msg = (char*) "InputData IE is missing.";
        status = OGS_SBI_HTTP_STATUS_BAD_REQUEST;
        goto err;
    }

    /*
     * Looking for mandatory IEs (from our perspective):
     *
     * - SUPI,
     * - LCS Correlation ID,
     * - AMF NF ID.
     */
    if (!input_data->supi ||
        !input_data->correlation_id ||
        !input_data->amf_id)
    {
        err_msg = (char*) "Mandatory IEs are missing.";
        status = OGS_SBI_HTTP_STATUS_BAD_REQUEST;
        goto err;
    }

    /* Create location request context */
    location_request = lmf_create_location_request();
    if (!location_request) {
        err_msg = (char*) "Internal server error";
        status = OGS_SBI_HTTP_STATUS_INTERNAL_SERVER_ERROR;
        goto err;
    }

    /* Store stream ID for async response */
    location_request->stream_id = ogs_sbi_id_from_stream(stream);

    /* Store mandatory IEs */
    location_request->correlation_id = atoi(input_data->correlation_id);

    location_request->supi = ogs_strdup(input_data->supi);
    ogs_assert(location_request->supi);

    location_request->amf_id = ogs_strdup(input_data->amf_id);
    ogs_assert(location_request->amf_id);

    /* Extract NR CGI - if present */
    if(input_data->ncgi)
    {
        if(!ogs_sbi_parse_plmn_id(&location_request->nr_cgi.plmn_id, input_data->ncgi->plmn_id))
        {
            err_msg = (char*) "Invalid NR Global Cell Identifier";
            status = OGS_SBI_HTTP_STATUS_INTERNAL_SERVER_ERROR;
			goto err;
		}
		location_request->nr_cgi.cell_id = ogs_uint64_from_string_hexadecimal(input_data->ncgi->nr_cell_id);
    }

    /* Extract MO-LR request type indicator - if present */
    if(input_data->ue_location_service_ind != OpenAPI_ue_location_service_ind_NULL)
    {
		location_request->is_molr = true;
		location_request->molr_request_type = input_data->ue_location_service_ind;

        /* If assistance data is requested, we set the positioning mode to UE based. */
        if(location_request->molr_request_type == OpenAPI_ue_location_service_ind_LOCATION_ASSISTANCE_DATA)
        {
            location_request->mode = POS_MODE_UE_BASED;
            location_request->ue_lcs_cap.lpp = true; // LPP support is mandatory
        }
    }

    /* Get supported GAD shapes and/or LCS QoS - if present */
    if(input_data->supported_gad_shapes
       && input_data->supported_gad_shapes->count)
    {
        location_request->gad_shapes = input_data->supported_gad_shapes;
        input_data->supported_gad_shapes = 0; // to prevent freeing
    }

    if(input_data->location_qo_s)
    {
        location_request->qos = input_data->location_qo_s;
        input_data->location_qo_s = 0; // to prevent freeing
    }

    /*
     * Get supported UE positioning capabilities:
     *
     * (a) LPP support (TS 37.355),
     * (b) LCS-UPP support (TS 24.572).
     */
    if(input_data->ue_lcs_cap &&
       input_data->ue_lcs_cap->is_lpp_support &&
       input_data->ue_lcs_cap->lpp_support)
    {
        location_request->ue_lcs_cap.lpp = true;
    }

    if(input_data->ue_up_pos_caps)
    {
        OpenAPI_list_for_each(input_data->ue_up_pos_caps, node) {
            OpenAPI_ue_up_positioning_capabilities_e val = (OpenAPI_ue_up_positioning_capabilities_e) node->data;

            if(val == OpenAPI_ue_up_positioning_capabilities_LCS_UPP)
            {
                /* Storing UPP support in LR context */
                location_request->ue_lcs_cap.lcsupp = true;
            }
            else if(val == OpenAPI_ue_up_positioning_capabilities_MULTIPLE_LCS_UPP)
            {
                /* Multiple LCS-UP connections are supported */
                location_request->ue_lcs_cap.mlcs_up = true;
            }
        }
    }

    /* Copy included LPP messages */
    if(input_data->lpp_message)
    {
        /*
         * LPP data can only be included by a MO-LR.
         * Therefore, the UE LCS service type indicator field must be present.
         */
        if(input_data->ue_location_service_ind == OpenAPI_ue_location_service_ind_NULL)
        {
            err_msg = (char*) "MO-LR request type is missing.";
            status = OGS_SBI_HTTP_STATUS_BAD_REQUEST;
            goto err;
        }

        /*
         * TS 29.572, 6.1.6.2.2, NOTE 5:
         *
         * If 3 LPP messages are received, then first LPP message shall be encoded in lppMessage IE
         * and additional 2 LPP messages shall be encoded in lppMessageExt IE.
         */
        pkbuf = ogs_sbi_find_part_by_content_id(recvmsg, input_data->lpp_message->content_id);
        ogs_assert(pkbuf);

        location_request->lpp_messages[0] = ogs_pkbuf_copy(pkbuf);
        ogs_assert(location_request->lpp_messages[0]);
        location_request->num_lpp_messages = 1;

        /* Checking if further LPP messages have been included */
        if(input_data->lpp_message_ext)
        {
            OpenAPI_list_for_each(input_data->lpp_message_ext, node) {
                payload = (OpenAPI_ref_to_binary_data_t*) node->data;
                ogs_assert(payload);

                /* Get pkbuf from multipart message body*/
                pkbuf = ogs_sbi_find_part_by_content_id(recvmsg, payload->content_id);
                ogs_assert(pkbuf);

                /* Copy LPP message data to location request context */
                location_request->lpp_messages[location_request->num_lpp_messages] = ogs_pkbuf_copy(pkbuf);
                ogs_assert(location_request->lpp_messages[location_request->num_lpp_messages]);
                location_request->num_lpp_messages++;
            }
        }

        /*
         * If a LPP message is included, we assume that:
         *
         * (a) the UE supports LPP generally,
         * (b) this location request corresponds to a MO-LR.
         */
        location_request->ue_lcs_cap.lpp = true;
        location_request->is_molr = true;
    }

    /* Debug output for created location request context */
    ogs_info("[%s] Location request: LCS ID=%d, LCS QoS=%s, LPP=%s (%d messages), LCS-UPP=%s",
            location_request->supi, location_request->correlation_id, location_request->qos ? "yes" : "no",
            location_request->ue_lcs_cap.lpp ? "yes" : "no", location_request->num_lpp_messages,
            location_request->ue_lcs_cap.lcsupp ? "yes" : "no");

    //TODO: When LCS QoS are included, we should first look up which positioning methods are available. Then we choose the positioning mode.
    //TODO: There is one exception: MO-LR that request assistance data. In this case, we can directly choose the target method - if present.

    /*
     * If no LPP support, we switch to network based mode.
     */
    if(!location_request->ue_lcs_cap.lpp)
    {
        location_request->mode = POS_MODE_NETWORK_BASED;

        //FIXME: Network based positioning is currently not supported.
        //TODO: If we will support network based positioning, we trigger the NRPPa state machine here instead. :-)

        /*
         * TS 29.572, 6.1.4.2.2:
         *
         * Table 6.1.4.2.2-2: The "cause" attribute may be used to indicate the
         * following application error:
         *      - POSITIONING_FAILED .
         */
        err_msg = (char*) "LPP support is currently mandatory.";
        cause_msg = (char*) "POSITIONING_FAILED";
        status = OGS_SBI_HTTP_STATUS_INTERNAL_SERVER_ERROR;
        goto err;
    }

    else
    {
        /*
         * If LCS-UP is supported and a LCS-UP server
         * is running, we create a LCS-UP context.
         */
        lcsup_server = lmf_get_lcs_up_server_instance();
	    if(location_request->ue_lcs_cap.lcsupp && lcsup_server->initialized)
	    {
		    /* Create a LCS-UP context if it does not exist */
            if((up_context = lmf_find_lcs_up_context_by_supi(location_request->supi)) == NULL)
            {
                /* The connection establishment procedure is triggered later - if needed. */
        	    up_context = lmf_create_lcs_up_context(location_request->supi, location_request->ue_lcs_cap.lpp, location_request->ue_lcs_cap.mlcs_up);
                ogs_assert(up_context);

                ogs_info("[%s] Created a new LCS-UP context with ID=%d", location_request->supi, up_context->id);
            }

            /* Otherwise, we update the LCS-UP context */
            else
            {
                up_context->ue_cap.lpp = location_request->ue_lcs_cap.lpp;
            }
	    }

        /*
         * If LPP messages were already received, we continue with processing them.
         * Otherwise, we request the UE's positioning capabilities.
         */
        if(location_request->num_lpp_messages)
        {
            e = lmf_event_new(LMF_EVENT_LPP_MOLR);
        }

        else
        {
            /* If assistance data is requested via MO-LR, we have to stop here! */
            if(location_request->molr_request_type == OpenAPI_ue_location_service_ind_LOCATION_ASSISTANCE_DATA)
            {
                err_msg = (char*) "LPP Assistance Data PDU is missing.";
                status = OGS_SBI_HTTP_STATUS_BAD_REQUEST;
                goto err;
            }

            e = lmf_event_new(LMF_EVENT_LPP_REQUEST_CAPABILITIES);
        }

        ogs_assert(e);
        e->lr_id = location_request->id;
        rv = ogs_queue_push(ogs_app()->queue, e);
        if (rv != OGS_OK) {
            ogs_event_free(e);

            err_msg = (char*) "Internal server error";
            status = OGS_SBI_HTTP_STATUS_INTERNAL_SERVER_ERROR;
            goto err;
        }

    }

    /* SBI response is sent later */
    return OGS_OK;

err:
    /* Remove location request context if previously created */
    if(location_request)
    {
        lmf_remove_location_request(location_request);
    }

    /* Reject DetermineLocation request by sending an error NF */
    ogs_error("DetermineLocation request rejected.");
    ogs_assert(true ==
        ogs_sbi_server_send_error(stream, status, recvmsg, err_msg, NULL, cause_msg));
    return OGS_ERROR;
}

int lmf_nlmf_handle_upconfig(ogs_sbi_stream_t *stream, ogs_sbi_message_t *recvmsg)
{
    int rv;
	lmf_lcs_up_context_t *ctx = NULL;
	OpenAPI_up_config_t *upcfg;
	OpenAPI_lnode_t *node;
	lmf_lcs_up_server_t *lcsup_server = NULL;
    lmf_event_t *e = NULL;

	bool rc;
    OpenAPI_uri_scheme_e scheme = OpenAPI_uri_scheme_NULL;
    char *fqdn = NULL;
    uint16_t fqdn_port = 0;
    ogs_sockaddr_t *addr = NULL, *addr6 = NULL;

	ogs_assert(stream);
    ogs_assert(recvmsg);

	/* Get UpConfig IE from message */
    upcfg = recvmsg->UpConfig;
    if (!upcfg) {
        ogs_error("No UpConfig IE in SBI request");
        ogs_assert(true ==
            ogs_sbi_server_send_error(stream, OGS_SBI_HTTP_STATUS_BAD_REQUEST,
                recvmsg, "No UpConfig", NULL, NULL));
        return OGS_ERROR;
    }

    /* Check SUPI (required) */
    if (!upcfg->supi) {
        ogs_error("No SUPI in UpConfig");
        ogs_assert(true ==
            ogs_sbi_server_send_error(stream, OGS_SBI_HTTP_STATUS_BAD_REQUEST,
                recvmsg, "No SUPI in UpConfig", NULL, NULL));
        return OGS_ERROR;
    }

	/* Check Callback URI and Correlation ID */
	if(!upcfg->up_notify_call_back_uri || !upcfg->notif_correlation_id)
	{
		ogs_error("Missing callback URI and/or correlation ID in UpConfig IE.");
		ogs_assert(true ==
            ogs_sbi_server_send_error(stream, OGS_SBI_HTTP_STATUS_BAD_REQUEST,
                recvmsg, "Invalid UpConfig IE", NULL, NULL));
        return OGS_ERROR;
	}

	/* Get connection indication if present */
	if(!upcfg->lcs_up_connection_ind)
	{
		ogs_warn("[%s] Received UpConfig request does not include a connection indication. SETUP is assumed.", upcfg->supi);
		upcfg->lcs_up_connection_ind = OpenAPI_lcs_up_connection_ind_SETUP;
	}

	/* Check if a LCS-UP server is running */
	lcsup_server = lmf_get_lcs_up_server_instance();
	if(!lcsup_server->initialized)
	{
		ogs_error("[%s] No LCS-UP server is currently running. Aborting...", upcfg->supi);
		ogs_assert(true ==
            ogs_sbi_server_send_error(stream, OGS_SBI_HTTP_STATUS_INTERNAL_SERVER_ERROR,
                recvmsg, "No LCS-UP server is running", NULL, NULL));
        return OGS_ERROR;
	}

	/* Check, if LCS-UP context already exists and continue based on connection indicator */
	ctx = lmf_find_lcs_up_context_by_supi(upcfg->supi);
	switch(upcfg->lcs_up_connection_ind)
	{
		case OpenAPI_lcs_up_connection_ind_SETUP:
			if(ctx)
			{
				/*
				 * TS 24.572, 6.2.1.1.6c:
				 *
				 * If the LMF receives a USER PLANE CONNECTION ESTABLISHMENT REQUEST message during the
				 * network initiated user plane connection establishment procedure, the LMF shall ignore the USER PLANE
				 * CONNECTION ESTABLISHMENT REQUEST message and proceed with the network initiated user plane
				 * connection establishment procedure.
				 */
				if(ctx->init_establish)
				{
					ogs_warn("[%s] CONNECTION ESTABLISHMENT REQUEST message is ignored due to an ongoing connection establishment procedure.", ctx->supi);

                    //TODO: We have to store the stream ID (because sending response is scheduled after successful LCS-UP connection establishment.
					ogs_sbi_message_t sendmsg;
	                ogs_sbi_response_t *response = NULL;

					memset(&sendmsg, 0, sizeof(sendmsg));
                	response = ogs_sbi_build_response(&sendmsg, OGS_SBI_HTTP_STATUS_NO_CONTENT);
                	ogs_assert(response);
                	ogs_assert(true == ogs_sbi_server_send_response(stream, response));

                	return OGS_OK;
				}

				else
				{
					ogs_error("[%s] SETUP of an already established LCS-UP connection (ID=%d) is not allowed.", upcfg->supi, ctx->id);
	            	ogs_assert(true ==
    	        		ogs_sbi_server_send_error(stream, OGS_SBI_HTTP_STATUS_BAD_REQUEST,
                		recvmsg, "Invalid UpConfig IE", NULL, NULL));
	        	    return OGS_ERROR;
				}
			}

			if(upcfg->ue_up_pos_caps)
            {
                bool lcsupp = false, mlcs_up = false;

                OpenAPI_list_for_each(upcfg->ue_up_pos_caps, node) {
                    OpenAPI_ue_up_positioning_capabilities_e val = (OpenAPI_ue_up_positioning_capabilities_e) node->data;

                    if(val == OpenAPI_ue_up_positioning_capabilities_LCS_UPP)
                    {
                        lcsupp = true;
                    }
                    else if(val == OpenAPI_ue_up_positioning_capabilities_MULTIPLE_LCS_UPP)
                    {
                        mlcs_up = true;
                    }
                }

                /* If LCS-UPP is not supported, we reject the request! */
                if(!lcsupp)
                {
                    ogs_error("[%s] SETUP of a new LCS-UP context failed because UE does not support LCS-UPP.", upcfg->supi);
                    ogs_assert(true ==
                    ogs_sbi_server_send_error(stream, OGS_SBI_HTTP_STATUS_BAD_REQUEST,
                        recvmsg, "Invalid UpConfig IE", NULL, NULL));
                    return OGS_ERROR;
                }

                ctx = lmf_create_lcs_up_context(upcfg->supi, false, mlcs_up);
            }

            else
            {
                ogs_warn("[%s] UpConfig request does not contain UE's LCS capabilities. LCS-UPP support is assumed.", upcfg->supi);
                ctx = lmf_create_lcs_up_context(upcfg->supi, false, false);
            }

            ogs_assert(ctx);

            /* Assign correlation ID */
            ctx->correlation_id = atoi(upcfg->notif_correlation_id);

            /* Find client for AMF notifications */
            rc = ogs_sbi_getaddr_from_uri(&scheme, &fqdn, &fqdn_port, &addr, &addr6, upcfg->up_notify_call_back_uri);
	        if (rc == false || scheme == OpenAPI_uri_scheme_NULL) {
    	        ogs_error("[%s] Invalid URI [%s]", upcfg->supi, upcfg->up_notify_call_back_uri);
            	lmf_remove_lcs_up_context(ctx);

            	goto err;
        	}

        	ctx->client = ogs_sbi_client_find(scheme, fqdn, fqdn_port, addr, addr6);
			if(!ctx->client) {
            	ogs_debug("%s: ogs_sbi_client_add()", OGS_FUNC);
            	ctx->client = ogs_sbi_client_add(scheme, fqdn, fqdn_port, addr, addr6);
            	if(!ctx->client) {
                	ogs_error("%s: ogs_sbi_client_add() failed", OGS_FUNC);

                	ogs_free(fqdn);
                	ogs_freeaddrinfo(addr);
                	ogs_freeaddrinfo(addr6);

	                lmf_remove_lcs_up_context(ctx);

	                goto err;
    	       }
       		}
       		ogs_free(fqdn);
       		ogs_freeaddrinfo(addr);
       		ogs_freeaddrinfo(addr6);

			/* Store callback URI for notifications */
			ctx->amf_cb_uri = upcfg->up_notify_call_back_uri;
			upcfg->up_notify_call_back_uri = NULL;

            /* Mark context as UE initiated */
            ctx->ue_initiated = true;

            /* Trigger Connection Establishment procedure */
            e = lmf_event_new(LMF_EVENT_UPP_CONNECTION_ESTABLISHMENT);
            ogs_assert(e);
            e->binding_id = ctx->id;

            rv = ogs_queue_push(ogs_app()->queue, e);
            if (rv != OGS_OK) {
                ogs_event_free(e);
                lmf_remove_lcs_up_context(ctx);
                goto err;
            }

			break;

		case OpenAPI_lcs_up_connection_ind_TERMINATION:
			if(!ctx)
			{
				ogs_error("[%s] TERMINATION of a non-existing LCS-UP context is not possible.", upcfg->supi);
	            ogs_assert(true ==
    	        ogs_sbi_server_send_error(stream, OGS_SBI_HTTP_STATUS_BAD_REQUEST,
                recvmsg, "Invalid UpConfig IE", NULL, NULL));
        	    return OGS_ERROR;
			}

			/* No LMF relocation is needed, just remove the LCS-UP context */
			if(!upcfg->target_lmfid)
			{
				lmf_remove_lcs_up_context(ctx);

				ogs_sbi_message_t sendmsg;
				ogs_sbi_response_t *response = NULL;

				/* Build response message: TS 29.572, 6.1.4.7.2 */
			    memset(&sendmsg, 0, sizeof(sendmsg));
    			response = ogs_sbi_build_response(&sendmsg, OGS_SBI_HTTP_STATUS_NO_CONTENT);
    			ogs_assert(response);
    			ogs_assert(true == ogs_sbi_server_send_response(stream, response));

				return OGS_OK;
			}

			//TODO: move LCS-UP context to a different LMF, if @upcfg->target_lmfid is set!

			break;

		default:
			ogs_error("[%s] Unknown LCS-UP connection indication received (%.2x).", upcfg->supi, upcfg->lcs_up_connection_ind);
            ogs_assert(true ==
            ogs_sbi_server_send_error(stream, OGS_SBI_HTTP_STATUS_BAD_REQUEST,
                recvmsg, "Invalid UpConfig IE", NULL, NULL));
            return OGS_ERROR;
	}

	/*
	 * Store stream ID for asnyc response:
	 *
	 * a) The UpConfig request includes a SETUP indicator: The response is sent,
	 *	  after the LCS-UP connection has been set up (TS 23.273, 6.18.2).
	 *
	 * b) The UpConfig request includes a TERMINATE indicator: The response is sent, when LMF relocation is completed (TS 23.273, 6.18.3).
	 *	  If a target LMF identifier is not included in the UpConfig request (@upcfg->target_lmfid), then the response is sent directly,
	 *	  after the LCS-UP connection has been removed. In the latter case, however, we do not reach this line... . :-)
	 */
	ctx->stream_id = ogs_sbi_id_from_stream(stream);

	return OGS_OK;

err:

	ogs_assert(true ==
       ogs_sbi_server_send_error(stream, OGS_SBI_HTTP_STATUS_INTERNAL_SERVER_ERROR,
       recvmsg, "Handling failed", NULL, NULL));

	return OGS_ERROR;
}

int lmf_nlmf_handle_upsubscribe(ogs_sbi_stream_t *stream, ogs_sbi_message_t *recvmsg)
{
	int rv;
	ogs_sbi_message_t sendmsg;
	ogs_sbi_response_t *response = NULL;
	lmf_lcs_up_context_t *ctx = NULL;
    OpenAPI_up_subscription_t *subscription, sub_resp;

    bool rc;
    OpenAPI_uri_scheme_e scheme = OpenAPI_uri_scheme_NULL;
    char *fqdn = NULL;
    uint16_t fqdn_port = 0;
    ogs_sockaddr_t *addr = NULL, *addr6 = NULL;

    ogs_assert(stream);
    ogs_assert(recvmsg);

    /* Get UpConfig IE from message */
    subscription = recvmsg->UpSubscription;
    if (!subscription) {
        ogs_error("No UpSubscription IE in SBI request");
        ogs_assert(true ==
            ogs_sbi_server_send_error(stream, OGS_SBI_HTTP_STATUS_BAD_REQUEST,
                recvmsg, "No UpSubscription", NULL, NULL));
        return OGS_ERROR;
    }

    /* Check SUPI (required) */
    if (!subscription->supi) {
        ogs_error("No SUPI in UpSubscription");
        ogs_assert(true ==
            ogs_sbi_server_send_error(stream, OGS_SBI_HTTP_STATUS_BAD_REQUEST,
                recvmsg, "No SUPI in UpSubscription", NULL, NULL));
        return OGS_ERROR;
    }

    /* Check Callback URI and Correlation ID */
    if(!subscription->up_notify_call_back_uri || !subscription->notif_correlation_id)
    {
        ogs_error("Missing callback URI and/or correlation ID in UpSubscription IE.");
        ogs_assert(true ==
            ogs_sbi_server_send_error(stream, OGS_SBI_HTTP_STATUS_BAD_REQUEST,
                recvmsg, "Invalid UpCSubscription IE", NULL, NULL));
        return OGS_ERROR;
    }

    /* Get corresponding LCS-UP context (must already exist because
		AMF subscribes if LMF has initiated the UPP-CM establishment procedure...) */
    ctx = lmf_find_lcs_up_context_by_supi(subscription->supi);
	if(!ctx)
	{
		ogs_error("[%s] No LCS-UP context found for which AMF can subscribe.", subscription->supi);
		ogs_assert(true ==
            ogs_sbi_server_send_error(stream, OGS_SBI_HTTP_STATUS_BAD_REQUEST,
                recvmsg, "No LCS-UP context found for SUPI", NULL, NULL));
        return OGS_ERROR;
	}

	else if(ctx->ue_initiated)
	{
		ogs_error("[%s] Target LCS-UP context (ID=%d) is UE-initiated.", ctx->supi, ctx->id);
        ogs_assert(true ==
            ogs_sbi_server_send_error(stream, OGS_SBI_HTTP_STATUS_BAD_REQUEST,
                recvmsg, "LCS-UP context is not suitable.", NULL, NULL));
        return OGS_ERROR;

	}

    /* Find client for AMF notifications */
    rc = ogs_sbi_getaddr_from_uri(&scheme, &fqdn, &fqdn_port, &addr, &addr6, subscription->up_notify_call_back_uri);
    if (rc == false || scheme == OpenAPI_uri_scheme_NULL) {
	    ogs_error("[%s] Invalid URI [%s]", ctx->supi, subscription->up_notify_call_back_uri);
        goto err;
    }

    ctx->client = ogs_sbi_client_find(scheme, fqdn, fqdn_port, addr, addr6);
    if(!ctx->client) {
        ogs_debug("%s: ogs_sbi_client_add()", OGS_FUNC);
        ctx->client = ogs_sbi_client_add(scheme, fqdn, fqdn_port, addr, addr6);
        if(!ctx->client) {
            ogs_error("%s: ogs_sbi_client_add() failed", OGS_FUNC);

            ogs_free(fqdn);
            ogs_freeaddrinfo(addr);
            ogs_freeaddrinfo(addr6);

            goto err;
        }
    }
    ogs_free(fqdn);
    ogs_freeaddrinfo(addr);
    ogs_freeaddrinfo(addr6);

    /* Store callback URI for notifications */
	if(ctx->amf_cb_uri)
	{
		ogs_warn("[%s] LCS-UP connection notification URI for AMF is overwritten: [%s] => [%s].", ctx->supi, ctx->amf_cb_uri, subscription->up_notify_call_back_uri);
		ogs_free(ctx->amf_cb_uri);
	}
    ctx->amf_cb_uri = subscription->up_notify_call_back_uri;
    subscription->up_notify_call_back_uri = NULL;

	/* Assign correlation ID */
    ctx->correlation_id = atoi(subscription->notif_correlation_id);

	/* Build response message */
    memset(&sendmsg, 0, sizeof(sendmsg));
	memset(&sub_resp, 0, sizeof(sub_resp));

    sendmsg.UpSubscription = &sub_resp;
    sendmsg.http.location = ogs_msprintf("/%s/%s/%s/%d", OGS_SBI_SERVICE_NAME_NLMF_LOC, OGS_SBI_API_V1,
		OGS_SBI_RESOURCE_NAME_UP_SUBSCRIPTIONS, ctx->correlation_id); //we use the correlation ID from AMF because we do not create a subscription. Instead we only update the corresponding LCS-UP context. ;-)

	sub_resp.up_notify_call_back_uri = ctx->amf_cb_uri;
	sub_resp.notif_correlation_id = subscription->notif_correlation_id;
	sub_resp.supi = subscription->supi;

    response = ogs_sbi_build_response(&sendmsg, OGS_SBI_HTTP_STATUS_CREATED);
    if (!response) {
        ogs_error("[%s] ogs_sbi_build_response() failed", ctx->supi);
        ogs_free(sendmsg.http.location);
        ogs_assert(true ==
                ogs_sbi_server_send_error(stream,
                    OGS_SBI_HTTP_STATUS_INTERNAL_SERVER_ERROR,
                    recvmsg, "Failed to build response", NULL, NULL));
        return OGS_OK;
    }

    /* Send response message to NF consumer */
    rv = ogs_sbi_server_send_response(stream, response);
    if (!rv) {
        ogs_error("[%s] ogs_sbi_server_send_response() failed", ctx->supi);
        ogs_sbi_response_free(response);
        ogs_free(sendmsg.http.location);
        return OGS_ERROR;
    }

	/* Free allocated memory */
    if(sendmsg.http.location)
    {
        ogs_free(sendmsg.http.location);
    }

	ogs_info("[%s] AMF subscribed for LCS-UP status notifications (context ID=%d).", ctx->supi, ctx->id);

	return OGS_OK;

err:

    ogs_assert(true ==
       ogs_sbi_server_send_error(stream, OGS_SBI_HTTP_STATUS_INTERNAL_SERVER_ERROR,
       recvmsg, "Handling failed", NULL, NULL));

    return OGS_ERROR;
}
