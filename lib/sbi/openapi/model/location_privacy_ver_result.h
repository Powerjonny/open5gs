/*
 * location_privacy_ver_result.h
 *
 * The result of location privacy verification by UE
 */

#ifndef _OpenAPI_location_privacy_ver_result_H_
#define _OpenAPI_location_privacy_ver_result_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"
#include "location_privacy_ver_result_any_of.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OpenAPI_location_privacy_ver_result_s
        OpenAPI_location_privacy_ver_result_t;
typedef struct OpenAPI_location_privacy_ver_result_s {}
OpenAPI_location_privacy_ver_result_t;

OpenAPI_location_privacy_ver_result_t *
OpenAPI_location_privacy_ver_result_create();
void OpenAPI_location_privacy_ver_result_free(
	OpenAPI_location_privacy_ver_result_t *location_privacy_ver_result);
OpenAPI_location_privacy_ver_result_t *
OpenAPI_location_privacy_ver_result_parseFromJSON(
	cJSON *location_privacy_ver_resultJSON);
cJSON *OpenAPI_location_privacy_ver_result_convertToJSON(
	OpenAPI_location_privacy_ver_result_t *location_privacy_ver_result);
OpenAPI_location_privacy_ver_result_t *OpenAPI_location_privacy_ver_result_copy(
	OpenAPI_location_privacy_ver_result_t	*dst,
	OpenAPI_location_privacy_ver_result_t	*src);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_location_privacy_ver_result_H_ */
