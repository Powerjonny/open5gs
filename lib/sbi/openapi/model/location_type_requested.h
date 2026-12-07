/*
 * location_type_requested.h
 *
 *
 */

#ifndef _OpenAPI_location_type_requested_H_
#define _OpenAPI_location_type_requested_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum { OpenAPI_location_type_requested_NULL = 0,
	       OpenAPI_location_type_requested_CURRENT_LOCATION,
	       OpenAPI_location_type_requested_CURRENT_OR_LAST_KNOWN_LOCATION,
	       OpenAPI_location_type_requested_INITIAL_LOCATION,
	       OpenAPI_location_type_requested_NOTIFICATION_VERIFICATION_ONLY }
OpenAPI_location_type_requested_e;

char * OpenAPI_location_type_requested_ToString(
	OpenAPI_location_type_requested_e location_type_requested);

OpenAPI_location_type_requested_e OpenAPI_location_type_requested_FromString(
	char *location_type_requested);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_location_type_requested_H_ */
