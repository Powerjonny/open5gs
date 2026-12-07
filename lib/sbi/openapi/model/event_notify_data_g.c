#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "event_notify_data_g.h"

char *OpenAPI_nrppa_periodic_indevent_notify_data_g_ToString(
	OpenAPI_event_notify_data_g_nrppa_periodic_ind_e nrppa_periodic_ind) {
	const char *nrppa_periodic_indArray[] = { "NULL", "true" };
	size_t sizeofArray = sizeof(nrppa_periodic_indArray) /
	                     sizeof(nrppa_periodic_indArray[0]);
	if(nrppa_periodic_ind < sizeofArray) {
		return (char *) nrppa_periodic_indArray[nrppa_periodic_ind];
	} else {
		return (char *) "Unknown";
	}
}

OpenAPI_event_notify_data_g_nrppa_periodic_ind_e
OpenAPI_nrppa_periodic_indevent_notify_data_g_FromString(
	char *nrppa_periodic_ind) {
	int stringToReturn = 0;
	const char *nrppa_periodic_indArray[] = { "NULL", "true" };
	size_t sizeofArray = sizeof(nrppa_periodic_indArray) /
	                     sizeof(nrppa_periodic_indArray[0]);
	while(stringToReturn < sizeofArray) {
		if(strcmp(nrppa_periodic_ind,
		          nrppa_periodic_indArray[stringToReturn]) == 0)
		{
			return stringToReturn;
		}
		stringToReturn++;
	}
	return 0;
}
OpenAPI_event_notify_data_g_t *OpenAPI_event_notify_data_g_create(char	*gpsi,
                                                                  char	*supi,
                                                                  char *
                                                                  ldr_reference,
                                                                  OpenAPI_event_notify_data_type_e
                                                                  event_notify_data_type,
                                                                  OpenAPI_geographic_area_t
                                                                  *
                                                                  location_estimate,
                                                                  OpenAPI_civic_address_t
                                                                  *
                                                                        civic_address,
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
                                                                  char	*
                                                                        lmf_identification,
                                                                  char	*amf_id,
                                                                  OpenAPI_termination_cause_e
                                                                  termination_cause,
                                                                  OpenAPI_velocity_estimate_t
                                                                  *
                                                                  velocity_estimate,
                                                                  bool
                                                                  is_altitude,
                                                                  double
                                                                  altitude,
                                                                  char *
                                                                  target_node,
                                                                  OpenAPI_accuracy_fulfilment_indicator_e
                                                                  accuracy_fulfilment_indicator,
                                                                  OpenAPI_failure_cause_g_e
                                                                  failure_cause,
                                                                  OpenAPI_minor_location_qo_s_t
                                                                  *
                                                                        achieved_qos,
                                                                  OpenAPI_high_accuracy_gnss_metrics_t
                                                                  *
                                                                        ha_gnss_metrics,
                                                                  OpenAPI_los_nlos_measure_ind_e
                                                                  los_nlos_measure_ind,
                                                                  bool
                                                                  is_up_loc_rep_stat_af,
                                                                  int
                                                                  up_loc_rep_stat_af,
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
                                                                  integrity_result,
                                                                  OpenAPI_event_notify_data_g_nrppa_periodic_ind_e
                                                                  nrppa_periodic_ind)
{
	OpenAPI_event_notify_data_g_t *event_notify_data_g_local_var =
		ogs_malloc(sizeof(OpenAPI_event_notify_data_g_t));
	ogs_assert(event_notify_data_g_local_var);

	event_notify_data_g_local_var->gpsi = gpsi;
	event_notify_data_g_local_var->supi = supi;
	event_notify_data_g_local_var->ldr_reference = ldr_reference;
	event_notify_data_g_local_var->event_notify_data_type =
		event_notify_data_type;
	event_notify_data_g_local_var->location_estimate = location_estimate;
	event_notify_data_g_local_var->civic_address = civic_address;
	event_notify_data_g_local_var->local_location_estimate =
		local_location_estimate;
	event_notify_data_g_local_var->is_age_of_location_estimate =
		is_age_of_location_estimate;
	event_notify_data_g_local_var->age_of_location_estimate =
		age_of_location_estimate;
	event_notify_data_g_local_var->timestamp_of_location_estimate =
		timestamp_of_location_estimate;
	event_notify_data_g_local_var->positioning_data_list =
		positioning_data_list;
	event_notify_data_g_local_var->gnss_positioning_data_list =
		gnss_positioning_data_list;
	event_notify_data_g_local_var->lmf_identification = lmf_identification;
	event_notify_data_g_local_var->amf_id = amf_id;
	event_notify_data_g_local_var->termination_cause = termination_cause;
	event_notify_data_g_local_var->velocity_estimate = velocity_estimate;
	event_notify_data_g_local_var->is_altitude = is_altitude;
	event_notify_data_g_local_var->altitude = altitude;
	event_notify_data_g_local_var->target_node = target_node;
	event_notify_data_g_local_var->accuracy_fulfilment_indicator =
		accuracy_fulfilment_indicator;
	event_notify_data_g_local_var->failure_cause = failure_cause;
	event_notify_data_g_local_var->achieved_qos = achieved_qos;
	event_notify_data_g_local_var->ha_gnss_metrics = ha_gnss_metrics;
	event_notify_data_g_local_var->los_nlos_measure_ind =
		los_nlos_measure_ind;
	event_notify_data_g_local_var->is_up_loc_rep_stat_af =
		is_up_loc_rep_stat_af;
	event_notify_data_g_local_var->up_loc_rep_stat_af = up_loc_rep_stat_af;
	event_notify_data_g_local_var->indoor_outdoor_ind = indoor_outdoor_ind;
	event_notify_data_g_local_var->related_applicationlayer_id =
		related_applicationlayer_id;
	event_notify_data_g_local_var->distance_direction = distance_direction;
	event_notify_data_g_local_var->_2d_relative_location =
		_2d_relative_location;
	event_notify_data_g_local_var->_3d_relative_location =
		_3d_relative_location;
	event_notify_data_g_local_var->relative_velocity = relative_velocity;
	event_notify_data_g_local_var->integrity_result = integrity_result;
	event_notify_data_g_local_var->nrppa_periodic_ind = nrppa_periodic_ind;

	return event_notify_data_g_local_var;
}

