#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "area_event_info_addition.h"

OpenAPI_area_event_info_addition_t *OpenAPI_area_event_info_addition_create(
	OpenAPI_list_t *geo_area_list, bool is_ignore_area_def_ind,
	int ignore_area_def_ind, bool is_additional_check_ind,
	int additional_check_ind) {
	OpenAPI_area_event_info_addition_t *area_event_info_addition_local_var =
		ogs_malloc(sizeof(OpenAPI_area_event_info_addition_t));
	ogs_assert(area_event_info_addition_local_var);

	area_event_info_addition_local_var->geo_area_list = geo_area_list;
	area_event_info_addition_local_var->is_ignore_area_def_ind =
		is_ignore_area_def_ind;
	area_event_info_addition_local_var->ignore_area_def_ind =
		ignore_area_def_ind;
	area_event_info_addition_local_var->is_additional_check_ind =
		is_additional_check_ind;
	area_event_info_addition_local_var->additional_check_ind =
		additional_check_ind;

	return area_event_info_addition_local_var;
}

void OpenAPI_area_event_info_addition_free(
	OpenAPI_area_event_info_addition_t *area_event_info_addition) {
	OpenAPI_lnode_t *node = NULL;

	if(NULL == area_event_info_addition) {
		return;
	}
	if(area_event_info_addition->geo_area_list) {
		OpenAPI_list_for_each(area_event_info_addition->geo_area_list,
		                      node) {
			OpenAPI_geographic_area_free(node->data);
		}
		OpenAPI_list_free(area_event_info_addition->geo_area_list);
		area_event_info_addition->geo_area_list = NULL;
	}
	ogs_free(area_event_info_addition);
}

cJSON *OpenAPI_area_event_info_addition_convertToJSON(
	OpenAPI_area_event_info_addition_t *area_event_info_addition) {
	cJSON *item = NULL;
	OpenAPI_lnode_t *node = NULL;

	if(area_event_info_addition == NULL) {
		ogs_error(
			"OpenAPI_area_event_info_addition_convertToJSON() failed [AreaEventInfoAddition]");
		return NULL;
	}

	item = cJSON_CreateObject();
	if(area_event_info_addition->geo_area_list) {
		cJSON *geo_area_listList = cJSON_AddArrayToObject(item,
		                                                  "geoAreaList");
		if(geo_area_listList == NULL) {
			ogs_error(
				"OpenAPI_area_event_info_addition_convertToJSON() failed [geo_area_list]");
			goto end;
		}
		OpenAPI_list_for_each(area_event_info_addition->geo_area_list,
		                      node) {
			cJSON *itemLocal =
				OpenAPI_geographic_area_convertToJSON(
					node->data);
			if(itemLocal == NULL) {
				ogs_error(
					"OpenAPI_area_event_info_addition_convertToJSON() failed [geo_area_list]");
				goto end;
			}
			cJSON_AddItemToArray(geo_area_listList, itemLocal);
		}
	}

	if(area_event_info_addition->is_ignore_area_def_ind) {
		if(cJSON_AddBoolToObject(item, "ignoreAreaDefInd",
		                         area_event_info_addition->
		                         ignore_area_def_ind) == NULL)
		{
			ogs_error(
				"OpenAPI_area_event_info_addition_convertToJSON() failed [ignore_area_def_ind]");
			goto end;
		}
	}

	if(area_event_info_addition->is_additional_check_ind) {
		if(cJSON_AddBoolToObject(item, "additionalCheckInd",
		                         area_event_info_addition->
		                         additional_check_ind) == NULL)
		{
			ogs_error(
				"OpenAPI_area_event_info_addition_convertToJSON() failed [additional_check_ind]");
			goto end;
		}
	}

end:
	return item;
}

OpenAPI_area_event_info_addition_t *
OpenAPI_area_event_info_addition_parseFromJSON(
	cJSON *area_event_info_additionJSON) {
	OpenAPI_area_event_info_addition_t *area_event_info_addition_local_var =
		NULL;
	OpenAPI_lnode_t *node = NULL;
	cJSON *geo_area_list = NULL;
	OpenAPI_list_t *geo_area_listList = NULL;
	cJSON *ignore_area_def_ind = NULL;
	cJSON *additional_check_ind = NULL;
	geo_area_list =
		cJSON_GetObjectItemCaseSensitive(area_event_info_additionJSON,
		                                 "geoAreaList");
	if(geo_area_list) {
		cJSON *geo_area_list_local = NULL;
		if(!cJSON_IsArray(geo_area_list)) {
			ogs_error(
				"OpenAPI_area_event_info_addition_parseFromJSON() failed [geo_area_list]");
			goto end;
		}

		geo_area_listList = OpenAPI_list_create();

		cJSON_ArrayForEach(geo_area_list_local, geo_area_list) {
			if(!cJSON_IsObject(geo_area_list_local)) {
				ogs_error(
					"OpenAPI_area_event_info_addition_parseFromJSON() failed [geo_area_list]");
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
		cJSON_GetObjectItemCaseSensitive(area_event_info_additionJSON,
		                                 "ignoreAreaDefInd");
	if(ignore_area_def_ind) {
		if(!cJSON_IsBool(ignore_area_def_ind)) {
			ogs_error(
				"OpenAPI_area_event_info_addition_parseFromJSON() failed [ignore_area_def_ind]");
			goto end;
		}
	}

	additional_check_ind =
		cJSON_GetObjectItemCaseSensitive(area_event_info_additionJSON,
		                                 "additionalCheckInd");
	if(additional_check_ind) {
		if(!cJSON_IsBool(additional_check_ind)) {
			ogs_error(
				"OpenAPI_area_event_info_addition_parseFromJSON() failed [additional_check_ind]");
			goto end;
		}
	}

	area_event_info_addition_local_var =
		OpenAPI_area_event_info_addition_create(
			geo_area_list ? geo_area_listList : NULL,
			ignore_area_def_ind ? true : false,
			ignore_area_def_ind ? ignore_area_def_ind->valueint : 0,
			additional_check_ind ? true : false,
			additional_check_ind ? additional_check_ind->valueint :
			0
			);

	return area_event_info_addition_local_var;
end:
	if(geo_area_listList) {
		OpenAPI_list_for_each(geo_area_listList, node) {
			OpenAPI_geographic_area_free(node->data);
		}
		OpenAPI_list_free(geo_area_listList);
		geo_area_listList = NULL;
	}
	return NULL;
}

OpenAPI_area_event_info_addition_t *OpenAPI_area_event_info_addition_copy(
	OpenAPI_area_event_info_addition_t	*dst,
	OpenAPI_area_event_info_addition_t	*src) {
	cJSON *item = NULL;
	char *content = NULL;

	ogs_assert(src);
	item = OpenAPI_area_event_info_addition_convertToJSON(src);
	if(!item) {
		ogs_error(
			"OpenAPI_area_event_info_addition_convertToJSON() failed");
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

	OpenAPI_area_event_info_addition_free(dst);
	dst = OpenAPI_area_event_info_addition_parseFromJSON(item);
	cJSON_Delete(item);

	return dst;
}
