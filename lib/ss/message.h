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

#ifndef OGS_SS_MESSAGE_H
#define OGS_SS_MESSAGE_H

#include "ogs-core.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Macros */
#define SS_MESSAGE_SIZE_MAX 65535
#define SS_COMPONENTS_MAX 1 /* TS 24.080, 3.6 allows multiple components. We limit it to 1 for specific LCS! */

/* Forward declarations */
struct SS_Component;

/*
 * Transaction Identifier
 *
 *  8 | 7 | 6 | 5 |
 * fl |   value
 *
 * value: transaction value (bits 5 - 7)
 * fl: flag of transaction direction (bit 8)
 *		-> 0: sender = side of transaction initiation
 *		-> 1: otherwise
 *
 * see: 3GPP TS 24.007, 11.2.3.1.3
 */
#define SS_TRANSACTION_IDENTIFIER_VALUE_MAX 6 /*0 0 0 - 1 1 0*/
#define SS_TRANSACTION_IDENTIFIER_FLAG_OWNER 0
#define SS_TRANSACTION_IDENTIFIER_FLAG_OTHER 1

#define SET_TRANSACTION_IDENTIFIER(vAR, vALUE, fLAG) \
{ \
    vAR = 0; \
    vAR = (fLAG << 3); \
	if(vALUE <= SS_TRANSACTION_IDENTIFIER_VALUE_MAX && vALUE > 0) \
	{ \
		vAR |= (0b111 & vALUE); \
	} \
}
#define GET_TRANSACTION_IDENTIFIER_FLAG(vAR) (vAR >> 3)

/*
 * Supplementary Service message header
 *
 * see: 3GPP TS 24.080, 2.x
 */
#define SS_PROTOCOL_DISCRIMINATOR 0xb

/*
 * Message Type definitions for PS (Packet-Switched) Domain (TS 24.080, 3.4)
 *
 * TS 24.007, 11.2.3.1.1: Bits 1 to 4 are used for the PD. This means the lower nibble!
 */
#define SS_MESSAGE_TYPE_PS_FACILITY 0x3a
#define SS_MESSAGE_TYPE_PS_REGISTER 0x3b
#define SS_MESSAGE_TYPE_PS_RELEASE_COMPLETE 0x2a

typedef struct ss_header_s {
ED2(uint8_t transaction_identifier:4;,
    uint8_t protocol_discriminator:4;)
    uint8_t message_type;
} __attribute__ ((packed)) ss_header_t;

/*
 * Facility message body
 *
 * see: 3GPP TS 24.080, 2.3
 */
#define SS_FACILITY_EXTENDED_FACILITY_PRESENT ((uint64_t)1<<0)
typedef struct ss_facility_s
{
	/* Mandatory field */
	ss_facility_lv_t facility;

    /* Optional field */
    uint64_t presencemask;
    ss_extended_facility_t extfacility;

} ss_facility_t;

/*
 * Register message body (network to UE)
 *
 * see: 3GPP TS 24.080, 2.4.1
 */
#define SS_REGISTER_NETWORK_TO_UE_EXTENDED_FACILITY_PRESENT ((uint64_t)1<<0)
typedef struct ss_register_network_to_ue_s
{
	/* Mandatory field */
	ss_facility_tlv_t facility;

    /* Optional field */
    uint64_t presencemask;
    ss_extended_facility_t extfacility;

} ss_register_network_to_ue_t;

/*
 * Register message body (UE to network)
 *
 * see: 3GPP TS 24.080, 2.4.2
 */
#define SS_REGISTER_UE_TO_NETWORK_SS_VERSION_PRESENT ((uint64_t)1<<0)
#define SS_REGISTER_UE_TO_NETWORK_EXTENDED_FACILITY_PRESENT ((uint64_t)1<<1)
typedef struct ss_register_ue_to_network_s
{
	/* Mandatory field */
	ss_facility_tlv_t facility;

	/* Optional fields */
	uint64_t presencemask;
	ss_version_t version;
    ss_extended_facility_t extfacility;

} ss_register_ue_to_network_t;

/*
 * Release Complete message body
 *
 * see: 3GPP TS 24.080, 2.5
 */
#define SS_RELEASE_COMPLETE_CAUSE_PRESENT ((uint64_t)1<<0)
#define SS_RELEASE_COMPLETE_FACILITY_PRESENT ((uint64_t)1<<1)
#define SS_RELEASE_COMPLETE_EXTENDED_FACILITY_PRESENT ((uint64_t)1<<2)
typedef struct ss_release_complete_s
{
	/* Optional fields */
	uint64_t presencemask;
	ss_cause_t cause;
	ss_facility_tlv_t facility;
    ss_extended_facility_t extfacility;

} ss_release_complete_t;

/*
 * Supplementary Service message
 *
 * see: 3GPP TS 24.080, 2
 */
#define SS_MESSAGE_NOTHING_PRESENT 0x00
#define SS_MESSAGE_REGISTER_UE_TO_NETWORK_PRESENT 0x01
#define SS_MESSAGE_REGISTER_NETWORK_TO_UE_PRESENT 0x02
#define SS_MESSAGE_FACILITY_PRESENT 0x03
#define SS_MESSAGE_RELEASE_COMPLETE_PRESENT 0x04
typedef struct ogs_ss_message_s {
    ss_header_t header;
    uint8_t present;
    union {
        ss_register_ue_to_network_t register_ue;
        ss_register_network_to_ue_t register_nw;
        ss_facility_t facility;
        ss_release_complete_t complete;
    } choice;

    struct SS_Component components[SS_COMPONENTS_MAX]; // decoded components of (Extended) Facility IE
    int num_components;
} ogs_ss_message_t;

/* Encoding/Decoding functions for SS messages */
int ogs_ss_decode(ogs_ss_message_t *message, ogs_pkbuf_t *pkbuf);
ogs_pkbuf_t* ogs_ss_encode(ogs_ss_message_t *message);
void ogs_ss_free(ogs_ss_message_t *message);

#ifdef __cplusplus
}
#endif

#endif /* OGS_SS_MESSAGE_H */
