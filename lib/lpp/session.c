/*
 * Copyright (C) 2019,2020 by Sukchan Lee <acetcom@gmail.com>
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

#include "ogs-lpp.h"

void ogs_lpp_init_session(ogs_lpp_session_t *session)
{
    ogs_assert(session);

    /* Initialize target LPP session */
    memset(session, 0, sizeof(ogs_lpp_session_t));
    session->sqn_rx = -1; // to prevent duplicate detection of first received message

    /*
     * TS 37.355, 6.2:
     *
     * According to ASN.1 spec, the transaction ID's range is [0,255].
     * Therefore, 256 LPP transactions can be ongoing in parallel (theoretical worst case).
     * However, the minimum pool ID is currently 1. As a consequence, 255 parallel transactions are possible.
     */
    ogs_pool_create(&session->tpool, 255);

    ogs_list_init(&session->transactions);
    ogs_list_init(&session->pending);
}

void ogs_lpp_clear_session(ogs_lpp_session_t *session)
{
    ogs_lpp_transaction_t *transaction = 0;
    ogs_lpp_pending_t *pending = 0;
    ogs_assert(session);

    /* Remove all ongoing transactions */
    if(ogs_list_count(&session->transactions))
    {
        ogs_warn("LPP session with %d ongoing transactions will be removed.", ogs_list_count(&session->transactions));

        ogs_list_for_each(&session->transactions, transaction) {
            ogs_assert(transaction);
            ogs_lpp_remove_transaction(session, transaction);
        }
    }

    /* Remove pending LPP messages */
    if(ogs_list_count(&session->pending))
    {
        ogs_warn("LPP session with %d pending LPP messages will be removed.", ogs_list_count(&session->pending));

        ogs_list_for_each(&session->pending, pending) {
            ogs_assert(pending);
            ogs_assert(pending->message);

            ogs_pkbuf_free(pending->message);
            ogs_free(pending);
        }
    }

    /* Clear the transaction pool of this session */
    ogs_pool_destroy(&session->tpool);
}

ogs_lpp_transaction_t* ogs_lpp_create_transaction(ogs_lpp_session_t *session, ogs_lpp_transaction_type_t type, ogs_lpp_transaction_init_t initiator)
{
    ogs_lpp_transaction_t *transaction = NULL;

    ogs_assert(session);
    ogs_assert(type >= 0 && type <= LPP_TRANSACTION_TYPE_MAX); // we allow _TYPE_MAX if the UE initiates a new transaction.
    ogs_assert(initiator >= 0 && initiator < LPP_TRANSACTION_INITIATOR_MAX);

    /* Allocate a new transaction from session pool */
    ogs_pool_alloc(&session->tpool, &transaction);
    ogs_assert(transaction);
    memset(transaction, 0, sizeof(ogs_lpp_transaction_t));

    transaction->id = ogs_pool_index(&session->tpool, transaction);
    ogs_assert(transaction->id > 0 && transaction->id < 256);

    /* Assign transaction values */
    transaction->type = type;
    transaction->initiator = initiator;

    /* Add transaction to session list */
    ogs_list_add(&session->transactions, transaction);

    return transaction;
}

void ogs_lpp_remove_transaction(ogs_lpp_session_t *session, ogs_lpp_transaction_t *transaction)
{
    ogs_assert(session);
    ogs_assert(transaction);

    /* Remove the transaction from session list */
    ogs_list_remove(&session->transactions, transaction);

    /* Remove the transaction from the session pool */
    ogs_pool_id_free(&session->tpool, transaction);
}

ogs_lpp_transaction_t* ogs_lpp_find_transaction_by_id(ogs_lpp_session_t *session, ogs_pool_id_t id)
{
    ogs_lpp_transaction_t *transaction = NULL;

    ogs_assert(session);

    if(id <= 0 || id >= 256)
    {
        return NULL;
    }

    /* Looking for the corresponding transaction in session pool */
    transaction = ogs_pool_find(&session->tpool, id);

    return transaction;
}

void ogs_lpp_add_pending_entry(ogs_lpp_session_t *session, ogs_pkbuf_t *message, uint8_t sqn_tx)
{
    ogs_lpp_pending_t *pending = 0;

    ogs_assert(session);
    ogs_assert(message);

    /* Allocate a new pending entry */
    pending = ogs_calloc(1, sizeof(ogs_lpp_pending_t));
    ogs_assert(pending);

    pending->message = message;
    pending->sqn_tx = sqn_tx;

    /* Adding entry to session list */
    ogs_list_add(&session->pending, pending);
}

void ogs_lpp_remove_pending_entry(ogs_lpp_session_t *session, ogs_lpp_pending_t *pending)
{
    ogs_assert(session);
    ogs_assert(pending);

    /* Remove pending entry from session list */
    ogs_list_remove(&session->pending, pending);

    /* If message is still assigned, free it (normally it is used for retransmission). */
    if(pending->message)
    {
        ogs_pkbuf_free(pending->message);
    }

    /* Free pending entry */
    ogs_free(pending);
}

ogs_lpp_pending_t* ogs_lpp_find_pending_entry_by_sqn(ogs_lpp_session_t *session, long sqn_tx)
{
    ogs_lpp_pending_t *pending = 0;

    ogs_assert(session);
    ogs_assert(sqn_tx >= 0 && sqn_tx < 256);

    ogs_list_for_each(&session->pending, pending) {
        ogs_assert(pending);

        /* Check if sequence numbers match... */
        if(pending->sqn_tx == (uint8_t) sqn_tx)
        {
            return pending;
        }
    }

    return NULL;
}
