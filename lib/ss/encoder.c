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

int ogs_ss_encode_facility(ss_facility_t *facility, ogs_pkbuf_t *pkbuf)
{
    int encoded = 0, size;
    uint16_t len = 0;

    ogs_assert(facility);
    ogs_assert(pkbuf);

    /* ExtendedFacility IE if present */
    if(facility->presencemask & SS_FACILITY_EXTENDED_FACILITY_PRESENT)
    {
        /*
         * TS 24.080, 2.3:
         *
         * [When] the length of the component cannot be fitted into the Facility IE, i.e.
         * exceeds 255 octets, the ExtendedFacility IE shall be used. The Facility IE shall be empty and ignored when
         * ExtendedFacility IE is present.
         */
        size = 4;
        ogs_assert(ogs_pkbuf_pull(pkbuf, size));
        facility->facility.length = 0; //set to zero to skip components
        memcpy(pkbuf->data - size, &facility->facility.length, 1);

        /* Copy ExtendedFacility IE */
        memcpy(pkbuf->data - size + 1, &facility->extfacility.iei, 1);
        len = htons(facility->extfacility.length); // network byte ordering
        memcpy(pkbuf->data - size + 2, &len, 2);
        encoded += size;

        size = facility->extfacility.length;
        ogs_assert(ogs_pkbuf_pull(pkbuf, size));
        memcpy(pkbuf->data - size, facility->extfacility.components, size);
        encoded += size;
    }

    else
    {
        /* Copy Facility IE */
        size = 1;
        ogs_assert(ogs_pkbuf_pull(pkbuf, size));
        memcpy(pkbuf->data - size, &facility->facility.length, 1);
        encoded += size;

        size = facility->facility.length;
        ogs_assert(ogs_pkbuf_pull(pkbuf, size));
        memcpy(pkbuf->data - size, facility->facility.components, size);
        encoded += size;
    }

    return encoded;
}

int ogs_ss_encode_release_complete(ss_release_complete_t *complete, ogs_pkbuf_t *pkbuf)
{
    int encoded = 0, size;
    uint16_t len = 0;

    ogs_assert(complete);
    ogs_assert(pkbuf);

    /* Cause IE (optional) */
    if(complete->presencemask & SS_RELEASE_COMPLETE_CAUSE_PRESENT)
    {
        ogs_warn("Cause IE encoding in RELEASE COMPLETE message is currently not implemented.");
    }

    /* ExtendedFacility IE (optional) */
    if(complete->presencemask & SS_RELEASE_COMPLETE_EXTENDED_FACILITY_PRESENT)
    {
        size = 3;
        ogs_assert(ogs_pkbuf_pull(pkbuf, size));
        memcpy(pkbuf->data - size, &complete->extfacility.iei, 1);

        len = htons(complete->extfacility.length); // network byte ordering
        memcpy(pkbuf->data - size + 1, &len, 2);
        encoded += size;

        size = complete->extfacility.length;
        ogs_assert(ogs_pkbuf_pull(pkbuf, size));
        memcpy(pkbuf->data - size, complete->extfacility.components, size);
        encoded += size;
    }

    else
    {
        /* Facility IE (optional) */
        if(complete->presencemask & SS_RELEASE_COMPLETE_FACILITY_PRESENT)
        {
            size = 2;
            ogs_assert(ogs_pkbuf_pull(pkbuf, size));
            memcpy(pkbuf->data - size, &complete->facility.iei, 1);
            memcpy(pkbuf->data - size + 1, &complete->facility.length, 1);
            encoded += 2;

            size = complete->facility.length;
            ogs_assert(ogs_pkbuf_pull(pkbuf, size));
            memcpy(pkbuf->data - size, complete->facility.components, size);
            encoded += size;
        }
    }

    return encoded;
}
