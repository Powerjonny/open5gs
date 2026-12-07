#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "privacy_check_id_mapping_req_data.h"

OpenAPI_privacy_check_id_mapping_req_data_t *
OpenAPI_privacy_check_id_mapping_req_data_create(OpenAPI_list_t *gpsi_list,
                                                 OpenAPI_list_t *app_layer_ids,
                                                 char		*
                                                 external_client_id,
                                                 char *af_id) {
	OpenAPI_privacy_check_id_mapping_req_data_t *
	        privacy_check_id_mapping_req_data_local_var =
		ogs_malloc(sizeof(OpenAPI_privacy_check_id_mapping_req_data_t));
	ogs_assert(privacy_check_id_mapping_req_data_local_var);

	privacy_check_id_mapping_req_data_local_var->gpsi_list = gpsi_list;
	privacy_check_id_mapping_req_data_local_var->app_layer_ids =
		app_layer_ids;
	privacy_check_id_mapping_req_data_local_var->external_client_id =
		external_client_id;
	privacy_check_id_mapping_req_data_local_var->af_id = af_id;

	return privacy_check_id_mapping_req_data_local_var;
}

void OpenAPI_privacy_check_id_mapping_req_data_free(
	OpenAPI_privacy_check_id_mapping_req_data_t *
	privacy_check_id_mapping_req_data) {
	OpenAPI_lnode_t *node = NULL;

	if(NULL == privacy_check_id_mapping_req_data) {
		return;
	}
	if(privacy_check_id_mapping_req_data->gpsi_list) {
		OpenAPI_list_for_each(
			privacy_check_id_mapping_req_data->gpsi_list, node) {
			ogs_free(node->data);
		}
		OpenAPI_list_free(privacy_check_id_mapping_req_data->gpsi_list);
		privacy_check_id_mapping_req_data->gpsi_list = NULL;
	}
	if(privacy_check_id_mapping_req_data->app_layer_ids) {
		OpenAPI_list_for_each(
			privacy_check_id_mapping_req_data->app_layer_ids,
			node) {
			ogs_free(node->data);
		}
		OpenAPI_list_free(
			privacy_check_id_mapping_req_data->app_layer_ids);
		privacy_check_id_mapping_req_data->app_layer_ids = NULL;
	}
	if(privacy_check_id_mapping_req_data->external_client_id) {
		ogs_free(privacy_check_id_mapping_req_data->external_client_id);
		privacy_check_id_mapping_req_data->external_client_id = NULL;
	}
	if(privacy_check_id_mapping_req_data->af_id) {
		ogs_free(privacy_check_id_mapping_req_data->af_id);
		privacy_check_id_mapping_req_data->af_id = NULL;
	}
	ogs_free(privacy_check_id_mapping_req_data);
}

cJSON *OpenAPI_privacy_check_id_mapping_req_data_convertToJSON(
	OpenAPI_privacy_check_id_mapping_req_data_t *
	privacy_check_id_mapping_req_data) {
	cJSON *item = NULL;
	OpenAPI_lnode_t *node = NULL;

	if(privacy_check_id_mapping_req_data == NULL) {
		ogs_error(
			"OpenAPI_privacy_check_id_mapping_req_data_convertToJSON() failed [PrivacyCheckIdMappingReqData]");
		return NULL;
	}

	item = cJSON_CreateObject();
	if(privacy_check_id_mapping_req_data->gpsi_list) {
		cJSON *gpsi_listList = cJSON_AddArrayToObject(item, "gpsiList");
		if(gpsi_listList == NULL) {
			ogs_error(
				"OpenAPI_privacy_check_id_mapping_req_data_convertToJSON() failed [gpsi_list]");
			goto end;
		}
		OpenAPI_list_for_each(
			privacy_check_id_mapping_req_data->gpsi_list, node) {
			if(cJSON_AddStringToObject(gpsi_listList, "",
			                           (char *) node->data) == NULL)
			{
				ogs_error(
					"OpenAPI_privacy_check_id_mapping_req_data_convertToJSON() failed [gpsi_list]");
				goto end;
			}
		}
	}

	if(privacy_check_id_mapping_req_data->app_layer_ids) {
		cJSON *app_layer_idsList = cJSON_AddArrayToObject(item,
		                                                  "appLayerIds");
		if(app_layer_idsList == NULL) {
			ogs_error(
				"OpenAPI_privacy_check_id_mapping_req_data_convertToJSON() failed [app_layer_ids]");
			goto end;
		}
		OpenAPI_list_for_each(
			privacy_check_id_mapping_req_data->app_layer_ids,
			node) {
			if(cJSON_AddStringToObject(app_layer_idsList, "",
			                           (char *) node->data) == NULL)
			{
				ogs_error(
					"OpenAPI_privacy_check_id_mapping_req_data_convertToJSON() failed [app_layer_ids]");
				goto end;
			}
		}
	}

	if(privacy_check_id_mapping_req_data->external_client_id) {
		if(cJSON_AddStringToObject(item, "externalClientId",
		                           privacy_check_id_mapping_req_data->
		                           external_client_id) == NULL)
		{
			ogs_error(
				"OpenAPI_privacy_check_id_mapping_req_data_convertToJSON() failed [external_client_id]");
			goto end;
		}
	}

	if(privacy_check_id_mapping_req_data->af_id) {
		if(cJSON_AddStringToObject(item, "afId",
		                           privacy_check_id_mapping_req_data->
		                           af_id) == NULL)
		{
			ogs_error(
				"OpenAPI_privacy_check_id_mapping_req_data_convertToJSON() failed [af_id]");
			goto end;
		}
	}

end:
	return item;
}

