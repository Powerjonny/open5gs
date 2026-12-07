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

#ifndef GMLC_TIMER_H
#define GMLC_TIMER_H

#include "ogs-proto.h"

#ifdef __cplusplus
extern "C" {
#endif

/* forward declaration */
typedef enum {
    GMLC_TIMER_BASE = OGS_MAX_NUM_OF_PROTO_TIMER,

    GMLC_TIMER_SBI_CLIENT_WAIT,

    MAX_NUM_OF_GMLC_TIMER,

} gmlc_timer_e;

const char *gmlc_timer_get_name(int timer_id);

#ifdef __cplusplus
}
#endif

#endif /* GMLC_TIMER_H */
