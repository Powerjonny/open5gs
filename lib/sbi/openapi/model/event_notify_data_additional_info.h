/*
 * event_notify_data_additional_info.h
 *
 * Additional information to Event Notify Data
 */

#ifndef _OpenAPI_event_notify_data_additional_info_H_
#define _OpenAPI_event_notify_data_additional_info_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"
#include "event_notify_data_g.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OpenAPI_event_notify_data_additional_info_s
        OpenAPI_event_notify_data_additional_info_t;
typedef struct OpenAPI_event_notify_data_additional_info_s {
	OpenAPI_list_t *add_event_data_list;
} OpenAPI_event_notify_data_additional_info_t;

OpenAPI_event_notify_data_additional_info_t *
OpenAPI_event_notify_data_additional_info_create(
	OpenAPI_list_t *add_event_data_list);
void OpenAPI_event_notify_data_additional_info_free(
	OpenAPI_event_notify_data_additional_info_t *
	event_notify_data_additional_info);
OpenAPI_event_notify_data_additional_info_t *
OpenAPI_event_notify_data_additional_info_parseFromJSON(
	cJSON *event_notify_data_additional_infoJSON);
cJSON *OpenAPI_event_notify_data_additional_info_convertToJSON(
	OpenAPI_event_notify_data_additional_info_t *
	event_notify_data_additional_info);
OpenAPI_event_notify_data_additional_info_t *
OpenAPI_event_notify_data_additional_info_copy(
	OpenAPI_event_notify_data_additional_info_t	*dst,
	OpenAPI_event_notify_data_additional_info_t	*src);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_event_notify_data_additional_info_H_ */
