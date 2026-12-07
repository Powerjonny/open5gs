#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "lcs_service_auth.h"

OpenAPI_lcs_service_auth_t *OpenAPI_lcs_service_auth_create() {
	OpenAPI_lcs_service_auth_t *lcs_service_auth_local_var =
		ogs_malloc(sizeof(OpenAPI_lcs_service_auth_t));
	ogs_assert(lcs_service_auth_local_var);


	return lcs_service_auth_local_var;
}

void OpenAPI_lcs_service_auth_free(
	OpenAPI_lcs_service_auth_t *lcs_service_auth) {
	OpenAPI_lnode_t *node = NULL;

	if(NULL == lcs_service_auth) {
		return;
	}
	ogs_free(lcs_service_auth);
}

cJSON *OpenAPI_lcs_service_auth_convertToJSON(
	OpenAPI_lcs_service_auth_t *lcs_service_auth) {
	cJSON *item = NULL;
	OpenAPI_lnode_t *node = NULL;

	if(lcs_service_auth == NULL) {
		ogs_error(
			"OpenAPI_lcs_service_auth_convertToJSON() failed [LcsServiceAuth]");
		return NULL;
	}

	item = cJSON_CreateObject();
end:
	return item;
}

OpenAPI_lcs_service_auth_t *OpenAPI_lcs_service_auth_parseFromJSON(
	cJSON *lcs_service_authJSON) {
	OpenAPI_lcs_service_auth_t *lcs_service_auth_local_var = NULL;
	OpenAPI_lnode_t *node = NULL;
	lcs_service_auth_local_var = OpenAPI_lcs_service_auth_create(
		);

	return lcs_service_auth_local_var;
end:
	return NULL;
}

OpenAPI_lcs_service_auth_t *OpenAPI_lcs_service_auth_copy(
	OpenAPI_lcs_service_auth_t *dst, OpenAPI_lcs_service_auth_t *src) {
	cJSON *item = NULL;
	char *content = NULL;

	ogs_assert(src);
	item = OpenAPI_lcs_service_auth_convertToJSON(src);
	if(!item) {
		ogs_error("OpenAPI_lcs_service_auth_convertToJSON() failed");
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

	OpenAPI_lcs_service_auth_free(dst);
	dst = OpenAPI_lcs_service_auth_parseFromJSON(item);
	cJSON_Delete(item);

	return dst;
}
