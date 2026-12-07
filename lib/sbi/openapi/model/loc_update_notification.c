#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "loc_update_notification.h"

OpenAPI_loc_update_notification_t *OpenAPI_loc_update_notification_create(
	char *gpsi, char *supi,
	OpenAPI_location_request_type_e location_request_type,
	OpenAPI_geographic_area_t *location_estimate,
	int age_of_location_estimate, char *timestamp_of_location_estimate,
	OpenAPI_accuracy_fulfilment_indicator_e accuracy_fulfilment_indicator,
	OpenAPI_civic_address_t *civic_address,
	OpenAPI_lcs_qos_class_e lcs_qos_class, char *af_id,
	char *service_identity) {
	OpenAPI_loc_update_notification_t *loc_update_notification_local_var =
		ogs_malloc(sizeof(OpenAPI_loc_update_notification_t));
	ogs_assert(loc_update_notification_local_var);

	loc_update_notification_local_var->gpsi = gpsi;
	loc_update_notification_local_var->supi = supi;
	loc_update_notification_local_var->location_request_type =
		location_request_type;
	loc_update_notification_local_var->location_estimate =
		location_estimate;
	loc_update_notification_local_var->age_of_location_estimate =
		age_of_location_estimate;
	loc_update_notification_local_var->timestamp_of_location_estimate =
		timestamp_of_location_estimate;
	loc_update_notification_local_var->accuracy_fulfilment_indicator =
		accuracy_fulfilment_indicator;
	loc_update_notification_local_var->civic_address = civic_address;
	loc_update_notification_local_var->lcs_qos_class = lcs_qos_class;
	loc_update_notification_local_var->af_id = af_id;
	loc_update_notification_local_var->service_identity = service_identity;

	return loc_update_notification_local_var;
}

void OpenAPI_loc_update_notification_free(
	OpenAPI_loc_update_notification_t *loc_update_notification) {
	OpenAPI_lnode_t *node = NULL;

	if(NULL == loc_update_notification) {
		return;
	}
	if(loc_update_notification->gpsi) {
		ogs_free(loc_update_notification->gpsi);
		loc_update_notification->gpsi = NULL;
	}
	if(loc_update_notification->supi) {
		ogs_free(loc_update_notification->supi);
		loc_update_notification->supi = NULL;
	}
	if(loc_update_notification->location_estimate) {
		OpenAPI_geographic_area_free(
			loc_update_notification->location_estimate);
		loc_update_notification->location_estimate = NULL;
	}
	if(loc_update_notification->timestamp_of_location_estimate) {
		ogs_free(
			loc_update_notification->timestamp_of_location_estimate);
		loc_update_notification->timestamp_of_location_estimate = NULL;
	}
	if(loc_update_notification->civic_address) {
		OpenAPI_civic_address_free(
			loc_update_notification->civic_address);
		loc_update_notification->civic_address = NULL;
	}
	if(loc_update_notification->af_id) {
		ogs_free(loc_update_notification->af_id);
		loc_update_notification->af_id = NULL;
	}
	if(loc_update_notification->service_identity) {
		ogs_free(loc_update_notification->service_identity);
		loc_update_notification->service_identity = NULL;
	}
	ogs_free(loc_update_notification);
}

