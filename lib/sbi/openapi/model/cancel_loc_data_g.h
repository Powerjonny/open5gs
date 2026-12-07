/*
 * cancel_loc_data_g.h
 *
 * Contains the input parameters in CancelLocation service operation
 */

#ifndef _OpenAPI_cancel_loc_data_g_H_
#define _OpenAPI_cancel_loc_data_g_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OpenAPI_cancel_loc_data_g_s OpenAPI_cancel_loc_data_g_t;
typedef enum { OpenAPI_cancel_loc_data_g_NRPPAPERIODICIND_NULL = 0,
	       OpenAPI_cancel_loc_data_g_NRPPAPERIODICIND__true }
OpenAPI_cancel_loc_data_g_nrppa_periodic_ind_e;

char * OpenAPI_cancel_loc_data_g_nrppa_periodic_ind_ToString(
	OpenAPI_cancel_loc_data_g_nrppa_periodic_ind_e nrppa_periodic_ind);

OpenAPI_cancel_loc_data_g_nrppa_periodic_ind_e
OpenAPI_cancel_loc_data_g_nrppa_periodic_ind_FromString(
	char *nrppa_periodic_ind);
typedef struct OpenAPI_cancel_loc_data_g_s {
	char *gpsi;
	char *supi;
	char *ext_group_id;
	char *int_group_id;
	char *hgmlc_call_back_uri;
	char *ldr_reference;
	char *lmf_identification;
	char *amf_id;
	OpenAPI_cancel_loc_data_g_nrppa_periodic_ind_e nrppa_periodic_ind;
} OpenAPI_cancel_loc_data_g_t;

OpenAPI_cancel_loc_data_g_t *OpenAPI_cancel_loc_data_g_create(char	*gpsi,
                                                              char	*supi,
                                                              char	*
                                                              ext_group_id,
                                                              char	*
                                                              int_group_id,
                                                              char *
                                                              hgmlc_call_back_uri,
                                                              char *
                                                              ldr_reference,
                                                              char *
                                                              lmf_identification,
                                                              char *amf_id,
                                                              OpenAPI_cancel_loc_data_g_nrppa_periodic_ind_e
                                                              nrppa_periodic_ind);
void OpenAPI_cancel_loc_data_g_free(
	OpenAPI_cancel_loc_data_g_t *cancel_loc_data_g);
OpenAPI_cancel_loc_data_g_t *OpenAPI_cancel_loc_data_g_parseFromJSON(
	cJSON *cancel_loc_data_gJSON);
cJSON *OpenAPI_cancel_loc_data_g_convertToJSON(
	OpenAPI_cancel_loc_data_g_t *cancel_loc_data_g);
OpenAPI_cancel_loc_data_g_t *OpenAPI_cancel_loc_data_g_copy(
	OpenAPI_cancel_loc_data_g_t *dst, OpenAPI_cancel_loc_data_g_t *src);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_cancel_loc_data_g_H_ */
