/*
 * integrity_result_g.h
 *
 * Integrity Result.
 */

#ifndef _OpenAPI_integrity_result_g_H_
#define _OpenAPI_integrity_result_g_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"
#include "integrity_computing_entity_g.h"
#include "integrity_protection_level.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OpenAPI_integrity_result_g_s OpenAPI_integrity_result_g_t;
typedef struct OpenAPI_integrity_result_g_s {
	OpenAPI_integrity_computing_entity_g_e computing_entity;
	struct OpenAPI_integrity_protection_level_s *protection_level;
	bool is_integrity_req_met_ind;
	int integrity_req_met_ind;
	bool is_achieved_tir;
	int achieved_tir;
} OpenAPI_integrity_result_g_t;

OpenAPI_integrity_result_g_t *OpenAPI_integrity_result_g_create(
	OpenAPI_integrity_computing_entity_g_e computing_entity,
	OpenAPI_integrity_protection_level_t *protection_level,
	bool is_integrity_req_met_ind, int integrity_req_met_ind,
	bool is_achieved_tir, int achieved_tir);
void OpenAPI_integrity_result_g_free(
	OpenAPI_integrity_result_g_t *integrity_result_g);
OpenAPI_integrity_result_g_t *OpenAPI_integrity_result_g_parseFromJSON(
	cJSON *integrity_result_gJSON);
cJSON *OpenAPI_integrity_result_g_convertToJSON(
	OpenAPI_integrity_result_g_t *integrity_result_g);
OpenAPI_integrity_result_g_t *OpenAPI_integrity_result_g_copy(
	OpenAPI_integrity_result_g_t *dst, OpenAPI_integrity_result_g_t *src);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_integrity_result_g_H_ */
