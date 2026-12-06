/*
 * Copyright (C) 2026 by Nico Kalis <nico.kalis@uni-rostock.de>
 *
 * This file is part of Open5GS.
 *
 * Permission is hereby granted, free of charge, to any person obtaining
 * a copy of this software and associated documentation files (the
 * "Software"), to deal in the Software without restriction, including
 * without limitation the rights to use, copy, modify, merge, publish,
 * distribute, sublicense, and/or sell copies of the Software, and to
 * permit persons to whom the Software is furnished to do so, subject to
 * the following conditions:
 *
 * The above copyright notice and this permission notice shall be
 * included in all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
 * NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE
 * LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION
 * OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION
 * WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 */
#include "ogs-ss.h"

static void
decodeComponents(uint8_t *buf, int size, ogs_ss_message_t *message)
{
    ogs_pkbuf_t *tmp = NULL;

    ogs_assert(buf);
    ogs_assert(message);
    ogs_assert(size);

    /* Allocate pkbuf structure */
    tmp = ogs_pkbuf_alloc(NULL, size);
    if (!tmp) {
        ogs_error("ogs_pkbuf_alloc() failed");
        return;
    }
    ogs_pkbuf_put(tmp, size);
    memcpy(tmp->data, buf, size);

    /* ASN.1 BER decoding of included components */
    for(; tmp->len && message->num_components < SS_COMPONENTS_MAX; message->num_components++)
    {
       if(ogs_asn_decode_ber(&asn_DEF_SS_Component, message->components + message->num_components, sizeof(SS_Component_t), tmp) != OGS_OK)
       {
           ogs_warn("Component %d of Facility IE could not be decoded.", message->num_components + 1);
           break;
       }

    }

    ogs_info("%d component(s) were successfully decoded (%d/%d B)", message->num_components, size - tmp->len, size);
    ogs_pkbuf_free(tmp);
}

int
ogs_ss_decode_register(ogs_ss_message_t *message, ogs_pkbuf_t *pkbuf)
{
    int decoded = 0, size;

    ogs_assert(message);
    ogs_assert(pkbuf);

    if(pkbuf->len < 2)
    {
        ogs_error("REGISTER message body is too short.");
        return 0;
    }

    message->present = SS_MESSAGE_REGISTER_UE_TO_NETWORK_PRESENT;

    /* Facility IE (mandatory) */
    size = 2;
    ogs_assert(ogs_pkbuf_pull(pkbuf, size));
    memcpy(&message->choice.register_ue.facility, pkbuf->data - size, size);
    decoded += size;

    if(message->choice.register_ue.facility.iei != SS_FACILITY_IEI ||
       pkbuf->len < message->choice.register_ue.facility.length)
    {
        ogs_error("Facility IE is invalid.");
        return decoded;
    }
    size = message->choice.register_ue.facility.length;

    if(size)
    {
        ogs_assert(ogs_pkbuf_pull(pkbuf, size));
        memcpy(message->choice.register_ue.facility.components, pkbuf->data - size, size);
        decoded += size;

        /* Decode included components */
        decodeComponents(message->choice.register_ue.facility.components, size, message);
    }

    /* Optional IEs (SS version, Extended Facility) */
    while(pkbuf->len >= 3)
    {
        size = 3;
        switch(pkbuf->data[0])
        {
            case SS_VERSION_IEI:
                ogs_assert(ogs_pkbuf_pull(pkbuf, size));
                memcpy(&message->choice.register_ue.version, pkbuf->data - size, size);
                decoded += size;
                message->choice.register_ue.presencemask |= SS_REGISTER_UE_TO_NETWORK_SS_VERSION_PRESENT;
                break;

            case SS_EXTENDED_FACILITY_IEI:
                if(message->choice.register_ue.facility.length)
                {
                    ogs_warn("ExtendedFacility IE included, but Facility IE has also a non-zero length (%d).", message->choice.register_ue.facility.length);
                }

                ogs_assert(ogs_pkbuf_pull(pkbuf, size));
                memcpy(&message->choice.register_ue.extfacility, pkbuf->data - size, size);
                decoded += size;
                message->choice.register_ue.presencemask |= SS_REGISTER_UE_TO_NETWORK_EXTENDED_FACILITY_PRESENT;

                message->choice.register_ue.extfacility.length = ntohs(message->choice.register_ue.extfacility.length); //network byte order
                if(message->choice.register_ue.extfacility.length > pkbuf->len)
                {
                    ogs_error("ExtendedFacility IE is too short (%d < %d).", pkbuf->len, message->choice.register_ue.extfacility.length);
                    return decoded;
                }

                size = message->choice.register_ue.extfacility.length;
                if(size)
                {
                    ogs_assert(ogs_pkbuf_pull(pkbuf, size));
                    memcpy(message->choice.register_ue.extfacility.components, pkbuf->data - size, size);
                    decoded += size;

                    /* ASN.1 BER decoding of included component(s) */
                    decodeComponents(message->choice.register_ue.extfacility.components, size, message);
                }

                break;

            default:
                ogs_warn("Unknown IEI in Facility IE detected: %.2x", pkbuf->data[0]);
                return decoded;
        }
    }

    return decoded;
}

