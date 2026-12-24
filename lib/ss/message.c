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

#include "ogs-ss.h"

int __ogs_ss_domain;

int ogs_ss_decode(ogs_ss_message_t *message, ogs_pkbuf_t *pkbuf)
{
    int decoded = 0, size;

    ogs_assert(message);
    ogs_assert(pkbuf);

    if(pkbuf->len < 2)
    {
        ogs_error("Input buffer is too small to be decoded.");
        return 0;
    }

    memset(message, 0, sizeof(ogs_ss_message_t));

    /* Copy SS message header */
    size = 2;
    ogs_assert(ogs_pkbuf_pull(pkbuf, size));
    memcpy(&message->header, pkbuf->data - size, size);
    decoded += size;

    /* Check Protocol Discriminator (PD) */
    if(message->header.protocol_discriminator != SS_PROTOCOL_DISCRIMINATOR)
    {
        ogs_error("Received message (%d B) has an invalid message header.", pkbuf->len);
        return decoded;
    }

    /* Decode SS message body */
    switch(message->header.message_type)
    {
        /* FACILITY message (TS 24.080, 2.3) */
        case SS_MESSAGE_TYPE_PS_FACILITY:
            decoded += ogs_ss_decode_facility(message, pkbuf);
            break;

        /* REGISTER message (TS 24.080, 2.4.2) */
        case SS_MESSAGE_TYPE_PS_REGISTER:
            decoded += ogs_ss_decode_register(message, pkbuf);
            break;

        /* RELEASE COMPLETE message (TS 24.080, 2.5) */
        case SS_MESSAGE_TYPE_PS_RELEASE_COMPLETE:
            if(!pkbuf->len)
            {
                ogs_debug("RELEASE COMPLETE message does not contain additional data.");
                message->present = SS_MESSAGE_NOTHING_PRESENT;
                break;
            }
            decoded += ogs_ss_decode_release_complete(message, pkbuf);
            break;

        default:
            ogs_error("Invalid message type (%.2x) detected during decoding.", message->header.message_type);
    }

    return decoded;
}

ogs_pkbuf_t*
ogs_ss_encode(ogs_ss_message_t *message)
{
    ogs_pkbuf_t *pkbuf = NULL;
    int encoded = 0, size;

    ogs_assert(message);

    /* Allocate a new pkbuf structure */
    pkbuf = ogs_pkbuf_alloc(NULL, OGS_MAX_SDU_LEN);
    ogs_assert(pkbuf);
    ogs_pkbuf_put(pkbuf, OGS_MAX_SDU_LEN);

    /* Copy SS message header */
    size = 2;
    ogs_assert(ogs_pkbuf_pull(pkbuf, size));
    memcpy(pkbuf->data - size, &message->header, size);
    encoded += size;

    /* Continue depending on message type */
    switch(message->header.message_type)
    {
        /* FACILITY message (TS 24.080, 2.3) */
        case SS_MESSAGE_TYPE_PS_FACILITY:
            ogs_assert(message->present == SS_MESSAGE_FACILITY_PRESENT);
            encoded += ogs_ss_encode_facility(&message->choice.facility, pkbuf);
            break;

        /* RELEASE COMPLETE message (TS 24.080, 2.5) */
        case SS_MESSAGE_TYPE_PS_RELEASE_COMPLETE:
            ogs_assert(message->present == SS_MESSAGE_RELEASE_COMPLETE_PRESENT);
            encoded += ogs_ss_encode_release_complete(&message->choice.complete, pkbuf);
            break;

        default:
            ogs_error("Invalid message type (%.2x) detected during encoding.", message->header.message_type);
            break;
    }

    /* Align data pointer of pkbuf + reset length */
    ogs_assert(ogs_pkbuf_push(pkbuf, encoded));
    pkbuf->len = encoded;

    return pkbuf;
}

void
ogs_ss_free(ogs_ss_message_t *message)
{
    int i;

    ogs_assert(message);

    /* Free decoded components recursively */
    for(i = 0; i < message->num_components; i++)
    {
        ogs_asn_free(&asn_DEF_SS_Component, message->components + i);
    }
    message->num_components = 0;
}
