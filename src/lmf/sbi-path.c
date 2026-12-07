/*
 * Copyright (C) 2025 by Juraj Elias <juraj.elias@gmail.com>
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

#include "sbi-path.h"
#include "context.h"
#include "nnrf-handler.h"
#include "nnrf-build.h"
#include "namf-build.h"

int lmf_sbi_open(void)
{
    ogs_sbi_nf_instance_t *nf_instance = NULL;
    ogs_sbi_nf_service_t *service = NULL;

    /* Initialize SELF NF instance */
    nf_instance = ogs_sbi_self()->nf_instance;
    ogs_assert(nf_instance);
    ogs_sbi_nf_fsm_init(nf_instance);

    /* Build NF instance information. It will be transmitted to NRF. */
    ogs_sbi_nf_instance_build_default(nf_instance);
    ogs_sbi_nf_instance_add_allowed_nf_type(nf_instance, OpenAPI_nf_type_SCP);
    ogs_sbi_nf_instance_add_allowed_nf_type(nf_instance, OpenAPI_nf_type_AMF);
	ogs_sbi_nf_instance_add_allowed_nf_type(nf_instance, OpenAPI_nf_type_LMF);
    ogs_sbi_nf_instance_add_allowed_nf_type(nf_instance, OpenAPI_nf_type_GMLC);

    /* Build NF service information. It will be transmitted to NRF. */
    if (ogs_sbi_nf_service_is_available(OGS_SBI_SERVICE_NAME_NLMF_LOC)) {
        service = ogs_sbi_nf_service_build_default(
                    nf_instance, OGS_SBI_SERVICE_NAME_NLMF_LOC);
        ogs_assert(service);
        ogs_sbi_nf_service_add_version(
                    service, OGS_SBI_API_V1, OGS_SBI_API_V1_0_0, NULL);
        ogs_sbi_nf_service_add_allowed_nf_type(service, OpenAPI_nf_type_AMF);
		ogs_sbi_nf_service_add_allowed_nf_type(service, OpenAPI_nf_type_LMF);
        ogs_sbi_nf_service_add_allowed_nf_type(service, OpenAPI_nf_type_GMLC);
    }

    /* Initialize NRF NF Instance */
    nf_instance = ogs_sbi_self()->nrf_instance;
    if (nf_instance)
        ogs_sbi_nf_fsm_init(nf_instance);

    /* Setup Subscription-Data */
    ogs_sbi_subscription_spec_add(OpenAPI_nf_type_LMF, NULL);
    ogs_sbi_subscription_spec_add(OpenAPI_nf_type_AMF, NULL);
    ogs_sbi_subscription_spec_add(OpenAPI_nf_type_GMLC, NULL);

    if (ogs_sbi_server_start_all(ogs_sbi_server_handler) != OGS_OK)
        return OGS_ERROR;

    return OGS_OK;
}

void lmf_sbi_close(void)
{
    ogs_sbi_client_stop_all();
    ogs_sbi_server_stop_all();
}

int lmf_amf_sbi_discover_and_send(
        ogs_sbi_service_type_e service_type,
        ogs_sbi_discovery_option_t *discovery_option,
        ogs_sbi_request_t *(*build)(lmf_sbi_params_t *params, void *data),
        lmf_sbi_params_t *params, void *data)
{
    int rv;
    ogs_sbi_xact_t *xact = NULL, **txact = NULL;

	ogs_pool_id_t id = 0;
	ogs_sbi_object_t *sbi = NULL;

    ogs_assert(service_type);
    ogs_assert(params);
    ogs_assert(build);

	/* Set references to included data type */
	switch(params->type)
	{
		case LMF_SBI_PARAMS_TYPE_LOCATION_REQUEST:
			id = params->location_request->id;
			sbi = &params->location_request->sbi;
			txact = &params->location_request->xact;
			break;
		case LMF_SBI_PARAMS_TYPE_LCS_UP_CONTEXT:
			id = params->lcs_up_context->id;
			sbi = &params->lcs_up_context->sbi;
			txact = &params->lcs_up_context->xact;
			break;
		default:
			ogs_error("Unknown parameter type %.2x", params->type);
			return OGS_ERROR;
	}

    xact = ogs_sbi_xact_add(
            id, sbi,
            service_type, discovery_option,
            (ogs_sbi_build_f)build, params, data);
    if (!xact) {
        ogs_error("ogs_sbi_xact_add() failed");
        return OGS_ERROR;
    }

    *txact = xact;

    rv = ogs_sbi_discover_and_send(xact);
    if (rv != OGS_OK) {
        ogs_error("ogs_sbi_discover_and_send() failed");
        ogs_sbi_xact_remove(xact);
        *txact = 0;
        return rv;
    }

    return OGS_OK;
}

static int
lmf_sbi_lcsup_notification_cb(int status, ogs_sbi_response_t *response, void *data)
{
    int rv;
    ogs_sbi_message_t message;

    /* Check status */
    if(status != OGS_OK)
    {
        ogs_error("lmf_sbi_lcsup_notification_cb failed.");
        return OGS_ERROR;
    }

    /* Parse response message */
    ogs_assert(response);
    memset(&message, 0, sizeof(message));
    rv = ogs_sbi_parse_response(&message, response);

    if(rv != OGS_OK)
    {
        ogs_error("Parsing of HTTP response during LCS-UP connection notification failed.");
        ogs_sbi_message_free(&message);
        ogs_sbi_response_free(response);
        return OGS_ERROR;
    }

    /* Check HTTP return code */
    if(message.res_status != OGS_SBI_HTTP_STATUS_NO_CONTENT)
    {
        ogs_warn("LCS-UP connection notification failed [HTTP %d]", message.res_status);
    }

    /* Free allocated resource */
    ogs_sbi_message_free(&message);
    ogs_sbi_response_free(response);

    return OGS_OK;
}


bool lmf_sbi_send_lcsup_notification(lmf_lcs_up_context_t *context, const char *target_lmf)
{
	bool rv;
    ogs_sbi_request_t *request = NULL;

	ogs_assert(context);
	ogs_assert(context->client);

	request = lmf_namf_build_lcsup_notification(context, target_lmf);
    if(!request)
    {
        return false;
    }

    /* Send SBI message to target NF */
    rv = ogs_sbi_send_request_to_client(
            context->client, lmf_sbi_lcsup_notification_cb, request, NULL);
    ogs_expect(rv == true);

    /* Free allocated resources */
    ogs_sbi_request_free(request);

    return rv;
}
