/*
 * location_privacy_ver_result_any_of.h
 *
 *
 */

#ifndef _OpenAPI_location_privacy_ver_result_any_of_H_
#define _OpenAPI_location_privacy_ver_result_any_of_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum { OpenAPI_location_privacy_ver_result_any_of_NULL = 0,
	       OpenAPI_location_privacy_ver_result_any_of_LOCATION_ALLOWED,
	       OpenAPI_location_privacy_ver_result_any_of_LOCATION_NOT_ALLOWED,
	       OpenAPI_location_privacy_ver_result_any_of_RESPONSE_TIME_OUT }
OpenAPI_location_privacy_ver_result_any_of_e;

char * OpenAPI_location_privacy_ver_result_any_of_ToString(
	OpenAPI_location_privacy_ver_result_any_of_e
	location_privacy_ver_result_any_of);

OpenAPI_location_privacy_ver_result_any_of_e
OpenAPI_location_privacy_ver_result_any_of_FromString(
	char *location_privacy_ver_result_any_of);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_location_privacy_ver_result_any_of_H_ */
