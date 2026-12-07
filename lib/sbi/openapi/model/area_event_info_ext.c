#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "area_event_info_ext.h"

OpenAPI_area_event_info_ext_t *OpenAPI_area_event_info_ext_create(
	OpenAPI_list_t *area_definition,
	OpenAPI_occurrence_info_e occurrence_info, bool is_minimum_interval,
	int minimum_interval, bool is_maximum_interval, int maximum_interval,
	bool is_sampling_interval, int sampling_interval,
	bool is_reporting_duration, int reporting_duration,
	bool is_reporting_location_req, int reporting_location_req,
	OpenAPI_list_t *geo_area_list, bool is_ignore_area_def_ind,
	int ignore_area_def_ind, bool is_additional_check_ind,
	int additional_check_ind) {
	OpenAPI_area_event_info_ext_t *area_event_info_ext_local_var =
		ogs_malloc(sizeof(OpenAPI_area_event_info_ext_t));
	ogs_assert(area_event_info_ext_local_var);

	area_event_info_ext_local_var->area_definition = area_definition;
	area_event_info_ext_local_var->occurrence_info = occurrence_info;
	area_event_info_ext_local_var->is_minimum_interval =
		is_minimum_interval;
	area_event_info_ext_local_var->minimum_interval = minimum_interval;
	area_event_info_ext_local_var->is_maximum_interval =
		is_maximum_interval;
	area_event_info_ext_local_var->maximum_interval = maximum_interval;
	area_event_info_ext_local_var->is_sampling_interval =
		is_sampling_interval;
	area_event_info_ext_local_var->sampling_interval = sampling_interval;
	area_event_info_ext_local_var->is_reporting_duration =
		is_reporting_duration;
	area_event_info_ext_local_var->reporting_duration = reporting_duration;
	area_event_info_ext_local_var->is_reporting_location_req =
		is_reporting_location_req;
	area_event_info_ext_local_var->reporting_location_req =
		reporting_location_req;
	area_event_info_ext_local_var->geo_area_list = geo_area_list;
	area_event_info_ext_local_var->is_ignore_area_def_ind =
		is_ignore_area_def_ind;
	area_event_info_ext_local_var->ignore_area_def_ind =
		ignore_area_def_ind;
	area_event_info_ext_local_var->is_additional_check_ind =
		is_additional_check_ind;
	area_event_info_ext_local_var->additional_check_ind =
		additional_check_ind;

	return area_event_info_ext_local_var;
}

void OpenAPI_area_event_info_ext_free(
	OpenAPI_area_event_info_ext_t *area_event_info_ext) {
	OpenAPI_lnode_t *node = NULL;

	if(NULL == area_event_info_ext) {
		return;
	}
	if(area_event_info_ext->area_definition) {
		OpenAPI_list_for_each(area_event_info_ext->area_definition,
		                      node) {
			OpenAPI_reporting_area_free(node->data);
		}
		OpenAPI_list_free(area_event_info_ext->area_definition);
		area_event_info_ext->area_definition = NULL;
	}
	if(area_event_info_ext->geo_area_list) {
		OpenAPI_list_for_each(area_event_info_ext->geo_area_list,
		                      node) {
			OpenAPI_geographic_area_free(node->data);
		}
		OpenAPI_list_free(area_event_info_ext->geo_area_list);
		area_event_info_ext->geo_area_list = NULL;
	}
	ogs_free(area_event_info_ext);
}

