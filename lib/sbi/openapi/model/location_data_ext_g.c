#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "location_data_ext_g.h"

OpenAPI_location_data_ext_g_t *OpenAPI_location_data_ext_g_create(char	*gpsi,
                                                                  char	*supi,
                                                                  OpenAPI_geographic_area_t
                                                                  *
                                                                  location_estimate,
                                                                  OpenAPI_civic_address_t
                                                                  *civic_address,
                                                                  OpenAPI_local_area_t
                                                                  *
                                                                  local_location_estimate,
                                                                  bool
                                                                  is_age_of_location_estimate,
                                                                  int
                                                                  age_of_location_estimate,
                                                                  char *
                                                                  timestamp_of_location_estimate,
                                                                  OpenAPI_list_t
                                                                  *
                                                                  positioning_data_list,
                                                                  OpenAPI_list_t
                                                                  *
                                                                  gnss_positioning_data_list,
                                                                  OpenAPI_accuracy_fulfilment_indicator_e
                                                                  accuracy_fulfilment_indicator,
                                                                  OpenAPI_velocity_estimate_t
                                                                  *ue_velocity,
                                                                  char *
                                                                  ldr_reference,
                                                                  bool
                                                                  is_altitude,
                                                                  double
                                                                  altitude,
                                                                  char *
                                                                  serving_lmf_identification,
                                                                  OpenAPI_location_privacy_ver_result_t
                                                                  *
                                                                  location_privacy_ver_result,
                                                                  OpenAPI_success_type_e
                                                                  success_type,
                                                                  OpenAPI_minor_location_qo_s_t
                                                                  *achieved_qos,
                                                                  bool
                                                                  is_direct_report_ind,
                                                                  int
                                                                  direct_report_ind,
                                                                  OpenAPI_periodic_event_info_t
                                                                  *
                                                                  accepted_periodic_event_info,
                                                                  OpenAPI_high_accuracy_gnss_metrics_t
                                                                  *
                                                                  ha_gnss_metrics,
                                                                  OpenAPI_los_nlos_measure_ind_e
                                                                  los_nlos_measure_ind,
                                                                  OpenAPI_indoor_outdoor_ind_e
                                                                  indoor_outdoor_ind,
                                                                  char *
                                                                  related_applicationlayer_id,
                                                                  OpenAPI_range_direction_t
                                                                  *
                                                                  distance_direction,
                                                                  OpenAPI_model_2_d_relative_location_t
                                                                  *
                                                                  _2d_relative_location,
                                                                  OpenAPI_model_3_d_relative_location_t
                                                                  *
                                                                  _3d_relative_location,
                                                                  OpenAPI_velocity_estimate_t
                                                                  *
                                                                  relative_velocity,
                                                                  OpenAPI_integrity_result_g_t
                                                                  *
                                                                  integrity_result)
{
	OpenAPI_location_data_ext_g_t *location_data_ext_g_local_var =
		ogs_malloc(sizeof(OpenAPI_location_data_ext_g_t));
	ogs_assert(location_data_ext_g_local_var);

	location_data_ext_g_local_var->gpsi = gpsi;
	location_data_ext_g_local_var->supi = supi;
	location_data_ext_g_local_var->location_estimate = location_estimate;
	location_data_ext_g_local_var->civic_address = civic_address;
	location_data_ext_g_local_var->local_location_estimate =
		local_location_estimate;
	location_data_ext_g_local_var->is_age_of_location_estimate =
		is_age_of_location_estimate;
	location_data_ext_g_local_var->age_of_location_estimate =
		age_of_location_estimate;
	location_data_ext_g_local_var->timestamp_of_location_estimate =
		timestamp_of_location_estimate;
	location_data_ext_g_local_var->positioning_data_list =
		positioning_data_list;
	location_data_ext_g_local_var->gnss_positioning_data_list =
		gnss_positioning_data_list;
	location_data_ext_g_local_var->accuracy_fulfilment_indicator =
		accuracy_fulfilment_indicator;
	location_data_ext_g_local_var->ue_velocity = ue_velocity;
	location_data_ext_g_local_var->ldr_reference = ldr_reference;
	location_data_ext_g_local_var->is_altitude = is_altitude;
	location_data_ext_g_local_var->altitude = altitude;
	location_data_ext_g_local_var->serving_lmf_identification =
		serving_lmf_identification;
	location_data_ext_g_local_var->location_privacy_ver_result =
		location_privacy_ver_result;
	location_data_ext_g_local_var->success_type = success_type;
	location_data_ext_g_local_var->achieved_qos = achieved_qos;
	location_data_ext_g_local_var->is_direct_report_ind =
		is_direct_report_ind;
	location_data_ext_g_local_var->direct_report_ind = direct_report_ind;
	location_data_ext_g_local_var->accepted_periodic_event_info =
		accepted_periodic_event_info;
	location_data_ext_g_local_var->ha_gnss_metrics = ha_gnss_metrics;
	location_data_ext_g_local_var->los_nlos_measure_ind =
		los_nlos_measure_ind;
	location_data_ext_g_local_var->indoor_outdoor_ind = indoor_outdoor_ind;
	location_data_ext_g_local_var->related_applicationlayer_id =
		related_applicationlayer_id;
	location_data_ext_g_local_var->distance_direction = distance_direction;
	location_data_ext_g_local_var->_2d_relative_location =
		_2d_relative_location;
	location_data_ext_g_local_var->_3d_relative_location =
		_3d_relative_location;
	location_data_ext_g_local_var->relative_velocity = relative_velocity;
	location_data_ext_g_local_var->integrity_result = integrity_result;

	return location_data_ext_g_local_var;
}

