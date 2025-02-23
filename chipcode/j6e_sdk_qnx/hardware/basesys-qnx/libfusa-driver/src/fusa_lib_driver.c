/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/

#include <osal.h>
#include "fusa_lib_driver.h"
#include "fusa_lib_driver_osal.h"
#include <poll.h>
#include <osal_log_ctx.h>

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
#define DIAG_EINVAL  	(-1)/**< device no exist*/
#define DIAG_SUCC		(0)
#define DIAG_IPC_FILE "/dev/diag_ipc"
#define FUSA_EVENT_READ_TIMES 100


/******************************************************************************/
/*--------------------------------Enumerations--------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/

static struct diag_fusa_register lib_register_info[ModuleId_Max];
static int32_t fd = 0;

static osal_waitqueue_t stl_ops_queue;
static osal_waitqueue_t stl_ops_selfcheck_queue;
static osal_waitqueue_t stl_ops_handle_queue;
static osal_waitqueue_t stl_ops_inject_queue;
static osal_atomic_t stl_ops_num;
static osal_atomic_t stl_ops_selfcheck_num;
static osal_atomic_t stl_ops_handle_num;
static osal_atomic_t stl_ops_inject_num;
static osal_list_head_t stl_ops_list;
static osal_list_head_t stl_ops_selfcheck_list;
static osal_list_head_t stl_ops_handle_list;
static osal_list_head_t stl_ops_inject_list;
static osal_spinlock_t stl_ops_spinlock;
static osal_spinlock_t stl_ops_selfcheck_spinlock;
static osal_spinlock_t stl_ops_handle_spinlock;
static osal_spinlock_t stl_ops_inject_spinlock;

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static osal_atomic_t stl_wait_thread_done;


/******************************************************************************/
/*-------------------------- Function Prototypes -----------------------------*/
/******************************************************************************/

/******************************************************************************/
/*---------------------------- Global variables  -----------------------------*/
/******************************************************************************/

/******************************************************************************/
/*---------------------------- Local variables  ------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*---------------------------- Global Function -------------------------------*/
/******************************************************************************/

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t diag_send_event_hardware(uint16_t module_id, uint16_t event_id,
                                           uint8_t event_level, uint8_t event_status,
                                           struct fchm_info *fchm_err)
{	
	struct diag_event_info event;
	int32_t ret_r = 0;

	event.module_id = module_id;
    event.event_id = event_id;
    event.event_level = event_level;
    event.event_status = event_status;
    event.fchm_err.fchm_err_code = fchm_err->fchm_err_code;
    event.fchm_err.fchm_id = fchm_err->fchm_id;
    event.fchm_err.fchm_fault_sequence = fchm_err->fchm_fault_sequence;

	if (!(fd > 0)) {
		fd = open(DIAG_IPC_FILE, O_RDWR);
		if (fd < 0) {
			osal_pr_err("[%s, %d] Open DIAG_IPC_FILE failed\n", __func__, __LINE__);
			return DIAG_EINVAL;
		}
	}