void OpenAPI_event_notify_data_g_free(
	OpenAPI_event_notify_data_g_t *event_notify_data_g) {
	OpenAPI_lnode_t *node = NULL;

	if(NULL == event_notify_data_g) {
		return;
	}
	if(event_notify_data_g->gpsi) {
		ogs_free(event_notify_data_g->gpsi);
		event_notify_data_g->gpsi = NULL;
	}
	if(event_notify_data_g->supi) {
		ogs_free(event_notify_data_g->supi);
		event_notify_data_g->supi = NULL;
	}
	if(event_notify_data_g->ldr_reference) {
		ogs_free(event_notify_data_g->ldr_reference);
		event_notify_data_g->ldr_reference = NULL;
	}
	if(event_notify_data_g->location_estimate) {
		OpenAPI_geographic_area_free(
			event_notify_data_g->location_estimate);
		event_notify_data_g->location_estimate = NULL;
	}
	if(event_notify_data_g->civic_address) {
		OpenAPI_civic_address_free(event_notify_data_g->civic_address);
		event_notify_data_g->civic_address = NULL;
	}
	if(event_notify_data_g->local_location_estimate) {
		OpenAPI_local_area_free(
			event_notify_data_g->local_location_estimate);
		event_notify_data_g->local_location_estimate = NULL;
	}
	if(event_notify_data_g->timestamp_of_location_estimate) {
		ogs_free(event_notify_data_g->timestamp_of_location_estimate);
		event_notify_data_g->timestamp_of_location_estimate = NULL;
	}
	if(event_notify_data_g->positioning_data_list) {
		OpenAPI_list_for_each(
			event_notify_data_g->positioning_data_list, node) {
			OpenAPI_positioning_method_and_usage_free(node->data);
		}
		OpenAPI_list_free(event_notify_data_g->positioning_data_list);
		event_notify_data_g->positioning_data_list = NULL;
	}
	if(event_notify_data_g->gnss_positioning_data_list) {
		OpenAPI_list_for_each(
			event_notify_data_g->gnss_positioning_data_list, node) {
			OpenAPI_gnss_positioning_method_and_usage_free(
				node->data);
		}
		OpenAPI_list_free(
			event_notify_data_g->gnss_positioning_data_list);
		event_notify_data_g->gnss_positioning_data_list = NULL;
	}
	if(event_notify_data_g->lmf_identification) {
		ogs_free(event_notify_data_g->lmf_identification);
		event_notify_data_g->lmf_identification = NULL;
	}
	if(event_notify_data_g->amf_id) {
		ogs_free(event_notify_data_g->amf_id);
		event_notify_data_g->amf_id = NULL;
	}
	if(event_notify_data_g->velocity_estimate) {
		OpenAPI_velocity_estimate_free(
			event_notify_data_g->velocity_estimate);
		event_notify_data_g->velocity_estimate = NULL;
	}
	if(event_notify_data_g->target_node) {
		ogs_free(event_notify_data_g->target_node);
		event_notify_data_g->target_node = NULL;
	}
	if(event_notify_data_g->achieved_qos) {
		OpenAPI_minor_location_qo_s_free(
			event_notify_data_g->achieved_qos);
		event_notify_data_g->achieved_qos = NULL;
	}
	if(event_notify_data_g->ha_gnss_metrics) {
		OpenAPI_high_accuracy_gnss_metrics_free(
			event_notify_data_g->ha_gnss_metrics);
		event_notify_data_g->ha_gnss_metrics = NULL;
	}
	if(event_notify_data_g->related_applicationlayer_id) {
		ogs_free(event_notify_data_g->related_applicationlayer_id);
		event_notify_data_g->related_applicationlayer_id = NULL;
	}
	if(event_notify_data_g->distance_direction) {
		OpenAPI_range_direction_free(
			event_notify_data_g->distance_direction);
		event_notify_data_g->distance_direction = NULL;
	}
	if(event_notify_data_g->_2d_relative_location) {
		OpenAPI_model_2_d_relative_location_free(
			event_notify_data_g->_2d_relative_location);
		event_notify_data_g->_2d_relative_location = NULL;
	}
	if(event_notify_data_g->_3d_relative_location) {
		OpenAPI_model_3_d_relative_location_free(
			event_notify_data_g->_3d_relative_location);
		event_notify_data_g->_3d_relative_location = NULL;
	}
	if(event_notify_data_g->relative_velocity) {
		OpenAPI_velocity_estimate_free(
			event_notify_data_g->relative_velocity);
		event_notify_data_g->relative_velocity = NULL;
	}
	if(event_notify_data_g->integrity_result) {
		OpenAPI_integrity_result_g_free(
			event_notify_data_g->integrity_result);
		event_notify_data_g->integrity_result = NULL;
	}
	ogs_free(event_notify_data_g);
}

