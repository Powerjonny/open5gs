/*
 * privacy_check_id_mapping_req_data.h
 *
 * Privacy Check Id Mapping Request Data
 */

#ifndef _OpenAPI_privacy_check_id_mapping_req_data_H_
#define _OpenAPI_privacy_check_id_mapping_req_data_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OpenAPI_privacy_check_id_mapping_req_data_s
        OpenAPI_privacy_check_id_mapping_req_data_t;
typedef struct OpenAPI_privacy_check_id_mapping_req_data_s {
	OpenAPI_list_t *gpsi_list;
	OpenAPI_list_t *app_layer_ids;
	char *external_client_id;
	char *af_id;
} OpenAPI_privacy_check_id_mapping_req_data_t;

OpenAPI_privacy_check_id_mapping_req_data_t *
OpenAPI_privacy_check_id_mapping_req_data_create(OpenAPI_list_t *gpsi_list,
                                                 OpenAPI_list_t *app_layer_ids,
                                                 char		*
                                                 external_client_id,
                                                 char *af_id);
void OpenAPI_privacy_check_id_mapping_req_data_free(
	OpenAPI_privacy_check_id_mapping_req_data_t *
	privacy_check_id_mapping_req_data);
OpenAPI_privacy_check_id_mapping_req_data_t *
OpenAPI_privacy_check_id_mapping_req_data_parseFromJSON(
	cJSON *privacy_check_id_mapping_req_dataJSON);
cJSON *OpenAPI_privacy_check_id_mapping_req_data_convertToJSON(
	OpenAPI_privacy_check_id_mapping_req_data_t *
	privacy_check_id_mapping_req_data);
OpenAPI_privacy_check_id_mapping_req_data_t *
OpenAPI_privacy_check_id_mapping_req_data_copy(
	OpenAPI_privacy_check_id_mapping_req_data_t	*dst,
	OpenAPI_privacy_check_id_mapping_req_data_t	*src);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_privacy_check_id_mapping_req_data_H_ */
