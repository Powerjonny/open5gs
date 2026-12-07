/*
 * privacy_check_id_mapping_resp_data.h
 *
 * Privacy Check Id Mapping Response Data
 */

#ifndef _OpenAPI_privacy_check_id_mapping_resp_data_H_
#define _OpenAPI_privacy_check_id_mapping_resp_data_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OpenAPI_privacy_check_id_mapping_resp_data_s
        OpenAPI_privacy_check_id_mapping_resp_data_t;
typedef struct OpenAPI_privacy_check_id_mapping_resp_data_s {
	OpenAPI_list_t *app_layer_ids;
	OpenAPI_list_t *gpsi_list;
} OpenAPI_privacy_check_id_mapping_resp_data_t;

OpenAPI_privacy_check_id_mapping_resp_data_t *
OpenAPI_privacy_check_id_mapping_resp_data_create(
	OpenAPI_list_t *app_layer_ids,
	OpenAPI_list_t	      *
	gpsi_list);
void OpenAPI_privacy_check_id_mapping_resp_data_free(
	OpenAPI_privacy_check_id_mapping_resp_data_t *
	privacy_check_id_mapping_resp_data);
OpenAPI_privacy_check_id_mapping_resp_data_t *
OpenAPI_privacy_check_id_mapping_resp_data_parseFromJSON(
	cJSON *privacy_check_id_mapping_resp_dataJSON);
cJSON *OpenAPI_privacy_check_id_mapping_resp_data_convertToJSON(
	OpenAPI_privacy_check_id_mapping_resp_data_t *
	privacy_check_id_mapping_resp_data);
OpenAPI_privacy_check_id_mapping_resp_data_t *
OpenAPI_privacy_check_id_mapping_resp_data_copy(
	OpenAPI_privacy_check_id_mapping_resp_data_t	*dst,
	OpenAPI_privacy_check_id_mapping_resp_data_t	*src);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_privacy_check_id_mapping_resp_data_H_ */