	ret_r = osal_ioctl(fd, DIAG_SEND_EVENT_HARDWARE, &event, sizeof(event));
	return ret_r;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t diag_send_event_software(uint16_t module_id, uint16_t event_id, uint8_t event_level,  uint8_t event_stat)
{
	struct diag_event_info event;
	int32_t ret_r = 0;

	event.module_id = module_id;
    event.event_id = event_id;
    event.event_level = event_level;
	event.event_status = event_stat;


	if (!(fd > 0)) {
		fd = open(DIAG_IPC_FILE, O_RDWR);
		if (fd < 0) {
			osal_pr_err("[%s, %d] Open DIAG_IPC_FILE failed\n", __func__, __LINE__);
			return DIAG_EINVAL;
		}
	}

	ret_r = osal_ioctl(fd, DIAG_SEND_EVENT_SOFTWARE, &event, sizeof(event));
	return ret_r;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t diag_send_event_hardware_payload(uint16_t module_id, uint16_t event_id,
                                                       uint8_t event_level, uint8_t event_status,
                                                       struct fchm_info *fchm_err,
                                                       uint8_t payload[MAX_PAYLOAD_SIZE])
{
	int32_t ret_r = 0;
	struct diag_event_info event;

	event.module_id = module_id;
    event.event_id = event_id;
    event.event_level = event_level;
    event.event_status = event_status;
    event.fchm_err.fchm_err_code = fchm_err->fchm_err_code;
    event.fchm_err.fchm_id = fchm_err->fchm_id;
    event.fchm_err.fchm_fault_sequence = fchm_err->fchm_fault_sequence;
	memcpy(event.payload, payload, MAX_PAYLOAD_SIZE);

	if (!(fd > 0)) {
		fd = open(DIAG_IPC_FILE, O_RDWR);
		if (fd < 0) {
			osal_pr_err("[%s, %d] Open DIAG_IPC_FILE failed\n", __func__, __LINE__);
			return DIAG_EINVAL;
		}
	}

	ret_r = osal_ioctl(fd, DIAG_SEND_EVENT_HARDWARE_PLAYLOAD, &event, sizeof(event));
	return ret_r;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t diag_send_event_software_payload(uint16_t module_id, uint16_t event_id,
    uint8_t event_level, uint8_t event_status, uint8_t payload[MAX_PAYLOAD_SIZE]) 
{
	struct diag_event_info event;
	int32_t ret_r = 0;


    event.module_id = module_id;
    event.event_id = event_id;
    event.event_level = event_level;
    event.event_status = event_status;
    memcpy(event.payload, payload, MAX_PAYLOAD_SIZE);

	if (!(fd > 0)) {
		fd = open(DIAG_IPC_FILE, O_RDWR);
		if (fd < 0) {
			osal_pr_err("[%s, %d] Open DIAG_IPC_FILE failed\n", __func__, __LINE__);
			return DIAG_EINVAL;
		}
	}

	ret_r = osal_ioctl(fd, DIAG_SEND_EVENT_SOFTWARE_PLAYLOAD, &event, sizeof(event));
	return ret_r;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t diag_set_stl_location(uint16_t module_id, int8_t location) {
	struct diag_stl_location stl_location;
	int32_t ret_r = 0;

	stl_location.location = location;
	stl_location.module_id = module_id;

	if (!(fd > 0)) {
		fd = open(DIAG_IPC_FILE, O_RDWR);
		if (fd < 0) {
			osal_pr_err("[%s, %d] Open DIAG_IPC_FILE failed\n", __func__, __LINE__);
			return DIAG_EINVAL;
		}
	}

	ret_r = osal_ioctl(fd, DIAG_SET_STL_LOCATION, &stl_location, sizeof(stl_location));
	return ret_r;

}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t l2_fchm_cf_debug_port(uint16_t fchm_id) {
	int32_t ret_r = 0;

	if (!(fd > 0)) {
		fd = open(DIAG_IPC_FILE, O_RDWR);
		if (fd < 0) {
			osal_pr_err("[%s, %d] Open DIAG_IPC_FILE failed\n", __func__, __LINE__);
			return DIAG_EINVAL;
		}
	}

	ret_r = osal_ioctl(fd, DIAG_CF_DEBUG_PORT, &fchm_id, sizeof(fchm_id));
	return ret_r;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t l2_fchm_ncf_debug_port(uint16_t fchm_id) {
	int32_t ret_r = 0;

	if (!(fd > 0)) {
		fd = open(DIAG_IPC_FILE, O_RDWR);
		if (fd < 0) {
			osal_pr_err("[%s, %d] Open DIAG_IPC_FILE failed\n", __func__, __LINE__);
			return DIAG_EINVAL;
		}
	}

	ret_r = osal_ioctl(fd, DIAG_NCF_DEBUG_PORT, &fchm_id, sizeof(fchm_id));
	return ret_r;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t l2_fchm_clear_cf_debug_port(uint16_t fchm_id) {
	int32_t ret_r = 0;

	if (!(fd > 0)) {
		fd = open(DIAG_IPC_FILE, O_RDWR);
		if (fd < 0) {
			osal_pr_err("[%s, %d] Open DIAG_IPC_FILE failed\n", __func__, __LINE__);
			return DIAG_EINVAL;
		}
	}

	ret_r = osal_ioctl(fd, DIAG_CLEAR_CF_DEBUG_PORT, &fchm_id, sizeof(fchm_id));
	return ret_r;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t l2_fchm_clear_ncf_debug_port(uint16_t fchm_id) {
	int32_t ret_r = 0;

	if (!(fd > 0)) {
		fd = open(DIAG_IPC_FILE, O_RDWR);
		if (fd < 0) {
			osal_pr_err("[%s, %d] Open DIAG_IPC_FILE failed\n", __func__, __LINE__);
			return DIAG_EINVAL;
		}
	}

	ret_r = osal_ioctl(fd, DIAG_CLEAR_NCF_DEBUG_PORT, &fchm_id, sizeof(fchm_id));
	return ret_r;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t fchm_code_detect_switch(uint16_t fchm_id, uint16_t fchm_err_code,
    int8_t on_off_flag)
{
	struct diag_detect_switch_info detect_switch_info;
	int32_t ret_r;

	detect_switch_info.fchm_info.fchm_id = fchm_id;
	detect_switch_info.fchm_info.fchm_err_code = fchm_err_code;
	detect_switch_info.on_off_flag = on_off_flag;

	if (!(fd > 0)) {
		fd = open(DIAG_IPC_FILE, O_RDWR);
		if (fd < 0) {
			osal_pr_err("[%s, %d] Open DIAG_IPC_FILE failed\n", __func__, __LINE__);
			return DIAG_EINVAL;
		}
	}

	ret_r = osal_ioctl(fd, DIAG_CODE_DETECT_SWITCH, &detect_switch_info, sizeof(detect_switch_info));
	return ret_r;
}


static void *fusa_lib_handle_thread(void *arg) {
	int32_t ret_r;
	uint16_t module_id;
	struct diag_qnx_stl_register *handle_list_first;
	uint64_t flags;

	while (1) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		ret_r = osal_wait_event_interruptible(stl_ops_handle_queue, (osal_atomic_read(&stl_ops_handle_num) > 0));
		if (ret_r != 0) {
			osal_pr_err("[%s, %d] Error! osal_wait_event_interruptible failed\n", __func__, __LINE__);
			continue;
		}

		if (osal_list_empty(&stl_ops_handle_list)) {
			osal_pr_err("[%s, %d] Error! stl_ops_handle_list empty, stl_ops_handle_num %d\n", __func__, __LINE__, osal_atomic_read(&stl_ops_handle_num));
			osal_atomic_dec(&stl_ops_handle_num);
			continue;
		}
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		handle_list_first = osal_list_first_entry(&stl_ops_handle_list, struct diag_qnx_stl_register, list);
		module_id = handle_list_first->cb_info.module_id;
		void* data = lib_register_info[module_id].data;

		ret_r = lib_register_info[module_id].fusa_handler_cb(data, &handle_list_first->cb_info);
		if (ret_r != 0) {
			osal_pr_debug("[%s, %d]Fusa handler cb failed, ret_r:%d, module_id (%d)\n", __func__, __LINE__,
				ret_r, module_id);
		}
		osal_spin_lock_irqsave(&stl_ops_handle_spinlock, &flags);
        osal_list_del(&handle_list_first->list);
		osal_kfree(handle_list_first);
		osal_atomic_dec(&stl_ops_handle_num);
		osal_spin_unlock_irqrestore(&stl_ops_handle_spinlock, &flags);
	}/* while 1 */

	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
	return NULL;
}


static void *fusa_lib_inject_thread(void *arg) {
	int32_t ret_r;
	uint16_t module_id;
	struct diag_qnx_stl_register *inject_list_first;
	uint64_t flags;

	while (1) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		ret_r = osal_wait_event_interruptible(stl_ops_inject_queue, (osal_atomic_read(&stl_ops_inject_num) > 0));
		if (ret_r != 0) {
			osal_pr_err("[%s, %d] Error! osal_wait_event_interruptible failed\n", __func__, __LINE__);
			continue;
		}

		if (osal_list_empty(&stl_ops_inject_list)) {
			osal_pr_err("[%s, %d] Error! stl_ops_inject_list empty, stl_ops_inject_num %d\n", __func__, __LINE__, osal_atomic_read(&stl_ops_inject_num));
			osal_atomic_dec(&stl_ops_inject_num);
			continue;
		}

		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		inject_list_first = osal_list_first_entry(&stl_ops_inject_list, struct diag_qnx_stl_register, list);
		module_id = inject_list_first->cb_info.module_id;
		void* data = lib_register_info[module_id].data;

		ret_r = lib_register_info[module_id].inject_cb(data, &inject_list_first->cb_info);
		if (ret_r) {
			osal_pr_err("[%s, %d]module_id [%d]fusa_injectr_cb return %d, please check if error happened\n", __func__, __LINE__, module_id, ret_r);
		}

		osal_spin_lock_irqsave(&stl_ops_inject_spinlock, &flags);
        osal_list_del(&inject_list_first->list);
		osal_kfree(inject_list_first);
		osal_atomic_dec(&stl_ops_inject_num);
		osal_spin_unlock_irqrestore(&stl_ops_inject_spinlock, &flags);
	}/* while 1 */

	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
	return NULL;
}

static void *fusa_lib_selfcheck_thread(void *arg) {
	int32_t ret_r;
	uint16_t module_id;
	struct diag_qnx_stl_register *selfcheck_list_first;
	uint64_t flags;

	while (1) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		ret_r = osal_wait_event_interruptible(stl_ops_selfcheck_queue, (osal_atomic_read(&stl_ops_selfcheck_num) > 0));
		if (ret_r != 0) {
			osal_pr_err("[%s, %d] Error! osal_wait_event_interruptible failed\n", __func__, __LINE__);
			continue;
		}

		if (osal_list_empty(&stl_ops_selfcheck_list)) {
			osal_pr_err("[%s, %d] Error! stl_ops_selfcheck_list empty, stl_ops_selfcheck_num %d\n", __func__, __LINE__, osal_atomic_read(&stl_ops_selfcheck_num));
			osal_atomic_dec(&stl_ops_selfcheck_num);
			continue;
		}

		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		selfcheck_list_first = osal_list_first_entry(&stl_ops_selfcheck_list, struct diag_qnx_stl_register, list);
		module_id = selfcheck_list_first->cb_info.module_id;
		void* data = lib_register_info[module_id].data;

		ret_r = lib_register_info[module_id].selfcheck_cb(data, &selfcheck_list_first->cb_info);
		if (ret_r) {
			osal_pr_warn("[%s, %d]module_id [%d]selfcheck_cb return %d, please check if error happened\n", __func__, __LINE__, module_id, ret_r);
		}

		ret_r = osal_ioctl(fd, DIAG_REPORT_SELFCHECK_STA, &module_id, sizeof(module_id));
		if (ret_r) {
			osal_pr_err("[%s, %d] DIAG_REPORT_SELFCHECK_STA [%d] osal_ioctl failed\n", __func__, __LINE__, module_id);
		}

		osal_spin_lock_irqsave(&stl_ops_selfcheck_spinlock, &flags);
        osal_list_del(&selfcheck_list_first->list);
		osal_kfree(selfcheck_list_first);
		osal_atomic_dec(&stl_ops_selfcheck_num);
		osal_spin_unlock_irqrestore(&stl_ops_selfcheck_spinlock, &flags);	
	}/* while 1 */

	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
	return NULL;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void *fusa_lib_assign_ops(void *arg) {
	int32_t ret_r;
	void* data = NULL;
	uint16_t module_id = 0;
	struct diag_qnx_stl_register *stl_register_info_first;
	struct fchm_info fchm_err;
    uint8_t payload[MAX_PAYLOAD_SIZE] = {0};
	uint64_t flags;

	while (1)
	{
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		ret_r = osal_wait_event_interruptible(stl_ops_queue,
				osal_atomic_read(&stl_ops_num) > 0);
		if (ret_r) {
			osal_pr_err("[%s, %d] fusa_lib_assign_ops failed\n", __func__, __LINE__);
			close(fd);
			return NULL;
		}

		if (osal_list_empty(&stl_ops_list)) {
			osal_pr_err("[%s, %d] Error! stl_ops_list empty, stl_ops_num %d\n", __func__, __LINE__, osal_atomic_read(&stl_ops_num));
			osal_atomic_dec(&stl_ops_num);
			continue;
		}

		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		stl_register_info_first = osal_list_first_entry(&stl_ops_list,
            struct diag_qnx_stl_register, list);
		osal_pr_debug("**[%s, %d] fusa_lib received! ops[%d] moudle_id[%d], fchm_id[%d], fchm_err_code[%d]**\n", __func__, __LINE__, 
			stl_register_info_first->ops, stl_register_info_first->cb_info.module_id, stl_register_info_first->cb_info.fchm_err.fchm_id,stl_register_info_first->cb_info.fchm_err.fchm_err_code);
		
		module_id = stl_register_info_first->cb_info.module_id;
		if (module_id == (uint16_t)0 || module_id >= (uint16_t)ModuleId_Max) {
			osal_pr_err("[%s, %d] Error! invalid module_id [%d]!!!\n", __func__, __LINE__, module_id);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto fusa_lib_free;
		}

		if (lib_register_info[module_id].module_id == 0U) {
			osal_pr_err("[%s, %d] Error! module_id [%d] not yet registered!!!\n", __func__, __LINE__, module_id);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto fusa_lib_free;
		}

		data = lib_register_info[module_id].data;

		switch (stl_register_info_first->ops)
		{
			case FUSA_HANDLER_CB: {
				if (lib_register_info[module_id].fusa_handler_cb == NULL) {
					osal_pr_err("[%s, %d] [%d] fusa_handler_cb func NULL!\n", __func__, __LINE__, module_id);
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
					goto fusa_lib_free;
				}
				struct diag_qnx_stl_register *handle_list;
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				handle_list = (struct diag_qnx_stl_register *)osal_kzalloc(sizeof(struct diag_qnx_stl_register), OSAL_KMALLOC_ATOMIC);
				handle_list->cb_info = stl_register_info_first->cb_info;
				osal_spin_lock_irqsave(&stl_ops_handle_spinlock, &flags);
				osal_list_add_tail(&handle_list->list, &stl_ops_handle_list);
				osal_atomic_inc(&stl_ops_handle_num);
				osal_wake_up(&stl_ops_handle_queue);
				osal_spin_unlock_irqrestore(&stl_ops_handle_spinlock, &flags);
				break;
			}
			case INJECT_CB: {
				if (lib_register_info[module_id].fusa_handler_cb == NULL) {
					osal_pr_err("[%s, %d] [%d] fusa_handler_cb func NULL!\n", __func__, __LINE__, module_id);
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
					goto fusa_lib_free;
				}
				struct diag_qnx_stl_register *inject_list;
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				inject_list = (struct diag_qnx_stl_register *)osal_kzalloc(sizeof(struct diag_qnx_stl_register), OSAL_KMALLOC_ATOMIC);
				inject_list->cb_info = stl_register_info_first->cb_info;
				osal_spin_lock_irqsave(&stl_ops_inject_spinlock, &flags);
				osal_list_add_tail(&inject_list->list, &stl_ops_inject_list);
				osal_atomic_inc(&stl_ops_inject_num);
				osal_wake_up(&stl_ops_inject_queue);
				osal_spin_unlock_irqrestore(&stl_ops_inject_spinlock, &flags);
				break;
			}
			case SELFCHECK_CB: {
				if (lib_register_info[module_id].selfcheck_cb == NULL) {
					osal_pr_warn("[%s, %d] [%d] selfcheck_cb func NULL!\n", __func__, __LINE__, module_id);
					ret_r = osal_ioctl(fd, DIAG_REPORT_SELFCHECK_STA, &module_id, sizeof(module_id));
					if (ret_r) {
						osal_pr_err("[%s, %d] DIAG_REPORT_SELFCHECK_STA [%d] osal_ioctl failed\n", __func__, __LINE__, module_id);
					}
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
					goto fusa_lib_free;
				}
				struct diag_qnx_stl_register *selfcheck_list;
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				selfcheck_list = (struct diag_qnx_stl_register *)osal_kzalloc(sizeof(struct diag_qnx_stl_register), OSAL_KMALLOC_ATOMIC);
				selfcheck_list->cb_info = stl_register_info_first->cb_info;
				osal_spin_lock_irqsave(&stl_ops_selfcheck_spinlock, &flags);
				osal_list_add_tail(&selfcheck_list->list, &stl_ops_selfcheck_list);
				osal_atomic_inc(&stl_ops_selfcheck_num);
				osal_wake_up(&stl_ops_selfcheck_queue);
				osal_spin_unlock_irqrestore(&stl_ops_selfcheck_spinlock, &flags);
				break;
			}
			case CLEAR_CB: {
				if (lib_register_info[module_id].clear_cb == NULL) {
					osal_pr_err("[%s, %d] [%d] clear_cb func NULL!\n", __func__, __LINE__, module_id);
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
					goto fusa_lib_free;
				}
				ret_r = lib_register_info[module_id].clear_cb(data, &stl_register_info_first->cb_info);
				if (ret_r != 0) {
					if (ret_r == CLEAR_INCOMPLETE) {
						osal_pr_debug("[%s, %d]module_id (%d) jump out interrupt clear error \n", __func__, __LINE__,
							module_id);
					} else {
						osal_pr_debug("[%s, %d]clear_cb of module_id (%d) id failed\n", __func__, __LINE__, module_id);
					}
				}
				break;
			}
			case PERIODIC_CHECK: {
				if (lib_register_info[module_id].periodic_check_cb == NULL) {
					osal_pr_warn("[%s, %d] [%d] periodic_check_cb func NULL!\n", __func__, __LINE__, module_id);
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
					goto fusa_lib_free;
				}
				ret_r = lib_register_info[module_id].periodic_check_cb(data, &stl_register_info_first->cb_info);
				if (ret_r != 0) {
					//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
					//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
					//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
					//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
					payload[0] = (uint8_t)((module_id & 0xFF00) >> 8);
					//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
					//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
					//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
					//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
					payload[1] = (uint8_t)(module_id & 0xFF);
					(void)diag_send_event_software_payload((uint16_t)ModuleId_AcoreDiag0, (uint16_t)EventId_PeriodCheckFail, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail, payload);
				}
				break;
			}
			default:
				osal_pr_err("[%s, %d] fusa lib ops illegal! ops = %d\n", __func__, __LINE__, stl_register_info_first->ops);
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto fusa_lib_free;
		}/* switch done */

 fusa_lib_free:
		osal_spin_lock_irqsave(&stl_ops_spinlock, &flags);
        osal_list_del(&stl_register_info_first->list);
		osal_kfree(stl_register_info_first);
		osal_atomic_dec(&stl_ops_num);
		osal_spin_unlock_irqrestore(&stl_ops_spinlock, &flags);	
	} /* while */

	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
	return NULL;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void *fusa_lib_wait_event(void *arg) {
	int ret_r;
	struct pollfd pfds = { 0 };
	if (!(fd > 0)) {
		fd = open(DIAG_IPC_FILE, O_RDWR);
		if (fd < 0) {
			osal_pr_err("[%s, %d] Open DIAG_IPC_FILE failed\n", __func__, __LINE__);
			return DIAG_EINVAL;
		}
	}
	pfds.fd = fd;
    uint64_t flags;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	pfds.events = (short)(POLLIN | POLLERR);
	pfds.revents = 0;
	while (1) {
		struct diag_qnx_stl_register *stl_register_info_list;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		stl_register_info_list = (struct diag_qnx_stl_register *)osal_kzalloc(sizeof(struct diag_qnx_stl_register), OSAL_KMALLOC_ATOMIC);
		ret_r = poll(&pfds, 1, -1);
		if (ret_r < 0) {
			osal_pr_err("poll failed!\n");
		}
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		if ((pfds.revents & POLLIN) != 0) {
			ret_r = osal_ioctl(pfds.fd, DIAG_WAIT_EVENT, stl_register_info_list, sizeof(struct diag_qnx_stl_register));
			if (ret_r < 0) {
				osal_pr_err("[%s, %d] DIAG_WAIT_EVENT osal_ioctl return %d\n", __func__, __LINE__, ret_r);
				osal_kfree(stl_register_info_list);
			} else {
				osal_spin_lock_irqsave(&stl_ops_spinlock, &flags);
				osal_list_add_tail(&stl_register_info_list->list, &stl_ops_list);
				osal_atomic_inc(&stl_ops_num);
				osal_wake_up(&stl_ops_queue);
				osal_spin_unlock_irqrestore(&stl_ops_spinlock, &flags);	
				continue;
			}
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		} else if ((pfds.revents & POLLERR) != 0) {
			osal_pr_err("dev fd(%d) frame drop\n", fd);
			osal_kfree(stl_register_info_list);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		} else if ((pfds.revents & POLLHUP) != 0) {
			osal_pr_err("dev fd(%d) stop\n", fd);
			osal_kfree(stl_register_info_list);
		} else {
			osal_pr_err("dev fd(%d) unknow envent\n", fd);
			osal_kfree(stl_register_info_list);
		}
	

	}/* while 1 */

	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
	return NULL;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t diag_fusa_func_register(const struct diag_fusa_register *register_info) {
	int32_t ret_r = 0;
    pthread_t pth_wait_event;
    pthread_t pth_handle_ops;
	pthread_t pth_handle_selfcheck;
	uint16_t module_id = register_info->module_id;
	lib_register_info[module_id].module_id = module_id;


	if (!(fd > 0)) {
		fd = open(DIAG_IPC_FILE, O_RDWR);
		if (fd < 0) {
			osal_pr_err("[%s, %d] Open DIAG_IPC_FILE failed\n", __func__, __LINE__);
			return DIAG_EINVAL;
		}
	}

	lib_register_info[module_id].fusa_handler_cb = register_info->fusa_handler_cb;
	lib_register_info[module_id].inject_cb = register_info->inject_cb;
	lib_register_info[module_id].selfcheck_cb = register_info->selfcheck_cb;
	lib_register_info[module_id].clear_cb = register_info->clear_cb;
	lib_register_info[module_id].periodic_check_cb = register_info->periodic_check_cb;
	lib_register_info[module_id].data = register_info->data;


	if (osal_atomic_read(&stl_wait_thread_done) == 0) {
		osal_atomic_set(&stl_wait_thread_done, 1);
		osal_waitqueue_init(&stl_ops_queue);
		osal_waitqueue_init(&stl_ops_selfcheck_queue);
		osal_waitqueue_init(&stl_ops_handle_queue);
		osal_waitqueue_init(&stl_ops_inject_queue);

		osal_atomic_set(&stl_ops_num, 0);
		osal_atomic_set(&stl_ops_selfcheck_num, 0);
		osal_atomic_set(&stl_ops_handle_num, 0);
		osal_atomic_set(&stl_ops_inject_num, 0);

		osal_list_head_init(&stl_ops_list);
		osal_list_head_init(&stl_ops_selfcheck_list);
		osal_list_head_init(&stl_ops_handle_list);
		osal_list_head_init(&stl_ops_inject_list);

		osal_spin_init(&stl_ops_spinlock);
		osal_spin_init(&stl_ops_selfcheck_spinlock);
		osal_spin_init(&stl_ops_handle_spinlock);
		osal_spin_init(&stl_ops_inject_spinlock);

		if (pthread_create(&pth_wait_event, NULL, fusa_lib_wait_event, NULL) != 0) {
			osal_pr_err("Create fusa_lib_wait_event error\n");
			close(fd);
			return DIAG_EINVAL;
		}

		if (pthread_create(&pth_handle_ops, NULL, fusa_lib_assign_ops, NULL) != 0) {
			osal_pr_err("Create fusa_lib_assign_ops error\n");
			close(fd);
			return DIAG_EINVAL;
		}

		if (pthread_create(&pth_handle_selfcheck, NULL, fusa_lib_selfcheck_thread, NULL) != 0) {
			osal_pr_err("Create fusa_lib_selfcheck_thread error\n");
			close(fd);
			return DIAG_EINVAL;
		}


		if (pthread_create(&pth_handle_selfcheck, NULL, fusa_lib_handle_thread, NULL) != 0) {
			osal_pr_err("Create fusa_lib_handle_thread error\n");
			close(fd);
			return DIAG_EINVAL;
		}

		if (pthread_create(&pth_handle_selfcheck, NULL, fusa_lib_inject_thread, NULL) != 0) {
			osal_pr_err("Create fusa_lib_handle_thread error\n");
			close(fd);
			return DIAG_EINVAL;
		}
	}

	ret_r = osal_ioctl(fd, DIAG_FUSA_FUNC_REGISTER, &lib_register_info[module_id], sizeof(struct diag_fusa_register));
	return ret_r;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t diag_report_probe_sta(uint16_t module_id, enum module_status status)
{
	struct diag_report_sta report_probe_sta;
	int32_t ret_r;

	report_probe_sta.module_id = module_id;
	report_probe_sta.status = status;

	if (!(fd > 0)) {
		fd = open(DIAG_IPC_FILE, O_RDWR);
		if (fd < 0) {
			osal_pr_err("[%s, %d] module_id[%d] Open DIAG_IPC_FILE failed\n", __func__, __LINE__, module_id);
			return DIAG_EINVAL;
		}
	}

	ret_r = osal_ioctl(fd, DIAG_REPORT_PROBE_STA, &report_probe_sta, sizeof(report_probe_sta));
	return ret_r;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t diag_report_remove_sta(uint16_t module_id, enum module_status status)
{
	struct diag_report_sta report_remove_sta;
	int32_t ret_r;

	report_remove_sta.module_id = module_id;
	report_remove_sta.status = status;

	if (!(fd > 0)) {
		fd = open(DIAG_IPC_FILE, O_RDWR);
		if (fd < 0) {
			osal_pr_err("[%s, %d] Open DIAG_IPC_FILE failed\n", __func__, __LINE__);
			return DIAG_EINVAL;
		}
	}

	ret_r = osal_ioctl(fd, DIAG_REPORT_REMOVE_STA, &report_remove_sta, sizeof(report_remove_sta));
	return ret_r;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t diag_report_suspend_sta(uint16_t module_id, enum module_status status)
{
	struct diag_report_sta report_suspend_sta;
	int32_t ret_r;

	report_suspend_sta.module_id = module_id;
	report_suspend_sta.status = status;

	if (!(fd > 0)) {
		fd = open(DIAG_IPC_FILE, O_RDWR);
		if (fd < 0) {
			osal_pr_err("[%s, %d] Open DIAG_IPC_FILE failed\n", __func__, __LINE__);
			return DIAG_EINVAL;
		}
	}

	ret_r = osal_ioctl(fd, DIAG_REPORT_SUSPEND_STA, &report_suspend_sta, sizeof(report_suspend_sta));
	return ret_r;
}


//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t diag_report_resume_sta(uint16_t module_id, enum module_status status)
{
	struct diag_report_sta report_resume_sta;
	int32_t ret_r;

	report_resume_sta.module_id = module_id;
	report_resume_sta.status = status;

	if (!(fd > 0)) {
		fd = open(DIAG_IPC_FILE, O_RDWR);
		if (fd < 0) {
			osal_pr_err("[%s, %d] Open DIAG_IPC_FILE failed\n", __func__, __LINE__);
			return DIAG_EINVAL;
		}
	}

	ret_r = osal_ioctl(fd, DIAG_REPORT_RESMUE_STA, &report_resume_sta, sizeof(report_resume_sta));
	return ret_r;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t diag_fusa_func_unregister(uint16_t module_id)
{	
	int32_t ret_r;

	if (!(fd > 0)) {
		fd = open(DIAG_IPC_FILE, O_RDWR);
		if (fd < 0) {
			osal_pr_err("[%s, %d] Open DIAG_IPC_FILE failed\n", __func__, __LINE__);
			return DIAG_EINVAL;
		}
	}

	ret_r = osal_ioctl(fd, DIAG_FUSA_FUNC_UNREGISTER, &module_id, sizeof(module_id));
	return ret_r;

}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t fchm_code_set_answer_core(uint16_t fchm_id, uint16_t fchm_err_code, int8_t answer_core)
{	
	int32_t ret_r;
	struct core_fchm_info core_info;
	if (!(fd > 0)) {
		fd = open(DIAG_IPC_FILE, O_RDWR);
		if (fd < 0) {
			osal_pr_err("[%s, %d] Open DIAG_IPC_FILE failed\n", __func__, __LINE__);
			return DIAG_EINVAL;
		}
	}

	core_info.fchm_id = fchm_id;
	core_info.fchm_err_code = fchm_err_code;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	core_info.core = (uint8_t)answer_core;

	ret_r = osal_ioctl(fd, DIAG_CODE_SET_ANSWER_CORE, &core_info, sizeof(core_info));
	return ret_r;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint16_t diag_get_moduleid_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code)
{	
	int32_t ret_r;
	struct get_moduleid_info info;
	if (!(fd > 0)) {
		fd = open(DIAG_IPC_FILE, O_RDWR);
		if (fd < 0) {
			osal_pr_err("[%s, %d] Open DIAG_IPC_FILE failed\n", __func__, __LINE__);
			return 0;
		}
	}

	info.fchm_id = fchm_id;
	info.fchm_err_code = fchm_err_code;
	info.module_id = 0;

	ret_r = osal_ioctl(fd, DIAG_GET_MODULEID_BY_ERRCODE, &info, sizeof(info));
	return (uint16_t)ret_r;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t diag_obtain_execution_permissions(uint16_t module_id)
{	
	int32_t ret_r;

	if (!(fd > 0)) {
		fd = open(DIAG_IPC_FILE, O_RDWR);
		if (fd < 0) {
			osal_pr_err("[%s, %d] Open DIAG_IPC_FILE failed\n", __func__, __LINE__);
			return DIAG_EINVAL;
		}
	}

	ret_r = osal_ioctl(fd, DIAG_OBTAIN_EXECUTION_PERMISSIONS, &module_id, sizeof(uint16_t));
	return ret_r;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint8_t diag_get_selfcheck_by_errcode(uint16_t fchm_id, uint16_t fchm_err_code)
{	
	int32_t ret_r;
	struct fchm_info info;
	if (!(fd > 0)) {
		fd = open(DIAG_IPC_FILE, O_RDWR);
		if (fd < 0) {
			osal_pr_err("[%s, %d] Open DIAG_IPC_FILE failed\n", __func__, __LINE__);
			return 0;
		}
	}
	info.fchm_id = fchm_id;
	info.fchm_err_code = fchm_err_code;
	ret_r = osal_ioctl(fd, DIAG_GET_SELFCHECK_BY_ERRCODE, &info, sizeof(info));
	return (uint8_t)ret_r;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t diag_clear_stl_errcnt(uint16_t module_id)
{
	int32_t ret_r;

	if (!(fd > 0)) {
		fd = open(DIAG_IPC_FILE, O_RDWR);
		if (fd < 0) {
			osal_pr_err("[%s, %d] Open DIAG_IPC_FILE failed\n", __func__, __LINE__);
			return DIAG_EINVAL;
		}
	}

	ret_r = osal_ioctl(fd, DIAG_CLEAR_STL_ERRCNT, &module_id, sizeof(uint16_t));
	return ret_r;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t fchm_code_set_vm(uint16_t fchm_id, uint16_t fchm_err_code, int8_t vm_id)
{
	struct set_vm_fchm_info vm_info;
	int32_t ret_r;

	if (!(fd > 0)) {
		fd = open(DIAG_IPC_FILE, O_RDWR);
		if (fd < 0) {
			osal_pr_err("[%s, %d] Open DIAG_IPC_FILE failed\n", __func__, __LINE__);
			return DIAG_EINVAL;
		}
	}

	vm_info.fchm_id = fchm_id;
	vm_info.fchm_err_code = fchm_err_code;
	vm_info.vm_id = vm_id;

	ret_r = osal_ioctl(fd, DIAG_CODE_SET_VM, &vm_info, sizeof(vm_info));
	return ret_r;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t diag_send_event(uint16_t module_id, uint16_t event_id, uint8_t event_status)
{
	struct diag_event_info event;
	int32_t ret_r;

	if (!(fd > 0)) {
		fd = open(DIAG_IPC_FILE, O_RDWR);
		if (fd < 0) {
			osal_pr_err("[%s, %d] Open DIAG_IPC_FILE failed\n", __func__, __LINE__);
			return DIAG_EINVAL;
		}
	}

	event.module_id = module_id;
	event.event_id = event_id;
	event.event_status = event_status;

	ret_r = osal_ioctl(fd, DIAG_SEND_EVENT, &event, sizeof(event));
	return ret_r;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t diag_send_event_payload(uint16_t module_id, uint16_t event_id, uint8_t event_status, uint8_t payload[MAX_PAYLOAD_SIZE])
{
	struct diag_event_info event;
	int32_t ret_r;

	if (!(fd > 0)) {
		fd = open(DIAG_IPC_FILE, O_RDWR);
		if (fd < 0) {
			osal_pr_err("[%s, %d] Open DIAG_IPC_FILE failed\n", __func__, __LINE__);
			return DIAG_EINVAL;
		}
	}

	event.module_id = module_id;
	event.event_id = event_id;
	event.event_status = event_status;
    memcpy(event.payload, payload, MAX_PAYLOAD_SIZE);

	ret_r = osal_ioctl(fd, DIAG_SEND_EVENT_PAYLOAD, &event, sizeof(event));
	return ret_r;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t diag_fusa_register_u(const struct diag_fusa_register *fusa_register) 
{
    int32_t ret_r;

    ret_r = diag_fusa_func_register(fusa_register);
    return ret_r;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t diag_fusa_unregister_u(uint16_t module_id)
{
    int32_t ret_r;

    ret_r = diag_fusa_func_unregister(module_id);
    return ret_r;
}