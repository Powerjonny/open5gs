/*
 * area_event_info_addition.h
 *
 * Additional information for Extended Area event information
 */

#ifndef _OpenAPI_area_event_info_addition_H_
#define _OpenAPI_area_event_info_addition_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"
#include "geographic_area.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OpenAPI_area_event_info_addition_s
        OpenAPI_area_event_info_addition_t;
typedef struct OpenAPI_area_event_info_addition_s {
	OpenAPI_list_t *geo_area_list;
	bool is_ignore_area_def_ind;
	int ignore_area_def_ind;
	bool is_additional_check_ind;
	int additional_check_ind;
} OpenAPI_area_event_info_addition_t;

OpenAPI_area_event_info_addition_t *OpenAPI_area_event_info_addition_create(
	OpenAPI_list_t *geo_area_list, bool is_ignore_area_def_ind,
	int ignore_area_def_ind, bool is_additional_check_ind,
	int additional_check_ind);
void OpenAPI_area_event_info_addition_free(
	OpenAPI_area_event_info_addition_t *area_event_info_addition);
OpenAPI_area_event_info_addition_t *
OpenAPI_area_event_info_addition_parseFromJSON(
	cJSON *area_event_info_additionJSON);
cJSON *OpenAPI_area_event_info_addition_convertToJSON(
	OpenAPI_area_event_info_addition_t *area_event_info_addition);
OpenAPI_area_event_info_addition_t *OpenAPI_area_event_info_addition_copy(
	OpenAPI_area_event_info_addition_t	*dst,
	OpenAPI_area_event_info_addition_t	*src);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_area_event_info_addition_H_ */
