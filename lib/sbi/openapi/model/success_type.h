/*
 * success_type.h
 *
 *
 */

#ifndef _OpenAPI_success_type_H_
#define _OpenAPI_success_type_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum { OpenAPI_success_type_NULL = 0,
	       OpenAPI_success_type_SUCCESS_COMPLETELY,
	       OpenAPI_success_type_SUCCESS_PARTIALLY } OpenAPI_success_type_e;

char * OpenAPI_success_type_ToString(OpenAPI_success_type_e success_type);

OpenAPI_success_type_e OpenAPI_success_type_FromString(char *success_type);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_success_type_H_ */
