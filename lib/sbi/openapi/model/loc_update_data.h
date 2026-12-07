/*
 * loc_update_data.h
 *
 * Contains the input parameters in LocationUpdate service operation
 */

#ifndef _OpenAPI_loc_update_data_H_
#define _OpenAPI_loc_update_data_H_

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
#include "pseudonym_indicator.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OpenAPI_loc_update_data_s OpenAPI_loc_update_data_t;
typedef struct OpenAPI_loc_update_data_s {
	char *gpsi;
	char *supi;
	OpenAPI_pseudonym_indicator_e pseudonym_indicator;
	OpenAPI_location_request_type_e location_request_type;
	struct OpenAPI_geographic_area_s *location_estimate;
	int age_of_location_estimate;
	char *timestamp_of_location_estimate;
	OpenAPI_accuracy_fulfilment_indicator_e accuracy_fulfilment_indicator;
	struct OpenAPI_civic_address_s *civic_address;
	OpenAPI_lcs_qos_class_e lcs_qos_class;
	char *external_client_identification;
	char *af_id;
	char *gmlc_number;
	bool is_lcs_service_type;
	int lcs_service_type;
} OpenAPI_loc_update_data_t;

OpenAPI_loc_update_data_t *OpenAPI_loc_update_data_create(char	*gpsi,
                                                          char	*supi,
                                                          OpenAPI_pseudonym_indicator_e
                                                          pseudonym_indicator,
                                                          OpenAPI_location_request_type_e
                                                          location_request_type,
                                                          OpenAPI_geographic_area_t
                                                          *location_estimate,
                                                          int
                                                          age_of_location_estimate,
                                                          char *
                                                          timestamp_of_location_estimate,
                                                          OpenAPI_accuracy_fulfilment_indicator_e
                                                          accuracy_fulfilment_indicator,
                                                          OpenAPI_civic_address_t
                                                          *civic_address,
                                                          OpenAPI_lcs_qos_class_e
                                                          lcs_qos_class,
                                                          char *
                                                          external_client_identification,
                                                          char	*af_id,
                                                          char	*gmlc_number,
                                                          bool
                                                          is_lcs_service_type,
                                                          int lcs_service_type);
void OpenAPI_loc_update_data_free(OpenAPI_loc_update_data_t *loc_update_data);
OpenAPI_loc_update_data_t *OpenAPI_loc_update_data_parseFromJSON(
	cJSON *loc_update_dataJSON);
cJSON *OpenAPI_loc_update_data_convertToJSON(
	OpenAPI_loc_update_data_t *loc_update_data);
OpenAPI_loc_update_data_t *OpenAPI_loc_update_data_copy(
	OpenAPI_loc_update_data_t *dst, OpenAPI_loc_update_data_t *src);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_loc_update_data_H_ */
