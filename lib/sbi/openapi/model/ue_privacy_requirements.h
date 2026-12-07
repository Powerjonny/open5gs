/*
 * ue_privacy_requirements.h
 *
 * UE privacy requirements from (H)GMLC to the serving AMF or VGMLC(in the roaming case)  for the target UE
 */

#ifndef _OpenAPI_ue_privacy_requirements_H_
#define _OpenAPI_ue_privacy_requirements_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"
#include "lcs_service_auth.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OpenAPI_ue_privacy_requirements_s
        OpenAPI_ue_privacy_requirements_t;
typedef struct OpenAPI_ue_privacy_requirements_s {
	struct OpenAPI_lcs_service_auth_s *lcs_service_auth_info;
	bool is_code_word_check;
	int code_word_check;
} OpenAPI_ue_privacy_requirements_t;

OpenAPI_ue_privacy_requirements_t *OpenAPI_ue_privacy_requirements_create(
	OpenAPI_lcs_service_auth_t *lcs_service_auth_info,
	bool is_code_word_check, int code_word_check);
void OpenAPI_ue_privacy_requirements_free(
	OpenAPI_ue_privacy_requirements_t *ue_privacy_requirements);
OpenAPI_ue_privacy_requirements_t *OpenAPI_ue_privacy_requirements_parseFromJSON
        (cJSON *ue_privacy_requirementsJSON);
cJSON *OpenAPI_ue_privacy_requirements_convertToJSON(
	OpenAPI_ue_privacy_requirements_t *ue_privacy_requirements);
OpenAPI_ue_privacy_requirements_t *OpenAPI_ue_privacy_requirements_copy(
	OpenAPI_ue_privacy_requirements_t	*dst,
	OpenAPI_ue_privacy_requirements_t	*src);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_ue_privacy_requirements_H_ */
