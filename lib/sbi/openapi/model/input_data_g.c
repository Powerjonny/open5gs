#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "input_data_g.h"

char *OpenAPI_mbsr_pos_indinput_data_g_ToString(
	OpenAPI_input_data_g_mbsr_pos_ind_e mbsr_pos_ind) {
	const char *mbsr_pos_indArray[] = { "NULL", "true" };
	size_t sizeofArray = sizeof(mbsr_pos_indArray) /
	                     sizeof(mbsr_pos_indArray[0]);
	if(mbsr_pos_ind < sizeofArray) {
		return (char *) mbsr_pos_indArray[mbsr_pos_ind];
	} else {
		return (char *) "Unknown";
	}
}

OpenAPI_input_data_g_mbsr_pos_ind_e OpenAPI_mbsr_pos_indinput_data_g_FromString(
	char *mbsr_pos_ind) {
	int stringToReturn = 0;
	const char *mbsr_pos_indArray[] = { "NULL", "true" };
	size_t sizeofArray = sizeof(mbsr_pos_indArray) /
	                     sizeof(mbsr_pos_indArray[0]);
	while(stringToReturn < sizeofArray) {
		if(strcmp(mbsr_pos_ind,
		          mbsr_pos_indArray[stringToReturn]) == 0)
		{
			return stringToReturn;
		}
		stringToReturn++;
	}
	return 0;
}
char *OpenAPI_mwab_indinput_data_g_ToString(
	OpenAPI_input_data_g_mwab_ind_e mwab_ind) {
	const char *mwab_indArray[] = { "NULL", "true" };
	size_t sizeofArray = sizeof(mwab_indArray) / sizeof(mwab_indArray[0]);
	if(mwab_ind < sizeofArray) {
		return (char *) mwab_indArray[mwab_ind];
	} else {
		return (char *) "Unknown";
	}
}

OpenAPI_input_data_g_mwab_ind_e OpenAPI_mwab_indinput_data_g_FromString(
	char *mwab_ind) {
	int stringToReturn = 0;
	const char *mwab_indArray[] = { "NULL", "true" };
	size_t sizeofArray = sizeof(mwab_indArray) / sizeof(mwab_indArray[0]);
	while(stringToReturn < sizeofArray) {
		if(strcmp(mwab_ind, mwab_indArray[stringToReturn]) == 0) {
			return stringToReturn;
		}
		stringToReturn++;
	}
	return 0;
}
OpenAPI_input_data_g_t *OpenAPI_input_data_g_create(char *gpsi, char *supi,
                                                    char *app_layer_id,
                                                    char *ext_group_id,
                                                    char *int_group_id,
                                                    OpenAPI_external_client_type_e
                                                    external_client_type,
                                                    OpenAPI_location_qo_s_t *
                                                    location_qo_s,
                                                    OpenAPI_list_t *
                                                    supported_gad_shapes,
                                                    char *service_identity,
                                                    OpenAPI_list_t *
                                                    service_coverage,
                                                    OpenAPI_ldr_type_e ldr_type,
                                                    OpenAPI_periodic_event_info_t
                                                    *periodic_event_info,
                                                    OpenAPI_area_event_info_ext_t
                                                    *area_event_info,
                                                    OpenAPI_motion_event_info_t
                                                    *motion_event_info,
                                                    char *ldr_reference,
                                                    char *hgmlc_call_back_uri,
                                                    char *event_notification_uri,
                                                    char *
                                                    external_client_identification,
                                                    char *af_id,
                                                    OpenAPI_ue_privacy_requirements_t
                                                    *ue_privacy_requirements,
                                                    bool is_lcs_service_type,
                                                    int lcs_service_type,
                                                    OpenAPI_velocity_requested_e
                                                    velocity_requested,
                                                    OpenAPI_lcs_priority_e
                                                    priority,
                                                    OpenAPI_location_type_requested_e
                                                    location_type_requested,
                                                    bool
                                                    is_maximum_age_of_location_estimate,
                                                    int
                                                    maximum_age_of_location_estimate,
                                                    char *amf_id,
                                                    char *code_word,
                                                    char *scheduled_loc_time,
                                                    bool is_reliable_loc_req,
                                                    int reliable_loc_req,
                                                    char *serving_lmf_id,
                                                    OpenAPI_lp_hap_type_e
                                                    lp_hap_type,
                                                    OpenAPI_geographic_area_t *
                                                    evt_rpt_expected_area,
                                                    OpenAPI_reporting_ind_t *
                                                    reporting_ind,
                                                    OpenAPI_integrity_requirements_t
                                                    *integrity_requirements,
                                                    OpenAPI_up_loc_rep_info_af_t
                                                    *up_loc_rep_info_af,
                                                    OpenAPI_list_t *
                                                    requested_ranging_sl_result,
                                                    OpenAPI_list_t *related_ues,
                                                    OpenAPI_mapped_location_qo_s_eps_t
                                                    *mapped_qo_s_eps,
                                                    bool is_coordinate_id,
                                                    int coordinate_id,
                                                    OpenAPI_input_data_g_mbsr_pos_ind_e
                                                    mbsr_pos_ind,
                                                    OpenAPI_input_data_g_mwab_ind_e
                                                    mwab_ind) {
	OpenAPI_input_data_g_t *input_data_g_local_var =
		ogs_malloc(sizeof(OpenAPI_input_data_g_t));
	ogs_assert(input_data_g_local_var);

	input_data_g_local_var->gpsi = gpsi;
	input_data_g_local_var->supi = supi;
	input_data_g_local_var->app_layer_id = app_layer_id;
	input_data_g_local_var->ext_group_id = ext_group_id;
	input_data_g_local_var->int_group_id = int_group_id;
	input_data_g_local_var->external_client_type = external_client_type;
	input_data_g_local_var->location_qo_s = location_qo_s;
	input_data_g_local_var->supported_gad_shapes = supported_gad_shapes;
	input_data_g_local_var->service_identity = service_identity;
	input_data_g_local_var->service_coverage = service_coverage;
	input_data_g_local_var->ldr_type = ldr_type;
	input_data_g_local_var->periodic_event_info = periodic_event_info;
	input_data_g_local_var->area_event_info = area_event_info;
	input_data_g_local_var->motion_event_info = motion_event_info;
	input_data_g_local_var->ldr_reference = ldr_reference;
	input_data_g_local_var->hgmlc_call_back_uri = hgmlc_call_back_uri;
	input_data_g_local_var->event_notification_uri = event_notification_uri;
	input_data_g_local_var->external_client_identification =
		external_client_identification;
	input_data_g_local_var->af_id = af_id;
	input_data_g_local_var->ue_privacy_requirements =
		ue_privacy_requirements;
	input_data_g_local_var->is_lcs_service_type = is_lcs_service_type;
	input_data_g_local_var->lcs_service_type = lcs_service_type;
	input_data_g_local_var->velocity_requested = velocity_requested;
	input_data_g_local_var->priority = priority;
	input_data_g_local_var->location_type_requested =
		location_type_requested;
	input_data_g_local_var->is_maximum_age_of_location_estimate =
		is_maximum_age_of_location_estimate;
	input_data_g_local_var->maximum_age_of_location_estimate =
		maximum_age_of_location_estimate;
	input_data_g_local_var->amf_id = amf_id;
	input_data_g_local_var->code_word = code_word;
	input_data_g_local_var->scheduled_loc_time = scheduled_loc_time;
	input_data_g_local_var->is_reliable_loc_req = is_reliable_loc_req;
	input_data_g_local_var->reliable_loc_req = reliable_loc_req;
	input_data_g_local_var->serving_lmf_id = serving_lmf_id;
	input_data_g_local_var->lp_hap_type = lp_hap_type;
	input_data_g_local_var->evt_rpt_expected_area = evt_rpt_expected_area;
	input_data_g_local_var->reporting_ind = reporting_ind;
	input_data_g_local_var->integrity_requirements = integrity_requirements;
	input_data_g_local_var->up_loc_rep_info_af = up_loc_rep_info_af;
	input_data_g_local_var->requested_ranging_sl_result =
		requested_ranging_sl_result;
	input_data_g_local_var->related_ues = related_ues;
	input_data_g_local_var->mapped_qo_s_eps = mapped_qo_s_eps;
	input_data_g_local_var->is_coordinate_id = is_coordinate_id;
	input_data_g_local_var->coordinate_id = coordinate_id;
	input_data_g_local_var->mbsr_pos_ind = mbsr_pos_ind;
	input_data_g_local_var->mwab_ind = mwab_ind;

	return input_data_g_local_var;
}

