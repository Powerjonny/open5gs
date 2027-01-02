/*
 * input_data_g.h
 *
 * Contains the input parameters in ProvideLocation service operation
 */

#ifndef _OpenAPI_input_data_g_H_
#define _OpenAPI_input_data_g_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"
#include "area_event_info_ext.h"
#include "external_client_type.h"
#include "geographic_area.h"
#include "integrity_requirements.h"
#include "lcs_priority.h"
#include "ldr_type.h"
#include "location_qo_s.h"
#include "location_type_requested.h"
#include "lp_hap_type.h"
#include "mapped_location_qo_s_eps.h"
#include "motion_event_info.h"
#include "periodic_event_info.h"
#include "ranging_sl_result.h"
#include "related_ue_g.h"
#include "reporting_ind.h"
#include "supported_gad_shapes.h"
#include "ue_privacy_requirements.h"
#include "up_loc_rep_info_af.h"
#include "velocity_requested.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OpenAPI_input_data_g_s OpenAPI_input_data_g_t;
typedef enum { OpenAPI_input_data_g_MBSRPOSIND_NULL = 0,
	       OpenAPI_input_data_g_MBSRPOSIND__true }
OpenAPI_input_data_g_mbsr_pos_ind_e;

char * OpenAPI_input_data_g_mbsr_pos_ind_ToString(
	OpenAPI_input_data_g_mbsr_pos_ind_e mbsr_pos_ind);

OpenAPI_input_data_g_mbsr_pos_ind_e OpenAPI_input_data_g_mbsr_pos_ind_FromString
        (char *mbsr_pos_ind);
typedef enum { OpenAPI_input_data_g_MWABIND_NULL = 0,
	       OpenAPI_input_data_g_MWABIND__true }
OpenAPI_input_data_g_mwab_ind_e;

char * OpenAPI_input_data_g_mwab_ind_ToString(
	OpenAPI_input_data_g_mwab_ind_e mwab_ind);

OpenAPI_input_data_g_mwab_ind_e OpenAPI_input_data_g_mwab_ind_FromString(
	char *mwab_ind);
typedef struct OpenAPI_input_data_g_s {
	char *gpsi;
	char *supi;
	char *app_layer_id;
	char *ext_group_id;
	char *int_group_id;
	OpenAPI_external_client_type_e external_client_type;
	struct OpenAPI_location_qo_s_s *location_qo_s;
	OpenAPI_list_t *supported_gad_shapes;
	char *service_identity;
	OpenAPI_list_t *service_coverage;
	OpenAPI_ldr_type_e ldr_type;
	struct OpenAPI_periodic_event_info_s *periodic_event_info;
	struct OpenAPI_area_event_info_ext_s *area_event_info;
	struct OpenAPI_motion_event_info_s *motion_event_info;
	char *ldr_reference;
	char *hgmlc_call_back_uri;
	char *event_notification_uri;
	char *external_client_identification;
	char *af_id;
	struct OpenAPI_ue_privacy_requirements_s *ue_privacy_requirements;
	bool is_lcs_service_type;
	int lcs_service_type;
	OpenAPI_velocity_requested_e velocity_requested;
	OpenAPI_lcs_priority_e priority;
	OpenAPI_location_type_requested_e location_type_requested;
	bool is_maximum_age_of_location_estimate;
	int maximum_age_of_location_estimate;
	char *amf_id;
	char *code_word;
	char *scheduled_loc_time;
	bool is_reliable_loc_req;
	int reliable_loc_req;
	char *serving_lmf_id;
	OpenAPI_lp_hap_type_e lp_hap_type;
	struct OpenAPI_geographic_area_s *evt_rpt_expected_area;
	struct OpenAPI_reporting_ind_s *reporting_ind;
	struct OpenAPI_integrity_requirements_s *integrity_requirements;
	struct OpenAPI_up_loc_rep_info_af_s *up_loc_rep_info_af;
	OpenAPI_list_t *requested_ranging_sl_result;
	OpenAPI_list_t *related_ues;
	struct OpenAPI_mapped_location_qo_s_eps_s *mapped_qo_s_eps;
	bool is_coordinate_id;
	int coordinate_id;
	OpenAPI_input_data_g_mbsr_pos_ind_e mbsr_pos_ind;
	OpenAPI_input_data_g_mwab_ind_e mwab_ind;
} OpenAPI_input_data_g_t;

