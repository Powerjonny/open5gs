/*
 * reporting_ind_g.h
 *
 *
 */

#ifndef _OpenAPI_reporting_ind_g_H_
#define _OpenAPI_reporting_ind_g_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum { OpenAPI_reporting_ind_g_NULL = 0,
	       OpenAPI_reporting_ind_g_INSIDE_REPORTING,
	       OpenAPI_reporting_ind_g_OUTSIDE_REPORTING }
OpenAPI_reporting_ind_g_e;

char * OpenAPI_reporting_ind_g_ToString(
	OpenAPI_reporting_ind_g_e reporting_ind_g);

OpenAPI_reporting_ind_g_e OpenAPI_reporting_ind_g_FromString(
	char *reporting_ind_g);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_reporting_ind_g_H_ */