void OpenAPI_input_data_g_free(OpenAPI_input_data_g_t *input_data_g) {
	OpenAPI_lnode_t *node = NULL;

	if(NULL == input_data_g) {
		return;
	}
	if(input_data_g->gpsi) {
		ogs_free(input_data_g->gpsi);
		input_data_g->gpsi = NULL;
	}
	if(input_data_g->supi) {
		ogs_free(input_data_g->supi);
		input_data_g->supi = NULL;
	}
	if(input_data_g->app_layer_id) {
		ogs_free(input_data_g->app_layer_id);
		input_data_g->app_layer_id = NULL;
	}
	if(input_data_g->ext_group_id) {
		ogs_free(input_data_g->ext_group_id);
		input_data_g->ext_group_id = NULL;
	}
	if(input_data_g->int_group_id) {
		ogs_free(input_data_g->int_group_id);
		input_data_g->int_group_id = NULL;
	}
	if(input_data_g->location_qo_s) {
		OpenAPI_location_qo_s_free(input_data_g->location_qo_s);
		input_data_g->location_qo_s = NULL;
	}
	if(input_data_g->supported_gad_shapes) {
		OpenAPI_list_free(input_data_g->supported_gad_shapes);
		input_data_g->supported_gad_shapes = NULL;
	}
	if(input_data_g->service_identity) {
		ogs_free(input_data_g->service_identity);
		input_data_g->service_identity = NULL;
	}
	if(input_data_g->service_coverage) {
		OpenAPI_list_for_each(input_data_g->service_coverage, node) {
			ogs_free(node->data);
		}
		OpenAPI_list_free(input_data_g->service_coverage);
		input_data_g->service_coverage = NULL;
	}
	if(input_data_g->periodic_event_info) {
		OpenAPI_periodic_event_info_free(
			input_data_g->periodic_event_info);
		input_data_g->periodic_event_info = NULL;
	}
	if(input_data_g->area_event_info) {
		OpenAPI_area_event_info_ext_free(input_data_g->area_event_info);
		input_data_g->area_event_info = NULL;
	}
	if(input_data_g->motion_event_info) {
		OpenAPI_motion_event_info_free(input_data_g->motion_event_info);
		input_data_g->motion_event_info = NULL;
	}
	if(input_data_g->ldr_reference) {
		ogs_free(input_data_g->ldr_reference);
		input_data_g->ldr_reference = NULL;
	}
	if(input_data_g->hgmlc_call_back_uri) {
		ogs_free(input_data_g->hgmlc_call_back_uri);
		input_data_g->hgmlc_call_back_uri = NULL;
	}
	if(input_data_g->event_notification_uri) {
		ogs_free(input_data_g->event_notification_uri);
		input_data_g->event_notification_uri = NULL;
	}
	if(input_data_g->external_client_identification) {
		ogs_free(input_data_g->external_client_identification);
		input_data_g->external_client_identification = NULL;
	}
	if(input_data_g->af_id) {
		ogs_free(input_data_g->af_id);
		input_data_g->af_id = NULL;
	}
	if(input_data_g->ue_privacy_requirements) {
		OpenAPI_ue_privacy_requirements_free(
			input_data_g->ue_privacy_requirements);
		input_data_g->ue_privacy_requirements = NULL;
	}
	if(input_data_g->amf_id) {
		ogs_free(input_data_g->amf_id);
		input_data_g->amf_id = NULL;
	}
	if(input_data_g->code_word) {
		ogs_free(input_data_g->code_word);
		input_data_g->code_word = NULL;
	}
	if(input_data_g->scheduled_loc_time) {
		ogs_free(input_data_g->scheduled_loc_time);
		input_data_g->scheduled_loc_time = NULL;
	}
	if(input_data_g->serving_lmf_id) {
		ogs_free(input_data_g->serving_lmf_id);
		input_data_g->serving_lmf_id = NULL;
	}
	if(input_data_g->evt_rpt_expected_area) {
		OpenAPI_geographic_area_free(
			input_data_g->evt_rpt_expected_area);
		input_data_g->evt_rpt_expected_area = NULL;
	}
	if(input_data_g->reporting_ind) {
		OpenAPI_reporting_ind_free(input_data_g->reporting_ind);
		input_data_g->reporting_ind = NULL;
	}
	if(input_data_g->integrity_requirements) {
		OpenAPI_integrity_requirements_free(
			input_data_g->integrity_requirements);
		input_data_g->integrity_requirements = NULL;
	}
	if(input_data_g->up_loc_rep_info_af) {
		OpenAPI_up_loc_rep_info_af_free(
			input_data_g->up_loc_rep_info_af);
		input_data_g->up_loc_rep_info_af = NULL;
	}
	if(input_data_g->requested_ranging_sl_result) {
		OpenAPI_list_free(input_data_g->requested_ranging_sl_result);
		input_data_g->requested_ranging_sl_result = NULL;
	}
	if(input_data_g->related_ues) {
		OpenAPI_list_for_each(input_data_g->related_ues, node) {
			OpenAPI_related_ue_g_free(node->data);
		}
		OpenAPI_list_free(input_data_g->related_ues);
		input_data_g->related_ues = NULL;
	}
	if(input_data_g->mapped_qo_s_eps) {
		OpenAPI_mapped_location_qo_s_eps_free(
			input_data_g->mapped_qo_s_eps);
		input_data_g->mapped_qo_s_eps = NULL;
	}
	ogs_free(input_data_g);
}

