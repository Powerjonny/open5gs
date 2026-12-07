/*
 * failure_cause_g.h
 *
 *
 */

#ifndef _OpenAPI_failure_cause_g_H_
#define _OpenAPI_failure_cause_g_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum { OpenAPI_failure_cause_g_NULL = 0,
	       OpenAPI_failure_cause_g_POSITIONING_DENIED,
	       OpenAPI_failure_cause_g_UNSUPPORTED_BY_UE,
	       OpenAPI_failure_cause_g_NOT_REGISTED_UE,
	       OpenAPI_failure_cause_g_UNSPECIFIED } OpenAPI_failure_cause_g_e;

char * OpenAPI_failure_cause_g_ToString(
	OpenAPI_failure_cause_g_e failure_cause_g);

OpenAPI_failure_cause_g_e OpenAPI_failure_cause_g_FromString(
	char *failure_cause_g);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_failure_cause_g_H_ */