cJSON *OpenAPI_area_event_info_ext_convertToJSON(
	OpenAPI_area_event_info_ext_t *area_event_info_ext) {
	cJSON *item = NULL;
	OpenAPI_lnode_t *node = NULL;

	if(area_event_info_ext == NULL) {
		ogs_error(
			"OpenAPI_area_event_info_ext_convertToJSON() failed [AreaEventInfoExt]");
		return NULL;
	}

	item = cJSON_CreateObject();
	if(!area_event_info_ext->area_definition) {
		ogs_error(
			"OpenAPI_area_event_info_ext_convertToJSON() failed [area_definition]");
		return NULL;
	}
	cJSON *area_definitionList = cJSON_AddArrayToObject(item,
	                                                    "areaDefinition");
	if(area_definitionList == NULL) {
		ogs_error(
			"OpenAPI_area_event_info_ext_convertToJSON() failed [area_definition]");
		goto end;
	}
	OpenAPI_list_for_each(area_event_info_ext->area_definition, node) {
		cJSON *itemLocal =
			OpenAPI_reporting_area_convertToJSON(node->data);
		if(itemLocal == NULL) {
			ogs_error(
				"OpenAPI_area_event_info_ext_convertToJSON() failed [area_definition]");
			goto end;
		}
		cJSON_AddItemToArray(area_definitionList, itemLocal);
	}

	if(area_event_info_ext->occurrence_info !=
	   OpenAPI_occurrence_info_NULL)
	{
		if(cJSON_AddStringToObject(item, "occurrenceInfo",
		                           OpenAPI_occurrence_info_ToString(
						   area_event_info_ext->
						   occurrence_info)) == NULL)
		{
			ogs_error(
				"OpenAPI_area_event_info_ext_convertToJSON() failed [occurrence_info]");
			goto end;
		}
	}

	if(area_event_info_ext->is_minimum_interval) {
		if(cJSON_AddNumberToObject(item, "minimumInterval",
		                           area_event_info_ext->minimum_interval)
		   == NULL)
		{
			ogs_error(
				"OpenAPI_area_event_info_ext_convertToJSON() failed [minimum_interval]");
			goto end;
		}
	}

	if(area_event_info_ext->is_maximum_interval) {
		if(cJSON_AddNumberToObject(item, "maximumInterval",
		                           area_event_info_ext->maximum_interval)
		   == NULL)
		{
			ogs_error(
				"OpenAPI_area_event_info_ext_convertToJSON() failed [maximum_interval]");
			goto end;
		}
	}

	if(area_event_info_ext->is_sampling_interval) {
		if(cJSON_AddNumberToObject(item, "samplingInterval",
		                           area_event_info_ext->
		                           sampling_interval) == NULL)
		{
			ogs_error(
				"OpenAPI_area_event_info_ext_convertToJSON() failed [sampling_interval]");
			goto end;
		}
	}

	if(area_event_info_ext->is_reporting_duration) {
		if(cJSON_AddNumberToObject(item, "reportingDuration",
		                           area_event_info_ext->
		                           reporting_duration) == NULL)
		{
			ogs_error(
				"OpenAPI_area_event_info_ext_convertToJSON() failed [reporting_duration]");
			goto end;
		}
	}

	if(area_event_info_ext->is_reporting_location_req) {
		if(cJSON_AddBoolToObject(item, "reportingLocationReq",
		                         area_event_info_ext->
		                         reporting_location_req) == NULL)
		{
			ogs_error(
				"OpenAPI_area_event_info_ext_convertToJSON() failed [reporting_location_req]");
			goto end;
		}
	}

	if(area_event_info_ext->geo_area_list) {
		cJSON *geo_area_listList = cJSON_AddArrayToObject(item,
		                                                  "geoAreaList");
		if(geo_area_listList == NULL) {
			ogs_error(
				"OpenAPI_area_event_info_ext_convertToJSON() failed [geo_area_list]");
			goto end;
		}
		OpenAPI_list_for_each(area_event_info_ext->geo_area_list,
		                      node) {
			cJSON *itemLocal =
				OpenAPI_geographic_area_convertToJSON(
					node->data);
			if(itemLocal == NULL) {
				ogs_error(
					"OpenAPI_area_event_info_ext_convertToJSON() failed [geo_area_list]");
				goto end;
			}
			cJSON_AddItemToArray(geo_area_listList, itemLocal);
		}
	}

	if(area_event_info_ext->is_ignore_area_def_ind) {
		if(cJSON_AddBoolToObject(item, "ignoreAreaDefInd",
		                         area_event_info_ext->
		                         ignore_area_def_ind) == NULL)
		{
			ogs_error(
				"OpenAPI_area_event_info_ext_convertToJSON() failed [ignore_area_def_ind]");
			goto end;
		}
	}

	if(area_event_info_ext->is_additional_check_ind) {
		if(cJSON_AddBoolToObject(item, "additionalCheckInd",
		                         area_event_info_ext->
		                         additional_check_ind) == NULL)
		{
			ogs_error(
				"OpenAPI_area_event_info_ext_convertToJSON() failed [additional_check_ind]");
			goto end;
		}
	}

end:
	return item;
}