cJSON *OpenAPI_input_data_g_convertToJSON(
	OpenAPI_input_data_g_t *input_data_g) {
	cJSON *item = NULL;
	OpenAPI_lnode_t *node = NULL;

	if(input_data_g == NULL) {
		ogs_error(
			"OpenAPI_input_data_g_convertToJSON() failed [InputDataG]");
		return NULL;
	}

	item = cJSON_CreateObject();
	if(input_data_g->gpsi) {
		if(cJSON_AddStringToObject(item, "gpsi",
		                           input_data_g->gpsi) == NULL)
		{
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [gpsi]");
			goto end;
		}
	}

	if(input_data_g->supi) {
		if(cJSON_AddStringToObject(item, "supi",
		                           input_data_g->supi) == NULL)
		{
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [supi]");
			goto end;
		}
	}

	if(input_data_g->app_layer_id) {
		if(cJSON_AddStringToObject(item, "appLayerId",
		                           input_data_g->app_layer_id) == NULL)
		{
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [app_layer_id]");
			goto end;
		}
	}

	if(input_data_g->ext_group_id) {
		if(cJSON_AddStringToObject(item, "extGroupId",
		                           input_data_g->ext_group_id) == NULL)
		{
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [ext_group_id]");
			goto end;
		}
	}

	if(input_data_g->int_group_id) {
		if(cJSON_AddStringToObject(item, "intGroupId",
		                           input_data_g->int_group_id) == NULL)
		{
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [int_group_id]");
			goto end;
		}
	}

	if(input_data_g->external_client_type ==
	   OpenAPI_external_client_type_NULL)
	{
		ogs_error(
			"OpenAPI_input_data_g_convertToJSON() failed [external_client_type]");
		return NULL;
	}
	if(cJSON_AddStringToObject(item, "externalClientType",
	                           OpenAPI_external_client_type_ToString(
					   input_data_g->external_client_type))
	   == NULL)
	{
		ogs_error(
			"OpenAPI_input_data_g_convertToJSON() failed [external_client_type]");
		goto end;
	}

	if(input_data_g->location_qo_s) {
		cJSON *location_qo_s_local_JSON =
			OpenAPI_location_qo_s_convertToJSON(
				input_data_g->location_qo_s);
		if(location_qo_s_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [location_qo_s]");
			goto end;
		}
		cJSON_AddItemToObject(item, "locationQoS",
		                      location_qo_s_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [location_qo_s]");
			goto end;
		}
	}

	if(input_data_g->supported_gad_shapes !=
	   OpenAPI_supported_gad_shapes_NULL)
	{
		cJSON *supported_gad_shapesList = cJSON_AddArrayToObject(item,
		                                                         "supportedGADShapes");
		if(supported_gad_shapesList == NULL) {
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [supported_gad_shapes]");
			goto end;
		}
		OpenAPI_list_for_each(input_data_g->supported_gad_shapes,
		                      node) {
			if(cJSON_AddStringToObject(supported_gad_shapesList, "",
			                           OpenAPI_supported_gad_shapes_ToString
			                                   ((intptr_t) node->
			                                   data)) == NULL)
			{
				ogs_error(
					"OpenAPI_input_data_g_convertToJSON() failed [supported_gad_shapes]");
				goto end;
			}
		}
	}

	if(input_data_g->service_identity) {
		if(cJSON_AddStringToObject(item, "serviceIdentity",
		                           input_data_g->service_identity) ==
		   NULL)
		{
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [service_identity]");
			goto end;
		}
	}

	if(input_data_g->service_coverage) {
		cJSON *service_coverageList = cJSON_AddArrayToObject(item,
		                                                     "serviceCoverage");
		if(service_coverageList == NULL) {
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [service_coverage]");
			goto end;
		}
		OpenAPI_list_for_each(input_data_g->service_coverage, node) {
			if(cJSON_AddStringToObject(service_coverageList, "",
			                           (char *) node->data) == NULL)
			{
				ogs_error(
					"OpenAPI_input_data_g_convertToJSON() failed [service_coverage]");
				goto end;
			}
		}
	}

	if(input_data_g->ldr_type != OpenAPI_ldr_type_NULL) {
		if(cJSON_AddStringToObject(item, "ldrType",
		                           OpenAPI_ldr_type_ToString(
						   input_data_g->ldr_type)) ==
		   NULL)
		{
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [ldr_type]");
			goto end;
		}
	}

	if(input_data_g->periodic_event_info) {
		cJSON *periodic_event_info_local_JSON =
			OpenAPI_periodic_event_info_convertToJSON(
				input_data_g->periodic_event_info);
		if(periodic_event_info_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [periodic_event_info]");
			goto end;
		}
		cJSON_AddItemToObject(item, "periodicEventInfo",
		                      periodic_event_info_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [periodic_event_info]");
			goto end;
		}
	}

	if(input_data_g->area_event_info) {
		cJSON *area_event_info_local_JSON =
			OpenAPI_area_event_info_ext_convertToJSON(
				input_data_g->area_event_info);
		if(area_event_info_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [area_event_info]");
			goto end;
		}
		cJSON_AddItemToObject(item, "areaEventInfo",
		                      area_event_info_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [area_event_info]");
			goto end;
		}
	}

	if(input_data_g->motion_event_info) {
		cJSON *motion_event_info_local_JSON =
			OpenAPI_motion_event_info_convertToJSON(
				input_data_g->motion_event_info);
		if(motion_event_info_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [motion_event_info]");
			goto end;
		}
		cJSON_AddItemToObject(item, "motionEventInfo",
		                      motion_event_info_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [motion_event_info]");
			goto end;
		}
	}

	if(input_data_g->ldr_reference) {
		if(cJSON_AddStringToObject(item, "ldrReference",
		                           input_data_g->ldr_reference) == NULL)
		{
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [ldr_reference]");
			goto end;
		}
	}

	if(input_data_g->hgmlc_call_back_uri) {
		if(cJSON_AddStringToObject(item, "hgmlcCallBackUri",
		                           input_data_g->hgmlc_call_back_uri) ==
		   NULL)
		{
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [hgmlc_call_back_uri]");
			goto end;
		}
	}

	if(input_data_g->event_notification_uri) {
		if(cJSON_AddStringToObject(item, "eventNotificationUri",
		                           input_data_g->event_notification_uri)
		   == NULL)
		{
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [event_notification_uri]");
			goto end;
		}
	}

	if(input_data_g->external_client_identification) {
		if(cJSON_AddStringToObject(item, "externalClientIdentification",
		                           input_data_g->
		                           external_client_identification) ==
		   NULL)
		{
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [external_client_identification]");
			goto end;
		}
	}

	if(input_data_g->af_id) {
		if(cJSON_AddStringToObject(item, "afId",
		                           input_data_g->af_id) == NULL)
		{
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [af_id]");
			goto end;
		}
	}

	if(input_data_g->ue_privacy_requirements) {
		cJSON *ue_privacy_requirements_local_JSON =
			OpenAPI_ue_privacy_requirements_convertToJSON(
				input_data_g->ue_privacy_requirements);
		if(ue_privacy_requirements_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [ue_privacy_requirements]");
			goto end;
		}
		cJSON_AddItemToObject(item, "uePrivacyRequirements",
		                      ue_privacy_requirements_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [ue_privacy_requirements]");
			goto end;
		}
	}

	if(input_data_g->is_lcs_service_type) {
		if(cJSON_AddNumberToObject(item, "lcsServiceType",
		                           input_data_g->lcs_service_type) ==
		   NULL)
		{
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [lcs_service_type]");
			goto end;
		}
	}

	if(input_data_g->velocity_requested !=
	   OpenAPI_velocity_requested_NULL)
	{
		if(cJSON_AddStringToObject(item, "velocityRequested",
		                           OpenAPI_velocity_requested_ToString(
						   input_data_g->
						   velocity_requested)) == NULL)
		{
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [velocity_requested]");
			goto end;
		}
	}

	if(input_data_g->priority != OpenAPI_lcs_priority_NULL) {
		if(cJSON_AddStringToObject(item, "priority",
		                           OpenAPI_lcs_priority_ToString(
						   input_data_g->priority)) ==
		   NULL)
		{
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [priority]");
			goto end;
		}
	}

	if(input_data_g->location_type_requested !=
	   OpenAPI_location_type_requested_NULL)
	{
		if(cJSON_AddStringToObject(item, "locationTypeRequested",
		                           OpenAPI_location_type_requested_ToString
		                                   (input_data_g->
		                                   location_type_requested)) ==
		   NULL)
		{
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [location_type_requested]");
			goto end;
		}
	}

	if(input_data_g->is_maximum_age_of_location_estimate) {
		if(cJSON_AddNumberToObject(item, "maximumAgeOfLocationEstimate",
		                           input_data_g->
		                           maximum_age_of_location_estimate) ==
		   NULL)
		{
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [maximum_age_of_location_estimate]");
			goto end;
		}
	}

	if(input_data_g->amf_id) {
		if(cJSON_AddStringToObject(item, "amfId",
		                           input_data_g->amf_id) == NULL)
		{
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [amf_id]");
			goto end;
		}
	}

	if(input_data_g->code_word) {
		if(cJSON_AddStringToObject(item, "codeWord",
		                           input_data_g->code_word) == NULL)
		{
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [code_word]");
			goto end;
		}
	}

	if(input_data_g->scheduled_loc_time) {
		if(cJSON_AddStringToObject(item, "scheduledLocTime",
		                           input_data_g->scheduled_loc_time) ==
		   NULL)
		{
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [scheduled_loc_time]");
			goto end;
		}
	}

	if(input_data_g->is_reliable_loc_req) {
		if(cJSON_AddBoolToObject(item, "reliableLocReq",
		                         input_data_g->reliable_loc_req) ==
		   NULL)
		{
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [reliable_loc_req]");
			goto end;
		}
	}

	if(input_data_g->serving_lmf_id) {
		if(cJSON_AddStringToObject(item, "servingLmfId",
		                           input_data_g->serving_lmf_id) ==
		   NULL)
		{
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [serving_lmf_id]");
			goto end;
		}
	}

	if(input_data_g->lp_hap_type != OpenAPI_lp_hap_type_NULL) {
		if(cJSON_AddStringToObject(item, "lpHapType",
		                           OpenAPI_lp_hap_type_ToString(
						   input_data_g->lp_hap_type))
		   == NULL)
		{
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [lp_hap_type]");
			goto end;
		}
	}

	if(input_data_g->evt_rpt_expected_area) {
		cJSON *evt_rpt_expected_area_local_JSON =
			OpenAPI_geographic_area_convertToJSON(
				input_data_g->evt_rpt_expected_area);
		if(evt_rpt_expected_area_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [evt_rpt_expected_area]");
			goto end;
		}
		cJSON_AddItemToObject(item, "evtRptExpectedArea",
		                      evt_rpt_expected_area_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [evt_rpt_expected_area]");
			goto end;
		}
	}

	if(input_data_g->reporting_ind) {
		cJSON *reporting_ind_local_JSON =
			OpenAPI_reporting_ind_convertToJSON(
				input_data_g->reporting_ind);
		if(reporting_ind_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [reporting_ind]");
			goto end;
		}
		cJSON_AddItemToObject(item, "reportingInd",
		                      reporting_ind_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [reporting_ind]");
			goto end;
		}
	}

	if(input_data_g->integrity_requirements) {
		cJSON *integrity_requirements_local_JSON =
			OpenAPI_integrity_requirements_convertToJSON(
				input_data_g->integrity_requirements);
		if(integrity_requirements_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [integrity_requirements]");
			goto end;
		}
		cJSON_AddItemToObject(item, "integrityRequirements",
		                      integrity_requirements_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [integrity_requirements]");
			goto end;
		}
	}

	if(input_data_g->up_loc_rep_info_af) {
		cJSON *up_loc_rep_info_af_local_JSON =
			OpenAPI_up_loc_rep_info_af_convertToJSON(
				input_data_g->up_loc_rep_info_af);
		if(up_loc_rep_info_af_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [up_loc_rep_info_af]");
			goto end;
		}
		cJSON_AddItemToObject(item, "upLocRepInfoAf",
		                      up_loc_rep_info_af_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [up_loc_rep_info_af]");
			goto end;
		}
	}

	if(input_data_g->requested_ranging_sl_result !=
	   OpenAPI_ranging_sl_result_NULL)
	{
		cJSON *requested_ranging_sl_resultList =
			cJSON_AddArrayToObject(item,
			                       "requestedRangingSlResult");
		if(requested_ranging_sl_resultList == NULL) {
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [requested_ranging_sl_result]");
			goto end;
		}
		OpenAPI_list_for_each(input_data_g->requested_ranging_sl_result,
		                      node) {
			if(cJSON_AddStringToObject(
				   requested_ranging_sl_resultList, "",
				   OpenAPI_ranging_sl_result_ToString(
					   (intptr_t) node->data)) == NULL)
			{
				ogs_error(
					"OpenAPI_input_data_g_convertToJSON() failed [requested_ranging_sl_result]");
				goto end;
			}
		}
	}

	if(input_data_g->related_ues) {
		cJSON *related_uesList = cJSON_AddArrayToObject(item,
		                                                "relatedUes");
		if(related_uesList == NULL) {
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [related_ues]");
			goto end;
		}
		OpenAPI_list_for_each(input_data_g->related_ues, node) {
			cJSON *itemLocal =
				OpenAPI_related_ue_g_convertToJSON(node->data);
			if(itemLocal == NULL) {
				ogs_error(
					"OpenAPI_input_data_g_convertToJSON() failed [related_ues]");
				goto end;
			}
			cJSON_AddItemToArray(related_uesList, itemLocal);
		}
	}

	if(input_data_g->mapped_qo_s_eps) {
		cJSON *mapped_qo_s_eps_local_JSON =
			OpenAPI_mapped_location_qo_s_eps_convertToJSON(
				input_data_g->mapped_qo_s_eps);
		if(mapped_qo_s_eps_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [mapped_qo_s_eps]");
			goto end;
		}
		cJSON_AddItemToObject(item, "mappedQoSEps",
		                      mapped_qo_s_eps_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [mapped_qo_s_eps]");
			goto end;
		}
	}

	if(input_data_g->is_coordinate_id) {
		if(cJSON_AddNumberToObject(item, "coordinateID",
		                           input_data_g->coordinate_id) == NULL)
		{
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [coordinate_id]");
			goto end;
		}
	}

	if(input_data_g->mbsr_pos_ind != OpenAPI_input_data_g_MBSRPOSIND_NULL) {
		if(cJSON_AddStringToObject(item, "mbsrPosInd",
		                           OpenAPI_mbsr_pos_indinput_data_g_ToString
		                                   (input_data_g->mbsr_pos_ind))
		   == NULL)
		{
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [mbsr_pos_ind]");
			goto end;
		}
	}

	if(input_data_g->mwab_ind != OpenAPI_input_data_g_MWABIND_NULL) {
		if(cJSON_AddStringToObject(item, "mwabInd",
		                           OpenAPI_mwab_indinput_data_g_ToString
		                                   (input_data_g->mwab_ind)) ==
		   NULL)
		{
			ogs_error(
				"OpenAPI_input_data_g_convertToJSON() failed [mwab_ind]");
			goto end;
		}
	}

end:
	return item;
}

