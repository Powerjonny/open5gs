/*
 * event_notify_data_g.h
 *
 * Contains the input parameters for the target UE in EventNotify Notification  service operation
 */

#ifndef _OpenAPI_event_notify_data_g_H_
#define _OpenAPI_event_notify_data_g_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"
#include "accuracy_fulfilment_indicator.h"
#include "civic_address.h"
#include "event_notify_data_type.h"
#include "failure_cause_g.h"
#include "geographic_area.h"
#include "gnss_positioning_method_and_usage.h"
#include "high_accuracy_gnss_metrics.h"
#include "indoor_outdoor_ind.h"
#include "integrity_result_g.h"
#include "local_area.h"
#include "los_nlos_measure_ind.h"
#include "minor_location_qo_s.h"
#include "model_2_d_relative_location.h"
#include "model_3_d_relative_location.h"
#include "positioning_method_and_usage.h"
#include "range_direction.h"
#include "termination_cause.h"
#include "velocity_estimate.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OpenAPI_event_notify_data_g_s OpenAPI_event_notify_data_g_t;
typedef enum { OpenAPI_event_notify_data_g_NRPPAPERIODICIND_NULL = 0,
	       OpenAPI_event_notify_data_g_NRPPAPERIODICIND__true }
OpenAPI_event_notify_data_g_nrppa_periodic_ind_e;

char * OpenAPI_event_notify_data_g_nrppa_periodic_ind_ToString(
	OpenAPI_event_notify_data_g_nrppa_periodic_ind_e nrppa_periodic_ind);

OpenAPI_event_notify_data_g_nrppa_periodic_ind_e
OpenAPI_event_notify_data_g_nrppa_periodic_ind_FromString(
	char *nrppa_periodic_ind);
typedef struct OpenAPI_event_notify_data_g_s {
	char *gpsi;
	char *supi;
	char *ldr_reference;
	OpenAPI_event_notify_data_type_e event_notify_data_type;
	struct OpenAPI_geographic_area_s *location_estimate;
	struct OpenAPI_civic_address_s *civic_address;
	struct OpenAPI_local_area_s *local_location_estimate;
	bool is_age_of_location_estimate;
	int age_of_location_estimate;
	char *timestamp_of_location_estimate;
	OpenAPI_list_t *positioning_data_list;
	OpenAPI_list_t *gnss_positioning_data_list;
	char *lmf_identification;
	char *amf_id;
	OpenAPI_termination_cause_e termination_cause;
	struct OpenAPI_velocity_estimate_s *velocity_estimate;
	bool is_altitude;
	double altitude;
	char *target_node;
	OpenAPI_accuracy_fulfilment_indicator_e accuracy_fulfilment_indicator;
	OpenAPI_failure_cause_g_e failure_cause;
	struct OpenAPI_minor_location_qo_s_s *achieved_qos;
	struct OpenAPI_high_accuracy_gnss_metrics_s *ha_gnss_metrics;
	OpenAPI_los_nlos_measure_ind_e los_nlos_measure_ind;
	bool is_up_loc_rep_stat_af;
	int up_loc_rep_stat_af;
	OpenAPI_indoor_outdoor_ind_e indoor_outdoor_ind;
	char *related_applicationlayer_id;
	struct OpenAPI_range_direction_s *distance_direction;
	struct OpenAPI_model_2_d_relative_location_s *_2d_relative_location;
	struct OpenAPI_model_3_d_relative_location_s *_3d_relative_location;
	struct OpenAPI_velocity_estimate_s *relative_velocity;
	struct OpenAPI_integrity_result_g_s *integrity_result;
	OpenAPI_event_notify_data_g_nrppa_periodic_ind_e nrppa_periodic_ind;
} OpenAPI_event_notify_data_g_t;

OpenAPI_event_notify_data_g_t *OpenAPI_event_notify_data_g_create(char	*gpsi,
                                                                  char	*supi,
                                                                  char *
                                                                  ldr_reference,
                                                                  OpenAPI_event_notify_data_type_e
                                                                  event_notify_data_type,
                                                                  OpenAPI_geographic_area_t
                                                                  *
                                                                  location_estimate,
                                                                  OpenAPI_civic_address_t
                                                                  *
                                                                        civic_address,
                                                                  OpenAPI_local_area_t
                                                                  *
                                                                        local_location_estimate,
                                                                  bool
                                                                  is_age_of_location_estimate,
                                                                  int
                                                                  age_of_location_estimate,
                                                                  char *
                                                                  timestamp_of_location_estimate,
                                                                  OpenAPI_list_t
                                                                  *
                                                                  positioning_data_list,
                                                                  OpenAPI_list_t
                                                                  *
                                                                  gnss_positioning_data_list,
                                                                  char	*
                                                                        lmf_identification,
                                                                  char	*amf_id,
                                                                  OpenAPI_termination_cause_e
                                                                  termination_cause,
                                                                  OpenAPI_velocity_estimate_t
                                                                  *
                                                                  velocity_estimate,
                                                                  bool
                                                                  is_altitude,
                                                                  double
                                                                  altitude,
                                                                  char *
                                                                  target_node,
                                                                  OpenAPI_accuracy_fulfilment_indicator_e
                                                                  accuracy_fulfilment_indicator,
                                                                  OpenAPI_failure_cause_g_e
                                                                  failure_cause,
                                                                  OpenAPI_minor_location_qo_s_t
                                                                  *
                                                                        achieved_qos,
                                                                  OpenAPI_high_accuracy_gnss_metrics_t
                                                                  *
                                                                        ha_gnss_metrics,
                                                                  OpenAPI_los_nlos_measure_ind_e
                                                                  los_nlos_measure_ind,
                                                                  bool
                                                                  is_up_loc_rep_stat_af,
                                                                  int
                                                                  up_loc_rep_stat_af,
                                                                  OpenAPI_indoor_outdoor_ind_e
                                                                  indoor_outdoor_ind,
                                                                  char *
                                                                  related_applicationlayer_id,
                                                                  OpenAPI_range_direction_t
                                                                  *
                                                                  distance_direction,
                                                                  OpenAPI_model_2_d_relative_location_t
                                                                  *
                                                                  _2d_relative_location,
                                                                  OpenAPI_model_3_d_relative_location_t
                                                                  *
                                                                  _3d_relative_location,
                                                                  OpenAPI_velocity_estimate_t
                                                                  *
                                                                  relative_velocity,
                                                                  OpenAPI_integrity_result_g_t
                                                                  *
                                                                  integrity_result,
                                                                  OpenAPI_event_notify_data_g_nrppa_periodic_ind_e
                                                                  nrppa_periodic_ind);
void OpenAPI_event_notify_data_g_free(
	OpenAPI_event_notify_data_g_t *event_notify_data_g);
OpenAPI_event_notify_data_g_t *OpenAPI_event_notify_data_g_parseFromJSON(
	cJSON *event_notify_data_gJSON);
cJSON *OpenAPI_event_notify_data_g_convertToJSON(
	OpenAPI_event_notify_data_g_t *event_notify_data_g);
OpenAPI_event_notify_data_g_t *OpenAPI_event_notify_data_g_copy(
	OpenAPI_event_notify_data_g_t *dst, OpenAPI_event_notify_data_g_t *src);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_event_notify_data_g_H_ */
