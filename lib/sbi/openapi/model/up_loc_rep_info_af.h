/*
 * up_loc_rep_info_af.h
 *
 * Information for the location reporting over user plane
 */

#ifndef _OpenAPI_up_loc_rep_info_af_H_
#define _OpenAPI_up_loc_rep_info_af_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"
#include "up_cum_evt_rpt_criteria.h"
#include "up_loc_rep_addr_af.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OpenAPI_up_loc_rep_info_af_s OpenAPI_up_loc_rep_info_af_t;
typedef enum { OpenAPI_up_loc_rep_info_af_UPLOCREPAFIND_NULL = 0,
	       OpenAPI_up_loc_rep_info_af_UPLOCREPAFIND__true }
OpenAPI_up_loc_rep_info_af_up_loc_rep_af_ind_e;

char * OpenAPI_up_loc_rep_info_af_up_loc_rep_af_ind_ToString(
	OpenAPI_up_loc_rep_info_af_up_loc_rep_af_ind_e up_loc_rep_af_ind);

OpenAPI_up_loc_rep_info_af_up_loc_rep_af_ind_e
OpenAPI_up_loc_rep_info_af_up_loc_rep_af_ind_FromString(
	char *up_loc_rep_af_ind);
typedef struct OpenAPI_up_loc_rep_info_af_s {
	OpenAPI_up_loc_rep_info_af_up_loc_rep_af_ind_e up_loc_rep_af_ind;
	struct OpenAPI_up_loc_rep_addr_af_s *up_loc_rep_addr_af;
	struct OpenAPI_up_cum_evt_rpt_criteria_s *up_cum_evt_rpt_criteria;
} OpenAPI_up_loc_rep_info_af_t;

OpenAPI_up_loc_rep_info_af_t *OpenAPI_up_loc_rep_info_af_create(
	OpenAPI_up_loc_rep_info_af_up_loc_rep_af_ind_e	up_loc_rep_af_ind,
	OpenAPI_up_loc_rep_addr_af_t			*up_loc_rep_addr_af,
	OpenAPI_up_cum_evt_rpt_criteria_t		*up_cum_evt_rpt_criteria);
void OpenAPI_up_loc_rep_info_af_free(
	OpenAPI_up_loc_rep_info_af_t *up_loc_rep_info_af);
OpenAPI_up_loc_rep_info_af_t *OpenAPI_up_loc_rep_info_af_parseFromJSON(
	cJSON *up_loc_rep_info_afJSON);
cJSON *OpenAPI_up_loc_rep_info_af_convertToJSON(
	OpenAPI_up_loc_rep_info_af_t *up_loc_rep_info_af);
OpenAPI_up_loc_rep_info_af_t *OpenAPI_up_loc_rep_info_af_copy(
	OpenAPI_up_loc_rep_info_af_t *dst, OpenAPI_up_loc_rep_info_af_t *src);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_up_loc_rep_info_af_H_ */
