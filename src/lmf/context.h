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

#ifndef LMF_CONTEXT_H
#define LMF_CONTEXT_H

#include "ogs-app.h"
#include "ogs-sbi.h"

#include "ogs-lpp.h"
#include "ogs-nrppa.h"
#include "ogs-upp.h"

#include "lmf-sm.h"
#include "timer.h"

#include <wolfssl/options.h>
#include <wolfssl/wolfcrypt/settings.h>
#include <wolfssl/ssl.h>

#ifdef __cplusplus
extern "C" {
#endif

extern int __lmf_log_domain;

#undef OGS_LOG_DOMAIN
#define OGS_LOG_DOMAIN __lmf_log_domain

typedef enum {
	LMF_LCS_UP_SERVER_BASE_TCP = 0,
	LMF_LCS_UP_SERVER_BASE_QUIC,
	MAX_NUM_OF_LCS_UP_SERVER_BASE
} lmf_lcs_up_base_e;

typedef struct lmf_lcs_up_server_s {
    lmf_lcs_up_base_e base;
	bool initialized;

	int family;
	char *iface_name;
	char *private_key;
	char *cert_file;

	ogs_thread_t *thread;				/* Thread reference of waiting server */

    ogs_sock_t *sock;
	ogs_sockaddr_t addr;

	ogs_time_t timeout;					/* Timeout [ms] for LCS-UP connection establishment (TLS handshake, LCS-UP Binding Request) */

    WOLFSSL_CTX *ctx;
} lmf_lcs_up_server_t;

typedef struct lmf_context_s {
    ogs_list_t location_request_list;  	/* Active location requests */
	ogs_list_t lcs_up_context_list;		/* Active LCS-UP connections */
	lmf_lcs_up_server_t lcsup_server;	/* Server for LCS-UP interactions */
} lmf_context_t;

/* Helper structures to pass multiple parameters as void* */
typedef struct lmf_n1n2_message_params_s
{
    struct {
        OpenAPI_n1_message_class_e type;
        ogs_pkbuf_t *pkbuf;
    } n1;

    struct {
        OpenAPI_n2_information_class_e type;
        ogs_pkbuf_t *pkbuf;
    } n2;
} lmf_n1n2_message_params_t;

/* TLS context of secure LCS-UP connection */
typedef struct lmf_tls_context_s {
	lmf_lcs_up_base_e base;
	void *handle;
	ogs_sock_t *sock;
	ogs_poll_t *recv;
} lmf_tls_context_t;

/*
 * LCS-UP context structure of a target UE
 *
 * TS 23.273, 6.18.0:
 *
 * UE may have multiple LCS-UPP connections, UE shall have maximum one
 * LCS-UPP connection towards each LMF.
 */
typedef struct lmf_lcs_up_context_s {
	ogs_lnode_t lnode;

	ogs_sbi_object_t sbi;                   /* SBI object for transactions */

	char *supi;								/* SUPI of corresponding UE */
	char *amf_id;							/* NF ID of target AMF if known */

	bool ue_initiated;				        /* True, if this LCS-UP context was created during UE-initiated LCS user plane connection establishment */
	ogs_pool_id_t stream_id;				/* If > 0: LCS-UP context has been initialized by UpConfig request from AMF (UE-initiated) that have to respond to */

	/* Provided by UpConfig or UpSubscribe service */
	char *amf_cb_uri;
	ogs_sbi_client_t *client;				/* AMF notification client for LCS-UP context updates */
	ogs_pool_id_t correlation_id;			/* Correlation ID for AMF notifications */
	/* ---- */

	ogs_pool_id_t id;						/* Binding ID of LCS-UP connection */
	ogs_upp_cm_lcs_up_address_t address;	/* LMF LCS-UP address */

	OpenAPI_up_connection_status_e status;  /* LCS-UP connection status */

	struct
    {
        bool lpp;   	                     /* LPP is supported (TS 37.355) */
        bool mlcs_up;       	             /* Multiple LCS-UP connections are supported (TS 24.572) */
    } ue_cap;

	ogs_fsm_t sm;							/* State machine for UPP-CM handling */
	bool terminate;							/* flag to indicate the termination of @sm */
    bool init_establish;                    /* flag to indicate the LCS-UP connection establishment */
	bool init_release;					    /* flag to indicate if LCS-UP connection release procedure has been initiated (TS 24.572, 6.2.1.2) */

	lmf_tls_context_t *tls;					/* TLS context of secure LCS-UP connection */
	ogs_upp_message_t *message;			    /* UL LCS-UP TRANSPORT message, if received before the LCS-UP connection has been established. */

	ogs_upp_cm_failure_cause_t release_cause; /* Failure Cause IE, if received during UE-initiated LCS-UP connection release procedure */

	struct {								/* Timer for UPP-CM (TS 24.572, Table 12.3.2) */
        ogs_pkbuf_t     *pkbuf;
        ogs_timer_t     *timer;
        uint32_t        retry_count;
    } t5010, t5012, t5015, inactivity;

	/* Macros for timer management */
#define CLEAR_LCS_UP_ALL_TIMERS(__lCS) \
    do { \
		CLEAR_LCS_UP_TIMER((__lCS)->t5010); \
        CLEAR_LCS_UP_TIMER((__lCS)->t5012); \
		CLEAR_LCS_UP_TIMER((__lCS)->t5015); \
		CLEAR_LCS_UP_TIMER((__lCS)->inactivity); \
    } while(0);
#define CLEAR_LCS_UP_TIMER(__lCS_TIMER) \
    do { \
        ogs_timer_stop((__lCS_TIMER).timer); \
        if ((__lCS_TIMER).pkbuf) { \
            ogs_pkbuf_free((__lCS_TIMER).pkbuf); \
            (__lCS_TIMER).pkbuf = NULL; \
        } \
        (__lCS_TIMER).retry_count = 0; \
    } while(0);

} lmf_lcs_up_context_t;

/*
 * Supported UE positioning methods (TS 38.305)
 */
typedef enum {
    POS_METHOD_WLAN,
    POS_METHOD_BT,
    POS_METHOD_NR_ECID,
    POS_METHOD_FUSION,
    POS_METHOD_MAX
} lmf_pos_method_t;

typedef enum {
    POS_MODE_UE_ASSISTED,
    POS_MODE_UE_BASED,
    POS_MODE_NETWORK_BASED,
    POS_MODE_MAX
} lmf_pos_mode_t;

struct lmf_location_request_s;

typedef struct lmf_pos_method_entry_s
{
    const char *name;           /* user-defined name of this positioning method */
    uint64_t method;            /* positioning method bit mask (value is unknown when this entry is taken from table) */

    union {
        /* UE based mode */
        struct {
            uint64_t requested;                                                     /* bitmask to indicate the requested assistance data type(s) */
            ogs_lpp_assistance_data_t* (*provide)(struct lmf_location_request_s*);  /* callback to provide the requested assistance data */
        } ue_based;

        /* UE assisted / network based mode */
        struct {
            uint64_t needed;                                /* bitmask to indicate the required measurement types */
            uint32_t num;                                   /* max. number of needed measurements of used measurement type(s) */
            OpenAPI_supported_gad_shapes_e result_shape;    /* GAD shape of estimated location */
            OpenAPI_location_qo_s_t qos;                    /* QoS that are complied with */

            OpenAPI_geographic_area_t* (*estimate)(struct lmf_location_request_s*);    /* positioning algorithm callback */
        } other;
    };
} lmf_pos_method_entry_t;

typedef struct lmf_location_request_s {
    ogs_lnode_t lnode;

    ogs_sbi_object_t sbi;                /* SBI object for transactions */
    ogs_pool_id_t id;                    /* Internal Location Request ID */
	ogs_pool_id_t correlation_id;		 /* LCS Correlation Identifier */

    char *supi;                          /* UE SUPI */
    char *amf_id;                        /* AMF instance ID */
    ogs_nr_cgi_t nr_cgi;				 /* Serving NR cell identity */

    OpenAPI_location_qo_s_t *qos;        /* LCS Quality of Service (QoS) */
    OpenAPI_list_t *gad_shapes;          /* Supported GAD shapes */

    lmf_pos_mode_t mode;                 /* Positioning mode (default: UE assisted) */
    lmf_pos_method_entry_t *method;      /* Assigned positioning method */

    struct
    {
		bool lpp;						 /* LPP is supported (TS 37.355) */
		bool lcsupp;			 		 /* LCS via user plane is supported (TS 24.572) */
		bool mlcs_up;			 		 /* Multiple LCS-UP connections are supported (TS 24.572) */
    } ue_lcs_cap;

    bool is_molr;			 			 /* true if location request is a MO-LR */
    OpenAPI_ue_location_service_ind_e
                     molr_request_type;	 /* MO-LR type Indicator (Location estimate or requesting assistance data) */

    ogs_pkbuf_t *lpp_messages[3];        /* Included LPP messages (up to 3) of the MO-LR */
    uint8_t num_lpp_messages;

	/* LPP context */
	struct
	{
		ogs_fsm_t sm;					  					/* state machine for LPP handling */
		bool terminate;                   					/* flag to indicate the termination of @sm */

		ogs_lpp_session_t session;		  					/* control information of current LPP session */

        /* UE's positioning capabilities */
		struct {
            struct {
                /*
                 * Supported positioning modes for UE based mode
                 *
                 * This is used as fallback, if UE assisted mode does not work.
                 * This is the case, when no positioning methods were found in our internal table.
                 */
                uint64_t mask_method;
                uint64_t mask_data;
            } ue_based;

            struct {
                uint64_t mask_method;                       /* supported positioning methods */
                uint64_t mask_meas;                         /* supported measurements */
            } ue_assisted;
        } capabilities;

        struct {
            uint64_t mask_method;                           /* methods for which measurements are provided */
            uint64_t mask_meas;                             /* provided measurements types */

            ogs_lpp_location_info_t *req;                   /* received LPP IE */
        } loc_information;

        struct {
            uint64_t mask_method;                           /* methods for which assistance data is requested */
            uint64_t mask_data;                             /* requested assistance data values */

            ogs_lpp_req_assistance_data_t *req;             /* received LPP IE */
        } assistance_data;

		bool user_plane;									/* true, if LPP messages are exchanged over user plane */
	} lpp;

    union {
        OpenAPI_geographic_area_t *location;                /* calculated position of the UE (UE assisted / network based mode only) */
        ogs_lpp_assistance_data_t *assistance_data;         /* provided assistance data that were requested (UE based mode only) */
    };

    /* Callback */
    ogs_sbi_client_t *client;                               /* client for callback */

    /* Stream reference for async response (stored as stream_id) */
    ogs_pool_id_t stream_id;                                /* stream ID for async response */

	/* Timer */
#define CLEAR_LMF_ALL_TIMERS(__lMF) \
    do { \
        CLEAR_LMF_LR_TIMER((__lMF)->lpp_cp); \
    } while(0);
#define CLEAR_LMF_LR_TIMER(__lMF_TIMER) \
    do { \
        ogs_timer_stop((__lMF_TIMER).timer); \
        if ((__lMF_TIMER).pkbuf) { \
            ogs_pkbuf_free((__lMF_TIMER).pkbuf); \
            (__lMF_TIMER).pkbuf = NULL; \
        } \
        (__lMF_TIMER).retry_count = 0; \
    } while(0);
    struct {
        ogs_pkbuf_t     *pkbuf;
        ogs_timer_t     *timer;
        uint32_t        retry_count;
    } lpp_cp;

} lmf_location_request_t;

/* Data plane switch for LPP transmissions (default: control plane) */
#define LMF_LR_SWITCH_TO_UP(cTX, lR) { \
	if((cTX)->status == OpenAPI_up_connection_status_ESTABLISHED) \
	{ \
		(lR)->lpp.user_plane = true; \
		ogs_warn("[%s] Data Plane Switch: CP => UP (LCS ID=%d).", (lR)->supi, (lR)->correlation_id); \
	} \
}

