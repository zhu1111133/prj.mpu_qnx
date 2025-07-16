/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022-2024 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: zhe01.zhang<zhe01.zhang@horizon.cc>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#ifndef _INCLUDE_HOBOT_DIAG_H_
#define _INCLUDE_HOBOT_DIAG_H_

#ifdef __linux__
#include <linux/hobot_diag_id.h>
#include <linux/hwspinlock.h>
#include <linux/io.h>
#elif defined __QNX__
#include "osal.h"
#include "hobot_diag_id.h"
#endif


#define MAX_PAYLOAD_SIZE 16
#define MAX_NETLINK_SIZE 128

#ifdef __QNX__
/* diag ipc */
#define FUSA_IOC_MAGIC	'r'
#define	DIAG_FUSA_FUNC_REGISTER		            _IOWR(FUSA_IOC_MAGIC, 1U, int)
#define	DIAG_WAIT_EVENT                         _IOWR(FUSA_IOC_MAGIC, 2U, int)
#define	DIAG_SEND_EVENT_HARDWARE                _IOWR(FUSA_IOC_MAGIC, 3U, int)
#define DIAG_SEND_EVENT_HARDWARE_PLAYLOAD       _IOWR(FUSA_IOC_MAGIC, 4U, int)
#define	DIAG_SEND_EVENT_SOFTWARE_PLAYLOAD       _IOWR(FUSA_IOC_MAGIC, 5U, int)
#define	DIAG_SET_STL_LOCATION                   _IOWR(FUSA_IOC_MAGIC, 6U, int)
#define DIAG_CF_DEBUG_PORT                      _IOWR(FUSA_IOC_MAGIC, 7U, int)
#define DIAG_NCF_DEBUG_PORT                     _IOWR(FUSA_IOC_MAGIC, 8U, int)
#define DIAG_CLEAR_CF_DEBUG_PORT                _IOWR(FUSA_IOC_MAGIC, 9U, int)
#define DIAG_CLEAR_NCF_DEBUG_PORT               _IOWR(FUSA_IOC_MAGIC, 10U, int)
#define DIAG_CODE_DETECT_SWITCH                 _IOWR(FUSA_IOC_MAGIC, 11U, int)
// #define DIAG_INJECT_CB                          _IOWR(FUSA_IOC_MAGIC, 12, int)
#define DIAG_REPORT_PROBE_STA                   _IOWR(FUSA_IOC_MAGIC, 13U, int)
#define DIAG_REPORT_REMOVE_STA                  _IOWR(FUSA_IOC_MAGIC, 14U, int)
#define DIAG_REPORT_SUSPEND_STA                 _IOWR(FUSA_IOC_MAGIC, 15U, int)
#define DIAG_REPORT_RESMUE_STA                  _IOWR(FUSA_IOC_MAGIC, 16U, int)
#define	DIAG_FUSA_FUNC_UNREGISTER		        _IOWR(FUSA_IOC_MAGIC, 17U, int)
#define	DIAG_REPORT_SELFCHECK_STA		        _IOWR(FUSA_IOC_MAGIC, 18U, int)
#define	DIAG_SEND_EVENT_SOFTWARE		        _IOWR(FUSA_IOC_MAGIC, 19U, int)
#define	DIAG_CODE_SET_ANSWER_CORE		        _IOWR(FUSA_IOC_MAGIC, 20U, int)
#define	DIAG_GET_MODULEID_BY_ERRCODE		    _IOWR(FUSA_IOC_MAGIC, 21U, int)
#define	DIAG_OBTAIN_EXECUTION_PERMISSIONS	    _IOWR(FUSA_IOC_MAGIC, 22U, int)
#define	DIAG_GET_SELFCHECK_BY_ERRCODE	        _IOWR(FUSA_IOC_MAGIC, 23U, int)
#define	DIAG_CLEAR_STL_ERRCNT	                _IOWR(FUSA_IOC_MAGIC, 24U, int)
#define	DIAG_CODE_SET_VM	                    _IOWR(FUSA_IOC_MAGIC, 25U, int)

#define	DIAG_SEND_EVENT	                        _IOWR(FUSA_IOC_MAGIC, 26U, int)
#define	DIAG_SEND_EVENT_PAYLOAD                 _IOWR(FUSA_IOC_MAGIC, 27U, int)
#define	DIAG_REPORT_PERIODIC_STA                _IOWR(FUSA_IOC_MAGIC, 28U, int)

