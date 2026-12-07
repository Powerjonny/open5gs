#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "up_loc_rep_info_af.h"

char *OpenAPI_up_loc_rep_af_indup_loc_rep_info_af_ToString(
	OpenAPI_up_loc_rep_info_af_up_loc_rep_af_ind_e up_loc_rep_af_ind) {
	const char *up_loc_rep_af_indArray[] = { "NULL", "true" };
	size_t sizeofArray = sizeof(up_loc_rep_af_indArray) /
	                     sizeof(up_loc_rep_af_indArray[0]);
	if(up_loc_rep_af_ind < sizeofArray) {
		return (char *) up_loc_rep_af_indArray[up_loc_rep_af_ind];
	} else {
		return (char *) "Unknown";
	}
}

OpenAPI_up_loc_rep_info_af_up_loc_rep_af_ind_e
OpenAPI_up_loc_rep_af_indup_loc_rep_info_af_FromString(
	char *up_loc_rep_af_ind) {
	int stringToReturn = 0;
	const char *up_loc_rep_af_indArray[] = { "NULL", "true" };
	size_t sizeofArray = sizeof(up_loc_rep_af_indArray) /
	                     sizeof(up_loc_rep_af_indArray[0]);
	while(stringToReturn < sizeofArray) {
		if(strcmp(up_loc_rep_af_ind,
		          up_loc_rep_af_indArray[stringToReturn]) == 0)
		{
			return stringToReturn;
		}
		stringToReturn++;
	}
	return 0;
}
OpenAPI_up_loc_rep_info_af_t *OpenAPI_up_loc_rep_info_af_create(
	OpenAPI_up_loc_rep_info_af_up_loc_rep_af_ind_e	up_loc_rep_af_ind,
	OpenAPI_up_loc_rep_addr_af_t			*up_loc_rep_addr_af,
	OpenAPI_up_cum_evt_rpt_criteria_t		*up_cum_evt_rpt_criteria)
{
	OpenAPI_up_loc_rep_info_af_t *up_loc_rep_info_af_local_var =
		ogs_malloc(sizeof(OpenAPI_up_loc_rep_info_af_t));
	ogs_assert(up_loc_rep_info_af_local_var);

	up_loc_rep_info_af_local_var->up_loc_rep_af_ind = up_loc_rep_af_ind;
	up_loc_rep_info_af_local_var->up_loc_rep_addr_af = up_loc_rep_addr_af;
	up_loc_rep_info_af_local_var->up_cum_evt_rpt_criteria =
		up_cum_evt_rpt_criteria;

	return up_loc_rep_info_af_local_var;
}

void OpenAPI_up_loc_rep_info_af_free(
	OpenAPI_up_loc_rep_info_af_t *up_loc_rep_info_af) {
	OpenAPI_lnode_t *node = NULL;

	if(NULL == up_loc_rep_info_af) {
		return;
	}
	if(up_loc_rep_info_af->up_loc_rep_addr_af) {
		OpenAPI_up_loc_rep_addr_af_free(
			up_loc_rep_info_af->up_loc_rep_addr_af);
		up_loc_rep_info_af->up_loc_rep_addr_af = NULL;
	}
	if(up_loc_rep_info_af->up_cum_evt_rpt_criteria) {
		OpenAPI_up_cum_evt_rpt_criteria_free(
			up_loc_rep_info_af->up_cum_evt_rpt_criteria);
		up_loc_rep_info_af->up_cum_evt_rpt_criteria = NULL;
	}
	ogs_free(up_loc_rep_info_af);
}

cJSON *OpenAPI_up_loc_rep_info_af_convertToJSON(
	OpenAPI_up_loc_rep_info_af_t *up_loc_rep_info_af) {
	cJSON *item = NULL;
	OpenAPI_lnode_t *node = NULL;

	if(up_loc_rep_info_af == NULL) {
		ogs_error(
			"OpenAPI_up_loc_rep_info_af_convertToJSON() failed [UpLocRepInfoAf]");
		return NULL;
	}

	item = cJSON_CreateObject();
	if(up_loc_rep_info_af->up_loc_rep_af_ind !=
	   OpenAPI_up_loc_rep_info_af_UPLOCREPAFIND_NULL)
	{
		if(cJSON_AddStringToObject(item, "upLocRepAfInd",
		                           OpenAPI_up_loc_rep_af_indup_loc_rep_info_af_ToString
		                                   (up_loc_rep_info_af->
		                                   up_loc_rep_af_ind)) == NULL)
		{
			ogs_error(
				"OpenAPI_up_loc_rep_info_af_convertToJSON() failed [up_loc_rep_af_ind]");
			goto end;
		}
	}

	if(up_loc_rep_info_af->up_loc_rep_addr_af) {
		cJSON *up_loc_rep_addr_af_local_JSON =
			OpenAPI_up_loc_rep_addr_af_convertToJSON(
				up_loc_rep_info_af->up_loc_rep_addr_af);
		if(up_loc_rep_addr_af_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_up_loc_rep_info_af_convertToJSON() failed [up_loc_rep_addr_af]");
			goto end;
		}
		cJSON_AddItemToObject(item, "upLocRepAddrAf",
		                      up_loc_rep_addr_af_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_up_loc_rep_info_af_convertToJSON() failed [up_loc_rep_addr_af]");
			goto end;
		}
	}

	if(up_loc_rep_info_af->up_cum_evt_rpt_criteria) {
		cJSON *up_cum_evt_rpt_criteria_local_JSON =
			OpenAPI_up_cum_evt_rpt_criteria_convertToJSON(
				up_loc_rep_info_af->up_cum_evt_rpt_criteria);
		if(up_cum_evt_rpt_criteria_local_JSON == NULL) {
			ogs_error(
				"OpenAPI_up_loc_rep_info_af_convertToJSON() failed [up_cum_evt_rpt_criteria]");
			goto end;
		}
		cJSON_AddItemToObject(item, "upCumEvtRptCriteria",
		                      up_cum_evt_rpt_criteria_local_JSON);
		if(item->child == NULL) {
			ogs_error(
				"OpenAPI_up_loc_rep_info_af_convertToJSON() failed [up_cum_evt_rpt_criteria]");
			goto end;
		}
	}

end:
	return item;
}

