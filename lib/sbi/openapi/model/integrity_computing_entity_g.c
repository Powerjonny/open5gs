#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "integrity_computing_entity_g.h"

char * OpenAPI_integrity_computing_entity_g_ToString(
	OpenAPI_integrity_computing_entity_g_e integrity_computing_entity_g) {
	const char *integrity_computing_entity_gArray[] = { "NULL", "UE", "LMF",
		                                            "BOTH" };
	size_t sizeofArray = sizeof(integrity_computing_entity_gArray) /
	                     sizeof(integrity_computing_entity_gArray[0]);
	if(integrity_computing_entity_g < sizeofArray) {
		return (char *) integrity_computing_entity_gArray[
			integrity_computing_entity_g];
	} else {
		return (char *) "Unknown";
	}
}

OpenAPI_integrity_computing_entity_g_e
OpenAPI_integrity_computing_entity_g_FromString(
	char *integrity_computing_entity_g) {
	int stringToReturn = 0;
	const char *integrity_computing_entity_gArray[] = { "NULL", "UE", "LMF",
		                                            "BOTH" };
	size_t sizeofArray = sizeof(integrity_computing_entity_gArray) /
	                     sizeof(integrity_computing_entity_gArray[0]);
	while(stringToReturn < sizeofArray) {
		if(strcmp(integrity_computing_entity_g,
		          integrity_computing_entity_gArray[stringToReturn]) ==
		   0) {
			return stringToReturn;
		}
		stringToReturn++;
	}
	return 0;
}