#define	FUSA_HANDLER_CB		            1
#define	INJECT_CB		                2
#define	SELFCHECK_CB	                3
#define	CLEAR_CB	                    4
#define	PERIODIC_CHECK	                5

#define DIAG_CALLBACK_ONLINE            1
#define DIAG_CALLBACK_RECEIVED          2
#define DIAG_CALLBACK_GET               3

#define DIAG_PERIODIC_CHECK_MASK_INVALID      -4
#endif
/******************J6 ***********************************/
/**
 * @enum fchm_interupt_switch
 * fchm interupt switch
 */
enum fchm_interupt_switch {
    FCHM_INT_ON = 1,
    FCHM_INT_OFF,
};

/**
 * @enum fchm_ans_core
 * fchm interupt answer core
 */
enum fchm_ans_core {
    ACORE_ANS = 0,
    RCORE_ANS = 1,
};

/**
 * @enum vmid_flag
 * vm id
 */
enum vmid_flag {
    ACORE_VM0 = 0,
    ACORE_VM1,
    ACORE_VM2,
    ACORE_VM3,
    ACORE_VM4,
    ACORE_VM5,
    ACORE_VM6,
    ACORE_VM7,
    RCORE_VM0 = 8,
    RCORE_VM1,
    RCORE_VM2,
    RCORE_VM3,
    RCORE_VM4,
    RCORE_VM5,
    RCORE_VM6,
    RCORE_VM7,
};

/**
 * @enum module_status
 * module driver status.
 */
enum module_status {
    MODULE_STATE_BEGIN = 1,
    MODULE_STATE_END,
};


/**
 * @enum module_status
 * module driver status.
 */
enum selfchck_status {
    SELFCHECK_BEGIN = 1,
    SELFCHECK_END,
};


/**
 * @enum event_level_u
 * event level.
 */
enum event_level_u {
    NCF_LEVEL = 1,
    CF_LEVEL,
    INVALID_LEVEL,
};

/**
 * @enum event_sta_u
 * event status
 */
enum event_sta_u {
    EventStaSuccess = 1,        // error recovery
    EventStaFail,               // error happened
};

/**
 * @enum fusa_run_phase_k
 * stl run status
 */
enum fusa_run_phase_k {
    SELFCHECK_PHASE = 1,
    NO_SELFCHECK_PHASE,
};

/**
 * @def macro definition
 */
#define SEND_EVENT_FAIL (-3)
#define CLEAR_FUSA_FAIL (-4)
#define CLEAR_OK (0)
#define CLEAR_INCOMPLETE (1)

/**
 * @struct fchm_info
 * fchm_info struct
 * @NO{S20E01C01}
 */
struct fchm_info {
    uint16_t fchm_id;            /**< fchm_id: l1_fchm errcode */
    uint16_t fchm_err_code;      /**< fchm_err_code: l2_fchm errcode */
    uint32_t fchm_fault_sequence;/**< fchm_fault_sequence: fchm error sequence */
} ;

struct diag_detect_switch_info {
    struct fchm_info fchm_info;
    int8_t on_off_flag;
};

struct diag_inject_cb_info {
    uint16_t module_id;
    uint16_t fchm_id;
    uint16_t fchm_err_code;
    uint16_t source_id;
    uint16_t err_bit;
};

struct diag_report_sta
{
    uint16_t module_id;
    enum module_status status;
};

/**
 * @struct diag_cb_info
 * Callback function input parameter
 * @NO{S20E01C01}
 */
struct diag_cb_info {
    uint16_t module_id;         /**< module id: Get it from (enum diag_module_id) */
    struct fchm_info fchm_err;  /**< fchm_err: struct fchm_info */
    uint16_t err_source_id;     /**< err_source_id: Injection error id */
    uint32_t data;              /**< data: Revert data */
};
typedef int32_t (*callback_f)(void *dev, struct diag_cb_info* cb_info);

struct diag_cb_ioctl {
    struct diag_cb_info* cb_info;
    void *data;
};

/**
 * @struct diag_fusa_register
 * Define Registered callback function structure for diag
 * @NO{S20E01C01}
 */
struct diag_fusa_register {
    uint16_t module_id;           /**< module id: Get it from (enum diag_module_id) */
    callback_f fusa_handler_cb;   /**< fusa_handler_cb: fusa eoror handler callback */
    callback_f inject_cb;	      /**< inject_cb: inject fusa eoror callback */
    callback_f selfcheck_cb;      /**< selfcheck_cb: self check callback */
    callback_f clear_cb;       	  /**< clear_cb: clear error source callback */
    callback_f periodic_check_cb; /**< periodic_check: periodic_check callback */
    void* data;                   /**< data: Private data pointer */
};