OpenAPI_area_event_info_ext_t *OpenAPI_area_event_info_ext_parseFromJSON(
	cJSON *area_event_info_extJSON) {
	OpenAPI_area_event_info_ext_t *area_event_info_ext_local_var = NULL;
	OpenAPI_lnode_t *node = NULL;
	cJSON *area_definition = NULL;
	OpenAPI_list_t *area_definitionList = NULL;
	cJSON *occurrence_info = NULL;
	OpenAPI_occurrence_info_e occurrence_infoVariable = 0;
	cJSON *minimum_interval = NULL;
	cJSON *maximum_interval = NULL;
	cJSON *sampling_interval = NULL;
	cJSON *reporting_duration = NULL;
	cJSON *reporting_location_req = NULL;
	cJSON *geo_area_list = NULL;
	OpenAPI_list_t *geo_area_listList = NULL;
	cJSON *ignore_area_def_ind = NULL;
	cJSON *additional_check_ind = NULL;
	area_definition =
		cJSON_GetObjectItemCaseSensitive(area_event_info_extJSON,
		                                 "areaDefinition");
	if(!area_definition) {
		ogs_error(
			"OpenAPI_area_event_info_ext_parseFromJSON() failed [area_definition]");
		goto end;
	}
	cJSON *area_definition_local = NULL;
	if(!cJSON_IsArray(area_definition)) {
		ogs_error(
			"OpenAPI_area_event_info_ext_parseFromJSON() failed [area_definition]");
		goto end;
	}

	area_definitionList = OpenAPI_list_create();

	cJSON_ArrayForEach(area_definition_local, area_definition) {
		if(!cJSON_IsObject(area_definition_local)) {
			ogs_error(
				"OpenAPI_area_event_info_ext_parseFromJSON() failed [area_definition]");
			goto end;
		}
		OpenAPI_reporting_area_t *area_definitionItem =
			OpenAPI_reporting_area_parseFromJSON(
				area_definition_local);
		if(!area_definitionItem) {
			ogs_error("No area_definitionItem");
			goto end;
		}
		OpenAPI_list_add(area_definitionList, area_definitionItem);
	}

	occurrence_info =
		cJSON_GetObjectItemCaseSensitive(area_event_info_extJSON,
		                                 "occurrenceInfo");
	if(occurrence_info) {
		if(!cJSON_IsString(occurrence_info)) {
			ogs_error(
				"OpenAPI_area_event_info_ext_parseFromJSON() failed [occurrence_info]");
			goto end;
		}
		occurrence_infoVariable =
			OpenAPI_occurrence_info_FromString(
				occurrence_info->valuestring);
	}

	minimum_interval =
		cJSON_GetObjectItemCaseSensitive(area_event_info_extJSON,
		                                 "minimumInterval");
	if(minimum_interval) {
		if(!cJSON_IsNumber(minimum_interval)) {
			ogs_error(
				"OpenAPI_area_event_info_ext_parseFromJSON() failed [minimum_interval]");
			goto end;
		}
	}

	maximum_interval =
		cJSON_GetObjectItemCaseSensitive(area_event_info_extJSON,
		                                 "maximumInterval");
	if(maximum_interval) {
		if(!cJSON_IsNumber(maximum_interval)) {
			ogs_error(
				"OpenAPI_area_event_info_ext_parseFromJSON() failed [maximum_interval]");
			goto end;
		}
	}

	sampling_interval =
		cJSON_GetObjectItemCaseSensitive(area_event_info_extJSON,
		                                 "samplingInterval");
	if(sampling_interval) {
		if(!cJSON_IsNumber(sampling_interval)) {
			ogs_error(
				"OpenAPI_area_event_info_ext_parseFromJSON() failed [sampling_interval]");
			goto end;
		}
	}

	reporting_duration =
		cJSON_GetObjectItemCaseSensitive(area_event_info_extJSON,
		                                 "reportingDuration");
	if(reporting_duration) {
		if(!cJSON_IsNumber(reporting_duration)) {
			ogs_error(
				"OpenAPI_area_event_info_ext_parseFromJSON() failed [reporting_duration]");
			goto end;
		}
	}

	reporting_location_req =
		cJSON_GetObjectItemCaseSensitive(area_event_info_extJSON,
		                                 "reportingLocationReq");
	if(reporting_location_req) {
		if(!cJSON_IsBool(reporting_location_req)) {
			ogs_error(
				"OpenAPI_area_event_info_ext_parseFromJSON() failed [reporting_location_req]");
			goto end;
		}
	}

	geo_area_list =
		cJSON_GetObjectItemCaseSensitive(area_event_info_extJSON,
		                                 "geoAreaList");
	if(geo_area_list) {
		cJSON *geo_area_list_local = NULL;
		if(!cJSON_IsArray(geo_area_list)) {
			ogs_error(
				"OpenAPI_area_event_info_ext_parseFromJSON() failed [geo_area_list]");
			goto end;
		}

		geo_area_listList = OpenAPI_list_create();

		cJSON_ArrayForEach(geo_area_list_local, geo_area_list) {
			if(!cJSON_IsObject(geo_area_list_local)) {
				ogs_error(
					"OpenAPI_area_event_info_ext_parseFromJSON() failed [geo_area_list]");
				goto end;
			}
			OpenAPI_geographic_area_t *geo_area_listItem =
				OpenAPI_geographic_area_parseFromJSON(
					geo_area_list_local);
			if(!geo_area_listItem) {
				ogs_error("No geo_area_listItem");
				goto end;
			}
			OpenAPI_list_add(geo_area_listList, geo_area_listItem);
		}
	}

	ignore_area_def_ind =
		cJSON_GetObjectItemCaseSensitive(area_event_info_extJSON,
		                                 "ignoreAreaDefInd");
	if(ignore_area_def_ind) {
		if(!cJSON_IsBool(ignore_area_def_ind)) {
			ogs_error(
				"OpenAPI_area_event_info_ext_parseFromJSON() failed [ignore_area_def_ind]");
			goto end;
		}
	}

	additional_check_ind =
		cJSON_GetObjectItemCaseSensitive(area_event_info_extJSON,
		                                 "additionalCheckInd");
	if(additional_check_ind) {
		if(!cJSON_IsBool(additional_check_ind)) {
			ogs_error(
				"OpenAPI_area_event_info_ext_parseFromJSON() failed [additional_check_ind]");
			goto end;
		}
	}

	area_event_info_ext_local_var = OpenAPI_area_event_info_ext_create(
		area_definitionList,
		occurrence_info ? occurrence_infoVariable : 0,
		minimum_interval ? true : false,
		minimum_interval ? minimum_interval->valuedouble : 0,
		maximum_interval ? true : false,
		maximum_interval ? maximum_interval->valuedouble : 0,
		sampling_interval ? true : false,
		sampling_interval ? sampling_interval->valuedouble : 0,
		reporting_duration ? true : false,
		reporting_duration ? reporting_duration->valuedouble : 0,
		reporting_location_req ? true : false,
		reporting_location_req ? reporting_location_req->valueint : 0,
		geo_area_list ? geo_area_listList : NULL,
		ignore_area_def_ind ? true : false,
		ignore_area_def_ind ? ignore_area_def_ind->valueint : 0,
		additional_check_ind ? true : false,
		additional_check_ind ? additional_check_ind->valueint : 0
		);

	return area_event_info_ext_local_var;
end:
	if(area_definitionList) {
		OpenAPI_list_for_each(area_definitionList, node) {
			OpenAPI_reporting_area_free(node->data);
		}
		OpenAPI_list_free(area_definitionList);
		area_definitionList = NULL;
	}
	if(geo_area_listList) {
		OpenAPI_list_for_each(geo_area_listList, node) {
			OpenAPI_geographic_area_free(node->data);
		}
		OpenAPI_list_free(geo_area_listList);
		geo_area_listList = NULL;
	}
	return NULL;
}

OpenAPI_area_event_info_ext_t *OpenAPI_area_event_info_ext_copy(
	OpenAPI_area_event_info_ext_t	*dst,
	OpenAPI_area_event_info_ext_t	*src) {
	cJSON *item = NULL;
	char *content = NULL;

	ogs_assert(src);
	item = OpenAPI_area_event_info_ext_convertToJSON(src);
	if(!item) {
		ogs_error("OpenAPI_area_event_info_ext_convertToJSON() failed");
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

	OpenAPI_area_event_info_ext_free(dst);
	dst = OpenAPI_area_event_info_ext_parseFromJSON(item);
	cJSON_Delete(item);

	return dst;
}
