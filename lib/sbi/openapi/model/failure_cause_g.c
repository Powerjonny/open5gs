#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "failure_cause_g.h"

char * OpenAPI_failure_cause_g_ToString(
	OpenAPI_failure_cause_g_e failure_cause_g) {
	const char *failure_cause_gArray[] = { "NULL", "POSITIONING_DENIED",
		                               "UNSUPPORTED_BY_UE",
		                               "NOT_REGISTED_UE",
		                               "UNSPECIFIED" };
	size_t sizeofArray = sizeof(failure_cause_gArray) /
	                     sizeof(failure_cause_gArray[0]);
	if(failure_cause_g < sizeofArray) {
		return (char *) failure_cause_gArray[failure_cause_g];
	} else {
		return (char *) "Unknown";
	}
}

OpenAPI_failure_cause_g_e OpenAPI_failure_cause_g_FromString(
	char *failure_cause_g) {
	int stringToReturn = 0;
	const char *failure_cause_gArray[] = { "NULL", "POSITIONING_DENIED",
		                               "UNSUPPORTED_BY_UE",
		                               "NOT_REGISTED_UE",
		                               "UNSPECIFIED" };
	size_t sizeofArray = sizeof(failure_cause_gArray) /
	                     sizeof(failure_cause_gArray[0]);
	while(stringToReturn < sizeofArray) {
		if(strcmp(failure_cause_g,
		          failure_cause_gArray[stringToReturn]) == 0) {
			return stringToReturn;
		}
		stringToReturn++;
	}
	return 0;
}