/*
 * diagnose event struct defintion
 */
struct diag_event_info {
    uint16_t module_id;
    uint16_t event_id;
    struct fchm_info fchm_err;
    uint8_t event_level;        //event priority
    uint8_t event_status;        //event status
    uint32_t sec;                // record occurrence_time of the event
    uint16_t msec;
    uint32_t event_num;
    uint8_t payload[MAX_PAYLOAD_SIZE];
};

struct diag_stl_location {
    uint16_t module_id;
    int8_t location;
};

/**
 * @NO{S20E01C02}
 * @ASIL{B}
 * @brief Secure Read Register Interface
 *
 * @param[in] addr: Register addr
 * @param[out] None
 *
 * @retval >=0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
uint32_t safety_read_reg(volatile void* addr);

/**
 * @NO{S20E01C01}
 * @ASIL{B}
 * @brief Safely Writing Registers for Write back function
 *
 * @param[in] addr: Register addr
 * @param[in] val: Value writed to register
 * @param[in] module_id: module id
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void safety_write_reg(volatile void* addr, uint32_t val, uint16_t module_id);

/**
 * @NO{S20E01C01}
 * @ASIL{B}
 * @brief Registering FUSA Functions
 *
 * @param[in] fusa_register: struct diag_fusa_register
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t diag_fusa_func_register(const struct diag_fusa_register *register_info);

/**
 * @NO{S20E01C01}
 * @ASIL{B}
 * @brief Unregistering FUSA Functions
 *
 * @param[in] module_id: module id
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t diag_fusa_func_unregister(uint16_t module_id);


/**
 * @NO{S20E01C01}
 * @ASIL{B}
 * @brief report hardware(with FCHM) event with payload 
 *
 * @param[in] module_id: module id
 * @param[in] event_id: event id
 * @param[in] event_level: NCF_LEVEL=1, CF_LEVEL=2
 * @param[in] event_status: EventStaSuccess=1, EventStaFail=2
 * @param[in] fchm_info: struct fchm_info
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t diag_send_event_hardware(uint16_t module_id, uint16_t event_id, uint8_t event_level, uint8_t event_status, struct fchm_info *fchm_info);

/**
 * @NO{S20E01C01}
 * @ASIL{B}
 * @brief report hardware(with FCHM) event with payload 
 *
 * @param[in] module_id: module id
 * @param[in] event_id: event id
 * @param[in] event_level: NCF_LEVEL=1, CF_LEVEL=2
 * @param[in] event_status: EventStaSuccess=1, EventStaFail=2
 * @param[in] fchm_info: struct fchm_info
 * @param[in] payload: Users can carry information with payload[16]
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t diag_send_event_hardware_payload(uint16_t module_id, uint16_t event_id, uint8_t event_level, uint8_t event_status, struct fchm_info *fchm_info, uint8_t payload[MAX_PAYLOAD_SIZE]);


/**
 * @NO{S20E01C01}
 * @ASIL{B}
 * @brief report software(without FCHM) event with payload
 *
 * @param[in] module_id: module id
 * @param[in] event_id: event id
 * @param[in] event_level: NCF_LEVEL=1, CF_LEVEL=2
 * @param[in] event_status: EventStaSuccess=1, EventStaFail=2
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t diag_send_event_software(uint16_t module_id, uint16_t event_id, uint8_t event_level,  uint8_t event_stat);

/**
 * @NO{S20E01C01}
 * @ASIL{B}
 * @brief report software(without FCHM) event with payload
 *
 * @param[in] module_id: module id
 * @param[in] event_id: event id
 * @param[in] event_level: NCF_LEVEL=1, CF_LEVEL=2
 * @param[in] event_status: EventStaSuccess=1, EventStaFail=2
 * @param[in] payload: Users can carry information with payload[16]
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t diag_send_event_software_payload(uint16_t module_id, uint16_t event_id,  uint8_t event_level,  uint8_t event_stat, uint8_t payload[MAX_PAYLOAD_SIZE]);

/**
 * @NO{S20E01C01}
 * @ASIL{B}
 * @brief report probe status for driver
 *
 * @param[in] module_id: module id
 * @param[in] status: MODULE_STATE_BEGIN = 1, MODULE_STATE_END = 2
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t diag_report_probe_sta(uint16_t module_id, enum module_status status);

/**
 * @NO{S20E01C01}
 * @ASIL{B}
 * @brief report remove status for driver
 *
 * @param[in] module_id: module id
 * @param[in] status: MODULE_STATE_BEGIN = 1, MODULE_STATE_END = 2
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t diag_report_remove_sta(uint16_t module_id, enum module_status status);

/**
 * @NO{S20E01C01}
 * @ASIL{B}
 * @brief report suspend status for driver
 *
 * @param[in] module_id: module id
 * @param[in] status: MODULE_STATE_BEGIN = 1, MODULE_STATE_END = 2
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t diag_report_suspend_sta(uint16_t module_id, enum module_status status);

/**
 * @NO{S20E01C01}
 * @ASIL{B}
 * @brief report resume status for driver
 *
 * @param[in] module_id: module id
 * @param[in] status: MODULE_STATE_BEGIN = 1, MODULE_STATE_END = 2
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t diag_report_resume_sta(uint16_t module_id, enum module_status status);

/**
 * @NO{S20E01C02}
 * @ASIL{B}
 * @brief Switch fchm_err_code detection
 *
 * @param[in] fchm_id: fchm id with l1_fchm
 * @param[in] fchm_err_code: fchm error code with l2_fchm
 * @param[in] on_off_flag: FCHM_INT_ON = 1, FCHM_INT_OFF = 2
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t fchm_code_detect_switch(uint16_t fchm_id, uint16_t fchm_err_code, int8_t on_off_flag);

/**
 * @NO{S20E01C02}
 * @ASIL{B}
 * @brief Set vmid for fchm_err_code 
 *
 * @param[in] fchm_id: fchm id with l1_fchm
 * @param[in] fchm_err_code: fchm error code with l2_fchm
 * @param[in] vm_id: enum fchm_ans_core
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t fchm_code_set_vm(uint16_t fchm_id, uint16_t fchm_err_code, int8_t vm_id);

/**
 * @NO{S20E01C02}
 * @ASIL{B}
 * @brief Set answer_core for fchm_err_code 
 *
 * @param[in] fchm_id: fchm id with l1_fchm
 * @param[in] fchm_err_code: fchm error code with l2_fchm
 * @param[in] answer_core: enum fchm_ans_core
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t fchm_code_set_answer_core(uint16_t fchm_id, uint16_t fchm_err_code, int8_t answer_core);
/**
 * @NO{S20E01C02}
 * @ASIL{B}
 * @brief Get moduleid based on (fchm_id and fchm_err_code)
 *
 * @param[in] fchm_id: fchm id with l1_fchm
 * @param[in] fchm_err_code: fchm error code with l2_fchm
 * @param[out] None
 *
 * @retval >0: mean succ! retval = module_id
 * @retval =0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
uint16_t diag_get_moduleid_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code);

/**
 * @NO{S20E01C02}
 * @ASIL{B}
 * @brief Obtaining permissions for IP driver during suspend or remove phase
 *
 * @param[in] module_id: module ID
 * @param[out] None
 *
 * @retval =0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t diag_obtain_execution_permissions(uint16_t module_id);

/**
 * @enum stl_location_m
 * stl location
 */
enum stl_location_m {
    USER_SPACE_STL = 1,
    KERNEL_SPACE_STL,
    UNKNOWN_SPACE_STL,
};
/**
 * @NO{S20E01C02}
 * @ASIL{B}
 * @brief Set the location of stl
 *
 * @param[in] module_id: module ID
 * @param[in] location: the location of STL (USER_SPACE_STL or KERNEL_SPACE_STL) PS: The default location for stl is USER_SPACE_STL;
 * @param[out] None
 *
 * @retval =0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t diag_set_stl_location(uint16_t module_id, int8_t location);

enum if_selfcheck {
    Y = 1,
    N
};
/**
 * @NO{S20E01C02}
 * @ASIL{B}
 * @brief get the result of selfcheck by errcode
 *
 * @param[in] fchm_id: l1_fchm err_code
 * @param[in] fchm_err_code: l2_fchm_err_code;
 * @param[out] None
 *
 * @retval =0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
uint8_t diag_get_selfcheck_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code);

/**
 * @NO{S20E01C02}
 * @ASIL{B}
 * @brief clear all errcode cnt about the module_id
 *
 * @param[in] module_id: module ID
 * @param[out] None
 *
 * @retval =0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t diag_clear_stl_errcnt(uint16_t module_id);
#endif