void OpenAPI_location_data_ext_g_free(
	OpenAPI_location_data_ext_g_t *location_data_ext_g) {
	OpenAPI_lnode_t *node = NULL;

	if(NULL == location_data_ext_g) {
		return;
	}
	if(location_data_ext_g->gpsi) {
		ogs_free(location_data_ext_g->gpsi);
		location_data_ext_g->gpsi = NULL;
	}
	if(location_data_ext_g->supi) {
		ogs_free(location_data_ext_g->supi);
		location_data_ext_g->supi = NULL;
	}
	if(location_data_ext_g->location_estimate) {
		OpenAPI_geographic_area_free(
			location_data_ext_g->location_estimate);
		location_data_ext_g->location_estimate = NULL;
	}
	if(location_data_ext_g->civic_address) {
		OpenAPI_civic_address_free(location_data_ext_g->civic_address);
		location_data_ext_g->civic_address = NULL;
	}
	if(location_data_ext_g->local_location_estimate) {
		OpenAPI_local_area_free(
			location_data_ext_g->local_location_estimate);
		location_data_ext_g->local_location_estimate = NULL;
	}
	if(location_data_ext_g->timestamp_of_location_estimate) {
		ogs_free(location_data_ext_g->timestamp_of_location_estimate);
		location_data_ext_g->timestamp_of_location_estimate = NULL;
	}
	if(location_data_ext_g->positioning_data_list) {
		OpenAPI_list_for_each(
			location_data_ext_g->positioning_data_list, node) {
			OpenAPI_positioning_method_and_usage_free(node->data);
		}
		OpenAPI_list_free(location_data_ext_g->positioning_data_list);
		location_data_ext_g->positioning_data_list = NULL;
	}
	if(location_data_ext_g->gnss_positioning_data_list) {
		OpenAPI_list_for_each(
			location_data_ext_g->gnss_positioning_data_list, node) {
			OpenAPI_gnss_positioning_method_and_usage_free(
				node->data);
		}
		OpenAPI_list_free(
			location_data_ext_g->gnss_positioning_data_list);
		location_data_ext_g->gnss_positioning_data_list = NULL;
	}
	if(location_data_ext_g->ue_velocity) {
		OpenAPI_velocity_estimate_free(
			location_data_ext_g->ue_velocity);
		location_data_ext_g->ue_velocity = NULL;
	}
	if(location_data_ext_g->ldr_reference) {
		ogs_free(location_data_ext_g->ldr_reference);
		location_data_ext_g->ldr_reference = NULL;
	}
	if(location_data_ext_g->serving_lmf_identification) {
		ogs_free(location_data_ext_g->serving_lmf_identification);
		location_data_ext_g->serving_lmf_identification = NULL;
	}
	if(location_data_ext_g->location_privacy_ver_result) {
		OpenAPI_location_privacy_ver_result_free(
			location_data_ext_g->location_privacy_ver_result);
		location_data_ext_g->location_privacy_ver_result = NULL;
	}
	if(location_data_ext_g->achieved_qos) {
		OpenAPI_minor_location_qo_s_free(
			location_data_ext_g->achieved_qos);
		location_data_ext_g->achieved_qos = NULL;
	}
	if(location_data_ext_g->accepted_periodic_event_info) {
		OpenAPI_periodic_event_info_free(
			location_data_ext_g->accepted_periodic_event_info);
		location_data_ext_g->accepted_periodic_event_info = NULL;
	}
	if(location_data_ext_g->ha_gnss_metrics) {
		OpenAPI_high_accuracy_gnss_metrics_free(
			location_data_ext_g->ha_gnss_metrics);
		location_data_ext_g->ha_gnss_metrics = NULL;
	}
	if(location_data_ext_g->related_applicationlayer_id) {
		ogs_free(location_data_ext_g->related_applicationlayer_id);
		location_data_ext_g->related_applicationlayer_id = NULL;
	}
	if(location_data_ext_g->distance_direction) {
		OpenAPI_range_direction_free(
			location_data_ext_g->distance_direction);
		location_data_ext_g->distance_direction = NULL;
	}
	if(location_data_ext_g->_2d_relative_location) {
		OpenAPI_model_2_d_relative_location_free(
			location_data_ext_g->_2d_relative_location);
		location_data_ext_g->_2d_relative_location = NULL;
	}
	if(location_data_ext_g->_3d_relative_location) {
		OpenAPI_model_3_d_relative_location_free(
			location_data_ext_g->_3d_relative_location);
		location_data_ext_g->_3d_relative_location = NULL;
	}
	if(location_data_ext_g->relative_velocity) {
		OpenAPI_velocity_estimate_free(
			location_data_ext_g->relative_velocity);
		location_data_ext_g->relative_velocity = NULL;
	}
	if(location_data_ext_g->integrity_result) {
		OpenAPI_integrity_result_g_free(
			location_data_ext_g->integrity_result);
		location_data_ext_g->integrity_result = NULL;
	}
	ogs_free(location_data_ext_g);
}

