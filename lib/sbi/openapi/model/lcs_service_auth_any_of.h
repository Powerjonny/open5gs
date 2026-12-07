/*
 * lcs_service_auth_any_of.h
 *
 *
 */

#ifndef _OpenAPI_lcs_service_auth_any_of_H_
#define _OpenAPI_lcs_service_auth_any_of_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum { OpenAPI_lcs_service_auth_any_of_NULL = 0,
	       OpenAPI_lcs_service_auth_any_of_LOCATION_ALLOWED_WITH_NOTIFICATION,
	       OpenAPI_lcs_service_auth_any_of_LOCATION_ALLOWED_WITHOUT_NOTIFICATION,
	       OpenAPI_lcs_service_auth_any_of_LOCATION_ALLOWED_WITHOUT_RESPONSE,
	       OpenAPI_lcs_service_auth_any_of_LOCATION_RESTRICTED_WITHOUT_RESPONSE,
	       OpenAPI_lcs_service_auth_any_of_NOTIFICATION_ONLY,
	       OpenAPI_lcs_service_auth_any_of_NOTIFICATION_AND_VERIFICATION_ONLY }
OpenAPI_lcs_service_auth_any_of_e;

char * OpenAPI_lcs_service_auth_any_of_ToString(
	OpenAPI_lcs_service_auth_any_of_e lcs_service_auth_any_of);

OpenAPI_lcs_service_auth_any_of_e OpenAPI_lcs_service_auth_any_of_FromString(
	char *lcs_service_auth_any_of);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_lcs_service_auth_any_of_H_ */
