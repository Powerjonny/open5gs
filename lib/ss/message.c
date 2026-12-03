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
    int decoded = 0;

    //TODO:

    return decoded;
}

ogs_pkbuf_t*
ogs_ss_encode(ogs_ss_message_t *message)
{
    ogs_pkbuf_t *pkbuf = NULL;

    ogs_assert(message);

    //TODO:

    return pkbuf;
}

void
ogs_ss_free(ogs_ss_message_t *message)
{
    //TODO:
}