OpenAPI_input_data_g_t *OpenAPI_input_data_g_parseFromJSON(
	cJSON *input_data_gJSON) {
	OpenAPI_input_data_g_t *input_data_g_local_var = NULL;
	OpenAPI_lnode_t *node = NULL;
	cJSON *gpsi = NULL;
	cJSON *supi = NULL;
	cJSON *app_layer_id = NULL;
	cJSON *ext_group_id = NULL;
	cJSON *int_group_id = NULL;
	cJSON *external_client_type = NULL;
	OpenAPI_external_client_type_e external_client_typeVariable = 0;
	cJSON *location_qo_s = NULL;
	OpenAPI_location_qo_s_t *location_qo_s_local_nonprim = NULL;
	cJSON *supported_gad_shapes = NULL;
	OpenAPI_list_t *supported_gad_shapesList = NULL;
	cJSON *service_identity = NULL;
	cJSON *service_coverage = NULL;
	OpenAPI_list_t *service_coverageList = NULL;
	cJSON *ldr_type = NULL;
	OpenAPI_ldr_type_e ldr_typeVariable = 0;
	cJSON *periodic_event_info = NULL;
	OpenAPI_periodic_event_info_t *periodic_event_info_local_nonprim = NULL;
	cJSON *area_event_info = NULL;
	OpenAPI_area_event_info_ext_t *area_event_info_local_nonprim = NULL;
	cJSON *motion_event_info = NULL;
	OpenAPI_motion_event_info_t *motion_event_info_local_nonprim = NULL;
	cJSON *ldr_reference = NULL;
	cJSON *hgmlc_call_back_uri = NULL;
	cJSON *event_notification_uri = NULL;
	cJSON *external_client_identification = NULL;
	cJSON *af_id = NULL;
	cJSON *ue_privacy_requirements = NULL;
	OpenAPI_ue_privacy_requirements_t *ue_privacy_requirements_local_nonprim
	        = NULL;
	cJSON *lcs_service_type = NULL;
	cJSON *velocity_requested = NULL;
	OpenAPI_velocity_requested_e velocity_requestedVariable = 0;
	cJSON *priority = NULL;
	OpenAPI_lcs_priority_e priorityVariable = 0;
	cJSON *location_type_requested = NULL;
	OpenAPI_location_type_requested_e location_type_requestedVariable = 0;
	cJSON *maximum_age_of_location_estimate = NULL;
	cJSON *amf_id = NULL;
	cJSON *code_word = NULL;
	cJSON *scheduled_loc_time = NULL;
	cJSON *reliable_loc_req = NULL;
	cJSON *serving_lmf_id = NULL;
	cJSON *lp_hap_type = NULL;
	OpenAPI_lp_hap_type_e lp_hap_typeVariable = 0;
	cJSON *evt_rpt_expected_area = NULL;
	OpenAPI_geographic_area_t *evt_rpt_expected_area_local_nonprim = NULL;
	cJSON *reporting_ind = NULL;
	OpenAPI_reporting_ind_t *reporting_ind_local_nonprim = NULL;
	cJSON *integrity_requirements = NULL;
	OpenAPI_integrity_requirements_t *integrity_requirements_local_nonprim =
		NULL;
	cJSON *up_loc_rep_info_af = NULL;
	OpenAPI_up_loc_rep_info_af_t *up_loc_rep_info_af_local_nonprim = NULL;
	cJSON *requested_ranging_sl_result = NULL;
	OpenAPI_list_t *requested_ranging_sl_resultList = NULL;
	cJSON *related_ues = NULL;
	OpenAPI_list_t *related_uesList = NULL;
	cJSON *mapped_qo_s_eps = NULL;
	OpenAPI_mapped_location_qo_s_eps_t *mapped_qo_s_eps_local_nonprim =
		NULL;
	cJSON *coordinate_id = NULL;
	cJSON *mbsr_pos_ind = NULL;
	OpenAPI_input_data_g_mbsr_pos_ind_e mbsr_pos_indVariable = 0;
	cJSON *mwab_ind = NULL;
	OpenAPI_input_data_g_mwab_ind_e mwab_indVariable = 0;
	gpsi = cJSON_GetObjectItemCaseSensitive(input_data_gJSON, "gpsi");
	if(gpsi) {
		if(!cJSON_IsString(gpsi) &&
		   !cJSON_IsNull(gpsi))
		{
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [gpsi]");
			goto end;
		}
	}

	supi = cJSON_GetObjectItemCaseSensitive(input_data_gJSON, "supi");
	if(supi) {
		if(!cJSON_IsString(supi) &&
		   !cJSON_IsNull(supi))
		{
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [supi]");
			goto end;
		}
	}

	app_layer_id = cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
	                                                "appLayerId");
	if(app_layer_id) {
		if(!cJSON_IsString(app_layer_id) &&
		   !cJSON_IsNull(app_layer_id))
		{
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [app_layer_id]");
			goto end;
		}
	}

	ext_group_id = cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
	                                                "extGroupId");
	if(ext_group_id) {
		if(!cJSON_IsString(ext_group_id) &&
		   !cJSON_IsNull(ext_group_id))
		{
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [ext_group_id]");
			goto end;
		}
	}

	int_group_id = cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
	                                                "intGroupId");
	if(int_group_id) {
		if(!cJSON_IsString(int_group_id) &&
		   !cJSON_IsNull(int_group_id))
		{
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [int_group_id]");
			goto end;
		}
	}

	external_client_type =
		cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
		                                 "externalClientType");
	if(!external_client_type) {
		ogs_error(
			"OpenAPI_input_data_g_parseFromJSON() failed [external_client_type]");
		goto end;
	}
	if(!cJSON_IsString(external_client_type)) {
		ogs_error(
			"OpenAPI_input_data_g_parseFromJSON() failed [external_client_type]");
		goto end;
	}
	external_client_typeVariable =
		OpenAPI_external_client_type_FromString(
			external_client_type->valuestring);

	location_qo_s = cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
	                                                 "locationQoS");
	if(location_qo_s) {
		location_qo_s_local_nonprim =
			OpenAPI_location_qo_s_parseFromJSON(location_qo_s);
		if(!location_qo_s_local_nonprim) {
			ogs_error(
				"OpenAPI_location_qo_s_parseFromJSON failed [location_qo_s]");
			goto end;
		}
	}

	supported_gad_shapes =
		cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
		                                 "supportedGADShapes");
	if(supported_gad_shapes) {
		cJSON *supported_gad_shapes_local = NULL;
		if(!cJSON_IsArray(supported_gad_shapes)) {
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [supported_gad_shapes]");
			goto end;
		}

		supported_gad_shapesList = OpenAPI_list_create();

		cJSON_ArrayForEach(supported_gad_shapes_local,
		                   supported_gad_shapes) {
			OpenAPI_supported_gad_shapes_e localEnum =
				OpenAPI_supported_gad_shapes_NULL;
			if(!cJSON_IsString(supported_gad_shapes_local)) {
				ogs_error(
					"OpenAPI_input_data_g_parseFromJSON() failed [supported_gad_shapes]");
				goto end;
			}
			localEnum =
				OpenAPI_supported_gad_shapes_FromString(
					supported_gad_shapes_local->valuestring);
			if(!localEnum) {
				ogs_info(
					"Enum value \"%s\" for field \"supported_gad_shapes\" is not supported. Ignoring it ...",
					supported_gad_shapes_local->valuestring);
			} else {
				OpenAPI_list_add(supported_gad_shapesList,
				                 (void *) localEnum);
			}
		}
		if(supported_gad_shapesList->count == 0) {
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed: Expected supported_gad_shapesList to not be empty (after ignoring unsupported enum values).");
			goto end;
		}
	}

	service_identity = cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
	                                                    "serviceIdentity");
	if(service_identity) {
		if(!cJSON_IsString(service_identity) &&
		   !cJSON_IsNull(service_identity))
		{
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [service_identity]");
			goto end;
		}
	}

	service_coverage = cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
	                                                    "serviceCoverage");
	if(service_coverage) {
		cJSON *service_coverage_local = NULL;
		if(!cJSON_IsArray(service_coverage)) {
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [service_coverage]");
			goto end;
		}

		service_coverageList = OpenAPI_list_create();

		cJSON_ArrayForEach(service_coverage_local, service_coverage) {
			double *localDouble = NULL;
			int *localInt = NULL;
			if(!cJSON_IsString(service_coverage_local)) {
				ogs_error(
					"OpenAPI_input_data_g_parseFromJSON() failed [service_coverage]");
				goto end;
			}
			OpenAPI_list_add(service_coverageList,
			                 ogs_strdup(
						 service_coverage_local->
						 valuestring));
		}
	}

	ldr_type = cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
	                                            "ldrType");
	if(ldr_type) {
		if(!cJSON_IsString(ldr_type)) {
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [ldr_type]");
			goto end;
		}
		ldr_typeVariable =
			OpenAPI_ldr_type_FromString(ldr_type->valuestring);
	}

	periodic_event_info = cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
	                                                       "periodicEventInfo");
	if(periodic_event_info) {
		periodic_event_info_local_nonprim =
			OpenAPI_periodic_event_info_parseFromJSON(
				periodic_event_info);
		if(!periodic_event_info_local_nonprim) {
			ogs_error(
				"OpenAPI_periodic_event_info_parseFromJSON failed [periodic_event_info]");
			goto end;
		}
	}

	area_event_info = cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
	                                                   "areaEventInfo");
	if(area_event_info) {
		area_event_info_local_nonprim =
			OpenAPI_area_event_info_ext_parseFromJSON(
				area_event_info);
		if(!area_event_info_local_nonprim) {
			ogs_error(
				"OpenAPI_area_event_info_ext_parseFromJSON failed [area_event_info]");
			goto end;
		}
	}

	motion_event_info = cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
	                                                     "motionEventInfo");
	if(motion_event_info) {
		motion_event_info_local_nonprim =
			OpenAPI_motion_event_info_parseFromJSON(
				motion_event_info);
		if(!motion_event_info_local_nonprim) {
			ogs_error(
				"OpenAPI_motion_event_info_parseFromJSON failed [motion_event_info]");
			goto end;
		}
	}

	ldr_reference = cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
	                                                 "ldrReference");
	if(ldr_reference) {
		if(!cJSON_IsString(ldr_reference) &&
		   !cJSON_IsNull(ldr_reference))
		{
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [ldr_reference]");
			goto end;
		}
	}

	hgmlc_call_back_uri = cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
	                                                       "hgmlcCallBackUri");
	if(hgmlc_call_back_uri) {
		if(!cJSON_IsString(hgmlc_call_back_uri) &&
		   !cJSON_IsNull(hgmlc_call_back_uri))
		{
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [hgmlc_call_back_uri]");
			goto end;
		}
	}

	event_notification_uri =
		cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
		                                 "eventNotificationUri");
	if(event_notification_uri) {
		if(!cJSON_IsString(event_notification_uri) &&
		   !cJSON_IsNull(event_notification_uri))
		{
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [event_notification_uri]");
			goto end;
		}
	}

	external_client_identification =
		cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
		                                 "externalClientIdentification");
	if(external_client_identification) {
		if(!cJSON_IsString(external_client_identification) &&
		   !cJSON_IsNull(external_client_identification))
		{
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [external_client_identification]");
			goto end;
		}
	}

	af_id = cJSON_GetObjectItemCaseSensitive(input_data_gJSON, "afId");
	if(af_id) {
		if(!cJSON_IsString(af_id) &&
		   !cJSON_IsNull(af_id))
		{
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [af_id]");
			goto end;
		}
	}

	ue_privacy_requirements =
		cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
		                                 "uePrivacyRequirements");
	if(ue_privacy_requirements) {
		ue_privacy_requirements_local_nonprim =
			OpenAPI_ue_privacy_requirements_parseFromJSON(
				ue_privacy_requirements);
		if(!ue_privacy_requirements_local_nonprim) {
			ogs_error(
				"OpenAPI_ue_privacy_requirements_parseFromJSON failed [ue_privacy_requirements]");
			goto end;
		}
	}

	lcs_service_type = cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
	                                                    "lcsServiceType");
	if(lcs_service_type) {
		if(!cJSON_IsNumber(lcs_service_type)) {
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [lcs_service_type]");
			goto end;
		}
	}

	velocity_requested = cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
	                                                      "velocityRequested");
	if(velocity_requested) {
		if(!cJSON_IsString(velocity_requested)) {
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [velocity_requested]");
			goto end;
		}
		velocity_requestedVariable =
			OpenAPI_velocity_requested_FromString(
				velocity_requested->valuestring);
	}

	priority = cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
	                                            "priority");
	if(priority) {
		if(!cJSON_IsString(priority)) {
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [priority]");
			goto end;
		}
		priorityVariable =
			OpenAPI_lcs_priority_FromString(priority->valuestring);
	}

	location_type_requested =
		cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
		                                 "locationTypeRequested");
	if(location_type_requested) {
		if(!cJSON_IsString(location_type_requested)) {
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [location_type_requested]");
			goto end;
		}
		location_type_requestedVariable =
			OpenAPI_location_type_requested_FromString(
				location_type_requested->valuestring);
	}

	maximum_age_of_location_estimate =
		cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
		                                 "maximumAgeOfLocationEstimate");
	if(maximum_age_of_location_estimate) {
		if(!cJSON_IsNumber(maximum_age_of_location_estimate)) {
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [maximum_age_of_location_estimate]");
			goto end;
		}
	}

	amf_id = cJSON_GetObjectItemCaseSensitive(input_data_gJSON, "amfId");
	if(amf_id) {
		if(!cJSON_IsString(amf_id) &&
		   !cJSON_IsNull(amf_id))
		{
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [amf_id]");
			goto end;
		}
	}

	code_word = cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
	                                             "codeWord");
	if(code_word) {
		if(!cJSON_IsString(code_word) &&
		   !cJSON_IsNull(code_word))
		{
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [code_word]");
			goto end;
		}
	}

	scheduled_loc_time = cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
	                                                      "scheduledLocTime");
	if(scheduled_loc_time) {
		if(!cJSON_IsString(scheduled_loc_time) &&
		   !cJSON_IsNull(scheduled_loc_time))
		{
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [scheduled_loc_time]");
			goto end;
		}
	}

	reliable_loc_req = cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
	                                                    "reliableLocReq");
	if(reliable_loc_req) {
		if(!cJSON_IsBool(reliable_loc_req)) {
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [reliable_loc_req]");
			goto end;
		}
	}

	serving_lmf_id = cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
	                                                  "servingLmfId");
	if(serving_lmf_id) {
		if(!cJSON_IsString(serving_lmf_id) &&
		   !cJSON_IsNull(serving_lmf_id))
		{
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [serving_lmf_id]");
			goto end;
		}
	}

	lp_hap_type = cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
	                                               "lpHapType");
	if(lp_hap_type) {
		if(!cJSON_IsString(lp_hap_type)) {
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [lp_hap_type]");
			goto end;
		}
		lp_hap_typeVariable =
			OpenAPI_lp_hap_type_FromString(
				lp_hap_type->valuestring);
	}

	evt_rpt_expected_area =
		cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
		                                 "evtRptExpectedArea");
	if(evt_rpt_expected_area) {
		evt_rpt_expected_area_local_nonprim =
			OpenAPI_geographic_area_parseFromJSON(
				evt_rpt_expected_area);
		if(!evt_rpt_expected_area_local_nonprim) {
			ogs_error(
				"OpenAPI_geographic_area_parseFromJSON failed [evt_rpt_expected_area]");
			goto end;
		}
	}

	reporting_ind = cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
	                                                 "reportingInd");
	if(reporting_ind) {
		reporting_ind_local_nonprim =
			OpenAPI_reporting_ind_parseFromJSON(reporting_ind);
		if(!reporting_ind_local_nonprim) {
			ogs_error(
				"OpenAPI_reporting_ind_parseFromJSON failed [reporting_ind]");
			goto end;
		}
	}

	integrity_requirements =
		cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
		                                 "integrityRequirements");
	if(integrity_requirements) {
		integrity_requirements_local_nonprim =
			OpenAPI_integrity_requirements_parseFromJSON(
				integrity_requirements);
		if(!integrity_requirements_local_nonprim) {
			ogs_error(
				"OpenAPI_integrity_requirements_parseFromJSON failed [integrity_requirements]");
			goto end;
		}
	}

	up_loc_rep_info_af = cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
	                                                      "upLocRepInfoAf");
	if(up_loc_rep_info_af) {
		up_loc_rep_info_af_local_nonprim =
			OpenAPI_up_loc_rep_info_af_parseFromJSON(
				up_loc_rep_info_af);
		if(!up_loc_rep_info_af_local_nonprim) {
			ogs_error(
				"OpenAPI_up_loc_rep_info_af_parseFromJSON failed [up_loc_rep_info_af]");
			goto end;
		}
	}

	requested_ranging_sl_result =
		cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
		                                 "requestedRangingSlResult");
	if(requested_ranging_sl_result) {
		cJSON *requested_ranging_sl_result_local = NULL;
		if(!cJSON_IsArray(requested_ranging_sl_result)) {
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [requested_ranging_sl_result]");
			goto end;
		}

		requested_ranging_sl_resultList = OpenAPI_list_create();

		cJSON_ArrayForEach(requested_ranging_sl_result_local,
		                   requested_ranging_sl_result) {
			OpenAPI_ranging_sl_result_e localEnum =
				OpenAPI_ranging_sl_result_NULL;
			if(!cJSON_IsString(requested_ranging_sl_result_local)) {
				ogs_error(
					"OpenAPI_input_data_g_parseFromJSON() failed [requested_ranging_sl_result]");
				goto end;
			}
			localEnum =
				OpenAPI_ranging_sl_result_FromString(
					requested_ranging_sl_result_local->
					valuestring);
			if(!localEnum) {
				ogs_info(
					"Enum value \"%s\" for field \"requested_ranging_sl_result\" is not supported. Ignoring it ...",
					requested_ranging_sl_result_local->
					valuestring);
			} else {
				OpenAPI_list_add(
					requested_ranging_sl_resultList,
					(void *) localEnum);
			}
		}
		if(requested_ranging_sl_resultList->count == 0) {
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed: Expected requested_ranging_sl_resultList to not be empty (after ignoring unsupported enum values).");
			goto end;
		}
	}

	related_ues = cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
	                                               "relatedUes");
	if(related_ues) {
		cJSON *related_ues_local = NULL;
		if(!cJSON_IsArray(related_ues)) {
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [related_ues]");
			goto end;
		}

		related_uesList = OpenAPI_list_create();

		cJSON_ArrayForEach(related_ues_local, related_ues) {
			if(!cJSON_IsObject(related_ues_local)) {
				ogs_error(
					"OpenAPI_input_data_g_parseFromJSON() failed [related_ues]");
				goto end;
			}
			OpenAPI_related_ue_g_t *related_uesItem =
				OpenAPI_related_ue_g_parseFromJSON(
					related_ues_local);
			if(!related_uesItem) {
				ogs_error("No related_uesItem");
				goto end;
			}
			OpenAPI_list_add(related_uesList, related_uesItem);
		}
	}

	mapped_qo_s_eps = cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
	                                                   "mappedQoSEps");
	if(mapped_qo_s_eps) {
		mapped_qo_s_eps_local_nonprim =
			OpenAPI_mapped_location_qo_s_eps_parseFromJSON(
				mapped_qo_s_eps);
		if(!mapped_qo_s_eps_local_nonprim) {
			ogs_error(
				"OpenAPI_mapped_location_qo_s_eps_parseFromJSON failed [mapped_qo_s_eps]");
			goto end;
		}
	}

	coordinate_id = cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
	                                                 "coordinateID");
	if(coordinate_id) {
		if(!cJSON_IsNumber(coordinate_id)) {
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [coordinate_id]");
			goto end;
		}
	}

	mbsr_pos_ind = cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
	                                                "mbsrPosInd");
	if(mbsr_pos_ind) {
		if(!cJSON_IsString(mbsr_pos_ind)) {
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [mbsr_pos_ind]");
			goto end;
		}
		mbsr_pos_indVariable =
			OpenAPI_mbsr_pos_indinput_data_g_FromString(
				mbsr_pos_ind->valuestring);
	}

	mwab_ind = cJSON_GetObjectItemCaseSensitive(input_data_gJSON,
	                                            "mwabInd");
	if(mwab_ind) {
		if(!cJSON_IsString(mwab_ind)) {
			ogs_error(
				"OpenAPI_input_data_g_parseFromJSON() failed [mwab_ind]");
			goto end;
		}
		mwab_indVariable =
			OpenAPI_mwab_indinput_data_g_FromString(
				mwab_ind->valuestring);
	}

	input_data_g_local_var = OpenAPI_input_data_g_create(
		gpsi &&
		!cJSON_IsNull(gpsi) ? ogs_strdup(gpsi->valuestring) : NULL,
		supi &&
		!cJSON_IsNull(supi) ? ogs_strdup(supi->valuestring) : NULL,
		app_layer_id &&
		!cJSON_IsNull(app_layer_id) ?
		ogs_strdup(app_layer_id->valuestring) : NULL,
		ext_group_id &&
		!cJSON_IsNull(ext_group_id) ?
		ogs_strdup(ext_group_id->valuestring) : NULL,
		int_group_id &&
		!cJSON_IsNull(int_group_id) ?
		ogs_strdup(int_group_id->valuestring) : NULL,
		external_client_typeVariable,
		location_qo_s ? location_qo_s_local_nonprim : NULL,
		supported_gad_shapes ? supported_gad_shapesList : NULL,
		service_identity &&
		!cJSON_IsNull(service_identity) ?
		ogs_strdup(service_identity->valuestring) : NULL,
		service_coverage ? service_coverageList : NULL,
		ldr_type ? ldr_typeVariable : 0,
		periodic_event_info ? periodic_event_info_local_nonprim : NULL,
		area_event_info ? area_event_info_local_nonprim : NULL,
		motion_event_info ? motion_event_info_local_nonprim : NULL,
		ldr_reference &&
		!cJSON_IsNull(ldr_reference) ?
		ogs_strdup(ldr_reference->valuestring) : NULL,
		hgmlc_call_back_uri &&
		!cJSON_IsNull(hgmlc_call_back_uri) ?
		ogs_strdup(hgmlc_call_back_uri->valuestring) : NULL,
		event_notification_uri &&
		!cJSON_IsNull(event_notification_uri) ?
		ogs_strdup(event_notification_uri->valuestring) : NULL,
		external_client_identification &&
		!cJSON_IsNull(external_client_identification) ?
		ogs_strdup(external_client_identification->valuestring) : NULL,
		af_id &&
		!cJSON_IsNull(af_id) ? ogs_strdup(af_id->valuestring) : NULL,
		ue_privacy_requirements ?
		ue_privacy_requirements_local_nonprim : NULL,
		lcs_service_type ? true : false,
		lcs_service_type ? lcs_service_type->valuedouble : 0,
		velocity_requested ? velocity_requestedVariable : 0,
		priority ? priorityVariable : 0,
		location_type_requested ? location_type_requestedVariable : 0,
		maximum_age_of_location_estimate ? true : false,
		maximum_age_of_location_estimate ?
		maximum_age_of_location_estimate->valuedouble : 0,
		amf_id &&
		!cJSON_IsNull(amf_id) ? ogs_strdup(amf_id->valuestring) : NULL,
		code_word &&
		!cJSON_IsNull(code_word) ? ogs_strdup(code_word->valuestring) :
		NULL,
		scheduled_loc_time &&
		!cJSON_IsNull(scheduled_loc_time) ?
		ogs_strdup(scheduled_loc_time->valuestring) : NULL,
		reliable_loc_req ? true : false,
		reliable_loc_req ? reliable_loc_req->valueint : 0,
		serving_lmf_id &&
		!cJSON_IsNull(serving_lmf_id) ?
		ogs_strdup(serving_lmf_id->valuestring) : NULL,
		lp_hap_type ? lp_hap_typeVariable : 0,
		evt_rpt_expected_area ? evt_rpt_expected_area_local_nonprim :
		NULL,
		reporting_ind ? reporting_ind_local_nonprim : NULL,
		integrity_requirements ? integrity_requirements_local_nonprim :
		NULL,
		up_loc_rep_info_af ? up_loc_rep_info_af_local_nonprim : NULL,
		requested_ranging_sl_result ? requested_ranging_sl_resultList :
		NULL,
		related_ues ? related_uesList : NULL,
		mapped_qo_s_eps ? mapped_qo_s_eps_local_nonprim : NULL,
		coordinate_id ? true : false,
		coordinate_id ? coordinate_id->valuedouble : 0,
		mbsr_pos_ind ? mbsr_pos_indVariable : 0,
		mwab_ind ? mwab_indVariable : 0
		);

	return input_data_g_local_var;
