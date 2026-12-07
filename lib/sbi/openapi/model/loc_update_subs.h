/*
 * loc_update_subs.h
 *
 * UE location information subscription
 */

#ifndef _OpenAPI_loc_update_subs_H_
#define _OpenAPI_loc_update_subs_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OpenAPI_loc_update_subs_s OpenAPI_loc_update_subs_t;
typedef struct OpenAPI_loc_update_subs_s {
	char *nf_instance_id;
	char *notif_uri;
	char *gpsi;
	char *supi;
} OpenAPI_loc_update_subs_t;

OpenAPI_loc_update_subs_t *OpenAPI_loc_update_subs_create(char	*nf_instance_id,
                                                          char	*notif_uri,
                                                          char	*gpsi,
                                                          char	*supi);
void OpenAPI_loc_update_subs_free(OpenAPI_loc_update_subs_t *loc_update_subs);
OpenAPI_loc_update_subs_t *OpenAPI_loc_update_subs_parseFromJSON(
	cJSON *loc_update_subsJSON);
cJSON *OpenAPI_loc_update_subs_convertToJSON(
	OpenAPI_loc_update_subs_t *loc_update_subs);
OpenAPI_loc_update_subs_t *OpenAPI_loc_update_subs_copy(
	OpenAPI_loc_update_subs_t *dst, OpenAPI_loc_update_subs_t *src);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_loc_update_subs_H_ */
