#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "cancel_loc_data_g.h"

char *OpenAPI_nrppa_periodic_indcancel_loc_data_g_ToString(
	OpenAPI_cancel_loc_data_g_nrppa_periodic_ind_e nrppa_periodic_ind) {
	const char *nrppa_periodic_indArray[] = { "NULL", "true" };
	size_t sizeofArray = sizeof(nrppa_periodic_indArray) /
	                     sizeof(nrppa_periodic_indArray[0]);
	if(nrppa_periodic_ind < sizeofArray) {
		return (char *) nrppa_periodic_indArray[nrppa_periodic_ind];
	} else {
		return (char *) "Unknown";
	}
}

OpenAPI_cancel_loc_data_g_nrppa_periodic_ind_e
OpenAPI_nrppa_periodic_indcancel_loc_data_g_FromString(
	char *nrppa_periodic_ind) {
	int stringToReturn = 0;
	const char *nrppa_periodic_indArray[] = { "NULL", "true" };
	size_t sizeofArray = sizeof(nrppa_periodic_indArray) /
	                     sizeof(nrppa_periodic_indArray[0]);
	while(stringToReturn < sizeofArray) {
		if(strcmp(nrppa_periodic_ind,
		          nrppa_periodic_indArray[stringToReturn]) == 0)
		{
			return stringToReturn;
		}
		stringToReturn++;
	}
	return 0;
}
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
                                                              nrppa_periodic_ind)
{
	OpenAPI_cancel_loc_data_g_t *cancel_loc_data_g_local_var =
		ogs_malloc(sizeof(OpenAPI_cancel_loc_data_g_t));
	ogs_assert(cancel_loc_data_g_local_var);

	cancel_loc_data_g_local_var->gpsi = gpsi;
	cancel_loc_data_g_local_var->supi = supi;
	cancel_loc_data_g_local_var->ext_group_id = ext_group_id;
	cancel_loc_data_g_local_var->int_group_id = int_group_id;
	cancel_loc_data_g_local_var->hgmlc_call_back_uri = hgmlc_call_back_uri;
	cancel_loc_data_g_local_var->ldr_reference = ldr_reference;
	cancel_loc_data_g_local_var->lmf_identification = lmf_identification;
	cancel_loc_data_g_local_var->amf_id = amf_id;
	cancel_loc_data_g_local_var->nrppa_periodic_ind = nrppa_periodic_ind;

	return cancel_loc_data_g_local_var;
}

void OpenAPI_cancel_loc_data_g_free(
	OpenAPI_cancel_loc_data_g_t *cancel_loc_data_g) {
	OpenAPI_lnode_t *node = NULL;

	if(NULL == cancel_loc_data_g) {
		return;
	}
	if(cancel_loc_data_g->gpsi) {
		ogs_free(cancel_loc_data_g->gpsi);
		cancel_loc_data_g->gpsi = NULL;
	}
	if(cancel_loc_data_g->supi) {
		ogs_free(cancel_loc_data_g->supi);
		cancel_loc_data_g->supi = NULL;
	}
	if(cancel_loc_data_g->ext_group_id) {
		ogs_free(cancel_loc_data_g->ext_group_id);
		cancel_loc_data_g->ext_group_id = NULL;
	}
	if(cancel_loc_data_g->int_group_id) {
		ogs_free(cancel_loc_data_g->int_group_id);
		cancel_loc_data_g->int_group_id = NULL;
	}
	if(cancel_loc_data_g->hgmlc_call_back_uri) {
		ogs_free(cancel_loc_data_g->hgmlc_call_back_uri);
		cancel_loc_data_g->hgmlc_call_back_uri = NULL;
	}
	if(cancel_loc_data_g->ldr_reference) {
		ogs_free(cancel_loc_data_g->ldr_reference);
		cancel_loc_data_g->ldr_reference = NULL;
	}
	if(cancel_loc_data_g->lmf_identification) {
		ogs_free(cancel_loc_data_g->lmf_identification);
		cancel_loc_data_g->lmf_identification = NULL;
	}
	if(cancel_loc_data_g->amf_id) {
		ogs_free(cancel_loc_data_g->amf_id);
		cancel_loc_data_g->amf_id = NULL;
	}
	ogs_free(cancel_loc_data_g);
}

