#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "related_ue_g.h"

OpenAPI_related_ue_g_t *OpenAPI_related_ue_g_create(char *app_layer_id,
                                                    char *gpsi, char *supi,
                                                    OpenAPI_related_ue_type_e
                                                    related_ue_type) {
	OpenAPI_related_ue_g_t *related_ue_g_local_var =
		ogs_malloc(sizeof(OpenAPI_related_ue_g_t));
	ogs_assert(related_ue_g_local_var);

	related_ue_g_local_var->app_layer_id = app_layer_id;
	related_ue_g_local_var->gpsi = gpsi;
	related_ue_g_local_var->supi = supi;
	related_ue_g_local_var->related_ue_type = related_ue_type;

	return related_ue_g_local_var;
}

void OpenAPI_related_ue_g_free(OpenAPI_related_ue_g_t *related_ue_g) {
	OpenAPI_lnode_t *node = NULL;

	if(NULL == related_ue_g) {
		return;
	}
	if(related_ue_g->app_layer_id) {
		ogs_free(related_ue_g->app_layer_id);
		related_ue_g->app_layer_id = NULL;
	}
	if(related_ue_g->gpsi) {
		ogs_free(related_ue_g->gpsi);
		related_ue_g->gpsi = NULL;
	}
	if(related_ue_g->supi) {
		ogs_free(related_ue_g->supi);
		related_ue_g->supi = NULL;
	}
	ogs_free(related_ue_g);
}

cJSON *OpenAPI_related_ue_g_convertToJSON(
	OpenAPI_related_ue_g_t *related_ue_g) {
	cJSON *item = NULL;
	OpenAPI_lnode_t *node = NULL;

	if(related_ue_g == NULL) {
		ogs_error(
			"OpenAPI_related_ue_g_convertToJSON() failed [RelatedUeG]");
		return NULL;
	}

	item = cJSON_CreateObject();
	if(related_ue_g->app_layer_id) {
		if(cJSON_AddStringToObject(item, "appLayerId",
		                           related_ue_g->app_layer_id) == NULL)
		{
			ogs_error(
				"OpenAPI_related_ue_g_convertToJSON() failed [app_layer_id]");
			goto end;
		}
	}

	if(related_ue_g->gpsi) {
		if(cJSON_AddStringToObject(item, "gpsi",
		                           related_ue_g->gpsi) == NULL)
		{
			ogs_error(
				"OpenAPI_related_ue_g_convertToJSON() failed [gpsi]");
			goto end;
		}
	}

	if(related_ue_g->supi) {
		if(cJSON_AddStringToObject(item, "supi",
		                           related_ue_g->supi) == NULL)
		{
			ogs_error(
				"OpenAPI_related_ue_g_convertToJSON() failed [supi]");
			goto end;
		}
	}

	if(related_ue_g->related_ue_type == OpenAPI_related_ue_type_NULL) {
		ogs_error(
			"OpenAPI_related_ue_g_convertToJSON() failed [related_ue_type]");
		return NULL;
	}
	if(cJSON_AddStringToObject(item, "relatedUeType",
	                           OpenAPI_related_ue_type_ToString(
					   related_ue_g->related_ue_type)) ==
	   NULL)
	{
		ogs_error(
			"OpenAPI_related_ue_g_convertToJSON() failed [related_ue_type]");
		goto end;
	}

end:
	return item;
}

OpenAPI_related_ue_g_t *OpenAPI_related_ue_g_parseFromJSON(
	cJSON *related_ue_gJSON) {
	OpenAPI_related_ue_g_t *related_ue_g_local_var = NULL;
	OpenAPI_lnode_t *node = NULL;
	cJSON *app_layer_id = NULL;
	cJSON *gpsi = NULL;
	cJSON *supi = NULL;
	cJSON *related_ue_type = NULL;
	OpenAPI_related_ue_type_e related_ue_typeVariable = 0;
	app_layer_id = cJSON_GetObjectItemCaseSensitive(related_ue_gJSON,
	                                                "appLayerId");
	if(app_layer_id) {
		if(!cJSON_IsString(app_layer_id) &&
		   !cJSON_IsNull(app_layer_id))
		{
			ogs_error(
				"OpenAPI_related_ue_g_parseFromJSON() failed [app_layer_id]");
			goto end;
		}
	}

	gpsi = cJSON_GetObjectItemCaseSensitive(related_ue_gJSON, "gpsi");
	if(gpsi) {
		if(!cJSON_IsString(gpsi) &&
		   !cJSON_IsNull(gpsi))
		{
			ogs_error(
				"OpenAPI_related_ue_g_parseFromJSON() failed [gpsi]");
			goto end;
		}
	}

	supi = cJSON_GetObjectItemCaseSensitive(related_ue_gJSON, "supi");
	if(supi) {
		if(!cJSON_IsString(supi) &&
		   !cJSON_IsNull(supi))
		{
			ogs_error(
				"OpenAPI_related_ue_g_parseFromJSON() failed [supi]");
			goto end;
		}
	}

	related_ue_type = cJSON_GetObjectItemCaseSensitive(related_ue_gJSON,
	                                                   "relatedUeType");
	if(!related_ue_type) {
		ogs_error(
			"OpenAPI_related_ue_g_parseFromJSON() failed [related_ue_type]");
		goto end;
	}
	if(!cJSON_IsString(related_ue_type)) {
		ogs_error(
			"OpenAPI_related_ue_g_parseFromJSON() failed [related_ue_type]");
		goto end;
	}
	related_ue_typeVariable =
		OpenAPI_related_ue_type_FromString(
			related_ue_type->valuestring);

	related_ue_g_local_var = OpenAPI_related_ue_g_create(
		app_layer_id &&
		!cJSON_IsNull(app_layer_id) ?
		ogs_strdup(app_layer_id->valuestring) : NULL,
		gpsi &&
		!cJSON_IsNull(gpsi) ? ogs_strdup(gpsi->valuestring) : NULL,
		supi &&
		!cJSON_IsNull(supi) ? ogs_strdup(supi->valuestring) : NULL,
		related_ue_typeVariable
		);

	return related_ue_g_local_var;
end:
	return NULL;
}

OpenAPI_related_ue_g_t *OpenAPI_related_ue_g_copy(
	OpenAPI_related_ue_g_t	*dst,
	OpenAPI_related_ue_g_t
	                        *src) {
	cJSON *item = NULL;
	char *content = NULL;

	ogs_assert(src);
	item = OpenAPI_related_ue_g_convertToJSON(src);
	if(!item) {
		ogs_error("OpenAPI_related_ue_g_convertToJSON() failed");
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

	OpenAPI_related_ue_g_free(dst);
	dst = OpenAPI_related_ue_g_parseFromJSON(item);
	cJSON_Delete(item);

	return dst;
}
