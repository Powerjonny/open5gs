#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "event_notify_data_additional_info.h"

OpenAPI_event_notify_data_additional_info_t *
OpenAPI_event_notify_data_additional_info_create(
	OpenAPI_list_t *add_event_data_list) {
	OpenAPI_event_notify_data_additional_info_t *
	        event_notify_data_additional_info_local_var =
		ogs_malloc(sizeof(OpenAPI_event_notify_data_additional_info_t));
	ogs_assert(event_notify_data_additional_info_local_var);

	event_notify_data_additional_info_local_var->add_event_data_list =
		add_event_data_list;

	return event_notify_data_additional_info_local_var;
}

void OpenAPI_event_notify_data_additional_info_free(
	OpenAPI_event_notify_data_additional_info_t *
	event_notify_data_additional_info) {
	OpenAPI_lnode_t *node = NULL;

	if(NULL == event_notify_data_additional_info) {
		return;
	}
	if(event_notify_data_additional_info->add_event_data_list) {
		OpenAPI_list_for_each(
			event_notify_data_additional_info->add_event_data_list,
			node) {
			OpenAPI_event_notify_data_g_free(node->data);
		}
		OpenAPI_list_free(
			event_notify_data_additional_info->add_event_data_list);
		event_notify_data_additional_info->add_event_data_list = NULL;
	}
	ogs_free(event_notify_data_additional_info);
}

cJSON *OpenAPI_event_notify_data_additional_info_convertToJSON(
	OpenAPI_event_notify_data_additional_info_t *
	event_notify_data_additional_info) {
	cJSON *item = NULL;
	OpenAPI_lnode_t *node = NULL;

	if(event_notify_data_additional_info == NULL) {
		ogs_error(
			"OpenAPI_event_notify_data_additional_info_convertToJSON() failed [EventNotifyDataAdditionalInfo]");
		return NULL;
	}

	item = cJSON_CreateObject();
	if(event_notify_data_additional_info->add_event_data_list) {
		cJSON *add_event_data_listList = cJSON_AddArrayToObject(item,
		                                                        "addEventDataList");
		if(add_event_data_listList == NULL) {
			ogs_error(
				"OpenAPI_event_notify_data_additional_info_convertToJSON() failed [add_event_data_list]");
			goto end;
		}
		OpenAPI_list_for_each(
			event_notify_data_additional_info->add_event_data_list,
			node) {
			cJSON *itemLocal =
				OpenAPI_event_notify_data_g_convertToJSON(
					node->data);
			if(itemLocal == NULL) {
				ogs_error(
					"OpenAPI_event_notify_data_additional_info_convertToJSON() failed [add_event_data_list]");
				goto end;
			}
			cJSON_AddItemToArray(add_event_data_listList,
			                     itemLocal);
		}
	}

end:
	return item;
}

OpenAPI_event_notify_data_additional_info_t *
OpenAPI_event_notify_data_additional_info_parseFromJSON(
	cJSON *event_notify_data_additional_infoJSON) {
	OpenAPI_event_notify_data_additional_info_t *
	        event_notify_data_additional_info_local_var = NULL;
	OpenAPI_lnode_t *node = NULL;
	cJSON *add_event_data_list = NULL;
	OpenAPI_list_t *add_event_data_listList = NULL;
	add_event_data_list =
		cJSON_GetObjectItemCaseSensitive(
			event_notify_data_additional_infoJSON,
			"addEventDataList");
	if(add_event_data_list) {
		cJSON *add_event_data_list_local = NULL;
		if(!cJSON_IsArray(add_event_data_list)) {
			ogs_error(
				"OpenAPI_event_notify_data_additional_info_parseFromJSON() failed [add_event_data_list]");
			goto end;
		}

		add_event_data_listList = OpenAPI_list_create();

		cJSON_ArrayForEach(add_event_data_list_local,
		                   add_event_data_list) {
			if(!cJSON_IsObject(add_event_data_list_local)) {
				ogs_error(
					"OpenAPI_event_notify_data_additional_info_parseFromJSON() failed [add_event_data_list]");
				goto end;
			}
			OpenAPI_event_notify_data_g_t *add_event_data_listItem =
				OpenAPI_event_notify_data_g_parseFromJSON(
					add_event_data_list_local);
			if(!add_event_data_listItem) {
				ogs_error("No add_event_data_listItem");
				goto end;
			}
			OpenAPI_list_add(add_event_data_listList,
			                 add_event_data_listItem);
		}
	}

	event_notify_data_additional_info_local_var =
		OpenAPI_event_notify_data_additional_info_create(
			add_event_data_list ? add_event_data_listList : NULL
			);

	return event_notify_data_additional_info_local_var;
end:
	if(add_event_data_listList) {
		OpenAPI_list_for_each(add_event_data_listList, node) {
			OpenAPI_event_notify_data_g_free(node->data);
		}
		OpenAPI_list_free(add_event_data_listList);
		add_event_data_listList = NULL;
	}
	return NULL;
}

OpenAPI_event_notify_data_additional_info_t *
OpenAPI_event_notify_data_additional_info_copy(
	OpenAPI_event_notify_data_additional_info_t	*dst,
	OpenAPI_event_notify_data_additional_info_t	*src) {
	cJSON *item = NULL;
	char *content = NULL;

	ogs_assert(src);
	item = OpenAPI_event_notify_data_additional_info_convertToJSON(src);
	if(!item) {
		ogs_error(
			"OpenAPI_event_notify_data_additional_info_convertToJSON() failed");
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

	OpenAPI_event_notify_data_additional_info_free(dst);
	dst = OpenAPI_event_notify_data_additional_info_parseFromJSON(item);
	cJSON_Delete(item);

	return dst;
}