cJSON *OpenAPI_event_notify_data_g_convertToJSON(
	OpenAPI_event_notify_data_g_t *event_notify_data_g) {
	cJSON *item = NULL;
	OpenAPI_lnode_t *node = NULL;

	if(event_notify_data_g == NULL) {
		ogs_error(
			"OpenAPI_event_notify_data_g_convertToJSON() failed [EventNotifyDataG]");
		return NULL;
	}

	item = cJSON_CreateObject();
	if(event_notify_data_g->gpsi) {
		if(cJSON_AddStringToObject(item, "gpsi",
		                           event_notify_data_g->gpsi) == NULL)
		{
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [gpsi]");
			goto end;
		}
	}

	if(event_notify_data_g->supi) {
		if(cJSON_AddStringToObject(item, "supi",
		                           event_notify_data_g->supi) == NULL)
		{
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [supi]");
			goto end;
		}
	}

	if(!event_notify_data_g->ldr_reference) {
		ogs_error(
			"OpenAPI_event_notify_data_g_convertToJSON() failed [ldr_reference]");
		return NULL;
	}
	if(cJSON_AddStringToObject(item, "ldrReference",
	                           event_notify_data_g->ldr_reference) == NULL)
	{
		ogs_error(
			"OpenAPI_event_notify_data_g_convertToJSON() failed [ldr_reference]");
		goto end;
	}

	if(event_notify_data_g->event_notify_data_type ==
	   OpenAPI_event_notify_data_type_NULL)
	{
		ogs_error(
			"OpenAPI_event_notify_data_g_convertToJSON() failed [event_notify_data_type]");
		return NULL;
	}
	if(cJSON_AddStringToObject(item, "eventNotifyDataType",
	                           OpenAPI_event_notify_data_type_ToString(
					   event_notify_data_g->
					   event_notify_data_type)) == NULL)
	{
		ogs_error(
			"OpenAPI_event_notify_data_g_convertToJSON() failed [event_notify_data_type]");
		goto end;
	}

	if(event_notify_data_g->location_estimate) {
		cJSON *location_estimate_local_JSON =
			OpenAPI_geographic_area_convertToJSON(
				event_notify_data_g->location_estimate);
		if(location_estimate_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [location_estimate]");
			goto end;
		}
		cJSON_AddItemToObject(item, "locationEstimate",
		                      location_estimate_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [location_estimate]");
			goto end;
		}
	}

	if(event_notify_data_g->civic_address) {
		cJSON *civic_address_local_JSON =
			OpenAPI_civic_address_convertToJSON(
				event_notify_data_g->civic_address);
		if(civic_address_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [civic_address]");
			goto end;
		}
		cJSON_AddItemToObject(item, "civicAddress",
		                      civic_address_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [civic_address]");
			goto end;
		}
	}

	if(event_notify_data_g->local_location_estimate) {
		cJSON *local_location_estimate_local_JSON =
			OpenAPI_local_area_convertToJSON(
				event_notify_data_g->local_location_estimate);
		if(local_location_estimate_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [local_location_estimate]");
			goto end;
		}
		cJSON_AddItemToObject(item, "localLocationEstimate",
		                      local_location_estimate_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [local_location_estimate]");
			goto end;
		}
	}

	if(event_notify_data_g->is_age_of_location_estimate) {
		if(cJSON_AddNumberToObject(item, "ageOfLocationEstimate",
		                           event_notify_data_g->
		                           age_of_location_estimate) == NULL)
		{
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [age_of_location_estimate]");
			goto end;
		}
	}

	if(event_notify_data_g->timestamp_of_location_estimate) {
		if(cJSON_AddStringToObject(item, "timestampOfLocationEstimate",
		                           event_notify_data_g->
		                           timestamp_of_location_estimate) ==
		   NULL)
		{
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [timestamp_of_location_estimate]");
			goto end;
		}
	}

	if(event_notify_data_g->positioning_data_list) {
		cJSON *positioning_data_listList = cJSON_AddArrayToObject(item,
		                                                          "positioningDataList");
		if(positioning_data_listList == NULL) {
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [positioning_data_list]");
			goto end;
		}
		OpenAPI_list_for_each(
			event_notify_data_g->positioning_data_list, node) {
			cJSON *itemLocal =
				OpenAPI_positioning_method_and_usage_convertToJSON
				        (node->data);
			if(itemLocal == NULL) {
				ogs_error(
					"OpenAPI_event_notify_data_g_convertToJSON() failed [positioning_data_list]");
				goto end;
			}
			cJSON_AddItemToArray(positioning_data_listList,
			                     itemLocal);
		}
	}

	if(event_notify_data_g->gnss_positioning_data_list) {
		cJSON *gnss_positioning_data_listList =
			cJSON_AddArrayToObject(item, "gnssPositioningDataList");
		if(gnss_positioning_data_listList == NULL) {
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [gnss_positioning_data_list]");
			goto end;
		}
		OpenAPI_list_for_each(
			event_notify_data_g->gnss_positioning_data_list, node) {
			cJSON *itemLocal =
				OpenAPI_gnss_positioning_method_and_usage_convertToJSON
				        (node->data);
			if(itemLocal == NULL) {
				ogs_error(
					"OpenAPI_event_notify_data_g_convertToJSON() failed [gnss_positioning_data_list]");
				goto end;
			}
			cJSON_AddItemToArray(gnss_positioning_data_listList,
			                     itemLocal);
		}
	}

	if(event_notify_data_g->lmf_identification) {
		if(cJSON_AddStringToObject(item, "lmfIdentification",
		                           event_notify_data_g->
		                           lmf_identification) == NULL)
		{
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [lmf_identification]");
			goto end;
		}
	}

	if(event_notify_data_g->amf_id) {
		if(cJSON_AddStringToObject(item, "amfId",
		                           event_notify_data_g->amf_id) == NULL)
		{
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [amf_id]");
			goto end;
		}
	}

	if(event_notify_data_g->termination_cause !=
	   OpenAPI_termination_cause_NULL)
	{
		if(cJSON_AddStringToObject(item, "terminationCause",
		                           OpenAPI_termination_cause_ToString(
						   event_notify_data_g->
						   termination_cause)) == NULL)
		{
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [termination_cause]");
			goto end;
		}
	}

	if(event_notify_data_g->velocity_estimate) {
		cJSON *velocity_estimate_local_JSON =
			OpenAPI_velocity_estimate_convertToJSON(
				event_notify_data_g->velocity_estimate);
		if(velocity_estimate_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [velocity_estimate]");
			goto end;
		}
		cJSON_AddItemToObject(item, "velocityEstimate",
		                      velocity_estimate_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [velocity_estimate]");
			goto end;
		}
	}

	if(event_notify_data_g->is_altitude) {
		if(cJSON_AddNumberToObject(item, "altitude",
		                           event_notify_data_g->altitude) ==
		   NULL)
		{
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [altitude]");
			goto end;
		}
	}

	if(event_notify_data_g->target_node) {
		if(cJSON_AddStringToObject(item, "targetNode",
		                           event_notify_data_g->target_node) ==
		   NULL)
		{
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [target_node]");
			goto end;
		}
	}

	if(event_notify_data_g->accuracy_fulfilment_indicator !=
	   OpenAPI_accuracy_fulfilment_indicator_NULL)
	{
		if(cJSON_AddStringToObject(item, "accuracyFulfilmentIndicator",
		                           OpenAPI_accuracy_fulfilment_indicator_ToString
		                                   (event_notify_data_g->
		                                   accuracy_fulfilment_indicator))
		   == NULL)
		{
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [accuracy_fulfilment_indicator]");
			goto end;
		}
	}

	if(event_notify_data_g->failure_cause != OpenAPI_failure_cause_g_NULL) {
		if(cJSON_AddStringToObject(item, "failureCause",
		                           OpenAPI_failure_cause_g_ToString(
						   event_notify_data_g->
						   failure_cause)) == NULL)
		{
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [failure_cause]");
			goto end;
		}
	}

	if(event_notify_data_g->achieved_qos) {
		cJSON *achieved_qos_local_JSON =
			OpenAPI_minor_location_qo_s_convertToJSON(
				event_notify_data_g->achieved_qos);
		if(achieved_qos_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [achieved_qos]");
			goto end;
		}
		cJSON_AddItemToObject(item, "achievedQos",
		                      achieved_qos_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [achieved_qos]");
			goto end;
		}
	}

	if(event_notify_data_g->ha_gnss_metrics) {
		cJSON *ha_gnss_metrics_local_JSON =
			OpenAPI_high_accuracy_gnss_metrics_convertToJSON(
				event_notify_data_g->ha_gnss_metrics);
		if(ha_gnss_metrics_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [ha_gnss_metrics]");
			goto end;
		}
		cJSON_AddItemToObject(item, "haGnssMetrics",
		                      ha_gnss_metrics_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [ha_gnss_metrics]");
			goto end;
		}
	}

	if(event_notify_data_g->los_nlos_measure_ind !=
	   OpenAPI_los_nlos_measure_ind_NULL)
	{
		if(cJSON_AddStringToObject(item, "losNlosMeasureInd",
		                           OpenAPI_los_nlos_measure_ind_ToString
		                                   (event_notify_data_g->
		                                   los_nlos_measure_ind)) ==
		   NULL)
		{
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [los_nlos_measure_ind]");
			goto end;
		}
	}

	if(event_notify_data_g->is_up_loc_rep_stat_af) {
		if(cJSON_AddNumberToObject(item, "upLocRepStatAf",
		                           event_notify_data_g->
		                           up_loc_rep_stat_af) == NULL)
		{
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [up_loc_rep_stat_af]");
			goto end;
		}
	}

	if(event_notify_data_g->indoor_outdoor_ind !=
	   OpenAPI_indoor_outdoor_ind_NULL)
	{
		if(cJSON_AddStringToObject(item, "indoorOutdoorInd",
		                           OpenAPI_indoor_outdoor_ind_ToString(
						   event_notify_data_g->
						   indoor_outdoor_ind)) == NULL)
		{
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [indoor_outdoor_ind]");
			goto end;
		}
	}

	if(event_notify_data_g->related_applicationlayer_id) {
		if(cJSON_AddStringToObject(item, "relatedApplicationlayerId",
		                           event_notify_data_g->
		                           related_applicationlayer_id) == NULL)
		{
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [related_applicationlayer_id]");
			goto end;
		}
	}

	if(event_notify_data_g->distance_direction) {
		cJSON *distance_direction_local_JSON =
			OpenAPI_range_direction_convertToJSON(
				event_notify_data_g->distance_direction);
		if(distance_direction_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [distance_direction]");
			goto end;
		}
		cJSON_AddItemToObject(item, "distanceDirection",
		                      distance_direction_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [distance_direction]");
			goto end;
		}
	}

	if(event_notify_data_g->_2d_relative_location) {
		cJSON *_2d_relative_location_local_JSON =
			OpenAPI_model_2_d_relative_location_convertToJSON(
				event_notify_data_g->_2d_relative_location);
		if(_2d_relative_location_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [_2d_relative_location]");
			goto end;
		}
		cJSON_AddItemToObject(item, "2dRelativeLocation",
		                      _2d_relative_location_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [_2d_relative_location]");
			goto end;
		}
	}

	if(event_notify_data_g->_3d_relative_location) {
		cJSON *_3d_relative_location_local_JSON =
			OpenAPI_model_3_d_relative_location_convertToJSON(
				event_notify_data_g->_3d_relative_location);
		if(_3d_relative_location_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [_3d_relative_location]");
			goto end;
		}
		cJSON_AddItemToObject(item, "3dRelativeLocation",
		                      _3d_relative_location_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [_3d_relative_location]");
			goto end;
		}
	}

	if(event_notify_data_g->relative_velocity) {
		cJSON *relative_velocity_local_JSON =
			OpenAPI_velocity_estimate_convertToJSON(
				event_notify_data_g->relative_velocity);
		if(relative_velocity_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [relative_velocity]");
			goto end;
		}
		cJSON_AddItemToObject(item, "relativeVelocity",
		                      relative_velocity_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [relative_velocity]");
			goto end;
		}
	}

	if(event_notify_data_g->integrity_result) {
		cJSON *integrity_result_local_JSON =
			OpenAPI_integrity_result_g_convertToJSON(
				event_notify_data_g->integrity_result);
		if(integrity_result_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [integrity_result]");
			goto end;
		}
		cJSON_AddItemToObject(item, "integrityResult",
		                      integrity_result_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [integrity_result]");
			goto end;
		}
	}

	if(event_notify_data_g->nrppa_periodic_ind !=
	   OpenAPI_event_notify_data_g_NRPPAPERIODICIND_NULL)
	{
		if(cJSON_AddStringToObject(item, "nrppaPeriodicInd",
		                           OpenAPI_nrppa_periodic_indevent_notify_data_g_ToString
		                                   (event_notify_data_g->
		                                   nrppa_periodic_ind)) == NULL)
		{
			ogs_error(
				"OpenAPI_event_notify_data_g_convertToJSON() failed [nrppa_periodic_ind]");
			goto end;
		}
	}

end:
	return item;
}