cJSON *OpenAPI_location_data_ext_g_convertToJSON(
	OpenAPI_location_data_ext_g_t *location_data_ext_g) {
	cJSON *item = NULL;
	OpenAPI_lnode_t *node = NULL;

	if(location_data_ext_g == NULL) {
		ogs_error(
			"OpenAPI_location_data_ext_g_convertToJSON() failed [LocationDataExtG]");
		return NULL;
	}

	item = cJSON_CreateObject();
	if(location_data_ext_g->gpsi) {
		if(cJSON_AddStringToObject(item, "gpsi",
		                           location_data_ext_g->gpsi) == NULL)
		{
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [gpsi]");
			goto end;
		}
	}

	if(location_data_ext_g->supi) {
		if(cJSON_AddStringToObject(item, "supi",
		                           location_data_ext_g->supi) == NULL)
		{
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [supi]");
			goto end;
		}
	}

	if(location_data_ext_g->location_estimate) {
		cJSON *location_estimate_local_JSON =
			OpenAPI_geographic_area_convertToJSON(
				location_data_ext_g->location_estimate);
		if(location_estimate_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [location_estimate]");
			goto end;
		}
		cJSON_AddItemToObject(item, "locationEstimate",
		                      location_estimate_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [location_estimate]");
			goto end;
		}
	}

	if(location_data_ext_g->civic_address) {
		cJSON *civic_address_local_JSON =
			OpenAPI_civic_address_convertToJSON(
				location_data_ext_g->civic_address);
		if(civic_address_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [civic_address]");
			goto end;
		}
		cJSON_AddItemToObject(item, "civicAddress",
		                      civic_address_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [civic_address]");
			goto end;
		}
	}

	if(location_data_ext_g->local_location_estimate) {
		cJSON *local_location_estimate_local_JSON =
			OpenAPI_local_area_convertToJSON(
				location_data_ext_g->local_location_estimate);
		if(local_location_estimate_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [local_location_estimate]");
			goto end;
		}
		cJSON_AddItemToObject(item, "localLocationEstimate",
		                      local_location_estimate_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [local_location_estimate]");
			goto end;
		}
	}

	if(location_data_ext_g->is_age_of_location_estimate) {
		if(cJSON_AddNumberToObject(item, "ageOfLocationEstimate",
		                           location_data_ext_g->
		                           age_of_location_estimate) == NULL)
		{
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [age_of_location_estimate]");
			goto end;
		}
	}

	if(location_data_ext_g->timestamp_of_location_estimate) {
		if(cJSON_AddStringToObject(item, "timestampOfLocationEstimate",
		                           location_data_ext_g->
		                           timestamp_of_location_estimate) ==
		   NULL)
		{
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [timestamp_of_location_estimate]");
			goto end;
		}
	}

	if(location_data_ext_g->positioning_data_list) {
		cJSON *positioning_data_listList = cJSON_AddArrayToObject(item,
		                                                          "positioningDataList");
		if(positioning_data_listList == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [positioning_data_list]");
			goto end;
		}
		OpenAPI_list_for_each(
			location_data_ext_g->positioning_data_list, node) {
			cJSON *itemLocal =
				OpenAPI_positioning_method_and_usage_convertToJSON
				        (node->data);
			if(itemLocal == NULL) {
				ogs_error(
					"OpenAPI_location_data_ext_g_convertToJSON() failed [positioning_data_list]");
				goto end;
			}
			cJSON_AddItemToArray(positioning_data_listList,
			                     itemLocal);
		}
	}

	if(location_data_ext_g->gnss_positioning_data_list) {
		cJSON *gnss_positioning_data_listList =
			cJSON_AddArrayToObject(item, "gnssPositioningDataList");
		if(gnss_positioning_data_listList == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [gnss_positioning_data_list]");
			goto end;
		}
		OpenAPI_list_for_each(
			location_data_ext_g->gnss_positioning_data_list, node) {
			cJSON *itemLocal =
				OpenAPI_gnss_positioning_method_and_usage_convertToJSON
				        (node->data);
			if(itemLocal == NULL) {
				ogs_error(
					"OpenAPI_location_data_ext_g_convertToJSON() failed [gnss_positioning_data_list]");
				goto end;
			}
			cJSON_AddItemToArray(gnss_positioning_data_listList,
			                     itemLocal);
		}
	}

	if(location_data_ext_g->accuracy_fulfilment_indicator !=
	   OpenAPI_accuracy_fulfilment_indicator_NULL)
	{
		if(cJSON_AddStringToObject(item, "accuracyFulfilmentIndicator",
		                           OpenAPI_accuracy_fulfilment_indicator_ToString
		                                   (location_data_ext_g->
		                                   accuracy_fulfilment_indicator))
		   == NULL)
		{
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [accuracy_fulfilment_indicator]");
			goto end;
		}
	}

	if(location_data_ext_g->ue_velocity) {
		cJSON *ue_velocity_local_JSON =
			OpenAPI_velocity_estimate_convertToJSON(
				location_data_ext_g->ue_velocity);
		if(ue_velocity_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [ue_velocity]");
			goto end;
		}
		cJSON_AddItemToObject(item, "ueVelocity",
		                      ue_velocity_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [ue_velocity]");
			goto end;
		}
	}

	if(location_data_ext_g->ldr_reference) {
		if(cJSON_AddStringToObject(item, "ldrReference",
		                           location_data_ext_g->ldr_reference)
		   == NULL)
		{
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [ldr_reference]");
			goto end;
		}
	}

	if(location_data_ext_g->is_altitude) {
		if(cJSON_AddNumberToObject(item, "altitude",
		                           location_data_ext_g->altitude) ==
		   NULL)
		{
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [altitude]");
			goto end;
		}
	}

	if(location_data_ext_g->serving_lmf_identification) {
		if(cJSON_AddStringToObject(item, "servingLMFIdentification",
		                           location_data_ext_g->
		                           serving_lmf_identification) == NULL)
		{
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [serving_lmf_identification]");
			goto end;
		}
	}

	if(location_data_ext_g->location_privacy_ver_result) {
		cJSON *location_privacy_ver_result_local_JSON =
			OpenAPI_location_privacy_ver_result_convertToJSON(
				location_data_ext_g->location_privacy_ver_result);
		if(location_privacy_ver_result_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [location_privacy_ver_result]");
			goto end;
		}
		cJSON_AddItemToObject(item, "locationPrivacyVerResult",
		                      location_privacy_ver_result_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [location_privacy_ver_result]");
			goto end;
		}
	}

	if(location_data_ext_g->success_type != OpenAPI_success_type_NULL) {
		if(cJSON_AddStringToObject(item, "successType",
		                           OpenAPI_success_type_ToString(
						   location_data_ext_g->
						   success_type)) == NULL)
		{
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [success_type]");
			goto end;
		}
	}

	if(location_data_ext_g->achieved_qos) {
		cJSON *achieved_qos_local_JSON =
			OpenAPI_minor_location_qo_s_convertToJSON(
				location_data_ext_g->achieved_qos);
		if(achieved_qos_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [achieved_qos]");
			goto end;
		}
		cJSON_AddItemToObject(item, "achievedQos",
		                      achieved_qos_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [achieved_qos]");
			goto end;
		}
	}

	if(location_data_ext_g->is_direct_report_ind) {
		if(cJSON_AddBoolToObject(item, "directReportInd",
		                         location_data_ext_g->direct_report_ind)
		   == NULL)
		{
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [direct_report_ind]");
			goto end;
		}
	}

	if(location_data_ext_g->accepted_periodic_event_info) {
		cJSON *accepted_periodic_event_info_local_JSON =
			OpenAPI_periodic_event_info_convertToJSON(
				location_data_ext_g->
				accepted_periodic_event_info);
		if(accepted_periodic_event_info_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [accepted_periodic_event_info]");
			goto end;
		}
		cJSON_AddItemToObject(item, "acceptedPeriodicEventInfo",
		                      accepted_periodic_event_info_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [accepted_periodic_event_info]");
			goto end;
		}
	}

	if(location_data_ext_g->ha_gnss_metrics) {
		cJSON *ha_gnss_metrics_local_JSON =
			OpenAPI_high_accuracy_gnss_metrics_convertToJSON(
				location_data_ext_g->ha_gnss_metrics);
		if(ha_gnss_metrics_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [ha_gnss_metrics]");
			goto end;
		}
		cJSON_AddItemToObject(item, "haGnssMetrics",
		                      ha_gnss_metrics_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [ha_gnss_metrics]");
			goto end;
		}
	}

	if(location_data_ext_g->los_nlos_measure_ind !=
	   OpenAPI_los_nlos_measure_ind_NULL)
	{
		if(cJSON_AddStringToObject(item, "losNlosMeasureInd",
		                           OpenAPI_los_nlos_measure_ind_ToString
		                                   (location_data_ext_g->
		                                   los_nlos_measure_ind)) ==
		   NULL)
		{
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [los_nlos_measure_ind]");
			goto end;
		}
	}

	if(location_data_ext_g->indoor_outdoor_ind !=
	   OpenAPI_indoor_outdoor_ind_NULL)
	{
		if(cJSON_AddStringToObject(item, "indoorOutdoorInd",
		                           OpenAPI_indoor_outdoor_ind_ToString(
						   location_data_ext_g->
						   indoor_outdoor_ind)) == NULL)
		{
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [indoor_outdoor_ind]");
			goto end;
		}
	}

	if(location_data_ext_g->related_applicationlayer_id) {
		if(cJSON_AddStringToObject(item, "relatedApplicationlayerId",
		                           location_data_ext_g->
		                           related_applicationlayer_id) == NULL)
		{
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [related_applicationlayer_id]");
			goto end;
		}
	}

	if(location_data_ext_g->distance_direction) {
		cJSON *distance_direction_local_JSON =
			OpenAPI_range_direction_convertToJSON(
				location_data_ext_g->distance_direction);
		if(distance_direction_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [distance_direction]");
			goto end;
		}
		cJSON_AddItemToObject(item, "distanceDirection",
		                      distance_direction_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [distance_direction]");
			goto end;
		}
	}

	if(location_data_ext_g->_2d_relative_location) {
		cJSON *_2d_relative_location_local_JSON =
			OpenAPI_model_2_d_relative_location_convertToJSON(
				location_data_ext_g->_2d_relative_location);
		if(_2d_relative_location_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [_2d_relative_location]");
			goto end;
		}
		cJSON_AddItemToObject(item, "2dRelativeLocation",
		                      _2d_relative_location_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [_2d_relative_location]");
			goto end;
		}
	}

	if(location_data_ext_g->_3d_relative_location) {
		cJSON *_3d_relative_location_local_JSON =
			OpenAPI_model_3_d_relative_location_convertToJSON(
				location_data_ext_g->_3d_relative_location);
		if(_3d_relative_location_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [_3d_relative_location]");
			goto end;
		}
		cJSON_AddItemToObject(item, "3dRelativeLocation",
		                      _3d_relative_location_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [_3d_relative_location]");
			goto end;
		}
	}

	if(location_data_ext_g->relative_velocity) {
		cJSON *relative_velocity_local_JSON =
			OpenAPI_velocity_estimate_convertToJSON(
				location_data_ext_g->relative_velocity);
		if(relative_velocity_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [relative_velocity]");
			goto end;
		}
		cJSON_AddItemToObject(item, "relativeVelocity",
		                      relative_velocity_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [relative_velocity]");
			goto end;
		}
	}

	if(location_data_ext_g->integrity_result) {
		cJSON *integrity_result_local_JSON =
			OpenAPI_integrity_result_g_convertToJSON(
				location_data_ext_g->integrity_result);
		if(integrity_result_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [integrity_result]");
			goto end;
		}
		cJSON_AddItemToObject(item, "integrityResult",
		                      integrity_result_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_location_data_ext_g_convertToJSON() failed [integrity_result]");
			goto end;
		}
	}

end:
	return item;
}

