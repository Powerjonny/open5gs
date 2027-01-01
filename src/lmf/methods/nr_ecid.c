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
#include "../pos-method.h"

/*
 * fp_nr_ecid - determine the UE's position using fingerpring based on NR signals
 *
 * @location_request: location request for which the location is estimated.
 *
 * result: determined location as GAD shape (point) on success, NULL otherwise
 */
OpenAPI_geographic_area_t* fp_nr_ecid(lmf_location_request_t *location_request)
{
    OpenAPI_geographic_area_t *result = NULL;

    ogs_assert(location_request);
    ogs_assert(location_request->lpp.loc_information.req);

    //TODO:

    return result;
}