end:
	if(location_qo_s_local_nonprim) {
		OpenAPI_location_qo_s_free(location_qo_s_local_nonprim);
		location_qo_s_local_nonprim = NULL;
	}
	if(supported_gad_shapesList) {
		OpenAPI_list_free(supported_gad_shapesList);
		supported_gad_shapesList = NULL;
	}
	if(service_coverageList) {
		OpenAPI_list_for_each(service_coverageList, node) {
			ogs_free(node->data);
		}
		OpenAPI_list_free(service_coverageList);
		service_coverageList = NULL;
	}
	if(periodic_event_info_local_nonprim) {
		OpenAPI_periodic_event_info_free(
			periodic_event_info_local_nonprim);
		periodic_event_info_local_nonprim = NULL;
	}
	if(area_event_info_local_nonprim) {
		OpenAPI_area_event_info_ext_free(area_event_info_local_nonprim);
		area_event_info_local_nonprim = NULL;
	}
	if(motion_event_info_local_nonprim) {
		OpenAPI_motion_event_info_free(motion_event_info_local_nonprim);
		motion_event_info_local_nonprim = NULL;
	}
	if(ue_privacy_requirements_local_nonprim) {
		OpenAPI_ue_privacy_requirements_free(
			ue_privacy_requirements_local_nonprim);
		ue_privacy_requirements_local_nonprim = NULL;
	}
	if(evt_rpt_expected_area_local_nonprim) {
		OpenAPI_geographic_area_free(
			evt_rpt_expected_area_local_nonprim);
		evt_rpt_expected_area_local_nonprim = NULL;
	}
	if(reporting_ind_local_nonprim) {
		OpenAPI_reporting_ind_free(reporting_ind_local_nonprim);
		reporting_ind_local_nonprim = NULL;
	}
	if(integrity_requirements_local_nonprim) {
		OpenAPI_integrity_requirements_free(
			integrity_requirements_local_nonprim);
		integrity_requirements_local_nonprim = NULL;
	}
	if(up_loc_rep_info_af_local_nonprim) {
		OpenAPI_up_loc_rep_info_af_free(
			up_loc_rep_info_af_local_nonprim);
		up_loc_rep_info_af_local_nonprim = NULL;
	}
	if(requested_ranging_sl_resultList) {
		OpenAPI_list_free(requested_ranging_sl_resultList);
		requested_ranging_sl_resultList = NULL;
	}
	if(related_uesList) {
		OpenAPI_list_for_each(related_uesList, node) {
			OpenAPI_related_ue_g_free(node->data);
		}
		OpenAPI_list_free(related_uesList);
		related_uesList = NULL;
	}
	if(mapped_qo_s_eps_local_nonprim) {
		OpenAPI_mapped_location_qo_s_eps_free(
			mapped_qo_s_eps_local_nonprim);
		mapped_qo_s_eps_local_nonprim = NULL;
	}
	return NULL;
}

OpenAPI_input_data_g_t *OpenAPI_input_data_g_copy(
	OpenAPI_input_data_g_t	*dst,
	OpenAPI_input_data_g_t
	                        *src) {
	cJSON *item = NULL;
	char *content = NULL;

	ogs_assert(src);
	item = OpenAPI_input_data_g_convertToJSON(src);
	if(!item) {
		ogs_error("OpenAPI_input_data_g_convertToJSON() failed");
		return NULL;
	}

	content = cJSON_Print(item);
	cJSON_Delete(item);

	if(!content) {
		ogs_error("cJSON_Print() failed");
		return NULL;
	}

	item = cJSON_Parse(content);
	ogs_free(content);
	if(!item) {
		ogs_error("cJSON_Parse() failed");
		return NULL;
	}

	OpenAPI_input_data_g_free(dst);
	dst = OpenAPI_input_data_g_parseFromJSON(item);
	cJSON_Delete(item);

	return dst;
}
