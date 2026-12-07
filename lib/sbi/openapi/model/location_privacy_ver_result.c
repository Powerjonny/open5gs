#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "location_privacy_ver_result.h"

OpenAPI_location_privacy_ver_result_t *
OpenAPI_location_privacy_ver_result_create() {
	OpenAPI_location_privacy_ver_result_t *
	        location_privacy_ver_result_local_var =
		ogs_malloc(sizeof(OpenAPI_location_privacy_ver_result_t));
	ogs_assert(location_privacy_ver_result_local_var);


	return location_privacy_ver_result_local_var;
}

void OpenAPI_location_privacy_ver_result_free(
	OpenAPI_location_privacy_ver_result_t *location_privacy_ver_result) {
	OpenAPI_lnode_t *node = NULL;

	if(NULL == location_privacy_ver_result) {
		return;
	}
	ogs_free(location_privacy_ver_result);
}

cJSON *OpenAPI_location_privacy_ver_result_convertToJSON(
	OpenAPI_location_privacy_ver_result_t *location_privacy_ver_result) {
	cJSON *item = NULL;
	OpenAPI_lnode_t *node = NULL;

	if(location_privacy_ver_result == NULL) {
		ogs_error(
			"OpenAPI_location_privacy_ver_result_convertToJSON() failed [LocationPrivacyVerResult]");
		return NULL;
	}

	item = cJSON_CreateObject();
end:
	return item;
}

OpenAPI_location_privacy_ver_result_t *
OpenAPI_location_privacy_ver_result_parseFromJSON(
	cJSON *location_privacy_ver_resultJSON) {
	OpenAPI_location_privacy_ver_result_t *
	        location_privacy_ver_result_local_var = NULL;
	OpenAPI_lnode_t *node = NULL;
	location_privacy_ver_result_local_var =
		OpenAPI_location_privacy_ver_result_create(
			);

	return location_privacy_ver_result_local_var;
end:
	return NULL;
}

OpenAPI_location_privacy_ver_result_t *OpenAPI_location_privacy_ver_result_copy(
	OpenAPI_location_privacy_ver_result_t	*dst,
	OpenAPI_location_privacy_ver_result_t	*src) {
	cJSON *item = NULL;
	char *content = NULL;

	ogs_assert(src);
	item = OpenAPI_location_privacy_ver_result_convertToJSON(src);
	if(!item) {
		ogs_error(
			"OpenAPI_location_privacy_ver_result_convertToJSON() failed");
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

	OpenAPI_location_privacy_ver_result_free(dst);
	dst = OpenAPI_location_privacy_ver_result_parseFromJSON(item);
	cJSON_Delete(item);

	return dst;
}