int
ogs_ss_decode_facility(ogs_ss_message_t *message, ogs_pkbuf_t *pkbuf)
{
    int decoded = 0, size;

    ogs_assert(message);
    ogs_assert(pkbuf);

    if(pkbuf->len < 2)
    {
        ogs_error("FACILITY message body is too short.");
        return 0;
    }

    message->present = SS_MESSAGE_FACILITY_PRESENT;

    /* Facility IE (mandatory, LV) */
    size = 1; // TS 24.080, 2.3 says that the Facility IE shall be empty and ignored when ExtendedFacility IE is present. But it is a LV type: length = 0 means just 1 octet not 2, as specified in Table 2.2.
    ogs_assert(ogs_pkbuf_pull(pkbuf, size));
    memcpy(&message->choice.facility.facility.length, pkbuf->data - size, size);
    decoded += size;

    if(pkbuf->len < message->choice.register_ue.facility.length)
    {
        ogs_error("Facility IE is too short.");
        return decoded;
    }
    size = message->choice.register_ue.facility.length;

    if(size)
    {
        ogs_assert(ogs_pkbuf_pull(pkbuf, size));
        memcpy(message->choice.facility.facility.components, pkbuf->data - size, size);
        decoded += size;

        /* Decode included component(s) */
        decodeComponents(message->choice.facility.facility.components, size, message);
    }

    /* ExtendedFacility IE can be included */
    if(pkbuf->len >= 3 && pkbuf->data[0] == SS_EXTENDED_FACILITY_IEI)
    {
        size = 3;
        ogs_assert(ogs_pkbuf_pull(pkbuf, size));
        memcpy(&message->choice.facility.extfacility, pkbuf->data - size, size);
        decoded += size;

        message->choice.facility.presencemask |= SS_FACILITY_EXTENDED_FACILITY_PRESENT;
        message->choice.facility.extfacility.length = ntohs(message->choice.facility.extfacility.length); //network byte order
        if(message->choice.facility.extfacility.length > pkbuf->len)
        {
            ogs_error("ExtendedFacility IE is too short (%d < %d).", pkbuf->len, message->choice.facility.extfacility.length);
            return decoded;
        }

        size = message->choice.facility.extfacility.length;
        if(size)
        {
           ogs_assert(ogs_pkbuf_pull(pkbuf, size));
           memcpy(message->choice.facility.extfacility.components, pkbuf->data - size, size);
           decoded += size;

           /* ASN.1 BER decoding of included component(s) */
           decodeComponents(message->choice.facility.extfacility.components, size, message);
        }
    }

    return decoded;
}

int
ogs_ss_decode_release_complete(ogs_ss_message_t *message, ogs_pkbuf_t *pkbuf)
{
    int decoded = 0, size;

    ogs_assert(message);
    ogs_assert(pkbuf);

    if(pkbuf->len < 2)
    {
        ogs_error("RELEASE COMPLETE message body is too short.");
        return 0;
    }

    message->present = SS_MESSAGE_RELEASE_COMPLETE_PRESENT;

    //TODO

    return decoded;
}
