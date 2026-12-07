/*
 * related_ue_g.h
 *
 * Related UE Information
 */

#ifndef _OpenAPI_related_ue_g_H_
#define _OpenAPI_related_ue_g_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"
#include "related_ue_type.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OpenAPI_related_ue_g_s OpenAPI_related_ue_g_t;
typedef struct OpenAPI_related_ue_g_s {
	char *app_layer_id;
	char *gpsi;
	char *supi;
	OpenAPI_related_ue_type_e related_ue_type;
} OpenAPI_related_ue_g_t;

OpenAPI_related_ue_g_t *OpenAPI_related_ue_g_create(char *app_layer_id,
                                                    char *gpsi, char *supi,
                                                    OpenAPI_related_ue_type_e
                                                    related_ue_type);
void OpenAPI_related_ue_g_free(OpenAPI_related_ue_g_t *related_ue_g);
OpenAPI_related_ue_g_t *OpenAPI_related_ue_g_parseFromJSON(
	cJSON *related_ue_gJSON);
cJSON *OpenAPI_related_ue_g_convertToJSON(OpenAPI_related_ue_g_t *related_ue_g);
OpenAPI_related_ue_g_t *OpenAPI_related_ue_g_copy(
	OpenAPI_related_ue_g_t	*dst,
	OpenAPI_related_ue_g_t
	                        *src);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_related_ue_g_H_ */