OpenAPI_location_data_ext_g_t *OpenAPI_location_data_ext_g_parseFromJSON(
	cJSON *location_data_ext_gJSON) {
	OpenAPI_location_data_ext_g_t *location_data_ext_g_local_var = NULL;
	OpenAPI_lnode_t *node = NULL;
	cJSON *gpsi = NULL;
	cJSON *supi = NULL;
	cJSON *location_estimate = NULL;
	OpenAPI_geographic_area_t *location_estimate_local_nonprim = NULL;
	cJSON *civic_address = NULL;
	OpenAPI_civic_address_t *civic_address_local_nonprim = NULL;
	cJSON *local_location_estimate = NULL;
	OpenAPI_local_area_t *local_location_estimate_local_nonprim = NULL;
	cJSON *age_of_location_estimate = NULL;
	cJSON *timestamp_of_location_estimate = NULL;
	cJSON *positioning_data_list = NULL;
	OpenAPI_list_t *positioning_data_listList = NULL;
	cJSON *gnss_positioning_data_list = NULL;
	OpenAPI_list_t *gnss_positioning_data_listList = NULL;
	cJSON *accuracy_fulfilment_indicator = NULL;
	OpenAPI_accuracy_fulfilment_indicator_e
	        accuracy_fulfilment_indicatorVariable = 0;
	cJSON *ue_velocity = NULL;
	OpenAPI_velocity_estimate_t *ue_velocity_local_nonprim = NULL;
	cJSON *ldr_reference = NULL;
	cJSON *altitude = NULL;
	cJSON *serving_lmf_identification = NULL;
	cJSON *location_privacy_ver_result = NULL;
	OpenAPI_location_privacy_ver_result_t *
	        location_privacy_ver_result_local_nonprim = NULL;
	cJSON *success_type = NULL;
	OpenAPI_success_type_e success_typeVariable = 0;
	cJSON *achieved_qos = NULL;
	OpenAPI_minor_location_qo_s_t *achieved_qos_local_nonprim = NULL;
	cJSON *direct_report_ind = NULL;
	cJSON *accepted_periodic_event_info = NULL;
	OpenAPI_periodic_event_info_t *
	        accepted_periodic_event_info_local_nonprim = NULL;
	cJSON *ha_gnss_metrics = NULL;
	OpenAPI_high_accuracy_gnss_metrics_t *ha_gnss_metrics_local_nonprim =
		NULL;
	cJSON *los_nlos_measure_ind = NULL;
	OpenAPI_los_nlos_measure_ind_e los_nlos_measure_indVariable = 0;
	cJSON *indoor_outdoor_ind = NULL;
	OpenAPI_indoor_outdoor_ind_e indoor_outdoor_indVariable = 0;
	cJSON *related_applicationlayer_id = NULL;
	cJSON *distance_direction = NULL;
	OpenAPI_range_direction_t *distance_direction_local_nonprim = NULL;
	cJSON *_2d_relative_location = NULL;
	OpenAPI_model_2_d_relative_location_t *
	        _2d_relative_location_local_nonprim = NULL;
	cJSON *_3d_relative_location = NULL;
	OpenAPI_model_3_d_relative_location_t *
	        _3d_relative_location_local_nonprim = NULL;
	cJSON *relative_velocity = NULL;
	OpenAPI_velocity_estimate_t *relative_velocity_local_nonprim = NULL;
	cJSON *integrity_result = NULL;
	OpenAPI_integrity_result_g_t *integrity_result_local_nonprim = NULL;
	gpsi = cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
	                                        "gpsi");
	if(gpsi) {
		if(!cJSON_IsString(gpsi) &&
		   !cJSON_IsNull(gpsi))
		{
			ogs_error(
				"OpenAPI_location_data_ext_g_parseFromJSON() failed [gpsi]");
			goto end;
		}
	}

	supi = cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
	                                        "supi");
	if(supi) {
		if(!cJSON_IsString(supi) &&
		   !cJSON_IsNull(supi))
		{
			ogs_error(
				"OpenAPI_location_data_ext_g_parseFromJSON() failed [supi]");
			goto end;
		}
	}

	location_estimate =
		cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
		                                 "locationEstimate");
	if(location_estimate) {
		location_estimate_local_nonprim =
			OpenAPI_geographic_area_parseFromJSON(
				location_estimate);
		if(!location_estimate_local_nonprim) {
			ogs_error(
				"OpenAPI_geographic_area_parseFromJSON failed [location_estimate]");
			goto end;
		}
	}

	civic_address =
		cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
		                                 "civicAddress");
	if(civic_address) {
		civic_address_local_nonprim =
			OpenAPI_civic_address_parseFromJSON(civic_address);
		if(!civic_address_local_nonprim) {
			ogs_error(
				"OpenAPI_civic_address_parseFromJSON failed [civic_address]");
			goto end;
		}
	}

	local_location_estimate =
		cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
		                                 "localLocationEstimate");
	if(local_location_estimate) {
		local_location_estimate_local_nonprim =
			OpenAPI_local_area_parseFromJSON(
				local_location_estimate);
		if(!local_location_estimate_local_nonprim) {
			ogs_error(
				"OpenAPI_local_area_parseFromJSON failed [local_location_estimate]");
			goto end;
		}
	}

	age_of_location_estimate =
		cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
		                                 "ageOfLocationEstimate");
	if(age_of_location_estimate) {
		if(!cJSON_IsNumber(age_of_location_estimate)) {
			ogs_error(
				"OpenAPI_location_data_ext_g_parseFromJSON() failed [age_of_location_estimate]");
			goto end;
		}
	}

	timestamp_of_location_estimate =
		cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
		                                 "timestampOfLocationEstimate");
	if(timestamp_of_location_estimate) {
		if(!cJSON_IsString(timestamp_of_location_estimate) &&
		   !cJSON_IsNull(timestamp_of_location_estimate))
		{
			ogs_error(
				"OpenAPI_location_data_ext_g_parseFromJSON() failed [timestamp_of_location_estimate]");
			goto end;
		}
	}

	positioning_data_list =
		cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
		                                 "positioningDataList");
	if(positioning_data_list) {
		cJSON *positioning_data_list_local = NULL;
		if(!cJSON_IsArray(positioning_data_list)) {
			ogs_error(
				"OpenAPI_location_data_ext_g_parseFromJSON() failed [positioning_data_list]");
			goto end;
		}

		positioning_data_listList = OpenAPI_list_create();

		cJSON_ArrayForEach(positioning_data_list_local,
		                   positioning_data_list) {
			if(!cJSON_IsObject(positioning_data_list_local)) {
				ogs_error(
					"OpenAPI_location_data_ext_g_parseFromJSON() failed [positioning_data_list]");
				goto end;
			}
			OpenAPI_positioning_method_and_usage_t *
			        positioning_data_listItem =
				OpenAPI_positioning_method_and_usage_parseFromJSON
				        (positioning_data_list_local);
			if(!positioning_data_listItem) {
				ogs_error("No positioning_data_listItem");
				goto end;
			}
			OpenAPI_list_add(positioning_data_listList,
			                 positioning_data_listItem);
		}
	}

	gnss_positioning_data_list =
		cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
		                                 "gnssPositioningDataList");
	if(gnss_positioning_data_list) {
		cJSON *gnss_positioning_data_list_local = NULL;
		if(!cJSON_IsArray(gnss_positioning_data_list)) {
			ogs_error(
				"OpenAPI_location_data_ext_g_parseFromJSON() failed [gnss_positioning_data_list]");
			goto end;
		}

		gnss_positioning_data_listList = OpenAPI_list_create();

		cJSON_ArrayForEach(gnss_positioning_data_list_local,
		                   gnss_positioning_data_list) {
			if(!cJSON_IsObject(gnss_positioning_data_list_local)) {
				ogs_error(
					"OpenAPI_location_data_ext_g_parseFromJSON() failed [gnss_positioning_data_list]");
				goto end;
			}
			OpenAPI_gnss_positioning_method_and_usage_t *
			        gnss_positioning_data_listItem =
				OpenAPI_gnss_positioning_method_and_usage_parseFromJSON
				        (gnss_positioning_data_list_local);
			if(!gnss_positioning_data_listItem) {
				ogs_error("No gnss_positioning_data_listItem");
				goto end;
			}
			OpenAPI_list_add(gnss_positioning_data_listList,
			                 gnss_positioning_data_listItem);
		}
	}

	accuracy_fulfilment_indicator =
		cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
		                                 "accuracyFulfilmentIndicator");
	if(accuracy_fulfilment_indicator) {
		if(!cJSON_IsString(accuracy_fulfilment_indicator)) {
			ogs_error(
				"OpenAPI_location_data_ext_g_parseFromJSON() failed [accuracy_fulfilment_indicator]");
			goto end;
		}
		accuracy_fulfilment_indicatorVariable =
			OpenAPI_accuracy_fulfilment_indicator_FromString(
				accuracy_fulfilment_indicator->valuestring);
	}

	ue_velocity = cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
	                                               "ueVelocity");
	if(ue_velocity) {
		ue_velocity_local_nonprim =
			OpenAPI_velocity_estimate_parseFromJSON(ue_velocity);
		if(!ue_velocity_local_nonprim) {
			ogs_error(
				"OpenAPI_velocity_estimate_parseFromJSON failed [ue_velocity]");
			goto end;
		}
	}

	ldr_reference =
		cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
		                                 "ldrReference");
	if(ldr_reference) {
		if(!cJSON_IsString(ldr_reference) &&
		   !cJSON_IsNull(ldr_reference))
		{
			ogs_error(
				"OpenAPI_location_data_ext_g_parseFromJSON() failed [ldr_reference]");
			goto end;
		}
	}

	altitude = cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
	                                            "altitude");
	if(altitude) {
		if(!cJSON_IsNumber(altitude)) {
			ogs_error(
				"OpenAPI_location_data_ext_g_parseFromJSON() failed [altitude]");
			goto end;
		}
	}

	serving_lmf_identification =
		cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
		                                 "servingLMFIdentification");
	if(serving_lmf_identification) {
		if(!cJSON_IsString(serving_lmf_identification) &&
		   !cJSON_IsNull(serving_lmf_identification))
		{
			ogs_error(
				"OpenAPI_location_data_ext_g_parseFromJSON() failed [serving_lmf_identification]");
			goto end;
		}
	}

	location_privacy_ver_result =
		cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
		                                 "locationPrivacyVerResult");
	if(location_privacy_ver_result) {
		location_privacy_ver_result_local_nonprim =
			OpenAPI_location_privacy_ver_result_parseFromJSON(
				location_privacy_ver_result);
		if(!location_privacy_ver_result_local_nonprim) {
			ogs_error(
				"OpenAPI_location_privacy_ver_result_parseFromJSON failed [location_privacy_ver_result]");
			goto end;
		}
	}

	success_type = cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
	                                                "successType");
	if(success_type) {
		if(!cJSON_IsString(success_type)) {
			ogs_error(
				"OpenAPI_location_data_ext_g_parseFromJSON() failed [success_type]");
			goto end;
		}
		success_typeVariable =
			OpenAPI_success_type_FromString(
				success_type->valuestring);
	}

	achieved_qos = cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
	                                                "achievedQos");
	if(achieved_qos) {
		achieved_qos_local_nonprim =
			OpenAPI_minor_location_qo_s_parseFromJSON(achieved_qos);
		if(!achieved_qos_local_nonprim) {
			ogs_error(
				"OpenAPI_minor_location_qo_s_parseFromJSON failed [achieved_qos]");
			goto end;
		}
	}

	direct_report_ind =
		cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
		                                 "directReportInd");
	if(direct_report_ind) {
		if(!cJSON_IsBool(direct_report_ind)) {
			ogs_error(
				"OpenAPI_location_data_ext_g_parseFromJSON() failed [direct_report_ind]");
			goto end;
		}
	}

	accepted_periodic_event_info =
		cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
		                                 "acceptedPeriodicEventInfo");
	if(accepted_periodic_event_info) {
		accepted_periodic_event_info_local_nonprim =
			OpenAPI_periodic_event_info_parseFromJSON(
				accepted_periodic_event_info);
		if(!accepted_periodic_event_info_local_nonprim) {
			ogs_error(
				"OpenAPI_periodic_event_info_parseFromJSON failed [accepted_periodic_event_info]");
			goto end;
		}
	}

	ha_gnss_metrics =
		cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
		                                 "haGnssMetrics");
	if(ha_gnss_metrics) {
		ha_gnss_metrics_local_nonprim =
			OpenAPI_high_accuracy_gnss_metrics_parseFromJSON(
				ha_gnss_metrics);
		if(!ha_gnss_metrics_local_nonprim) {
			ogs_error(
				"OpenAPI_high_accuracy_gnss_metrics_parseFromJSON failed [ha_gnss_metrics]");
			goto end;
		}
	}

	los_nlos_measure_ind =
		cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
		                                 "losNlosMeasureInd");
	if(los_nlos_measure_ind) {
		if(!cJSON_IsString(los_nlos_measure_ind)) {
			ogs_error(
				"OpenAPI_location_data_ext_g_parseFromJSON() failed [los_nlos_measure_ind]");
			goto end;
		}
		los_nlos_measure_indVariable =
			OpenAPI_los_nlos_measure_ind_FromString(
				los_nlos_measure_ind->valuestring);
	}

	indoor_outdoor_ind =
		cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
		                                 "indoorOutdoorInd");
	if(indoor_outdoor_ind) {
		if(!cJSON_IsString(indoor_outdoor_ind)) {
			ogs_error(
				"OpenAPI_location_data_ext_g_parseFromJSON() failed [indoor_outdoor_ind]");
			goto end;
		}
		indoor_outdoor_indVariable =
			OpenAPI_indoor_outdoor_ind_FromString(
				indoor_outdoor_ind->valuestring);
	}

	related_applicationlayer_id =
		cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
		                                 "relatedApplicationlayerId");
	if(related_applicationlayer_id) {
		if(!cJSON_IsString(related_applicationlayer_id) &&
		   !cJSON_IsNull(related_applicationlayer_id))
		{
			ogs_error(
				"OpenAPI_location_data_ext_g_parseFromJSON() failed [related_applicationlayer_id]");
			goto end;
		}
	}

	distance_direction =
		cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
		                                 "distanceDirection");
	if(distance_direction) {
		distance_direction_local_nonprim =
			OpenAPI_range_direction_parseFromJSON(
				distance_direction);
		if(!distance_direction_local_nonprim) {
			ogs_error(
				"OpenAPI_range_direction_parseFromJSON failed [distance_direction]");
			goto end;
		}
	}

	_2d_relative_location =
		cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
		                                 "2dRelativeLocation");
	if(_2d_relative_location) {
		_2d_relative_location_local_nonprim =
			OpenAPI_model_2_d_relative_location_parseFromJSON(
				_2d_relative_location);
		if(!_2d_relative_location_local_nonprim) {
			ogs_error(
				"OpenAPI_model_2_d_relative_location_parseFromJSON failed [_2d_relative_location]");
			goto end;
		}
	}

	_3d_relative_location =
		cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
		                                 "3dRelativeLocation");
	if(_3d_relative_location) {
		_3d_relative_location_local_nonprim =
			OpenAPI_model_3_d_relative_location_parseFromJSON(
				_3d_relative_location);
		if(!_3d_relative_location_local_nonprim) {
			ogs_error(
				"OpenAPI_model_3_d_relative_location_parseFromJSON failed [_3d_relative_location]");
			goto end;
		}
	}

	relative_velocity =
		cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
		                                 "relativeVelocity");
	if(relative_velocity) {
		relative_velocity_local_nonprim =
			OpenAPI_velocity_estimate_parseFromJSON(
				relative_velocity);
		if(!relative_velocity_local_nonprim) {
			ogs_error(
				"OpenAPI_velocity_estimate_parseFromJSON failed [relative_velocity]");
			goto end;
		}
	}

	integrity_result =
		cJSON_GetObjectItemCaseSensitive(location_data_ext_gJSON,
		                                 "integrityResult");
	if(integrity_result) {
		integrity_result_local_nonprim =
			OpenAPI_integrity_result_g_parseFromJSON(
				integrity_result);
		if(!integrity_result_local_nonprim) {
			ogs_error(
				"OpenAPI_integrity_result_g_parseFromJSON failed [integrity_result]");
			goto end;
		}
	}

	location_data_ext_g_local_var = OpenAPI_location_data_ext_g_create(
		gpsi &&
		!cJSON_IsNull(gpsi) ? ogs_strdup(gpsi->valuestring) : NULL,
		supi &&
		!cJSON_IsNull(supi) ? ogs_strdup(supi->valuestring) : NULL,
		location_estimate ? location_estimate_local_nonprim : NULL,
		civic_address ? civic_address_local_nonprim : NULL,
		local_location_estimate ?
		local_location_estimate_local_nonprim : NULL,
		age_of_location_estimate ? true : false,
		age_of_location_estimate ?
		age_of_location_estimate->valuedouble : 0,
		timestamp_of_location_estimate &&
		!cJSON_IsNull(timestamp_of_location_estimate) ?
		ogs_strdup(timestamp_of_location_estimate->valuestring) : NULL,
		positioning_data_list ? positioning_data_listList : NULL,
		gnss_positioning_data_list ? gnss_positioning_data_listList :
		NULL,
		accuracy_fulfilment_indicator ?
		accuracy_fulfilment_indicatorVariable : 0,
		ue_velocity ? ue_velocity_local_nonprim : NULL,
		ldr_reference &&
		!cJSON_IsNull(ldr_reference) ?
		ogs_strdup(ldr_reference->valuestring) : NULL,
		altitude ? true : false,
		altitude ? altitude->valuedouble : 0,
		serving_lmf_identification &&
		!cJSON_IsNull(serving_lmf_identification) ?
		ogs_strdup(serving_lmf_identification->valuestring) : NULL,
		location_privacy_ver_result ?
		location_privacy_ver_result_local_nonprim : NULL,
		success_type ? success_typeVariable : 0,
		achieved_qos ? achieved_qos_local_nonprim : NULL,
		direct_report_ind ? true : false,
		direct_report_ind ? direct_report_ind->valueint : 0,
		accepted_periodic_event_info ?
		accepted_periodic_event_info_local_nonprim : NULL,
		ha_gnss_metrics ? ha_gnss_metrics_local_nonprim : NULL,
		los_nlos_measure_ind ? los_nlos_measure_indVariable : 0,
		indoor_outdoor_ind ? indoor_outdoor_indVariable : 0,
		related_applicationlayer_id &&
		!cJSON_IsNull(related_applicationlayer_id) ?
		ogs_strdup(related_applicationlayer_id->valuestring) : NULL,
		distance_direction ? distance_direction_local_nonprim : NULL,
		_2d_relative_location ? _2d_relative_location_local_nonprim :
		NULL,
		_3d_relative_location ? _3d_relative_location_local_nonprim :
		NULL,
		relative_velocity ? relative_velocity_local_nonprim : NULL,
		integrity_result ? integrity_result_local_nonprim : NULL
		);

	return location_data_ext_g_local_var;
