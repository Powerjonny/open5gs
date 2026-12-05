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
#include "context.h"
//#include "ngap-build.h"
//#include "ngap-handler.h"
//#include "ngap-path.h"

void lcs_state_initial(ogs_fsm_t *s, amf_event_t *e)
{
    ogs_assert(s);

    amf_sm_debug(e);

    OGS_FSM_TRAN(s, &lcs_state_idle);
}

void lcs_state_final(ogs_fsm_t *s, amf_event_t *e)
{
    ogs_assert(s);

    amf_sm_debug(e);
}

/* Waiting for a REGISTER message to initiate a LCS session */
void lcs_state_idle(ogs_fsm_t *s, amf_event_t *e)
{
//    int r;

//    ogs_pkbuf_t *pkbuf = NULL;


    ogs_assert(s);
    ogs_assert(e);

    amf_sm_debug(e);

    switch (e->h.id) {

        case OGS_FSM_ENTRY_SIG:
            break;

        case OGS_FSM_EXIT_SIG:
            break;

        case AMF_EVENT_LCS_MESSAGE:
            break;

        default:
            ogs_error("Unknown event %s", amf_event_get_name(e));
            break;

    }
}

/* Waiting for a FACILITY message to continue the LCS session */
void lcs_state_operational(ogs_fsm_t *s, amf_event_t *e)
{
//    int r;

//    ogs_pkbuf_t *pkbuf = NULL;


    ogs_assert(s);
    ogs_assert(e);

    amf_sm_debug(e);

    switch (e->h.id) {

        case OGS_FSM_ENTRY_SIG:
            break;

        case OGS_FSM_EXIT_SIG:
            break;

        case AMF_EVENT_LCS_MESSAGE:
            break;

        case AMF_EVENT_LCS_TIMER:
            switch (e->h.timer_id) {
                case AMF_TIMER_LCS_SESSION:
                   //TODO: Send RELEASE COMPLETE to UE and go back to IDLE state
                   break;

                default:
                    ogs_error("Unknown timer event %s", amf_timer_get_name(e->h.timer_id));
                    break;
            }
            break;

        default:
            ogs_error("Unknown event %s", amf_event_get_name(e));
            break;

    }
}
