#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "ue_privacy_requirements.h"

OpenAPI_ue_privacy_requirements_t *OpenAPI_ue_privacy_requirements_create(
	OpenAPI_lcs_service_auth_t *lcs_service_auth_info,
	bool is_code_word_check, int code_word_check) {
	OpenAPI_ue_privacy_requirements_t *ue_privacy_requirements_local_var =
		ogs_malloc(sizeof(OpenAPI_ue_privacy_requirements_t));
	ogs_assert(ue_privacy_requirements_local_var);

	ue_privacy_requirements_local_var->lcs_service_auth_info =
		lcs_service_auth_info;
	ue_privacy_requirements_local_var->is_code_word_check =
		is_code_word_check;
	ue_privacy_requirements_local_var->code_word_check = code_word_check;

	return ue_privacy_requirements_local_var;
}

void OpenAPI_ue_privacy_requirements_free(
	OpenAPI_ue_privacy_requirements_t *ue_privacy_requirements) {
	OpenAPI_lnode_t *node = NULL;

	if(NULL == ue_privacy_requirements) {
		return;
	}
	if(ue_privacy_requirements->lcs_service_auth_info) {
		OpenAPI_lcs_service_auth_free(
			ue_privacy_requirements->lcs_service_auth_info);
		ue_privacy_requirements->lcs_service_auth_info = NULL;
	}
	ogs_free(ue_privacy_requirements);
}

cJSON *OpenAPI_ue_privacy_requirements_convertToJSON(
	OpenAPI_ue_privacy_requirements_t *ue_privacy_requirements) {
	cJSON *item = NULL;
	OpenAPI_lnode_t *node = NULL;

	if(ue_privacy_requirements == NULL) {
		ogs_error(
			"OpenAPI_ue_privacy_requirements_convertToJSON() failed [UePrivacyRequirements]");
		return NULL;
	}

	item = cJSON_CreateObject();
	if(ue_privacy_requirements->lcs_service_auth_info) {
		cJSON *lcs_service_auth_info_local_JSON =
			OpenAPI_lcs_service_auth_convertToJSON(
				ue_privacy_requirements->lcs_service_auth_info);
		if(lcs_service_auth_info_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_ue_privacy_requirements_convertToJSON() failed [lcs_service_auth_info]");
			goto end;
		}
		cJSON_AddItemToObject(item, "lcsServiceAuthInfo",
		                      lcs_service_auth_info_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_ue_privacy_requirements_convertToJSON() failed [lcs_service_auth_info]");
			goto end;
		}
	}

	if(ue_privacy_requirements->is_code_word_check) {
		if(cJSON_AddBoolToObject(item, "codeWordCheck",
		                         ue_privacy_requirements->
		                         code_word_check) == NULL)
		{
			ogs_error(
				"OpenAPI_ue_privacy_requirements_convertToJSON() failed [code_word_check]");
			goto end;
		}
	}

end:
	return item;
}

OpenAPI_ue_privacy_requirements_t *OpenAPI_ue_privacy_requirements_parseFromJSON
        (cJSON *ue_privacy_requirementsJSON) {
	OpenAPI_ue_privacy_requirements_t *ue_privacy_requirements_local_var =
		NULL;
	OpenAPI_lnode_t *node = NULL;
	cJSON *lcs_service_auth_info = NULL;
	OpenAPI_lcs_service_auth_t *lcs_service_auth_info_local_nonprim = NULL;
	cJSON *code_word_check = NULL;
	lcs_service_auth_info =
		cJSON_GetObjectItemCaseSensitive(ue_privacy_requirementsJSON,
		                                 "lcsServiceAuthInfo");
	if(lcs_service_auth_info) {
		lcs_service_auth_info_local_nonprim =
			OpenAPI_lcs_service_auth_parseFromJSON(
				lcs_service_auth_info);
		if(!lcs_service_auth_info_local_nonprim) {
			ogs_error(
				"OpenAPI_lcs_service_auth_parseFromJSON failed [lcs_service_auth_info]");
			goto end;
		}
	}

	code_word_check =
		cJSON_GetObjectItemCaseSensitive(ue_privacy_requirementsJSON,
		                                 "codeWordCheck");
	if(code_word_check) {
		if(!cJSON_IsBool(code_word_check)) {
			ogs_error(
				"OpenAPI_ue_privacy_requirements_parseFromJSON() failed [code_word_check]");
			goto end;
		}
	}

	ue_privacy_requirements_local_var =
		OpenAPI_ue_privacy_requirements_create(
			lcs_service_auth_info ?
			lcs_service_auth_info_local_nonprim :
			NULL,
			code_word_check ? true : false,
			code_word_check ? code_word_check->valueint : 0
			);

	return ue_privacy_requirements_local_var;
end:
	if(lcs_service_auth_info_local_nonprim) {
		OpenAPI_lcs_service_auth_free(
			lcs_service_auth_info_local_nonprim);
		lcs_service_auth_info_local_nonprim = NULL;
	}
	return NULL;
}

OpenAPI_ue_privacy_requirements_t *OpenAPI_ue_privacy_requirements_copy(
	OpenAPI_ue_privacy_requirements_t	*dst,
	OpenAPI_ue_privacy_requirements_t	*src) {
	cJSON *item = NULL;
	char *content = NULL;

	ogs_assert(src);
	item = OpenAPI_ue_privacy_requirements_convertToJSON(src);
	if(!item) {
		ogs_error(
			"OpenAPI_ue_privacy_requirements_convertToJSON() failed");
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

	OpenAPI_ue_privacy_requirements_free(dst);
	dst = OpenAPI_ue_privacy_requirements_parseFromJSON(item);
	cJSON_Delete(item);

	return dst;
}