OpenAPI_privacy_check_id_mapping_req_data_t *
OpenAPI_privacy_check_id_mapping_req_data_parseFromJSON(
	cJSON *privacy_check_id_mapping_req_dataJSON) {
	OpenAPI_privacy_check_id_mapping_req_data_t *
	        privacy_check_id_mapping_req_data_local_var = NULL;
	OpenAPI_lnode_t *node = NULL;
	cJSON *gpsi_list = NULL;
	OpenAPI_list_t *gpsi_listList = NULL;
	cJSON *app_layer_ids = NULL;
	OpenAPI_list_t *app_layer_idsList = NULL;
	cJSON *external_client_id = NULL;
	cJSON *af_id = NULL;
	gpsi_list =
		cJSON_GetObjectItemCaseSensitive(
			privacy_check_id_mapping_req_dataJSON, "gpsiList");
	if(gpsi_list) {
		cJSON *gpsi_list_local = NULL;
		if(!cJSON_IsArray(gpsi_list)) {
			ogs_error(
				"OpenAPI_privacy_check_id_mapping_req_data_parseFromJSON() failed [gpsi_list]");
			goto end;
		}

		gpsi_listList = OpenAPI_list_create();

		cJSON_ArrayForEach(gpsi_list_local, gpsi_list) {
			double *localDouble = NULL;
			int *localInt = NULL;
			if(!cJSON_IsString(gpsi_list_local)) {
				ogs_error(
					"OpenAPI_privacy_check_id_mapping_req_data_parseFromJSON() failed [gpsi_list]");
				goto end;
			}
			OpenAPI_list_add(gpsi_listList,
			                 ogs_strdup(
						 gpsi_list_local->valuestring));
		}
	}

	app_layer_ids =
		cJSON_GetObjectItemCaseSensitive(
			privacy_check_id_mapping_req_dataJSON, "appLayerIds");
	if(app_layer_ids) {
		cJSON *app_layer_ids_local = NULL;
		if(!cJSON_IsArray(app_layer_ids)) {
			ogs_error(
				"OpenAPI_privacy_check_id_mapping_req_data_parseFromJSON() failed [app_layer_ids]");
			goto end;
		}

		app_layer_idsList = OpenAPI_list_create();

		cJSON_ArrayForEach(app_layer_ids_local, app_layer_ids) {
			double *localDouble = NULL;
			int *localInt = NULL;
			if(!cJSON_IsString(app_layer_ids_local)) {
				ogs_error(
					"OpenAPI_privacy_check_id_mapping_req_data_parseFromJSON() failed [app_layer_ids]");
				goto end;
			}
			OpenAPI_list_add(app_layer_idsList,
			                 ogs_strdup(
						 app_layer_ids_local->
						 valuestring));
		}
	}

	external_client_id =
		cJSON_GetObjectItemCaseSensitive(
			privacy_check_id_mapping_req_dataJSON,
			"externalClientId");
	if(external_client_id) {
		if(!cJSON_IsString(external_client_id) &&
		   !cJSON_IsNull(external_client_id))
		{
			ogs_error(
				"OpenAPI_privacy_check_id_mapping_req_data_parseFromJSON() failed [external_client_id]");
			goto end;
		}
	}

	af_id =
		cJSON_GetObjectItemCaseSensitive(
			privacy_check_id_mapping_req_dataJSON, "afId");
	if(af_id) {
		if(!cJSON_IsString(af_id) &&
		   !cJSON_IsNull(af_id))
		{
			ogs_error(
				"OpenAPI_privacy_check_id_mapping_req_data_parseFromJSON() failed [af_id]");
			goto end;
		}
	}

	privacy_check_id_mapping_req_data_local_var =
		OpenAPI_privacy_check_id_mapping_req_data_create(
			gpsi_list ? gpsi_listList : NULL,
			app_layer_ids ? app_layer_idsList : NULL,
			external_client_id &&
			!cJSON_IsNull(external_client_id) ?
			ogs_strdup(external_client_id->valuestring) : NULL,
			af_id &&
			!cJSON_IsNull(af_id) ? ogs_strdup(af_id->valuestring) :
			NULL
			);

	return privacy_check_id_mapping_req_data_local_var;
end:
	if(gpsi_listList) {
		OpenAPI_list_for_each(gpsi_listList, node) {
			ogs_free(node->data);
		}
		OpenAPI_list_free(gpsi_listList);
		gpsi_listList = NULL;
	}
	if(app_layer_idsList) {
		OpenAPI_list_for_each(app_layer_idsList, node) {
			ogs_free(node->data);
		}
		OpenAPI_list_free(app_layer_idsList);
		app_layer_idsList = NULL;
	}
	return NULL;
}

OpenAPI_privacy_check_id_mapping_req_data_t *
OpenAPI_privacy_check_id_mapping_req_data_copy(
	OpenAPI_privacy_check_id_mapping_req_data_t	*dst,
	OpenAPI_privacy_check_id_mapping_req_data_t	*src) {
	cJSON *item = NULL;
	char *content = NULL;

	ogs_assert(src);
	item = OpenAPI_privacy_check_id_mapping_req_data_convertToJSON(src);
	if(!item) {
		ogs_error(
			"OpenAPI_privacy_check_id_mapping_req_data_convertToJSON() failed");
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

	OpenAPI_privacy_check_id_mapping_req_data_free(dst);
	dst = OpenAPI_privacy_check_id_mapping_req_data_parseFromJSON(item);
	cJSON_Delete(item);

	return dst;
}