cJSON *OpenAPI_cancel_loc_data_g_convertToJSON(
	OpenAPI_cancel_loc_data_g_t *cancel_loc_data_g) {
	cJSON *item = NULL;
	OpenAPI_lnode_t *node = NULL;

	if(cancel_loc_data_g == NULL) {
		ogs_error(
			"OpenAPI_cancel_loc_data_g_convertToJSON() failed [CancelLocDataG]");
		return NULL;
	}

	item = cJSON_CreateObject();
	if(cancel_loc_data_g->gpsi) {
		if(cJSON_AddStringToObject(item, "gpsi",
		                           cancel_loc_data_g->gpsi) == NULL)
		{
			ogs_error(
				"OpenAPI_cancel_loc_data_g_convertToJSON() failed [gpsi]");
			goto end;
		}
	}

	if(cancel_loc_data_g->supi) {
		if(cJSON_AddStringToObject(item, "supi",
		                           cancel_loc_data_g->supi) == NULL)
		{
			ogs_error(
				"OpenAPI_cancel_loc_data_g_convertToJSON() failed [supi]");
			goto end;
		}
	}

	if(cancel_loc_data_g->ext_group_id) {
		if(cJSON_AddStringToObject(item, "extGroupId",
		                           cancel_loc_data_g->ext_group_id) ==
		   NULL)
		{
			ogs_error(
				"OpenAPI_cancel_loc_data_g_convertToJSON() failed [ext_group_id]");
			goto end;
		}
	}

	if(cancel_loc_data_g->int_group_id) {
		if(cJSON_AddStringToObject(item, "intGroupId",
		                           cancel_loc_data_g->int_group_id) ==
		   NULL)
		{
			ogs_error(
				"OpenAPI_cancel_loc_data_g_convertToJSON() failed [int_group_id]");
			goto end;
		}
	}

	if(!cancel_loc_data_g->hgmlc_call_back_uri) {
		ogs_error(
			"OpenAPI_cancel_loc_data_g_convertToJSON() failed [hgmlc_call_back_uri]");
		return NULL;
	}
	if(cJSON_AddStringToObject(item, "hgmlcCallBackUri",
	                           cancel_loc_data_g->hgmlc_call_back_uri) ==
	   NULL)
	{
		ogs_error(
			"OpenAPI_cancel_loc_data_g_convertToJSON() failed [hgmlc_call_back_uri]");
		goto end;
	}

	if(!cancel_loc_data_g->ldr_reference) {
		ogs_error(
			"OpenAPI_cancel_loc_data_g_convertToJSON() failed [ldr_reference]");
		return NULL;
	}
	if(cJSON_AddStringToObject(item, "ldrReference",
	                           cancel_loc_data_g->ldr_reference) == NULL)
	{
		ogs_error(
			"OpenAPI_cancel_loc_data_g_convertToJSON() failed [ldr_reference]");
		goto end;
	}

	if(cancel_loc_data_g->lmf_identification) {
		if(cJSON_AddStringToObject(item, "lmfIdentification",
		                           cancel_loc_data_g->lmf_identification)
		   == NULL)
		{
			ogs_error(
				"OpenAPI_cancel_loc_data_g_convertToJSON() failed [lmf_identification]");
			goto end;
		}
	}

	if(cancel_loc_data_g->amf_id) {
		if(cJSON_AddStringToObject(item, "amfId",
		                           cancel_loc_data_g->amf_id) == NULL)
		{
			ogs_error(
				"OpenAPI_cancel_loc_data_g_convertToJSON() failed [amf_id]");
			goto end;
		}
	}

	if(cancel_loc_data_g->nrppa_periodic_ind !=
	   OpenAPI_cancel_loc_data_g_NRPPAPERIODICIND_NULL)
	{
		if(cJSON_AddStringToObject(item, "nrppaPeriodicInd",
		                           OpenAPI_nrppa_periodic_indcancel_loc_data_g_ToString
		                                   (cancel_loc_data_g->
		                                   nrppa_periodic_ind)) == NULL)
		{
			ogs_error(
				"OpenAPI_cancel_loc_data_g_convertToJSON() failed [nrppa_periodic_ind]");
			goto end;
		}
	}

end:
	return item;
}