end:
	if(location_estimate_local_nonprim) {
		OpenAPI_geographic_area_free(location_estimate_local_nonprim);
		location_estimate_local_nonprim = NULL;
	}
	if(civic_address_local_nonprim) {
		OpenAPI_civic_address_free(civic_address_local_nonprim);
		civic_address_local_nonprim = NULL;
	}
	if(local_location_estimate_local_nonprim) {
		OpenAPI_local_area_free(local_location_estimate_local_nonprim);
		local_location_estimate_local_nonprim = NULL;
	}
	if(positioning_data_listList) {
		OpenAPI_list_for_each(positioning_data_listList, node) {
			OpenAPI_positioning_method_and_usage_free(node->data);
		}
		OpenAPI_list_free(positioning_data_listList);
		positioning_data_listList = NULL;
	}
	if(gnss_positioning_data_listList) {
		OpenAPI_list_for_each(gnss_positioning_data_listList, node) {
			OpenAPI_gnss_positioning_method_and_usage_free(
				node->data);
		}
		OpenAPI_list_free(gnss_positioning_data_listList);
		gnss_positioning_data_listList = NULL;
	}
	if(ue_velocity_local_nonprim) {
		OpenAPI_velocity_estimate_free(ue_velocity_local_nonprim);
		ue_velocity_local_nonprim = NULL;
	}
	if(location_privacy_ver_result_local_nonprim) {
		OpenAPI_location_privacy_ver_result_free(
			location_privacy_ver_result_local_nonprim);
		location_privacy_ver_result_local_nonprim = NULL;
	}
	if(achieved_qos_local_nonprim) {
		OpenAPI_minor_location_qo_s_free(achieved_qos_local_nonprim);
		achieved_qos_local_nonprim = NULL;
	}
	if(accepted_periodic_event_info_local_nonprim) {
		OpenAPI_periodic_event_info_free(
			accepted_periodic_event_info_local_nonprim);
		accepted_periodic_event_info_local_nonprim = NULL;
	}
	if(ha_gnss_metrics_local_nonprim) {
		OpenAPI_high_accuracy_gnss_metrics_free(
			ha_gnss_metrics_local_nonprim);
		ha_gnss_metrics_local_nonprim = NULL;
	}
	if(distance_direction_local_nonprim) {
		OpenAPI_range_direction_free(distance_direction_local_nonprim);
		distance_direction_local_nonprim = NULL;
	}
	if(_2d_relative_location_local_nonprim) {
		OpenAPI_model_2_d_relative_location_free(
			_2d_relative_location_local_nonprim);
		_2d_relative_location_local_nonprim = NULL;
	}
	if(_3d_relative_location_local_nonprim) {
		OpenAPI_model_3_d_relative_location_free(
			_3d_relative_location_local_nonprim);
		_3d_relative_location_local_nonprim = NULL;
	}
	if(relative_velocity_local_nonprim) {
		OpenAPI_velocity_estimate_free(relative_velocity_local_nonprim);
		relative_velocity_local_nonprim = NULL;
	}
	if(integrity_result_local_nonprim) {
		OpenAPI_integrity_result_g_free(integrity_result_local_nonprim);
		integrity_result_local_nonprim = NULL;
	}
	return NULL;
}

OpenAPI_location_data_ext_g_t *OpenAPI_location_data_ext_g_copy(
	OpenAPI_location_data_ext_g_t	*dst,
	OpenAPI_location_data_ext_g_t	*src) {
	cJSON *item = NULL;
	char *content = NULL;

	ogs_assert(src);
	item = OpenAPI_location_data_ext_g_convertToJSON(src);
	if(!item) {
		ogs_error("OpenAPI_location_data_ext_g_convertToJSON() failed");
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

	OpenAPI_location_data_ext_g_free(dst);
	dst = OpenAPI_location_data_ext_g_parseFromJSON(item);
	cJSON_Delete(item);

	return dst;
}