OpenAPI_input_data_g_t *OpenAPI_input_data_g_create(char *gpsi, char *supi,
                                                    char *app_layer_id,
                                                    char *ext_group_id,
                                                    char *int_group_id,
                                                    OpenAPI_external_client_type_e
                                                    external_client_type,
                                                    OpenAPI_location_qo_s_t *
                                                    location_qo_s,
                                                    OpenAPI_list_t *
                                                    supported_gad_shapes,
                                                    char *service_identity,
                                                    OpenAPI_list_t *
                                                    service_coverage,
                                                    OpenAPI_ldr_type_e ldr_type,
                                                    OpenAPI_periodic_event_info_t
                                                    *periodic_event_info,
                                                    OpenAPI_area_event_info_ext_t
                                                    *area_event_info,
                                                    OpenAPI_motion_event_info_t
                                                    *motion_event_info,
                                                    char *ldr_reference,
                                                    char *hgmlc_call_back_uri,
                                                    char *event_notification_uri,
                                                    char *
                                                    external_client_identification,
                                                    char *af_id,
                                                    OpenAPI_ue_privacy_requirements_t
                                                    *ue_privacy_requirements,
                                                    bool is_lcs_service_type,
                                                    int lcs_service_type,
                                                    OpenAPI_velocity_requested_e
                                                    velocity_requested,
                                                    OpenAPI_lcs_priority_e
                                                    priority,
                                                    OpenAPI_location_type_requested_e
                                                    location_type_requested,
                                                    bool
                                                    is_maximum_age_of_location_estimate,
                                                    int
                                                    maximum_age_of_location_estimate,
                                                    char *amf_id,
                                                    char *code_word,
                                                    char *scheduled_loc_time,
                                                    bool is_reliable_loc_req,
                                                    int reliable_loc_req,
                                                    char *serving_lmf_id,
                                                    OpenAPI_lp_hap_type_e
                                                    lp_hap_type,
                                                    OpenAPI_geographic_area_t *
                                                    evt_rpt_expected_area,
                                                    OpenAPI_reporting_ind_t *
                                                    reporting_ind,
                                                    OpenAPI_integrity_requirements_t
                                                    *integrity_requirements,
                                                    OpenAPI_up_loc_rep_info_af_t
                                                    *up_loc_rep_info_af,
                                                    OpenAPI_list_t *
                                                    requested_ranging_sl_result,
                                                    OpenAPI_list_t *related_ues,
                                                    OpenAPI_mapped_location_qo_s_eps_t
                                                    *mapped_qo_s_eps,
                                                    bool is_coordinate_id,
                                                    int coordinate_id,
                                                    OpenAPI_input_data_g_mbsr_pos_ind_e
                                                    mbsr_pos_ind,
                                                    OpenAPI_input_data_g_mwab_ind_e
                                                    mwab_ind);
void OpenAPI_input_data_g_free(OpenAPI_input_data_g_t *input_data_g);
OpenAPI_input_data_g_t *OpenAPI_input_data_g_parseFromJSON(
	cJSON *input_data_gJSON);
cJSON *OpenAPI_input_data_g_convertToJSON(OpenAPI_input_data_g_t *input_data_g);
OpenAPI_input_data_g_t *OpenAPI_input_data_g_copy(
	OpenAPI_input_data_g_t	*dst,
	OpenAPI_input_data_g_t
	                        *src);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_input_data_g_H_ */