#define LMF_LR_SWITCH_TO_CP(lR) { \
	if((lR)->lpp.user_plane) \
	{ \
		(lR)->lpp.user_plane = false; \
        ogs_warn("[%s] Data Plane Switch: UP => CP (LCS ID=%d).", (lR)->supi, (lR)->correlation_id); \
	} \
}

/*
 * Generic parameter structure to pass different
 * data types to lmf_amf_sbi_discover_and_send.
 */
#define LMF_SBI_PARAMS_TYPE_LOCATION_REQUEST 0x01
#define LMF_SBI_PARAMS_TYPE_LCS_UP_CONTEXT   0x02
typedef struct lmf_sbi_params_s {
    uint8_t type;
    union {
        lmf_location_request_t *location_request;
        lmf_lcs_up_context_t *lcs_up_context;
    };
} lmf_sbi_params_t;


void lmf_context_init(void);
void lmf_context_final(void);
lmf_context_t *lmf_self(void);

int lmf_context_parse_config(void);

int lmf_context_nf_info(void);

/* Location request management */
lmf_location_request_t* lmf_create_location_request(void);
void lmf_remove_location_request(lmf_location_request_t *location_request);
void lmf_location_request_remove_all(void);
void lmf_cancel_location_request(lmf_location_request_t *location_request, const char *message, int result_code, const char *cause);

lmf_location_request_t* lmf_location_request_find_by_id(ogs_pool_id_t id);
lmf_location_request_t* lmf_location_request_try_find_by_id(ogs_pool_id_t id);
void lmf_location_request_find_by_supi(const char *supi, ogs_list_t *list);
lmf_location_request_t* lmf_location_request_find_by_lcs_id(ogs_pool_id_t id);

/* LCS-UP context management */
lmf_lcs_up_context_t* lmf_create_lcs_up_context(const char *supi, bool lpp, bool mlcs_up);
void lmf_remove_lcs_up_context(lmf_lcs_up_context_t *ctx);

lmf_lcs_up_context_t* lmf_find_lcs_up_context_by_id(ogs_pool_id_t id);
lmf_lcs_up_context_t* lmf_find_lcs_up_context_by_supi(const char *supi);

void lmf_lcs_up_context_terminate_tls(lmf_lcs_up_context_t *context);

/* LCS-UP server management */
int lmf_init_lcsup_server(void);
lmf_lcs_up_server_t* lmf_get_lcs_up_server_instance(void);

#ifdef __cplusplus
}
#endif

#endif /* LMF_CONTEXT_H */