OpenAPI_up_loc_rep_info_af_t *OpenAPI_up_loc_rep_info_af_parseFromJSON(
	cJSON *up_loc_rep_info_afJSON) {
	OpenAPI_up_loc_rep_info_af_t *up_loc_rep_info_af_local_var = NULL;
	OpenAPI_lnode_t *node = NULL;
	cJSON *up_loc_rep_af_ind = NULL;
	OpenAPI_up_loc_rep_info_af_up_loc_rep_af_ind_e up_loc_rep_af_indVariable
	        = 0;
	cJSON *up_loc_rep_addr_af = NULL;
	OpenAPI_up_loc_rep_addr_af_t *up_loc_rep_addr_af_local_nonprim = NULL;
	cJSON *up_cum_evt_rpt_criteria = NULL;
	OpenAPI_up_cum_evt_rpt_criteria_t *up_cum_evt_rpt_criteria_local_nonprim
	        = NULL;
	up_loc_rep_af_ind =
		cJSON_GetObjectItemCaseSensitive(up_loc_rep_info_afJSON,
		                                 "upLocRepAfInd");
	if(up_loc_rep_af_ind) {
		if(!cJSON_IsString(up_loc_rep_af_ind)) {
			ogs_error(
				"OpenAPI_up_loc_rep_info_af_parseFromJSON() failed [up_loc_rep_af_ind]");
			goto end;
		}
		up_loc_rep_af_indVariable =
			OpenAPI_up_loc_rep_af_indup_loc_rep_info_af_FromString(
				up_loc_rep_af_ind->valuestring);
	}

	up_loc_rep_addr_af =
		cJSON_GetObjectItemCaseSensitive(up_loc_rep_info_afJSON,
		                                 "upLocRepAddrAf");
	if(up_loc_rep_addr_af) {
		up_loc_rep_addr_af_local_nonprim =
			OpenAPI_up_loc_rep_addr_af_parseFromJSON(
				up_loc_rep_addr_af);
		if(!up_loc_rep_addr_af_local_nonprim) {
			ogs_error(
				"OpenAPI_up_loc_rep_addr_af_parseFromJSON failed [up_loc_rep_addr_af]");
			goto end;
		}
	}

	up_cum_evt_rpt_criteria =
		cJSON_GetObjectItemCaseSensitive(up_loc_rep_info_afJSON,
		                                 "upCumEvtRptCriteria");
	if(up_cum_evt_rpt_criteria) {
		up_cum_evt_rpt_criteria_local_nonprim =
			OpenAPI_up_cum_evt_rpt_criteria_parseFromJSON(
				up_cum_evt_rpt_criteria);
		if(!up_cum_evt_rpt_criteria_local_nonprim) {
			ogs_error(
				"OpenAPI_up_cum_evt_rpt_criteria_parseFromJSON failed [up_cum_evt_rpt_criteria]");
			goto end;
		}
	}

	up_loc_rep_info_af_local_var = OpenAPI_up_loc_rep_info_af_create(
		up_loc_rep_af_ind ? up_loc_rep_af_indVariable : 0,
		up_loc_rep_addr_af ? up_loc_rep_addr_af_local_nonprim : NULL,
		up_cum_evt_rpt_criteria ?
		up_cum_evt_rpt_criteria_local_nonprim : NULL
		);

	return up_loc_rep_info_af_local_var;
end:
	if(up_loc_rep_addr_af_local_nonprim) {
		OpenAPI_up_loc_rep_addr_af_free(
			up_loc_rep_addr_af_local_nonprim);
		up_loc_rep_addr_af_local_nonprim = NULL;
	}
	if(up_cum_evt_rpt_criteria_local_nonprim) {
		OpenAPI_up_cum_evt_rpt_criteria_free(
			up_cum_evt_rpt_criteria_local_nonprim);
		up_cum_evt_rpt_criteria_local_nonprim = NULL;
	}
	return NULL;
}

OpenAPI_up_loc_rep_info_af_t *OpenAPI_up_loc_rep_info_af_copy(
	OpenAPI_up_loc_rep_info_af_t *dst, OpenAPI_up_loc_rep_info_af_t *src) {
	cJSON *item = NULL;
	char *content = NULL;

	ogs_assert(src);
	item = OpenAPI_up_loc_rep_info_af_convertToJSON(src);
	if(!item) {
		ogs_error("OpenAPI_up_loc_rep_info_af_convertToJSON() failed");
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

	OpenAPI_up_loc_rep_info_af_free(dst);
	dst = OpenAPI_up_loc_rep_info_af_parseFromJSON(item);
	cJSON_Delete(item);

	return dst;
}
