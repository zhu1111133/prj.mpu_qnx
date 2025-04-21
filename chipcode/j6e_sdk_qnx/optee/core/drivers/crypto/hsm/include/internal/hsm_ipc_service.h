/**
 * @file hsm_ipc_service.h
 *
 * @NO{S06E08C10}
 * @ASIL{B}
 */  

#ifndef _HSM_IPC_SERVICE_H_
#define _HSM_IPC_SERVICE_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <assert.h>
#include <trace.h>
#include <kernel/mutex.h>
#include <kernel/tee_time.h>
#include <tee_api_types.h>
#include "hsm_interface.h"
#include "Ipc.h"
//#include "Ipc_Lld.h"
/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
/**
 * @NO{S06E08C10}
 * @def HSM_MAILBOX_DATA_NUM
 * Data register number of mailbox
 */
#define HSM_MAILBOX_DATA_NUM       (7U)
/**
 * @NO{S06E08C10}
 * @def HSM_MAX_MAILBOX_NUM
 * Max mailbox count
 */
#define HSM_MAX_MAILBOX_NUM        (4U)

/**
 * @NO{S06E08C10}
 * @def HSM_IPC_CHANNEL_FREE
 * State of ipc channel
 */
#define HSM_IPC_CHANNEL_FREE       (0U)
/**
 * @NO{S06E08C10}
 * @def HSM_IPC_CHANNEL_USED
 * State of ipc channel
 */
#define HSM_IPC_CHANNEL_USED        (1U)

#define HSM_IPC_PRIV_FREED        (0U)
#define HSM_IPC_PRIV_INUSED       (1U)
#define HSM_IPC_PRIV_TIMEOUT      (2U)
#define HSM_IPC_PRIV_FREE_INTHR   (3U)
#define HSM_IPC_PRIV_FREE_INIRQ   (4U)
/**
 * @NO{S06E08C10}
 * @def HSM_POLL_TIME_MAX
 * Max timeus of ipc response
 */
#define HSM_POLL_TIME_MAX          (1000*1000U)
/**
 * @NO{S06E08C10}
 * @def HSM_POLL_TIME_MAX
 * timeus out of ipc response
 */
#define HSM_POLL_TIME_OUT          (5000U)

/**
 * @NO{S06E08C10}
 * @def HSM_SYNC_TIME_MAX
 * timeus out of ipc response
 */
#define HSM_SYNC_TIME_MAX          (1000000)//(5000)

#define IPC_SERVICE_NEED_COPY   (0U)
#define IPC_SERVICE_ZERO_COPY   (1U)

/** @brief     Enum defining the Channel type
 * @implements Hsm_Ipc_ChannelType
 */
typedef enum {
    HSM_IPC_CHANNEL_REQUEST = 0x00U, /*!< Request Channel for host to hsm */
    HSM_IPC_CHANNEL_SERVICE          /*!< Service Channel fo hsm to host */
} Hsm_Ipc_ChannelFuncType;

//#define HSM_DEBUG_LOG_OPEN  1
typedef void (*hsm_ipc_response_cb)(uint8_t u8MuChannel, Hsm_SrvResponseType HseResponse, void *pCallbackParam);

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
/**
 * @struct hsm_ipc_channel_t
 * @brief Describe ipc channel
 * @NO{S06E08C10}
 */
typedef struct {
	uint32_t instance_id; /**< mailbox id */
	uint32_t channel_id; /**< channel id of ipc */
	uint32_t state;  /**< state of ipc channel */
	uint32_t req_type; /**< Hsm_ReqType */
	uint32_t  data_ready;
	uint32_t  chan_type; /**< Hsm_Ipc_ChannelFuncType */
	uint32_t need_wakeup;
	struct wait_queue  wq;
	struct mutex   channel_mutex; /**< mutex lock of ipc channel */	
} hsm_ipc_channel_t;

/**
 * @hsm_ipc_entry_t
 * @brief Describe ipc entry in optee
 * @NO{S06E08C10}
 */
typedef Hsm_MsgEntryType hsm_ipc_entry_t;

struct hsm_ipc_priv_t {	
	Hsm_MsgSrvType     *reply_msg;
	uint64_t           priv_data;
	struct wait_queue  wq; /**< waitqueue in ipc entry; */
	uint32_t  state;
	uint32_t  priv_lock;
	TAILQ_ENTRY(hsm_ipc_priv_t) link;	/**< list entry for add gctx */
};

TAILQ_HEAD(hsm_ipc_ctx_head, hsm_ipc_priv_t);

/**
 * @struct hsm_ipc_ctx_t
 * @brief Describe global contex of ipc service
 * @NO{S06E08C10}
 */
typedef struct {
	//休眠、重启时会锁住某个vm
	uint32_t          locked[HSM_CORE_TYPE_COUNT];  /**< lock state of vm reset or Hibernation */
	//hsm_queue_t       *queue;  /**< ipc entry queue of ipc service */
	struct mutex      taiq_mutex; /**< mutex lock of ipc entry list */
	struct mutex      g_mutex; /**< mutex lock of ipc channel */	
	hsm_ipc_channel_t ipc_channel[IPC_MAX_INSTANCE_NUM][IPC_MAX_CHANNEL_NUM]; /**< ipc channel of ipc service */	
} hsm_ipc_ctx_t;

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/


/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
uint32_t hsm_ipc_service_init(void);
uint32_t hsm_ipc_pm_setlock(uint16_t part_type, uint32_t state);
uint32_t hsm_ipc_service_request(Hsm_MsgSrvType *req, Hsm_MsgSrvType *reply, uint32_t addr_type);
uint32_t hsm_ipc_service_request_nolock(Hsm_MsgSrvType *req, Hsm_MsgSrvType *reply, uint32_t addr_type);
uint32_t hsm_ipc_get_part(uint16_t *part_type , uint16_t *part_id);
uint32_t hsm_ipc_check_remoteready(uint32_t IpcInstance);
uint32_t hsm_ipc_service_reinit(void);
#endif  // _HSM_IPC_SERVICE_H_
