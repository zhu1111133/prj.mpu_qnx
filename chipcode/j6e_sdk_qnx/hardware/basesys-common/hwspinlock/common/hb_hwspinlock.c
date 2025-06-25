/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/

/**
 * @file hb_hwspinlock.c
 *
 * @NO{S17E09C04U}
 * @ASIL{B}
 */

#include "hwspinlock_os.h"
#include "hb_hwspinlock.h"

/*error code*/
#define HWSPINLOCK_ERR		(-1)/**< hwspinlock error code*/
#define HWSPINLOCK_TIMEOUT	(-2)/**< hwspinlock error code*/

/*status code*/
#define HWLOCK_IS_ERR		(-1)/**< error satus*/
#define HWLOCK_IS_OK		(0x4C4F434B)/**< normal status*/

/**
 * @struct spinlock_info
 * @brief Define the descriptor of hwspinlock.
 * @NO{S17E09C04}
 */
struct spinlock_info {
	uint32_t taken_call_value;/**< taken call value*/
	int32_t err_flag;/**< error flag*/
	uint32_t flags;/**< flags*/
	uint32_t irq_flag;/**< saving irq flag*/
	os_swlock_t swlock; /**< software lock*/
};

/*store the key value(callkey or returnkey) of holding the lock*/
static struct spinlock_info spinlock_taken[NUM_HWLOCK_TOTAL];

#if defined __QNX__
static struct spinlock_base_info {
	void *pa_base; /**< reg base pa */
	void *va_base; /**< reg base va */
} base_info[3] = {
	{(void *)BPU_INS0_BASE},
	{(void *)CPU_INS0_BASE},
	{(void *)CPU_INS1_BASE},
};

__attribute__ ((constructor))
static void hw_hwlock_base_init()
{
	for (int i = 0; i < sizeof(base_info)/sizeof(base_info[0]); i++) {
		base_info[i].va_base = osal_iomap((uint64_t)base_info[i].pa_base, 0x10000);
		hwlock_dbg("iomap [%d] pa:%#lx va:%#lx\n", i, base_info[i].pa_base, base_info[i].va_base);
	}
}

__attribute__ ((destructor))
static void hw_hwlock_base_uninit()
{
	for (int i = 0; i < sizeof(base_info)/sizeof(base_info[0]); i++) {
		osal_iounmap(base_info[i].va_base);
	}
}

static void* hw_get_hwlock_base(uint32_t lock_id)
{
	void *va_base = NULL;
	void *lock_id_va_base = NULL;

	if ((lock_id >= BPU_INS0_BASE_ID) &&
	    (lock_id < BPU_INS0_BASE_ID + NUM_HWLOCK_BPU_INS0)) {
		lock_id_va_base = base_info[0].va_base + (lock_id - BPU_INS0_BASE_ID) * SINGLE_LOCK_SIZE;
	} else if ((lock_id >= CPU_INS0_BASE_ID) &&
		   (lock_id < CPU_INS0_BASE_ID + NUM_HWLOCK_CPU_INS0)) {
		lock_id_va_base = base_info[1].va_base + (lock_id - CPU_INS0_BASE_ID) * SINGLE_LOCK_SIZE;
	} else if ((lock_id >= CPU_INS1_BASE_ID) &&
		   (lock_id < CPU_INS1_BASE_ID + NUM_HWLOCK_CPU_INS1)) {
		lock_id_va_base = base_info[2].va_base + (lock_id - CPU_INS1_BASE_ID) * SINGLE_LOCK_SIZE;
	}
	hwlock_dbg("lock_id[%d] va_base:%#x lock_id_va_base:%#x\n",
		   lock_id, va_base, lock_id_va_base);

	return lock_id_va_base;
}
#endif

