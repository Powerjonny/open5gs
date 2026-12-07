/*
 * loc_update_notification.h
 *
 * Location Update Notification
 */

#ifndef _OpenAPI_loc_update_notification_H_
#define _OpenAPI_loc_update_notification_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"
#include "accuracy_fulfilment_indicator.h"
#include "civic_address.h"
#include "geographic_area.h"
#include "lcs_qos_class.h"
#include "location_request_type.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OpenAPI_loc_update_notification_s
        OpenAPI_loc_update_notification_t;
typedef struct OpenAPI_loc_update_notification_s {
	char *gpsi;
	char *supi;
	OpenAPI_location_request_type_e location_request_type;
	struct OpenAPI_geographic_area_s *location_estimate;
	int age_of_location_estimate;
	char *timestamp_of_location_estimate;
	OpenAPI_accuracy_fulfilment_indicator_e accuracy_fulfilment_indicator;
	struct OpenAPI_civic_address_s *civic_address;
	OpenAPI_lcs_qos_class_e lcs_qos_class;
	char *af_id;
	char *service_identity;
} OpenAPI_loc_update_notification_t;

OpenAPI_loc_update_notification_t *OpenAPI_loc_update_notification_create(
	char *gpsi, char *supi,
	OpenAPI_location_request_type_e location_request_type,
	OpenAPI_geographic_area_t *location_estimate,
	int age_of_location_estimate, char *timestamp_of_location_estimate,
	OpenAPI_accuracy_fulfilment_indicator_e accuracy_fulfilment_indicator,
	OpenAPI_civic_address_t *civic_address,
	OpenAPI_lcs_qos_class_e lcs_qos_class, char *af_id,
	char *service_identity);
void OpenAPI_loc_update_notification_free(
	OpenAPI_loc_update_notification_t *loc_update_notification);
OpenAPI_loc_update_notification_t *OpenAPI_loc_update_notification_parseFromJSON
        (cJSON *loc_update_notificationJSON);
cJSON *OpenAPI_loc_update_notification_convertToJSON(
	OpenAPI_loc_update_notification_t *loc_update_notification);
OpenAPI_loc_update_notification_t *OpenAPI_loc_update_notification_copy(
	OpenAPI_loc_update_notification_t	*dst,
	OpenAPI_loc_update_notification_t	*src);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_loc_update_notification_H_ */
