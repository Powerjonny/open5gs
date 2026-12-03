/*
 * Copyright (C) 2026 by Nico Kalis <nico.kalis@uni-rostock.de>
 *
 * This file is part of Open5GS.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#if !defined(OGS_SS_INSIDE) && !defined(OGS_SS_COMPILATION)
#error "This header cannot be included directly."
#endif

#ifndef OGS_SS_TYPES_H
#define OGS_SS_TYPES_H

#include "ogs-core.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SS_COMPONENT_SIZE_MAX 255

/*
 * Cause IE
 *
 * see: 3GPP TS 24.008, 10.5.4.11
 */
#define SS_CAUSE_LENGTH_MIN 4
#define SS_CAUSE_LENGTH_MAX 32
#define SS_CAUSE_CODING_STANDARD_ITU 0x0
#define SS_CAUSE_CODING_STANDARD_RES 0x1
#define SS_CAUSE_CODING_STANDARD_NATIONAL 0x2
#define SS_CAUSE_CODING_STANDARD_GSM 0x3

#define SS_CAUSE_LOCATION_USER 0x0
#define SS_CAUSE_LOCATION_PRIVATE_NETWORK_LOCAL_USER 0x1
#define SS_CAUSE_LOCATION_PUBLIC_NETWORK_LOCAL_USER 0x2
#define SS_CAUSE_LOCATION_TRANSIT_NETWORK 0x3
#define SS_CAUSE_LOCATION_PUBLIC_NETWORK_REMOTE_USER 0x4
#define SS_CAUSE_LOCATION_PRIVATE_NETWORK_REMOTE_USER 0x5
#define SS_CAUSE_LOCATION_INTERNATIONAL_NETWORK 0x7
#define SS_CAUSE_LOCATION_NETWORK_BEYOND_INTERWORKING_POINT 0xa

#define SS_CAUSE_CLASS_NORMAL1 0x0
#define SS_CAUSE_CLASS_NORMAL2 0x1
#define SS_CAUSE_CLASS_RESOURCE_UNAVAILABLE 0x2
#define SS_CAUSE_CLASS_SERVICE_UNAVAILABLE 0x3
#define SS_CAUSE_CLASS_SERVICE_NOT_IMPLEMENTED 0x4
#define SS_CAUSE_CLASS_INVALID_MESSAGE 0x5
#define SS_CAUSE_CLASS_PROTOCOL_ERROR 0x6
#define SS_CAUSE_CLASS_INTERWORKING 0x7

/*TODO: Definition of Cause Values ...*/
#define SS_CAUSE_IEI 0x08
typedef struct ss_cause_s
{
	uint8_t iei;
	uint8_t length;
ED4(  uint8_t ext1:1;,
	uint8_t coding_standard:2;,
	uint8_t spare:1;,
	uint8_t location:4;)
#ifdef CAUSE_OPTIONAL /*Ignored here, because CODING STANDARD == GSM*/
ED2(  uint8_t ext2:1;,
	uint8_t recommendation:7;)
#endif
ED3(  uint8_t ext3:1;,
	uint8_t cause_class:3;,
	uint8_t cause_value:4;)

} __attribute__ ((packed)) ss_cause_t;


/*
 * SS Version Indicator
 *
 * TLV format
 *
 * see: 3GPP TS 24.080, 3.7.2
 */
#define SS_VERSION_IEI 0x7f
#define SS_VERSION_VALUE_PHASE_2 0x00
#define SS_VERSION_VALUE_VERSION_3 0x01
typedef struct ss_version_s
{
	uint8_t iei;
	uint8_t length;
	uint8_t value;
} __attribute__ ((packed)) ss_version_t;

/*
 * SS Facility IE
 *
 * LV format
 */
typedef struct ss_facility_lv_s {
	uint8_t length;
	uint8_t components[SS_COMPONENT_SIZE_MAX];
} __attribute__ ((packed)) ss_facility_lv_t;

/*
 * SS Facility IE
 *
 * TLV format
 */
#define SS_FACILITY_IEI 0x1c
typedef struct ss_facility_tlv_s {
	uint8_t iei;
	uint8_t length;
	uint8_t components[SS_COMPONENT_SIZE_MAX];
} __attribute__ ((packed)) ss_facility_tlv_t;

/*
 * SS ExtendedFacility IE
 *
 * TLV format
 */
#define SS_EXTENDED_FACILITY_IEI 0xf1
typedef struct ss_extended_facility_s {
    uint8_t iei;
    uint16_t length;
    uint8_t components[(SS_COMPONENT_SIZE_MAX+1)*(SS_COMPONENT_SIZE_MAX+1)-1]; //2^16 - 1
} ss_extended_facility_t;

#ifdef __cplusplus
}
#endif

#endif /* OGS_SS_TYPES_H */