cJSON *OpenAPI_loc_update_notification_convertToJSON(
	OpenAPI_loc_update_notification_t *loc_update_notification) {
	cJSON *item = NULL;
	OpenAPI_lnode_t *node = NULL;

	if(loc_update_notification == NULL) {
		ogs_error(
			"OpenAPI_loc_update_notification_convertToJSON() failed [LocUpdateNotification]");
		return NULL;
	}

	item = cJSON_CreateObject();
	if(loc_update_notification->gpsi) {
		if(cJSON_AddStringToObject(item, "gpsi",
		                           loc_update_notification->gpsi) ==
		   NULL)
		{
			ogs_error(
				"OpenAPI_loc_update_notification_convertToJSON() failed [gpsi]");
			goto end;
		}
	}

	if(loc_update_notification->supi) {
		if(cJSON_AddStringToObject(item, "supi",
		                           loc_update_notification->supi) ==
		   NULL)
		{
			ogs_error(
				"OpenAPI_loc_update_notification_convertToJSON() failed [supi]");
			goto end;
		}
	}

	if(loc_update_notification->location_request_type ==
	   OpenAPI_location_request_type_NULL)
	{
		ogs_error(
			"OpenAPI_loc_update_notification_convertToJSON() failed [location_request_type]");
		return NULL;
	}
	if(cJSON_AddStringToObject(item, "locationRequestType",
	                           OpenAPI_location_request_type_ToString(
					   loc_update_notification->
					   location_request_type)) == NULL)
	{
		ogs_error(
			"OpenAPI_loc_update_notification_convertToJSON() failed [location_request_type]");
		goto end;
	}

	if(!loc_update_notification->location_estimate) {
		ogs_error(
			"OpenAPI_loc_update_notification_convertToJSON() failed [location_estimate]");
		return NULL;
	}
	cJSON *location_estimate_local_JSON =
		OpenAPI_geographic_area_convertToJSON(
			loc_update_notification->location_estimate);
	if(location_estimate_local_JSON == NULL) {
		ogs_error(
			"OpenAPI_loc_update_notification_convertToJSON() failed [location_estimate]");
		goto end;
	}
	cJSON_AddItemToObject(item, "locationEstimate",
	                      location_estimate_local_JSON);
	if(item->child == NULL) {
		ogs_error(
			"OpenAPI_loc_update_notification_convertToJSON() failed [location_estimate]");
		goto end;
	}

	if(cJSON_AddNumberToObject(item, "ageOfLocationEstimate",
	                           loc_update_notification->
	                           age_of_location_estimate) == NULL)
	{
		ogs_error(
			"OpenAPI_loc_update_notification_convertToJSON() failed [age_of_location_estimate]");
		goto end;
	}

	if(loc_update_notification->timestamp_of_location_estimate) {
		if(cJSON_AddStringToObject(item, "timestampOfLocationEstimate",
		                           loc_update_notification->
		                           timestamp_of_location_estimate) ==
		   NULL)
		{
			ogs_error(
				"OpenAPI_loc_update_notification_convertToJSON() failed [timestamp_of_location_estimate]");
			goto end;
		}
	}

	if(loc_update_notification->accuracy_fulfilment_indicator ==
	   OpenAPI_accuracy_fulfilment_indicator_NULL)
	{
		ogs_error(
			"OpenAPI_loc_update_notification_convertToJSON() failed [accuracy_fulfilment_indicator]");
		return NULL;
	}
	if(cJSON_AddStringToObject(item, "accuracyFulfilmentIndicator",
	                           OpenAPI_accuracy_fulfilment_indicator_ToString
	                                   (loc_update_notification->
	                                   accuracy_fulfilment_indicator)) ==
	   NULL)
	{
		ogs_error(
			"OpenAPI_loc_update_notification_convertToJSON() failed [accuracy_fulfilment_indicator]");
		goto end;
	}

	if(loc_update_notification->civic_address) {
		cJSON *civic_address_local_JSON =
			OpenAPI_civic_address_convertToJSON(
				loc_update_notification->civic_address);
		if(civic_address_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_loc_update_notification_convertToJSON() failed [civic_address]");
			goto end;
		}
		cJSON_AddItemToObject(item, "civicAddress",
		                      civic_address_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_loc_update_notification_convertToJSON() failed [civic_address]");
			goto end;
		}
	}

	if(loc_update_notification->lcs_qos_class ==
	   OpenAPI_lcs_qos_class_NULL)
	{
		ogs_error(
			"OpenAPI_loc_update_notification_convertToJSON() failed [lcs_qos_class]");
		return NULL;
	}
	if(cJSON_AddStringToObject(item, "lcsQosClass",
	                           OpenAPI_lcs_qos_class_ToString(
					   loc_update_notification->
					   lcs_qos_class)) == NULL)
	{
		ogs_error(
			"OpenAPI_loc_update_notification_convertToJSON() failed [lcs_qos_class]");
		goto end;
	}

	if(loc_update_notification->af_id) {
		if(cJSON_AddStringToObject(item, "afId",
		                           loc_update_notification->af_id) ==
		   NULL)
		{
			ogs_error(
				"OpenAPI_loc_update_notification_convertToJSON() failed [af_id]");
			goto end;
		}
	}

	if(loc_update_notification->service_identity) {
		if(cJSON_AddStringToObject(item, "serviceIdentity",
		                           loc_update_notification->
		                           service_identity) == NULL)
		{
			ogs_error(
				"OpenAPI_loc_update_notification_convertToJSON() failed [service_identity]");
			goto end;
		}
	}

end:
	return item;
}

