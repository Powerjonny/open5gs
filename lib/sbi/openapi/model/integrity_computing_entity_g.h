/*
 * integrity_computing_entity_g.h
 *
 *
 */

#ifndef _OpenAPI_integrity_computing_entity_g_H_
#define _OpenAPI_integrity_computing_entity_g_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum { OpenAPI_integrity_computing_entity_g_NULL = 0,
	       OpenAPI_integrity_computing_entity_g_UE,
	       OpenAPI_integrity_computing_entity_g_LMF,
	       OpenAPI_integrity_computing_entity_g_BOTH }
OpenAPI_integrity_computing_entity_g_e;

char * OpenAPI_integrity_computing_entity_g_ToString(
	OpenAPI_integrity_computing_entity_g_e integrity_computing_entity_g);

OpenAPI_integrity_computing_entity_g_e
OpenAPI_integrity_computing_entity_g_FromString(
	char *integrity_computing_entity_g);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_integrity_computing_entity_g_H_ */