OpenAPI_cancel_loc_data_g_t *OpenAPI_cancel_loc_data_g_parseFromJSON(
	cJSON *cancel_loc_data_gJSON) {
	OpenAPI_cancel_loc_data_g_t *cancel_loc_data_g_local_var = NULL;
	OpenAPI_lnode_t *node = NULL;
	cJSON *gpsi = NULL;
	cJSON *supi = NULL;
	cJSON *ext_group_id = NULL;
	cJSON *int_group_id = NULL;
	cJSON *hgmlc_call_back_uri = NULL;
	cJSON *ldr_reference = NULL;
	cJSON *lmf_identification = NULL;
	cJSON *amf_id = NULL;
	cJSON *nrppa_periodic_ind = NULL;
	OpenAPI_cancel_loc_data_g_nrppa_periodic_ind_e
	        nrppa_periodic_indVariable = 0;
	gpsi = cJSON_GetObjectItemCaseSensitive(cancel_loc_data_gJSON, "gpsi");
	if(gpsi) {
		if(!cJSON_IsString(gpsi) &&
		   !cJSON_IsNull(gpsi))
		{
			ogs_error(
				"OpenAPI_cancel_loc_data_g_parseFromJSON() failed [gpsi]");
			goto end;
		}
	}

	supi = cJSON_GetObjectItemCaseSensitive(cancel_loc_data_gJSON, "supi");
	if(supi) {
		if(!cJSON_IsString(supi) &&
		   !cJSON_IsNull(supi))
		{
			ogs_error(
				"OpenAPI_cancel_loc_data_g_parseFromJSON() failed [supi]");
			goto end;
		}
	}

	ext_group_id = cJSON_GetObjectItemCaseSensitive(cancel_loc_data_gJSON,
	                                                "extGroupId");
	if(ext_group_id) {
		if(!cJSON_IsString(ext_group_id) &&
		   !cJSON_IsNull(ext_group_id))
		{
			ogs_error(
				"OpenAPI_cancel_loc_data_g_parseFromJSON() failed [ext_group_id]");
			goto end;
		}
	}

	int_group_id = cJSON_GetObjectItemCaseSensitive(cancel_loc_data_gJSON,
	                                                "intGroupId");
	if(int_group_id) {
		if(!cJSON_IsString(int_group_id) &&
		   !cJSON_IsNull(int_group_id))
		{
			ogs_error(
				"OpenAPI_cancel_loc_data_g_parseFromJSON() failed [int_group_id]");
			goto end;
		}
	}

	hgmlc_call_back_uri =
		cJSON_GetObjectItemCaseSensitive(cancel_loc_data_gJSON,
		                                 "hgmlcCallBackUri");
	if(!hgmlc_call_back_uri) {
		ogs_error(
			"OpenAPI_cancel_loc_data_g_parseFromJSON() failed [hgmlc_call_back_uri]");
		goto end;
	}
	if(!cJSON_IsString(hgmlc_call_back_uri)) {
		ogs_error(
			"OpenAPI_cancel_loc_data_g_parseFromJSON() failed [hgmlc_call_back_uri]");
		goto end;
	}

	ldr_reference = cJSON_GetObjectItemCaseSensitive(cancel_loc_data_gJSON,
	                                                 "ldrReference");
	if(!ldr_reference) {
		ogs_error(
			"OpenAPI_cancel_loc_data_g_parseFromJSON() failed [ldr_reference]");
		goto end;
	}
	if(!cJSON_IsString(ldr_reference)) {
		ogs_error(
			"OpenAPI_cancel_loc_data_g_parseFromJSON() failed [ldr_reference]");
		goto end;
	}

	lmf_identification =
		cJSON_GetObjectItemCaseSensitive(cancel_loc_data_gJSON,
		                                 "lmfIdentification");
	if(lmf_identification) {
		if(!cJSON_IsString(lmf_identification) &&
		   !cJSON_IsNull(lmf_identification))
		{
			ogs_error(
				"OpenAPI_cancel_loc_data_g_parseFromJSON() failed [lmf_identification]");
			goto end;
		}
	}

	amf_id = cJSON_GetObjectItemCaseSensitive(cancel_loc_data_gJSON,
	                                          "amfId");
	if(amf_id) {
		if(!cJSON_IsString(amf_id) &&
		   !cJSON_IsNull(amf_id))
		{
			ogs_error(
				"OpenAPI_cancel_loc_data_g_parseFromJSON() failed [amf_id]");
			goto end;
		}
	}

	nrppa_periodic_ind =
		cJSON_GetObjectItemCaseSensitive(cancel_loc_data_gJSON,
		                                 "nrppaPeriodicInd");
	if(nrppa_periodic_ind) {
		if(!cJSON_IsString(nrppa_periodic_ind)) {
			ogs_error(
				"OpenAPI_cancel_loc_data_g_parseFromJSON() failed [nrppa_periodic_ind]");
			goto end;
		}
		nrppa_periodic_indVariable =
			OpenAPI_nrppa_periodic_indcancel_loc_data_g_FromString(
				nrppa_periodic_ind->valuestring);
	}

	cancel_loc_data_g_local_var = OpenAPI_cancel_loc_data_g_create(
		gpsi &&
		!cJSON_IsNull(gpsi) ? ogs_strdup(gpsi->valuestring) : NULL,
		supi &&
		!cJSON_IsNull(supi) ? ogs_strdup(supi->valuestring) : NULL,
		ext_group_id &&
		!cJSON_IsNull(ext_group_id) ?
		ogs_strdup(ext_group_id->valuestring) : NULL,
		int_group_id &&
		!cJSON_IsNull(int_group_id) ?
		ogs_strdup(int_group_id->valuestring) : NULL,
		ogs_strdup(hgmlc_call_back_uri->valuestring),
		ogs_strdup(ldr_reference->valuestring),
		lmf_identification &&
		!cJSON_IsNull(lmf_identification) ?
		ogs_strdup(lmf_identification->valuestring) : NULL,
		amf_id &&
		!cJSON_IsNull(amf_id) ? ogs_strdup(amf_id->valuestring) : NULL,
		nrppa_periodic_ind ? nrppa_periodic_indVariable : 0
		);

	return cancel_loc_data_g_local_var;
end:
	return NULL;
}

OpenAPI_cancel_loc_data_g_t *OpenAPI_cancel_loc_data_g_copy(
	OpenAPI_cancel_loc_data_g_t *dst, OpenAPI_cancel_loc_data_g_t *src) {
	cJSON *item = NULL;
	char *content = NULL;

	ogs_assert(src);
	item = OpenAPI_cancel_loc_data_g_convertToJSON(src);
	if(!item) {
		ogs_error("OpenAPI_cancel_loc_data_g_convertToJSON() failed");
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

	OpenAPI_cancel_loc_data_g_free(dst);
	dst = OpenAPI_cancel_loc_data_g_parseFromJSON(item);
	cJSON_Delete(item);

	return dst;
}