OpenAPI_loc_update_notification_t *OpenAPI_loc_update_notification_parseFromJSON
        (cJSON *loc_update_notificationJSON) {
	OpenAPI_loc_update_notification_t *loc_update_notification_local_var =
		NULL;
	OpenAPI_lnode_t *node = NULL;
	cJSON *gpsi = NULL;
	cJSON *supi = NULL;
	cJSON *location_request_type = NULL;
	OpenAPI_location_request_type_e location_request_typeVariable = 0;
	cJSON *location_estimate = NULL;
	OpenAPI_geographic_area_t *location_estimate_local_nonprim = NULL;
	cJSON *age_of_location_estimate = NULL;
	cJSON *timestamp_of_location_estimate = NULL;
	cJSON *accuracy_fulfilment_indicator = NULL;
	OpenAPI_accuracy_fulfilment_indicator_e
	        accuracy_fulfilment_indicatorVariable = 0;
	cJSON *civic_address = NULL;
	OpenAPI_civic_address_t *civic_address_local_nonprim = NULL;
	cJSON *lcs_qos_class = NULL;
	OpenAPI_lcs_qos_class_e lcs_qos_classVariable = 0;
	cJSON *af_id = NULL;
	cJSON *service_identity = NULL;
	gpsi = cJSON_GetObjectItemCaseSensitive(loc_update_notificationJSON,
	                                        "gpsi");
	if(gpsi) {
		if(!cJSON_IsString(gpsi) &&
		   !cJSON_IsNull(gpsi))
		{
			ogs_error(
				"OpenAPI_loc_update_notification_parseFromJSON() failed [gpsi]");
			goto end;
		}
	}

	supi = cJSON_GetObjectItemCaseSensitive(loc_update_notificationJSON,
	                                        "supi");
	if(supi) {
		if(!cJSON_IsString(supi) &&
		   !cJSON_IsNull(supi))
		{
			ogs_error(
				"OpenAPI_loc_update_notification_parseFromJSON() failed [supi]");
			goto end;
		}
	}

	location_request_type =
		cJSON_GetObjectItemCaseSensitive(loc_update_notificationJSON,
		                                 "locationRequestType");
	if(!location_request_type) {
		ogs_error(
			"OpenAPI_loc_update_notification_parseFromJSON() failed [location_request_type]");
		goto end;
	}
	if(!cJSON_IsString(location_request_type)) {
		ogs_error(
			"OpenAPI_loc_update_notification_parseFromJSON() failed [location_request_type]");
		goto end;
	}
	location_request_typeVariable =
		OpenAPI_location_request_type_FromString(
			location_request_type->valuestring);

	location_estimate =
		cJSON_GetObjectItemCaseSensitive(loc_update_notificationJSON,
		                                 "locationEstimate");
	if(!location_estimate) {
		ogs_error(
			"OpenAPI_loc_update_notification_parseFromJSON() failed [location_estimate]");
		goto end;
	}
	location_estimate_local_nonprim =
		OpenAPI_geographic_area_parseFromJSON(location_estimate);
	if(!location_estimate_local_nonprim) {
		ogs_error(
			"OpenAPI_geographic_area_parseFromJSON failed [location_estimate]");
		goto end;
	}

	age_of_location_estimate =
		cJSON_GetObjectItemCaseSensitive(loc_update_notificationJSON,
		                                 "ageOfLocationEstimate");
	if(!age_of_location_estimate) {
		ogs_error(
			"OpenAPI_loc_update_notification_parseFromJSON() failed [age_of_location_estimate]");
		goto end;
	}
	if(!cJSON_IsNumber(age_of_location_estimate)) {
		ogs_error(
			"OpenAPI_loc_update_notification_parseFromJSON() failed [age_of_location_estimate]");
		goto end;
	}

	timestamp_of_location_estimate =
		cJSON_GetObjectItemCaseSensitive(loc_update_notificationJSON,
		                                 "timestampOfLocationEstimate");
	if(timestamp_of_location_estimate) {
		if(!cJSON_IsString(timestamp_of_location_estimate) &&
		   !cJSON_IsNull(timestamp_of_location_estimate))
		{
			ogs_error(
				"OpenAPI_loc_update_notification_parseFromJSON() failed [timestamp_of_location_estimate]");
			goto end;
		}
	}

	accuracy_fulfilment_indicator =
		cJSON_GetObjectItemCaseSensitive(loc_update_notificationJSON,
		                                 "accuracyFulfilmentIndicator");
	if(!accuracy_fulfilment_indicator) {
		ogs_error(
			"OpenAPI_loc_update_notification_parseFromJSON() failed [accuracy_fulfilment_indicator]");
		goto end;
	}
	if(!cJSON_IsString(accuracy_fulfilment_indicator)) {
		ogs_error(
			"OpenAPI_loc_update_notification_parseFromJSON() failed [accuracy_fulfilment_indicator]");
		goto end;
	}
	accuracy_fulfilment_indicatorVariable =
		OpenAPI_accuracy_fulfilment_indicator_FromString(
			accuracy_fulfilment_indicator->valuestring);

	civic_address =
		cJSON_GetObjectItemCaseSensitive(loc_update_notificationJSON,
		                                 "civicAddress");
	if(civic_address) {
		civic_address_local_nonprim =
			OpenAPI_civic_address_parseFromJSON(civic_address);
		if(!civic_address_local_nonprim) {
			ogs_error(
				"OpenAPI_civic_address_parseFromJSON failed [civic_address]");
			goto end;
		}
	}

	lcs_qos_class =
		cJSON_GetObjectItemCaseSensitive(loc_update_notificationJSON,
		                                 "lcsQosClass");
	if(!lcs_qos_class) {
		ogs_error(
			"OpenAPI_loc_update_notification_parseFromJSON() failed [lcs_qos_class]");
		goto end;
	}
	if(!cJSON_IsString(lcs_qos_class)) {
		ogs_error(
			"OpenAPI_loc_update_notification_parseFromJSON() failed [lcs_qos_class]");
		goto end;
	}
	lcs_qos_classVariable =
		OpenAPI_lcs_qos_class_FromString(lcs_qos_class->valuestring);

	af_id = cJSON_GetObjectItemCaseSensitive(loc_update_notificationJSON,
	                                         "afId");
	if(af_id) {
		if(!cJSON_IsString(af_id) &&
		   !cJSON_IsNull(af_id))
		{
			ogs_error(
				"OpenAPI_loc_update_notification_parseFromJSON() failed [af_id]");
			goto end;
		}
	}

	service_identity =
		cJSON_GetObjectItemCaseSensitive(loc_update_notificationJSON,
		                                 "serviceIdentity");
	if(service_identity) {
		if(!cJSON_IsString(service_identity) &&
		   !cJSON_IsNull(service_identity))
		{
			ogs_error(
				"OpenAPI_loc_update_notification_parseFromJSON() failed [service_identity]");
			goto end;
		}
	}

	loc_update_notification_local_var =
		OpenAPI_loc_update_notification_create(
			gpsi &&
			!cJSON_IsNull(gpsi) ? ogs_strdup(gpsi->valuestring) :
			NULL,
			supi &&
			!cJSON_IsNull(supi) ? ogs_strdup(supi->valuestring) :
			NULL,
			location_request_typeVariable,
			location_estimate_local_nonprim,

			age_of_location_estimate->valuedouble,
			timestamp_of_location_estimate &&
			!cJSON_IsNull(timestamp_of_location_estimate) ?
			ogs_strdup(
				timestamp_of_location_estimate->valuestring) :
			NULL,
			accuracy_fulfilment_indicatorVariable,
			civic_address ? civic_address_local_nonprim : NULL,
			lcs_qos_classVariable,
			af_id &&
			!cJSON_IsNull(af_id) ? ogs_strdup(af_id->valuestring) :
			NULL,
			service_identity &&
			!cJSON_IsNull(service_identity) ?
			ogs_strdup(service_identity->valuestring) : NULL
			);

	return loc_update_notification_local_var;
end:
	if(location_estimate_local_nonprim) {
		OpenAPI_geographic_area_free(location_estimate_local_nonprim);
		location_estimate_local_nonprim = NULL;
	}
	if(civic_address_local_nonprim) {
		OpenAPI_civic_address_free(civic_address_local_nonprim);
		civic_address_local_nonprim = NULL;
	}
	return NULL;
}

OpenAPI_loc_update_notification_t *OpenAPI_loc_update_notification_copy(
	OpenAPI_loc_update_notification_t	*dst,
	OpenAPI_loc_update_notification_t	*src) {
	cJSON *item = NULL;
	char *content = NULL;

	ogs_assert(src);
	item = OpenAPI_loc_update_notification_convertToJSON(src);
	if(!item) {
		ogs_error(
			"OpenAPI_loc_update_notification_convertToJSON() failed");
		return NULL;
	}

	content = cJSON_Print(item);
	cJSON_Delete(item);

	if(!content) {
		ogs_error("cJSON_Print() failed");
		return NULL;
	}

	item = cJSON_Parse(content);
	ogs_free(content);
	if(!item) {
		ogs_error("cJSON_Parse() failed");
		return NULL;
	}

	OpenAPI_loc_update_notification_free(dst);
	dst = OpenAPI_loc_update_notification_parseFromJSON(item);
	cJSON_Delete(item);

	return dst;
}
