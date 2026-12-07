/*
 * location_request_type.h
 *
 *
 */

#ifndef _OpenAPI_location_request_type_H_
#define _OpenAPI_location_request_type_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum { OpenAPI_location_request_type_NULL = 0,
	       OpenAPI_location_request_type_NI_LR,
	       OpenAPI_location_request_type_MT_LR,
	       OpenAPI_location_request_type_MO_LR }
OpenAPI_location_request_type_e;

char * OpenAPI_location_request_type_ToString(
	OpenAPI_location_request_type_e location_request_type);

OpenAPI_location_request_type_e OpenAPI_location_request_type_FromString(
	char *location_request_type);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_location_request_type_H_ */