OpenAPI_event_notify_data_g_t *OpenAPI_event_notify_data_g_parseFromJSON(
	cJSON *event_notify_data_gJSON) {
	OpenAPI_event_notify_data_g_t *event_notify_data_g_local_var = NULL;
	OpenAPI_lnode_t *node = NULL;
	cJSON *gpsi = NULL;
	cJSON *supi = NULL;
	cJSON *ldr_reference = NULL;
	cJSON *event_notify_data_type = NULL;
	OpenAPI_event_notify_data_type_e event_notify_data_typeVariable = 0;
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
	cJSON *lmf_identification = NULL;
	cJSON *amf_id = NULL;
	cJSON *termination_cause = NULL;
	OpenAPI_termination_cause_e termination_causeVariable = 0;
	cJSON *velocity_estimate = NULL;
	OpenAPI_velocity_estimate_t *velocity_estimate_local_nonprim = NULL;
	cJSON *altitude = NULL;
	cJSON *target_node = NULL;
	cJSON *accuracy_fulfilment_indicator = NULL;
	OpenAPI_accuracy_fulfilment_indicator_e
	        accuracy_fulfilment_indicatorVariable = 0;
	cJSON *failure_cause = NULL;
	OpenAPI_failure_cause_g_e failure_causeVariable = 0;
	cJSON *achieved_qos = NULL;
	OpenAPI_minor_location_qo_s_t *achieved_qos_local_nonprim = NULL;
	cJSON *ha_gnss_metrics = NULL;
	OpenAPI_high_accuracy_gnss_metrics_t *ha_gnss_metrics_local_nonprim =
		NULL;
	cJSON *los_nlos_measure_ind = NULL;
	OpenAPI_los_nlos_measure_ind_e los_nlos_measure_indVariable = 0;
	cJSON *up_loc_rep_stat_af = NULL;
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
	cJSON *nrppa_periodic_ind = NULL;
	OpenAPI_event_notify_data_g_nrppa_periodic_ind_e
	        nrppa_periodic_indVariable = 0;
	gpsi = cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
	                                        "gpsi");
	if(gpsi) {
		if(!cJSON_IsString(gpsi) &&
		   !cJSON_IsNull(gpsi))
		{
			ogs_error(
				"OpenAPI_event_notify_data_g_parseFromJSON() failed [gpsi]");
			goto end;
		}
	}

	supi = cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
	                                        "supi");
	if(supi) {
		if(!cJSON_IsString(supi) &&
		   !cJSON_IsNull(supi))
		{
			ogs_error(
				"OpenAPI_event_notify_data_g_parseFromJSON() failed [supi]");
			goto end;
		}
	}

	ldr_reference =
		cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
		                                 "ldrReference");
	if(!ldr_reference) {
		ogs_error(
			"OpenAPI_event_notify_data_g_parseFromJSON() failed [ldr_reference]");
		goto end;
	}
	if(!cJSON_IsString(ldr_reference)) {
		ogs_error(
			"OpenAPI_event_notify_data_g_parseFromJSON() failed [ldr_reference]");
		goto end;
	}

	event_notify_data_type =
		cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
		                                 "eventNotifyDataType");
	if(!event_notify_data_type) {
		ogs_error(
			"OpenAPI_event_notify_data_g_parseFromJSON() failed [event_notify_data_type]");
		goto end;
	}
	if(!cJSON_IsString(event_notify_data_type)) {
		ogs_error(
			"OpenAPI_event_notify_data_g_parseFromJSON() failed [event_notify_data_type]");
		goto end;
	}
	event_notify_data_typeVariable =
		OpenAPI_event_notify_data_type_FromString(
			event_notify_data_type->valuestring);

	location_estimate =
		cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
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
		cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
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
		cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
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
		cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
		                                 "ageOfLocationEstimate");
	if(age_of_location_estimate) {
		if(!cJSON_IsNumber(age_of_location_estimate)) {
			ogs_error(
				"OpenAPI_event_notify_data_g_parseFromJSON() failed [age_of_location_estimate]");
			goto end;
		}
	}

	timestamp_of_location_estimate =
		cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
		                                 "timestampOfLocationEstimate");
	if(timestamp_of_location_estimate) {
		if(!cJSON_IsString(timestamp_of_location_estimate) &&
		   !cJSON_IsNull(timestamp_of_location_estimate))
		{
			ogs_error(
				"OpenAPI_event_notify_data_g_parseFromJSON() failed [timestamp_of_location_estimate]");
			goto end;
		}
	}

	positioning_data_list =
		cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
		                                 "positioningDataList");
	if(positioning_data_list) {
		cJSON *positioning_data_list_local = NULL;
		if(!cJSON_IsArray(positioning_data_list)) {
			ogs_error(
				"OpenAPI_event_notify_data_g_parseFromJSON() failed [positioning_data_list]");
			goto end;
		}

		positioning_data_listList = OpenAPI_list_create();

		cJSON_ArrayForEach(positioning_data_list_local,
		                   positioning_data_list) {
			if(!cJSON_IsObject(positioning_data_list_local)) {
				ogs_error(
					"OpenAPI_event_notify_data_g_parseFromJSON() failed [positioning_data_list]");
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
		cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
		                                 "gnssPositioningDataList");
	if(gnss_positioning_data_list) {
		cJSON *gnss_positioning_data_list_local = NULL;
		if(!cJSON_IsArray(gnss_positioning_data_list)) {
			ogs_error(
				"OpenAPI_event_notify_data_g_parseFromJSON() failed [gnss_positioning_data_list]");
			goto end;
		}

		gnss_positioning_data_listList = OpenAPI_list_create();

		cJSON_ArrayForEach(gnss_positioning_data_list_local,
		                   gnss_positioning_data_list) {
			if(!cJSON_IsObject(gnss_positioning_data_list_local)) {
				ogs_error(
					"OpenAPI_event_notify_data_g_parseFromJSON() failed [gnss_positioning_data_list]");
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

	lmf_identification =
		cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
		                                 "lmfIdentification");
	if(lmf_identification) {
		if(!cJSON_IsString(lmf_identification) &&
		   !cJSON_IsNull(lmf_identification))
		{
			ogs_error(
				"OpenAPI_event_notify_data_g_parseFromJSON() failed [lmf_identification]");
			goto end;
		}
	}

	amf_id = cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
	                                          "amfId");
	if(amf_id) {
		if(!cJSON_IsString(amf_id) &&
		   !cJSON_IsNull(amf_id))
		{
			ogs_error(
				"OpenAPI_event_notify_data_g_parseFromJSON() failed [amf_id]");
			goto end;
		}
	}

	termination_cause =
		cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
		                                 "terminationCause");
	if(termination_cause) {
		if(!cJSON_IsString(termination_cause)) {
			ogs_error(
				"OpenAPI_event_notify_data_g_parseFromJSON() failed [termination_cause]");
			goto end;
		}
		termination_causeVariable =
			OpenAPI_termination_cause_FromString(
				termination_cause->valuestring);
	}

	velocity_estimate =
		cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
		                                 "velocityEstimate");
	if(velocity_estimate) {
		velocity_estimate_local_nonprim =
			OpenAPI_velocity_estimate_parseFromJSON(
				velocity_estimate);
		if(!velocity_estimate_local_nonprim) {
			ogs_error(
				"OpenAPI_velocity_estimate_parseFromJSON failed [velocity_estimate]");
			goto end;
		}
	}

	altitude = cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
	                                            "altitude");
	if(altitude) {
		if(!cJSON_IsNumber(altitude)) {
			ogs_error(
				"OpenAPI_event_notify_data_g_parseFromJSON() failed [altitude]");
			goto end;
		}
	}

	target_node = cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
	                                               "targetNode");
	if(target_node) {
		if(!cJSON_IsString(target_node) &&
		   !cJSON_IsNull(target_node))
		{
			ogs_error(
				"OpenAPI_event_notify_data_g_parseFromJSON() failed [target_node]");
			goto end;
		}
	}

	accuracy_fulfilment_indicator =
		cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
		                                 "accuracyFulfilmentIndicator");
	if(accuracy_fulfilment_indicator) {
		if(!cJSON_IsString(accuracy_fulfilment_indicator)) {
			ogs_error(
				"OpenAPI_event_notify_data_g_parseFromJSON() failed [accuracy_fulfilment_indicator]");
			goto end;
		}
		accuracy_fulfilment_indicatorVariable =
			OpenAPI_accuracy_fulfilment_indicator_FromString(
				accuracy_fulfilment_indicator->valuestring);
	}

	failure_cause =
		cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
		                                 "failureCause");
	if(failure_cause) {
		if(!cJSON_IsString(failure_cause)) {
			ogs_error(
				"OpenAPI_event_notify_data_g_parseFromJSON() failed [failure_cause]");
			goto end;
		}
		failure_causeVariable =
			OpenAPI_failure_cause_g_FromString(
				failure_cause->valuestring);
	}

	achieved_qos = cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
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

	ha_gnss_metrics =
		cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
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
		cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
		                                 "losNlosMeasureInd");
	if(los_nlos_measure_ind) {
		if(!cJSON_IsString(los_nlos_measure_ind)) {
			ogs_error(
				"OpenAPI_event_notify_data_g_parseFromJSON() failed [los_nlos_measure_ind]");
			goto end;
		}
		los_nlos_measure_indVariable =
			OpenAPI_los_nlos_measure_ind_FromString(
				los_nlos_measure_ind->valuestring);
	}

	up_loc_rep_stat_af =
		cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
		                                 "upLocRepStatAf");
	if(up_loc_rep_stat_af) {
		if(!cJSON_IsNumber(up_loc_rep_stat_af)) {
			ogs_error(
				"OpenAPI_event_notify_data_g_parseFromJSON() failed [up_loc_rep_stat_af]");
			goto end;
		}
	}

	indoor_outdoor_ind =
		cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
		                                 "indoorOutdoorInd");
	if(indoor_outdoor_ind) {
		if(!cJSON_IsString(indoor_outdoor_ind)) {
			ogs_error(
				"OpenAPI_event_notify_data_g_parseFromJSON() failed [indoor_outdoor_ind]");
			goto end;
		}
		indoor_outdoor_indVariable =
			OpenAPI_indoor_outdoor_ind_FromString(
				indoor_outdoor_ind->valuestring);
	}

	related_applicationlayer_id =
		cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
		                                 "relatedApplicationlayerId");
	if(related_applicationlayer_id) {
		if(!cJSON_IsString(related_applicationlayer_id) &&
		   !cJSON_IsNull(related_applicationlayer_id))
		{
			ogs_error(
				"OpenAPI_event_notify_data_g_parseFromJSON() failed [related_applicationlayer_id]");
			goto end;
		}
	}

	distance_direction =
		cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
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
		cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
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
		cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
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
		cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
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
		cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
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

	nrppa_periodic_ind =
		cJSON_GetObjectItemCaseSensitive(event_notify_data_gJSON,
		                                 "nrppaPeriodicInd");
	if(nrppa_periodic_ind) {
		if(!cJSON_IsString(nrppa_periodic_ind)) {
			ogs_error(
				"OpenAPI_event_notify_data_g_parseFromJSON() failed [nrppa_periodic_ind]");
			goto end;
		}
		nrppa_periodic_indVariable =
			OpenAPI_nrppa_periodic_indevent_notify_data_g_FromString
			        (nrppa_periodic_ind->valuestring);
	}

	event_notify_data_g_local_var = OpenAPI_event_notify_data_g_create(
		gpsi &&
		!cJSON_IsNull(gpsi) ? ogs_strdup(gpsi->valuestring) : NULL,
		supi &&
		!cJSON_IsNull(supi) ? ogs_strdup(supi->valuestring) : NULL,
		ogs_strdup(ldr_reference->valuestring),
		event_notify_data_typeVariable,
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
		lmf_identification &&
		!cJSON_IsNull(lmf_identification) ?
		ogs_strdup(lmf_identification->valuestring) : NULL,
		amf_id &&
		!cJSON_IsNull(amf_id) ? ogs_strdup(amf_id->valuestring) : NULL,
		termination_cause ? termination_causeVariable : 0,
		velocity_estimate ? velocity_estimate_local_nonprim : NULL,
		altitude ? true : false,
		altitude ? altitude->valuedouble : 0,
		target_node &&
		!cJSON_IsNull(target_node) ?
		ogs_strdup(target_node->valuestring) : NULL,
		accuracy_fulfilment_indicator ?
		accuracy_fulfilment_indicatorVariable : 0,
		failure_cause ? failure_causeVariable : 0,
		achieved_qos ? achieved_qos_local_nonprim : NULL,
		ha_gnss_metrics ? ha_gnss_metrics_local_nonprim : NULL,
		los_nlos_measure_ind ? los_nlos_measure_indVariable : 0,
		up_loc_rep_stat_af ? true : false,
		up_loc_rep_stat_af ? up_loc_rep_stat_af->valuedouble : 0,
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
		integrity_result ? integrity_result_local_nonprim : NULL,
		nrppa_periodic_ind ? nrppa_periodic_indVariable : 0
		);

	return event_notify_data_g_local_var;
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
	if(velocity_estimate_local_nonprim) {
		OpenAPI_velocity_estimate_free(velocity_estimate_local_nonprim);
		velocity_estimate_local_nonprim = NULL;
	}
	if(achieved_qos_local_nonprim) {
		OpenAPI_minor_location_qo_s_free(achieved_qos_local_nonprim);
		achieved_qos_local_nonprim = NULL;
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

OpenAPI_event_notify_data_g_t *OpenAPI_event_notify_data_g_copy(
	OpenAPI_event_notify_data_g_t	*dst,
	OpenAPI_event_notify_data_g_t	*src) {
	cJSON *item = NULL;
	char *content = NULL;

	ogs_assert(src);
	item = OpenAPI_event_notify_data_g_convertToJSON(src);
	if(!item) {
		ogs_error("OpenAPI_event_notify_data_g_convertToJSON() failed");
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

	OpenAPI_event_notify_data_g_free(dst);
	dst = OpenAPI_event_notify_data_g_parseFromJSON(item);
	cJSON_Delete(item);

	return dst;
}