int32_t hb_hwspinlock_lock(uint32_t lock_id, uint32_t timeout, uint32_t flags)
{
	uint32_t key_value, call_value;
	uint32_t count = 0;
	int32_t ret;
	uint8_t *current_lock_base;
	uint32_t lock_taken_id = 0;

	if (flags >= (uint32_t)MAX_MODE) {
		hwlock_err("lock_id[%d] flags %d is invalid\n", lock_id, flags);

		return HWSPINLOCK_ERR;
	}
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	current_lock_base = (uint8_t *)hw_get_hwlock_base(lock_id);
	if (current_lock_base == NULL) {
		hwlock_err("lock_id[%d] out of range\n", lock_id);

		return HWSPINLOCK_ERR;
	}
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	if (os_check_lockbase(current_lock_base) < 0) {
		hwlock_err("lock_id[%d] base out of range\n", lock_id);
		return HWSPINLOCK_ERR;
	}

	lock_taken_id = hw_get_spinlock_taken_id(lock_id);
	if (lock_taken_id == INVALID_TAKEN_ID) {
		hwlock_err("lock_id[%d] lock_taken_id %d is invalid\n",
			lock_id, lock_taken_id);

		return HWSPINLOCK_ERR;
	}

	if (flags == (uint32_t)SWLOCK_MODE) {
		ret = os_swlock_lock(&spinlock_taken[lock_taken_id].swlock);
		if (ret < 0) {
			hwlock_err("lock_id[%d] os_swlock_lock failed: %d\n", lock_id, ret);

			return ret;
		}
	}

	(void)os_preemption_disble();
	spinlock_taken[lock_taken_id].irq_flag = os_interrupt_save();
	if (spinlock_taken[lock_taken_id].err_flag != HWLOCK_IS_OK /*||
	    spinlock_taken[lock_taken_id].taken_call_value != 0U*/) {
		hwlock_err("lock_id[%d] has been taken or error, err_flag: %d, key: %d\n",
			lock_id, spinlock_taken[lock_taken_id].err_flag,
			spinlock_taken[lock_taken_id].taken_call_value);
		if (flags == (uint32_t)SWLOCK_MODE)
			(void)os_swlock_unlock(&spinlock_taken[lock_taken_id].swlock);

		return HWSPINLOCK_ERR;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	key_value = os_read_register(current_lock_base + GETKEY_OFFSET);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	call_value = os_read_register(current_lock_base + CALLKEY_OFFSET);
	hwlock_dbg("lock_id[%d] key_value %d callkey %d\n",
		lock_id, key_value, call_value);
	if (key_value > GETKEY_OVERFLOW) {
		hwlock_err("lock_id[%d] get_key overflow, key value: %d\n", lock_id, key_value);
		spinlock_taken[lock_taken_id].err_flag = HWLOCK_IS_ERR;
		if (flags == (uint32_t)SWLOCK_MODE)
			(void)os_swlock_unlock(&spinlock_taken[lock_taken_id].swlock);

		return HWSPINLOCK_ERR;
	}

	while(key_value != call_value) {
		os_udelay(HWLOCK_DELAY_INTERVAL);
		count += HWLOCK_DELAY_INTERVAL;
		if (count > timeout * HWLOCK_TIME_MS_TO_US) {
			spinlock_taken[lock_taken_id].err_flag = HWLOCK_IS_ERR;
			if (flags == (uint32_t)SWLOCK_MODE)
				(void)os_swlock_unlock(&spinlock_taken[lock_taken_id].swlock);
			hwlock_err("lock_id[%d] timeout: %d, count: %d key_value:%d call_value:%d\n",
				lock_id, timeout, count, key_value, call_value);
			(void)hb_hwspinlock_reset(lock_id);

			return HWSPINLOCK_TIMEOUT;
		}
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		call_value = os_read_register(current_lock_base + CALLKEY_OFFSET);
	}

	spinlock_taken[lock_taken_id].taken_call_value = call_value;
	spinlock_taken[lock_taken_id].flags = flags;

	return 0;
}

int32_t hb_hwspinlock_unlock(uint32_t lock_id)
{
	int32_t ret;
	uint8_t *current_lock_base;
	uint32_t lock_taken_id = 0;
	uint32_t call_value;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	current_lock_base = (uint8_t *)hw_get_hwlock_base(lock_id);
	if (current_lock_base == NULL) {
		hwlock_err("lock_id[%d] is invalid\n", lock_id);

		return HWSPINLOCK_ERR;
	}

	lock_taken_id = hw_get_spinlock_taken_id(lock_id);
	if (lock_taken_id == INVALID_TAKEN_ID) {
		hwlock_err("lock_id[%d] is invalid\n", lock_id);

		return HWSPINLOCK_ERR;
	}

	if (spinlock_taken[lock_taken_id].err_flag != HWLOCK_IS_OK ||
		spinlock_taken[lock_taken_id].taken_call_value == 0U) {
		hwlock_err("lock_id[%d] is no init or status fault\n", lock_id);

		return HWSPINLOCK_ERR;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	call_value = os_read_register(current_lock_base + CALLKEY_OFFSET);
	if ((uint32_t)spinlock_taken[lock_taken_id].taken_call_value != call_value) {
		hwlock_err("lock_id[%d] is not lock owner: "
				"taken_call_value %d call_value %d\n",
				lock_id,
				spinlock_taken[lock_taken_id].taken_call_value,
				call_value);

		return HWSPINLOCK_ERR;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	os_write_register(current_lock_base + RETURNKEY_OFFSET,
			(uint32_t)spinlock_taken[lock_taken_id].taken_call_value);

	spinlock_taken[lock_taken_id].taken_call_value = 0u;
	os_interrupt_restore(spinlock_taken[lock_taken_id].irq_flag);
	(void)os_preemption_enable();
	if (spinlock_taken[lock_taken_id].flags == (uint32_t)SWLOCK_MODE) {
		ret = os_swlock_unlock(&spinlock_taken[lock_taken_id].swlock);
		if (ret < 0) {
			hwlock_err("lock_id[%d] os_swlock_unlock failed: %d\n", lock_id, ret);

			return HWSPINLOCK_ERR;
		}
	}

	return 0;
}

int32_t hb_hwspinlock_init()
{
	int32_t  ret;
	uint32_t  i;

	/*
	 * init err_flag of spinlock
	 */
	for (i = 0; i < NUM_HWLOCK_TOTAL; i++) {
		if (spinlock_taken[i].err_flag == HWLOCK_IS_OK ||
		    spinlock_taken[i].err_flag == HWLOCK_IS_ERR) {
			hwlock_err("spinlock_taken[%d] has been inited, flag %d\n", i, spinlock_taken[i].err_flag);

			return HWSPINLOCK_ERR;
		}
		ret = os_swlock_init(&spinlock_taken[i].swlock);
		if (ret < 0) {
			hwlock_err("spinlock_taken[%d] swlock init failed: %d\n", i, ret);

			return ret;
		}

		spinlock_taken[i].err_flag = HWLOCK_IS_OK;
		spinlock_taken[i].taken_call_value = 0u;
	}

	return ret;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_hwspinlock_deinit()
{
	uint32_t i;

	/*
	 * deinit err_flag of spinlock
	 */
	for (i = 0; i < NUM_HWLOCK_TOTAL; i++) {
		if (spinlock_taken[i].err_flag != HWLOCK_IS_OK &&
		    spinlock_taken[i].err_flag != HWLOCK_IS_ERR) {
			hwlock_err("spinlock_taken[%d] no init, flag %d\n", i, spinlock_taken[i].err_flag);

			return HWSPINLOCK_ERR;
		}
		(void)os_swlock_deinit(&spinlock_taken[i].swlock);
		spinlock_taken[i].err_flag = 0;
		spinlock_taken[i].taken_call_value = 0u;
	}

	return 0;
}

/**
 * note: the reset api does not support multithreading
 */
int32_t hb_hwspinlock_reset(uint32_t lock_id)
{
	uint32_t key_value, call_value;
	uint32_t lock_taken_id = 0;
	uint8_t *current_lock_base = NULL;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	current_lock_base = (uint8_t *)hw_get_hwlock_base(lock_id);
	if (current_lock_base == NULL) {
		hwlock_err("lock_id[%d] out of range\n", lock_id);
		return HWSPINLOCK_ERR;
	}

	lock_taken_id = hw_get_spinlock_taken_id(lock_id);
	if (lock_taken_id == INVALID_TAKEN_ID) {
		hwlock_err("lock_id[%d] lock_taken_id %d is invalid\n",
			lock_id, lock_taken_id);
		return HWSPINLOCK_ERR;
	}

	hwlock_dbg("lock_id[%d] reset\n", lock_id);
	/*clear err_flag*/
	if (spinlock_taken[lock_taken_id].err_flag == HWLOCK_IS_ERR) {
		spinlock_taken[lock_taken_id].err_flag = HWLOCK_IS_OK;
	}

	/*getkey == callkey == returnkey*/
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	key_value = os_read_register(current_lock_base + GETKEY_OFFSET);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	call_value = os_read_register(current_lock_base + CALLKEY_OFFSET);
	while (key_value != call_value) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		os_write_register(current_lock_base + RETURNKEY_OFFSET, call_value);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		call_value = os_read_register(current_lock_base + CALLKEY_OFFSET);
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	os_write_register(current_lock_base + RETURNKEY_OFFSET, call_value);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	call_value = os_read_register(current_lock_base + CALLKEY_OFFSET);
	if (call_value != KEY_INIT_VAL) {
		hwlock_err("lock_id[%d] reset failed, callkey [%d] != KEY_INIT_VAL\n", lock_id, call_value);
		return HWSPINLOCK_ERR;
	}

	hwlock_dbg("lock_id[%d] reset success\n", lock_id);

	return 0;
}
