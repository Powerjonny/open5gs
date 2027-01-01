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

#if !defined(OGS_LPP_INSIDE) && !defined(OGS_LPP_COMPILATION)
#error "This header cannot be included directly."
#endif

#ifndef OGS_LPP_SESSION_H
#define OGS_LPP_SESSION_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* LPP transaction types */
typedef enum {
    LPP_TRANSACTION_CAPABILITIES,
    LPP_TRANSACTION_ASSISTANCE_DATA,
    LPP_TRANSACTION_LOCATION_INFORMATION,
    LPP_TRANSACTION_TYPE_MAX
} ogs_lpp_transaction_type_t;

/* LPP transaction intiator */
#define LPP_TRANSACTION_INITIATOR_LMF LPP_Initiator_locationServer
#define LPP_TRANSACTION_INITIATOR_UE LPP_Initiator_targetDevice
typedef uint8_t ogs_lpp_transaction_init_t;

/* LPP transaction */
typedef struct ogs_lpp_transaction_s {
    ogs_lnode_t lnode;

    ogs_pool_id_t id;
    ogs_lpp_transaction_type_t type;
    ogs_lpp_transaction_init_t initiator;
} ogs_lpp_transaction_t;

/* Entry for a pending LPP message */
typedef struct ogs_lpp_pending_s
{
    ogs_lnode_t lnode;

    uint8_t sqn_tx;             /* sequence number that was used for this pending LPP message (idea: use (+ ogs_list_count(&session->pending) + 1)%256 to get the next sequence number during message encoding :-) */
    ogs_pkbuf_t *message;       /* encoded LPP message that is pending */
} ogs_lpp_pending_t;

/* LPP session */
typedef struct ogs_lpp_session_s {
    uint8_t sqn_tx;                          /* sequence number of the last LPP message that was sent towards the UE */
    long sqn_rx;                             /* sequence number of the last LPP message that was received from the UE */
    OGS_POOL(tpool, ogs_lpp_transaction_t);  /* pool to manage unique LPP transactions of this session */
    ogs_list_t transactions;                 /* list of ongoing transactions of this LPP session */
    ogs_list_t pending;                      /* list of pending LPP messages (that are not acknowledged by the UE) */
} ogs_lpp_session_t;

/* Prototypes for session management */
void ogs_lpp_init_session(ogs_lpp_session_t *session);
void ogs_lpp_clear_session(ogs_lpp_session_t *session);

ogs_lpp_transaction_t* ogs_lpp_create_transaction(ogs_lpp_session_t *session, ogs_lpp_transaction_type_t type,
                                                ogs_lpp_transaction_init_t initiator, uint8_t id);
void ogs_lpp_remove_transaction(ogs_lpp_session_t *session, ogs_lpp_transaction_t *transaction);
ogs_lpp_transaction_t* ogs_lpp_find_transaction_by_id(ogs_lpp_session_t *session, ogs_pool_id_t id, ogs_lpp_transaction_init_t initiator);

void ogs_lpp_add_pending_entry(ogs_lpp_session_t *session, ogs_pkbuf_t *message, uint8_t sqn_tx);
void ogs_lpp_remove_pending_entry(ogs_lpp_session_t *session, ogs_lpp_pending_t *pending);
ogs_lpp_pending_t* ogs_lpp_find_pending_entry_by_sqn(ogs_lpp_session_t *session, long sqn_tx);

/* Misc */
const char* ogs_lpp_transaction_type_to_string(ogs_lpp_transaction_type_t type);

#ifdef __cplusplus
}
#endif

#endif /* OGS_LPP_SESSION_H */
