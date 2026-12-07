/*
 * pseudonym_indicator.h
 *
 *
 */

#ifndef _OpenAPI_pseudonym_indicator_H_
#define _OpenAPI_pseudonym_indicator_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum { OpenAPI_pseudonym_indicator_NULL = 0,
	       OpenAPI_pseudonym_indicator_PSEUDONYM_REQUESTED,
	       OpenAPI_pseudonym_indicator_PSEUDONYM_NOT_REQUESTED }
OpenAPI_pseudonym_indicator_e;

char * OpenAPI_pseudonym_indicator_ToString(
	OpenAPI_pseudonym_indicator_e pseudonym_indicator);

OpenAPI_pseudonym_indicator_e OpenAPI_pseudonym_indicator_FromString(
	char *pseudonym_indicator);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_pseudonym_indicator_H_ */
