#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "reporting_ind_g.h"

char * OpenAPI_reporting_ind_g_ToString(
	OpenAPI_reporting_ind_g_e reporting_ind_g) {
	const char *reporting_ind_gArray[] = { "NULL", "INSIDE_REPORTING",
		                               "OUTSIDE_REPORTING" };
	size_t sizeofArray = sizeof(reporting_ind_gArray) /
	                     sizeof(reporting_ind_gArray[0]);
	if(reporting_ind_g < sizeofArray) {
		return (char *) reporting_ind_gArray[reporting_ind_g];
	} else {
		return (char *) "Unknown";
	}
}

OpenAPI_reporting_ind_g_e OpenAPI_reporting_ind_g_FromString(
	char *reporting_ind_g) {
	int stringToReturn = 0;
	const char *reporting_ind_gArray[] = { "NULL", "INSIDE_REPORTING",
		                               "OUTSIDE_REPORTING" };
	size_t sizeofArray = sizeof(reporting_ind_gArray) /
	                     sizeof(reporting_ind_gArray[0]);
	while(stringToReturn < sizeofArray) {
		if(strcmp(reporting_ind_g,
		          reporting_ind_gArray[stringToReturn]) == 0) {
			return stringToReturn;
		}
		stringToReturn++;
	}
	return 0;
}
