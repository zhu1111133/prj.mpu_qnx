/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/***************************************************************************
 *	> File Name: hb_apbtimer.c
 *	> Author: ping.li
 *	> Mail: ping.li@horizon.cc
 *	> Created Time: 2022-11-29
 *	> Func: HOBOT apbtimer driver
 **************************************************************************/
/**
 * @file hb_apbtimer.c
 *
 * @NO{S17E04C02}
 * @ASIL{B}
 */
#include "hb_apbtimer.h"
#ifdef __QNX__
#include "of_fdt.h"
#include "of_fdt_int.h"
#endif

/* recode the device number */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
uint32_t g_counter_num = APBTIMER_MAX;
/* restore the counter information */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
counter_t g_counter_chip[COUNTER_NUM];

/*********************************** Register Operations Part ************************************/
/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief Get counter information
 * @param[in] counter_index: counter index, range from 0 to COUNTER_NUM
 * @param[out] None
 * @retval counter_t: the counter struct including counter info
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static counter_t* get_counter(uint32_t counter_index)
{
	if (counter_index >= g_counter_num) {
		DEBUG("Invalid counter index: %u\n", counter_index);
		return NULL;
	}

	return &g_counter_chip[counter_index];
}

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief Get register address by counter index and offset
 * @param[in] counter_index: counter index
 * @param[in] offset: register offset
 * @param[out] None
 * @retval void __iomem* : the register address
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void __iomem* get_address(uint32_t counter_index, uint32_t offset)
{
	counter_t* apb_counter;
	void __iomem* address;

	if (counter_index >= (uint32_t)COUNTER_NUM) {
		DEBUG("Invalid counter index: %u\n", counter_index);
		return NULL;
	}

	if (offset > (uint32_t)REG_OFFSET_MAX) {
		DEBUG("Invalid address offset: 0X%x\n", offset);
		return NULL;
	}

	apb_counter = get_counter(counter_index);
	if (IS_ERR_OR_NULL((void*)apb_counter)) {
		DEBUG("Invalid apb_counter");
		return NULL;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	address = apb_counter->base + offset;
	return address;
}

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief Check counter index and part index
 * @param[in] counter_index: counter index
 * @param[in] part_index   : 0=first 32 bit counter, 1=second 32 bit counter
 * @param[in] tick: tick value
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t check_counter(uint32_t counter_index, uint8_t part_index)
{
	if (counter_index >= (uint32_t)COUNTER_NUM) {
		DEBUG("Invalid counter index: %u\n", counter_index);
		return -EINVAL;
	}

	if (part_index >= (uint32_t)PART_NUM) {
		DEBUG("Invalid part index: %u\n", part_index);
		return -EINVAL;
	}

	return 0;
}

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief Set counter value by counter index, part index and tick
 * @param[in] counter_index: counter index
 * @param[in] part_index   : 0=first 32 bit counter, 1=second 32 bit counter
 * @param[in] tick: tick value
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t set_count(uint32_t counter_index, uint8_t part_index, uint64_t tick)
{
	void __iomem* address;

	if (check_counter(counter_index, part_index) != 0) {
		DEBUG("Invalid counter index or part index\n");
		return -EINVAL;
	}

	address = get_address(counter_index, TIMER_LOAD_COUNT(((uint32_t)part_index)));
	if (IS_ERR_OR_NULL(address)) {
		DEBUG("Invalid address\n");
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_05
	writel(tick, address);
	return 0;
}

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief Get counter value by counter index, part index and tick
 * @param[in] counter_index: counter index
 * @param[in] part_index   : 0=first 32 bit counter, 1=second 32 bit counter
 * @param[in] tick: pointer to restore the tick value
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t get_count(uint32_t counter_index, uint8_t part_index, uint64_t *tick)
{
	void __iomem* address;

	if (check_counter(counter_index, part_index) != 0) {
		DEBUG("Invalid counter index or part index\n");
		return -EINVAL;
	}

	address = get_address(counter_index, TIMER_CURRENT_VALUE(((uint32_t)part_index)));
	if (IS_ERR_OR_NULL(address)) {
		DEBUG("Invalid address\n");
		return -EINVAL;
	}

	*tick = (uint64_t)readl(address);
	return 0;
}

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief Enable or disable counter by counter index, part index
 * @param[in] counter_index: counter index
 * @param[in] part_index   : 0=first 32 bit counter, 1=second 32 bit counter
 * @param[in] enable: 0 disable; 1 enable
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t enable_counter(uint32_t counter_index, uint32_t part_index, uint32_t enable)
{
	uint32_t val;
	void __iomem* address;

	if (check_counter(counter_index, (uint8_t)part_index) != 0) {
		DEBUG("Invalid counter index or part index\n");
		return -EINVAL;
	}

	address = get_address(counter_index, TIMER_CONTROL_REG((part_index)));
	if (IS_ERR_OR_NULL(address)) {
		DEBUG("Invalid address\n");
		return -EINVAL;
	}

	val = readl(address);
	val = (enable == ENABLE) ? (val | (uint32_t)TIMER_ENABLE) : (val & (~(uint32_t)TIMER_ENABLE));
	writel(val, address);

	return 0;
}

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief Enable or disable usermode by counter index, part index
 * @param[in] counter_index: counter index
 * @param[in] part_index   : 0=first 32 bit counter, 1=second 32 bit counter
 * @param[in] enable: 0 disable; 1 enable
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t enable_usermode(uint32_t counter_index, uint32_t part_index, uint32_t enable)
{
	uint32_t val;
	void __iomem* address;

	if (check_counter(counter_index, (uint8_t)part_index) != 0) {
		DEBUG("Invalid counter index or part index\n");
		return -EINVAL;
	}

	address = get_address(counter_index, TIMER_CONTROL_REG((part_index)));
	if (IS_ERR_OR_NULL(address)) {
		DEBUG("Invalid address\n");
		return -EINVAL;
	}

	val = readl(address);
	val = (enable == ENABLE) ? (val | (uint32_t)TIMER_USER_MODE) : (val & (~(uint32_t)TIMER_USER_MODE));
	writel(val, address);

	return 0;
}

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief Enable or disable interrupt by counter index, part index
 * @param[in] counter_index: counter index
 * @param[in] part_index   : 0=first 32 bit counter, 1=second 32 bit counter
 * @param[in] enable: 0 disable; 1 enable
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t enable_interrupt(uint32_t counter_index, uint32_t part_index, uint32_t enable)
{
	uint32_t val;
	void __iomem* address;

	if (check_counter(counter_index, (uint8_t)part_index) != 0) {
		DEBUG("Invalid counter index or part index\n");
		return -EINVAL;
	}

	address = get_address(counter_index, TIMER_CONTROL_REG((part_index)));
	if (IS_ERR_OR_NULL(address)) {
		DEBUG("Invalid address\n");
		return -EINVAL;
	}

	val = readl(address);
	val = (enable == DISABLE) ? (val | (uint32_t)TIMER_INTERRUPT_MASK) : (val & (~(uint32_t)TIMER_INTERRUPT_MASK));
	writel(val, address);

	return 0;
}

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief Enable or disable timer64 by counter index, part index
 * @param[in] counter_index: counter index
 * @param[in] part_index   : 0=first 32 bit counter, 1=second 32 bit counter
 * @param[in] enable: 0 disable; 1 enable
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t enable_64mode(uint32_t counter_index, uint32_t part_index, uint32_t enable)
{
	uint32_t val;
	void __iomem* address;

	if (counter_index >= (uint32_t)COUNTER_NUM) {
		DEBUG("Invalid counter index: %u\n", counter_index);
		return -EINVAL;
	}

	if (part_index != 0U) {
		DEBUG("Invalid part index: %u\n", part_index);
		return -EINVAL;
	}

	address = get_address(counter_index, TIMER_CONTROL_REG((part_index)));
	if (IS_ERR_OR_NULL(address)) {
		DEBUG("Invalid address\n");
		return -EINVAL;
	}

	val = readl(address);
	val = (enable == ENABLE) ? (val | (uint32_t)TIMER_64_MODE) : (val & (~(uint32_t)TIMER_64_MODE));
	writel(val, address);

	return 0;
}

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief clear interrupt status of counter by counter index, part index
 * @param[in] counter_index: counter index
 * @param[in] part_index   : 0=first 32 bit counter, 1=second 32 bit counter
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t clear_interrupt_status(uint32_t counter_index, uint32_t part_index)
{
	void __iomem* address;

	if (check_counter(counter_index, (uint8_t)part_index) != 0) {
		DEBUG("Invalid counter index or part index\n");
		return -EINVAL;
	}

	address = get_address(counter_index, TIMER_EOI((part_index)));
	if (IS_ERR_OR_NULL(address)) {
		DEBUG("Invalid address\n");
		return -EINVAL;
	}

	/* read to clear interrupt */
	readl(address);
	return 0;
}

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief read interrupt status of counter by counter index, part index
 * @param[in] counter_index: counter index
 * @param[in] part_index   : 0=first 32 bit counter, 1=second 32 bit counter
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t read_interrupt_status(uint32_t counter_index, uint32_t part_index)
{
	void __iomem* address;

	if (check_counter(counter_index, (uint8_t)part_index) != 0) {
		DEBUG("Invalid counter index or part index\n");
		return -EINVAL;
	}

	address = get_address(counter_index, TIMER_INT_STATUS((part_index)));
	if (IS_ERR_OR_NULL(address)) {
		DEBUG("Invalid address\n");
		return -EINVAL;
	}

	unsigned long tmp = readl(address) & INTERRPUT_STATUS;

	return (int32_t)tmp;
}

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief transfer us to tick
 * @param[in] freq: frequency
 * @param[in] usecs: useconds
 * @param[out] None
 * @retval tick vlaue
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static uint64_t us_to_tick(uint64_t freq, uint64_t usecs)
{
	return (div64_u64(freq, (uint64_t)USEC_PER_SEC) * usecs);
}

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief transfer tick to us
 * @param[in] freq: frequency
 * @param[in] tick: tick value
 * @param[out] None
 * @retval tick vlaue
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static uint64_t tick_to_us(uint64_t freq, uint64_t tick)
{
	return div64_u64(tick, div64_u64(freq, (uint64_t)USEC_PER_SEC));
}

/**************************************** API Part ***********************************************/
/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief set loadcount for a counter
 * @param[in] counter_index: timer index
 * @param[in] usecs: us
 * @param[out] None
 * @retval 0:success 1:failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_apbtimer_set_loadcount(uint32_t counter_index, uint64_t usecs)
{
	int32_t ret;
	uint64_t max32_usecs;
	uint64_t max64_usecs;

	counter_t* apb_counter = get_counter(counter_index);

	if (IS_ERR_OR_NULL((void*)apb_counter)) {
		DEBUG("Invalid apb_counter");
		return -EINVAL;
	}

	/* when the counter is uninitialized or running, we can't set count */
	if ((apb_counter->status & INITIALIZED) == UNINITIALIZED ||
			(apb_counter->status & RUNNING) == RUNNING) {
		DEBUG("Invalid status");
		return -EINVAL;
	}

	max32_usecs = tick_to_us(apb_counter->freq, MAX_32_BIT);
	max64_usecs = tick_to_us(apb_counter->freq, MAX_64_BIT);

	/* sorry, we can't count so big time~ */
	if (unlikely(usecs > max64_usecs)) {
		DEBUG("Max usecs of counter64 is %llu, current usecs is %llu",
                (long long unsigned int)max64_usecs, (long long unsigned int)usecs);
		return -1;
	} else {
		/* set lower count and high counter */
		ret = set_count(counter_index, HIGHER_COUNTER_INDEX, usecs / max32_usecs);
		if (ret != 0) {
			DEBUG("Set count failed!\n");
			return -1;
		}
		ret = set_count(counter_index, LOWER_COUNTER_INDEX,
				us_to_tick(apb_counter->freq, usecs % max32_usecs));
		if (ret != 0) {
			DEBUG("Set count failed!\n");
			return -1;
		}
		DEBUG("High tick:%llu Low tick:%llu",
                (long long unsigned int)(usecs / max32_usecs),
                (long long unsigned int)us_to_tick(apb_counter->freq, usecs % max32_usecs));
	}

	apb_counter->usecs = usecs;
	return 0;
}

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief set function for a counter
 * @param[in] counter_index: counter index
 * @param[in] function: interrupt handler
 * @param[out] None
 * @retval 0:success 1:failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_apbtimer_set_function(uint32_t counter_index, void (*function)(void*), void* data)
{
	counter_t* apb_counter = get_counter(counter_index);

	if (IS_ERR_OR_NULL((void*)apb_counter)) {
		DEBUG("Invalid apb_counter");
		return -EINVAL;
	}

	/* when kernel user use counter, it must be initialized */
	apb_counter->status = (uint32_t)INITIALIZED;

	/* when the counter is uninitialized or running, we can't set function */
	if ((apb_counter->status & INITIALIZED) == UNINITIALIZED ||
			(apb_counter->status & RUNNING) == RUNNING) {
		DEBUG("Invalid status");
		return -EINVAL;
	}

	/* we will operate this function when entering into irq handler, now just record this function */
	apb_counter->data = data;
	apb_counter->function = function;
	return 0;
}
#ifdef __linux__
EXPORT_SYMBOL_GPL(hb_apbtimer_set_function);
#endif

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief set counter config
 * @param[in] counter_index: counter index
 * @param[in] config: counter config
 * @param[out] None
 * @retval 0:success 1:failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @DESIGN
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hb_apbtimer_set_counter_config(uint32_t counter_index, timerconfig_t* config)
{
	int32_t ret;
	uint32_t enable;
	uint64_t usecs;
	uint32_t user_space;
	counter_t* apb_counter = get_counter(counter_index);

	/* let's get the time in usecs */
	int64_t tmp = config->timeval.tv_sec * USEC_PER_SEC + config->timeval.tv_usec;
	usecs = (uint64_t)tmp;

	/* Step1: before start counter, we need to config this counter */
	ret = hb_apbtimer_set_loadcount(counter_index, usecs);
	if (ret != 0) {
		DEBUG("Set loadcount failed!\n");
		return -1;
	}

	/* Step2: we don't need to enable high counter interrupt */
	ret = enable_interrupt(counter_index, LOWER_COUNTER_INDEX, config->interrupt_mode);
	if (ret != 0) {
		DEBUG("Enable interrupt failed!\n");
		return -1;
	}
	apb_counter->interrput_mode = config->interrupt_mode;

	/* Step3: Bit[0] = 0, userdefined mode; Bit[0] = 1, freerunning mode */
	enable = (uint32_t)((config->running_mode & BIT(0)) ^ BIT(0));
	ret = enable_usermode(counter_index, LOWER_COUNTER_INDEX, enable);
	if (ret != 0) {
		DEBUG("Enable usermode failed!\n");
		return -1;
	}

	/* software work around: we need enable both counters when using 64 feature */
	ret = enable_usermode(counter_index, HIGHER_COUNTER_INDEX, enable);
	if (ret != 0) {
		DEBUG("Enable usermode failed!\n");
		return -1;
	}
	apb_counter->user_mode = enable;

	/* Step4: Bit[1] = 0, oneshot mode; Bit[1] = 1, peridoc mode */
	apb_counter->oneshot_mode = (uint32_t)(((config->running_mode & BIT(1)) ^ BIT(1)) >> 1UL);

	/* Step5: enable counter64 mode */
	ret = enable_64mode(counter_index, LOWER_COUNTER_INDEX, ENABLE);
	if (ret != 0) {
		DEBUG("Enable 64mode failed!\n");
		return -1;
	}

	/* Step6: we should not enable high counter(hardware limit) */
	ret = enable_counter(counter_index, LOWER_COUNTER_INDEX, ENABLE);
	if (ret != 0) {
		DEBUG("Enable 64mode failed!\n");
		return -1;
	}

	/* Step7: set the running flags for counter */
	user_space = (uint32_t)(apb_counter->status & USER_SPACE);
	apb_counter->status = (uint32_t)(user_space | RUNNING | INITIALIZED);

	DEBUG("Start counter%d successfully, user_mode:%d, oneshot_mode:%d, usecs:%llu",
		apb_counter->counter_index, apb_counter->user_mode, apb_counter->oneshot_mode, (long long unsigned int)apb_counter->usecs);

	return 0;
}

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief start counter
 * @param[in] counter_index: counter index
 * @param[in] config: counter config
 * @param[out] None
 * @retval 0:success 1:failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @DESIGN
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_apbtimer_start_counter(uint32_t counter_index, timerconfig_t* config)
{
	int32_t ret;
#ifdef __linux__
	uint32_t enable;
	uint64_t usecs;
	uint32_t user_space;
#endif
	unsigned long flags;

	counter_t* apb_counter = get_counter(counter_index);

	/* clear irq_flag */
	apb_counter->irq_flag = 0;

	osal_spin_lock_irqsave(&apb_counter->lock, &flags);

	if (IS_ERR_OR_NULL((void*)apb_counter) || IS_ERR_OR_NULL((void*)config)) {
		DEBUG("Invalid parament");
		osal_spin_unlock_irqrestore(&apb_counter->lock, &flags);
		return -EINVAL;
	}

	/* when the counter is uninitialized or running, we can't start counter */
	if ((apb_counter->status & INITIALIZED) == UNINITIALIZED || (apb_counter->status & RUNNING) == RUNNING) {
		DEBUG("Invalid status");
		osal_spin_unlock_irqrestore(&apb_counter->lock, &flags);
		return -EINVAL;
	}

	ret = hb_apbtimer_set_counter_config(counter_index, config);
	if (ret != 0)
	{
		DEBUG("Set counter config failed\n");
		return -1;
	}

	osal_spin_unlock_irqrestore(&apb_counter->lock, &flags);
	return 0;
}
#ifdef __linux__
EXPORT_SYMBOL_GPL(hb_apbtimer_start_counter);
#endif

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief get elapsedtime for a counter
 * @param[in] counter_index: counter index
 * @param[in] usecs: pointer to restore us value
 * @retval 0:success 1:failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_apbtimer_get_elapsedtime(uint32_t counter_index, uint64_t* usecs)
{
	int32_t ret;
	uint32_t cycle = 0;
	unsigned long flags;
	uint64_t high_tick, low_tick, tmp_tick, cur_usecs;
	/* More precisely, rate is 0xFFFFFFFF + 1 */
	uint64_t rate = MAX_32_BIT + 1UL;

	counter_t* apb_counter = get_counter(counter_index);

	osal_spin_lock_irqsave(&apb_counter->lock, &flags);

	if (IS_ERR_OR_NULL((void*)apb_counter)) {
		DEBUG("Invalid apb_counter");
		osal_spin_unlock_irqrestore(&apb_counter->lock, &flags);
		return -EINVAL;
	}

	/* when the counter is uninitialized, we can't try to get time */
	if ((apb_counter->status & INITIALIZED) == UNINITIALIZED) {
		DEBUG("Invalid status");
		osal_spin_unlock_irqrestore(&apb_counter->lock, &flags);
		return -EINVAL;
	}

	/* let's get tick value of both counters when considering timer64 */
	do {
		ret = get_count(counter_index, HIGHER_COUNTER_INDEX, &high_tick);
		if (ret != 0) {
			DEBUG("Get count failed!\n");
			osal_spin_unlock_irqrestore(&apb_counter->lock, &flags);
			return -1;
		}
		ret = get_count(counter_index, LOWER_COUNTER_INDEX, &low_tick);
		if (ret != 0) {
			DEBUG("Get count failed!\n");
			osal_spin_unlock_irqrestore(&apb_counter->lock, &flags);
			return -1;
		}
		ret = get_count(counter_index, HIGHER_COUNTER_INDEX, &tmp_tick);
		if (ret != 0) {
			DEBUG("Get count failed!\n");
			osal_spin_unlock_irqrestore(&apb_counter->lock, &flags);
			return -1;
		}
		cycle++;
	} while ((high_tick != tmp_tick) && (cycle < (uint32_t)TIMER64_CYCLE_COUNT));

	cur_usecs = tick_to_us(apb_counter->freq, high_tick * rate + low_tick);
	DEBUG("cur_usecs:%ld, high tick:%ld low tick:%ld\n", cur_usecs, high_tick, low_tick);

	/* wrong situation */
	if (apb_counter->usecs < cur_usecs) {
		*usecs = 0;
		DEBUG("Wrong usecs!\n");
		osal_spin_unlock_irqrestore(&apb_counter->lock, &flags);
		return -EINVAL;
	} else {
		*usecs = apb_counter->usecs - cur_usecs;
	}

	osal_spin_unlock_irqrestore(&apb_counter->lock, &flags);
	return 0;
}
#ifdef __linux__
EXPORT_SYMBOL_GPL(hb_apbtimer_get_elapsedtime);
#endif

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief get remainingtime for a counter
 * @param[in] counter_index: counter index
 * @param[in] usecs: pointer to restore us value
 * @param[out] usecs: pointer to restore us value
 * @retval 0:success 1:failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_apbtimer_get_remainingtime(uint32_t counter_index, uint64_t *usecs)
{
	int32_t ret;
	uint64_t elapsed_time;
	counter_t* apb_counter = get_counter(counter_index);

	if (IS_ERR_OR_NULL((void*)apb_counter)) {
		DEBUG("Invalid apb_counter");
		return -EINVAL;
	}

	/* when the counter is uninitialized, we can't try to get time */
	if ((apb_counter->status & INITIALIZED) == UNINITIALIZED) {
		DEBUG("Invalid status");
		return -EINVAL;
	}

	/* just call elapsedtime api~ */
	ret = hb_apbtimer_get_elapsedtime(counter_index, &elapsed_time);
	if (ret != 0) {
		DEBUG("Failed to get elapsedtime\n");
		return -EINVAL;
	}

	*usecs = apb_counter->usecs - elapsed_time;
	return 0;
}
#ifdef __linux__
EXPORT_SYMBOL_GPL(hb_apbtimer_get_remainingtime);
#endif

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief stop counter
 * @param[in] counter_index: counter index
 * @param[out] None
 * @retval 0:success 1:failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_apbtimer_stop_counter(uint32_t counter_index)
{
	int32_t ret;
	uint32_t user_space;
	unsigned long flags;
	counter_t* apb_counter = get_counter(counter_index);

	osal_spin_lock_irqsave(&apb_counter->lock, &flags);

	if (IS_ERR_OR_NULL((void*)apb_counter)) {
		DEBUG("Invalid apb_counter");
		osal_spin_unlock_irqrestore(&apb_counter->lock, &flags);
		return -EINVAL;
	}

	/* when the counter is not running, we can't stop it */
	if ((apb_counter->status & RUNNING) != RUNNING) {
		DEBUG("Invalid status");
		osal_spin_unlock_irqrestore(&apb_counter->lock, &flags);
		return -EINVAL;
	}

	user_space = (uint32_t)(apb_counter->status & USER_SPACE);
	apb_counter->status = (uint32_t)(user_space | STOPPED | INITIALIZED);

	ret = enable_counter(counter_index, LOWER_COUNTER_INDEX, DISABLE);
	if (ret != 0) {
		DEBUG("Enable counter failed!\n");
		osal_spin_unlock_irqrestore(&apb_counter->lock, &flags);
		return -1;
	}

	osal_spin_unlock_irqrestore(&apb_counter->lock, &flags);
	return 0;
}
#ifdef __linux__
EXPORT_SYMBOL_GPL(hb_apbtimer_stop_counter);
#endif

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief release counter, but userspace need call by close->release->deinit->release_counter
 * @param[in] counter_index: counter index
 * @param[out] None
 * @retval 0:success 1:failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_apbtimer_release_counter(uint32_t counter_index)
{
	int32_t ret;
	uint32_t part_index;
	counter_t* apb_counter = get_counter(counter_index);

	if (IS_ERR_OR_NULL((void*)apb_counter)) {
		DEBUG("Invalid apb_counter");
		return -EINVAL;
	}

	/* when we are running, but call close in userspace, we need to release this counter */
	if ((apb_counter->status & INITIALIZED) == UNINITIALIZED) {
		DEBUG("Invalid status, apb_counter->status:%d", apb_counter->status);
		return -EINVAL;
	}

	apb_counter->status = UNINITIALIZED;

	/*  64mode is only in low counter */
	ret = enable_64mode(counter_index, LOWER_COUNTER_INDEX, DISABLE);
	if (ret != 0) {
		DEBUG("Enable 64mode failed!\n");
		return -1;
	}

	for (part_index = 0U; part_index < PART_NUM; part_index++) {
		ret = enable_counter(counter_index, part_index, DISABLE);
		if (ret != 0) {
			DEBUG("Enable counter failed!\n");
			return -1;
		}
		ret = enable_interrupt(counter_index, part_index, DISABLE);
		if (ret != 0) {
			DEBUG("Enable interrupt failed!\n");
			return -1;
		}
		ret = set_count(counter_index, (uint8_t)part_index, 0);
		if (ret != 0) {
			DEBUG("Set count failed!\n");
			return -1;
		}
	}

	DEBUG("Counter%u has been released", counter_index);
	return 0;
}
#ifdef __linux__
EXPORT_SYMBOL_GPL(hb_apbtimer_release_counter);
#endif

/************************************ File Operations Part ***************************************/
/**
 * @NO{S17E04C02I}
 * @ASIL{B}
 * @brief driver open function, register a counter
 * @param[in] apb_inode: pointer to struct inode
 * @param[in] filp: pointer to struct file
 * @param[out] None
 * @retval 0:success, others:failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_apbtimer_open(struct inode *apb_inode, struct file *filp)
{
	counter_t* apb_counter;
	unsigned long flags;
	struct comm_irq_param_s *irq_param = NULL;

	if (IS_ERR_OR_NULL((void*)apb_inode)) {
		DEBUG("Invalid apb_inode");
		return -EINVAL;
	}

	if (IS_ERR_OR_NULL((void*)filp)) {
		DEBUG("Invalid file pointer");
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	apb_counter = container_of(apb_inode->i_cdev, counter_t, cdev);

	if (IS_ERR_OR_NULL((void*)apb_counter)) {
		DEBUG("Invalid apb_counter");
		return -EINVAL;
	}

	osal_spin_lock_irqsave(&apb_counter->lock, &flags);
	/* we can't register a used counter */
	if ((apb_counter->status & INITIALIZED) == INITIALIZED) {
		DEBUG("apb_counter has been used\n");
		osal_spin_unlock_irqrestore(&apb_counter->lock, &flags);
		return -1;
	}

	/* let's set the userspace flags */
	apb_counter->status = (uint32_t)(USER_SPACE | INITIALIZED);
	osal_spin_unlock_irqrestore(&apb_counter->lock, &flags);

	/* When we release counter, we have disabled counter,
	   so we need reopen counter in open function.
	   notice: we can't enable irq in osal_spin_lock_irqsave. */
	irq_param = find_irq_param(apb_counter->irq);
	if (IS_ERR_OR_NULL(irq_param)) {
		DEBUG("Failed to find irq param\n");
		return -EINVAL;
	}
	osal_enable_irq(apb_counter->irq);
	filp->private_data = (void*)apb_counter;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_05
	IOFUNC_NOTIFY_INIT(apb_counter->notify);
	DEBUG("apb_counter%u opened.", apb_counter->counter_index);
	return 0;
}

/**
 * @NO{S17E04C02I}
 * @ASIL{B}
 * @brief driver release function
 * @param[in] inode: pointer to struct inode
 * @param[in] inode: pointer to struct fil
 * @param[out] None
 * @retval 0:success, others:failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_apbtimer_release(struct inode *apb_inode, struct file *filp)
{
	int32_t ret = -1;
	counter_t* apb_counter;
	unsigned long flags;

	if (IS_ERR_OR_NULL((void*)filp) || IS_ERR_OR_NULL((void*)apb_inode)) {
		DEBUG("Invalid apb_inode or filp");
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	apb_counter = filp->private_data;

	osal_spin_lock_irqsave(&apb_counter->lock, &flags);

	/* make sure this counter has userspace flags */
	if ((apb_counter->status & USER_SPACE) == USER_SPACE) {
		/* irqsave can only close local irq, we need disable this irq to gic */
		osal_disable_irq(apb_counter->irq);
		DEBUG("Release counter in close situation");
		ret = hb_apbtimer_release_counter(apb_counter->counter_index);
		if (ret != 0)
			DEBUG("Release counter failed");
	}
	osal_spin_unlock_irqrestore(&apb_counter->lock, &flags);

	return ret;
}

/**
 * @NO{S17E04C02I}
 * @ASIL{B}
 * @brief driver poll function
 * @param[in] apb_file: pointer to struct file
 * @param[in] wait: pointer to poll_table
 * @param[out] None
 * @retval success:event id, failed:-EINVAL
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static __poll_t hb_apbtimer_poll(struct file *apb_file, struct poll_table_struct *wait)
{
	int32_t ret;
	__poll_t mask = 0;
	counter_t* apb_counter;

	if (IS_ERR_OR_NULL((void*)apb_file)) {
		DEBUG("Invalid file pointer");
		return mask;
	}

	if (IS_ERR_OR_NULL((void*)wait)) {
		DEBUG("Invalid wait argument");
		return mask;
	}

	/* get this counter info */
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	apb_counter = (counter_t*)apb_file->private_data;

	/* check irq flags */
	if (apb_counter->irq_flag != 0U) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		mask |= (__poll_t)POLLIN;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ret = iofunc_notify(wait->ctp, wait->msg, apb_counter->notify, (int)mask, NULL, NULL);
	if (ret != -1) {
		DEBUG("Iofunc notify failed\n");
	}

	/* clear irq_flag */
	apb_counter->irq_flag = 0;

	return (__poll_t)ret;
}


/**
 * @NO{S17E04C02I}
 * @ASIL{B}
 * @brief apbtimer compat ioctl function for userspace
 * @param[in] filp: pointer to struct file
 * @param[in] cmd:  cmd case
 * @param[in] args: informatin transfer from userspace
 * @param[out] None
 * @retval return value in every ioctl case
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static long hb_apbtimer_compat_ioctl(struct file *filp, uint32_t cmd, ulong args)
{
	int32_t ret;
	uint64_t real_usecs;
	timerconfig_t config;
	struct __kernel_old_timeval elapsed_time, remaining_time;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	counter_t* apb_counter = filp->private_data;

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if ((_IOC_TYPE(cmd) != MAGIC_NUM )|| (IS_ERR_OR_NULL((void*)filp))) {
		DEBUG("Invalid Input");
		return -EINVAL;
	}

	switch (cmd) {
		case START_COUNTER:
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			ret = copy_from_user(&config, (timerconfig_t *)args, sizeof(timerconfig_t));
			if (ret != 0) {
				DEBUG("Copy from user failed");
				return -EFAULT;
			}
			ret = hb_apbtimer_start_counter(apb_counter->counter_index, &config);
			if (ret != 0) {
				DEBUG("Start counter failed");
				return -EFAULT;
			}
			break;

		case GET_ELAPSEDTIME:
			ret = hb_apbtimer_get_elapsedtime(apb_counter->counter_index, &real_usecs);
			if (ret != 0) {
				DEBUG("Get elapsed time failed");
				return -EFAULT;
			}
			elapsed_time.tv_sec  = (int64_t)div_u64_rem(real_usecs, USEC_PER_SEC,
				(uint32_t*)(&elapsed_time.tv_usec));
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
			ret = copy_to_user((void __user *)args, (void *)&elapsed_time, sizeof(elapsed_time));
			if (ret < 0) {
				DEBUG("copy to user failed");
				return -EFAULT;
			}
			break;

		case GET_REMAININGTIME:
			ret = hb_apbtimer_get_remainingtime(apb_counter->counter_index, &real_usecs);
			if (ret != 0) {
				DEBUG("Get remaining time failed");
				return -EFAULT;
			}
			remaining_time.tv_sec  = (int64_t)div_u64_rem(real_usecs, USEC_PER_SEC,
				(uint32_t*)(&remaining_time.tv_usec));
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
			ret = copy_to_user((void __user *)args, (void *)&remaining_time, sizeof(remaining_time));
			if (ret < 0) {
				DEBUG("copy to user failed");
				return -EFAULT;
			}
			break;

		case STOP_COUNTER:
			ret = hb_apbtimer_stop_counter(apb_counter->counter_index);
			if (ret != 0) {
				DEBUG("Stop apb_counter failed");
				return -EFAULT;
			}
			break;

		default:
			ret = -EFAULT;
			break;
	}
	return ret;
}

/**
 * @NO{S17E04C02I}
 * @ASIL{B}
 * @brief apbtimer unlocked ioctl function for userspace
 * @param[in] filp: pointer to struct file
 * @param[in] cmd:  cmd case
 * @param[in] args: informatin transfer from userspace
 * @param[out] None
 * @retval return value in every ioctl case
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static long hb_apbtimer_unlocked_ioctl(struct file *filp, uint32_t cmd, ulong args)
{
	return hb_apbtimer_compat_ioctl(filp, cmd, args);
}

/* apbtimer file operations */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
const struct file_operations fops = {
	.owner = THIS_MODULE,
	.open = hb_apbtimer_open,
	.release = hb_apbtimer_release,
	.unlocked_ioctl = hb_apbtimer_unlocked_ioctl,
	.compat_ioctl = hb_apbtimer_compat_ioctl,
	.poll = hb_apbtimer_poll,
};

/************************************ Driver Operations Part **************************************/
/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief irq sub handler
 * @param[in] apb_counter: pointer to counter
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_apbtimer_irq_sub_handler(counter_t* apb_counter)
{
	int32_t ret;
	uint32_t user_space;

	/* operate the function registeted by kernel module */
	if (apb_counter->function != NULL)
		apb_counter->function(apb_counter->data);

	/* in one-shot mode, we need disable counter */
	if (apb_counter->oneshot_mode == (uint32_t)ONESHOT_MODE) {
		user_space = (uint32_t)(apb_counter->status & USER_SPACE);
		apb_counter->status = (uint32_t)(user_space | EXPIRED | INITIALIZED);
		ret = enable_counter(apb_counter->counter_index, 0, DISABLE);
		if (ret != 0) {
			DEBUG("Enable apb_counter failed!\n");
			return -1;
		}

		DEBUG("Counter Index:%u has entered oneshot mode.\n", apb_counter->counter_index);
	}

#ifdef __linux__
	/* start tasklet */
	apb_counter->tasklet.data = (uint64_t)apb_counter;
	tasklet_schedule(&apb_counter->tasklet);
#endif
#ifdef __QNX__
	/* iofunc notify trigger */
	apb_counter->irq_flag = 1;
	iofunc_notify_trigger(apb_counter->notify, 1, IOFUNC_NOTIFY_INPUT);
#endif

	/* clear interrupt status for next interrupt */
	ret = clear_interrupt_status(apb_counter->counter_index, 0);
	if (ret != 0) {
		DEBUG("Clear interrupt status failed!\n");
		return -1;
	}

	return 0;
}

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief interrupt handler
 * @param[in] irq: irq number
 * @param[in] data: pointer to counter
 * @param[out] None
 * @retval irqreturn_t
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static irqreturn_t hb_apbtimer_irq_handler(int32_t irq, void *data)
{
	int32_t ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	counter_t* apb_counter = (counter_t* )data;

	/* make sure we has interrupt status */
	ret = read_interrupt_status(apb_counter->counter_index, 0);
	if (ret == 0) {
		DEBUG("Counter Index:%u, interrupt status is wrong.\n", apb_counter->counter_index);
		return IRQ_NONE;
	}

	ret = hb_apbtimer_irq_sub_handler(apb_counter);
	if (ret != 0) {
		DEBUG("Irq sub handler failed!n");
		return IRQ_NONE;
	}

	return IRQ_HANDLED;
}

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief timer pre-init function
 * @param[in] pdev: pointer to platform_device
 * @param[in] node: pointer to device_node
 * @param[out] None
 * @retval apbtimer info
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static counter_t* hb_apbtimer_pre_init(struct platform_device *pdev, struct device_node *node)
{
	int32_t id;
	counter_t* apb_counter;
	struct resource* res;

	/* parse alias node */
	id = of_alias_get_id(node, "counter");
	if (id < 0) {
		pr_err("Get id of counter:%d is err!\n", id);
		return NULL;
	}

	/* get counter structure info */
	apb_counter = get_counter((uint32_t)id);
	if (IS_ERR_OR_NULL((void*)apb_counter)) {
		pr_err("Get pointer of counter:%d fail.\n", id);
		return NULL;
	}
	apb_counter->counter_index = (uint32_t)id;

	/* get counter device name */
	(void)snprintf(apb_counter->name, sizeof(apb_counter->name), "%s%d", HOBOT_TIMER_NAME, id);

	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	pr_info("resource: 0x%llx-0x%llx\n", (long long unsigned int)res->start, (long long unsigned int)res->end);

	/* do ioremap operation */
	apb_counter->size = res->end - res->start;
#ifdef __linux__
	apb_counter->base = devm_ioremap_resource(&pdev->dev, res);
#endif
#ifdef __QNX__
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	apb_counter->base = (void *)mmap_device_io(apb_counter->size, (uint64_t)res->start);
#endif
	if (IS_ERR_OR_NULL(apb_counter->base)) {
		pr_err("base address error\n");
		return NULL;
	}
	
	pr_info("iomap base: 0x%pK\n", apb_counter->base);

	return apb_counter;
}

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief timer irq-init function
 * @param[in] pdev: pointer to platform_device
 * @param[in] apb_counter: pointer to counter_t
 * @param[out] None
 * @retval 0:succeses, others:failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_apbtimer_irq_init(struct platform_device *pdev, counter_t* apb_counter)
{
	int32_t ret;

	apb_counter->irq = (uint32_t)platform_get_irq(pdev, 0);
	if (apb_counter->irq == 0U) {
		pr_err("IRQ map failed\n");
		return -EINVAL;
	}

#ifdef __linux__
	ret = devm_request_irq(&pdev->dev, apb_counter->irq,
		hb_apbtimer_irq_handler, IRQF_NO_THREAD, pdev->name, (void*)apb_counter);
#endif
#ifdef __QNX__
	ret = qnx_drv_start_irqthread(apb_counter->irq, pdev->name, hb_apbtimer_irq_handler, (void*)apb_counter);
#endif
	if (ret != 0) {
		pr_err("unable to request IRQ %d\n", apb_counter->irq);
		return ret;
	}

	/* counter0 and counter1 is used for
	 * monitoring arch timer of each cluster.
	 * if counter is used for userspace,
	 * we need disable irq for irq balance */
#ifdef __linux__
	if ((apb_counter->counter_index == 0) || (apb_counter->counter_index == 1)) {
		apb_counter->status = INITIALIZED;
		irq_set_affinity(apb_counter->irq, cpumask_of(apb_counter->counter_index * 4));
	} else {
#endif
		osal_msleep(1000);
		osal_disable_irq(apb_counter->irq);
#ifdef __linux__
	}
#endif

	pr_info("IRQ num: %d\n", apb_counter->irq);

	/* do part of work during tasklet */
#ifdef __linux__
	tasklet_init(&apb_counter->tasklet, hb_counter_tasklet, 0);
#endif

	return ret;
}

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief timer init function
 * @param[in] apb_counter: potiner to struct counter
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void counter_init(counter_t* apb_counter)
{
	if (IS_ERR_OR_NULL((void*)apb_counter)) {
		DEBUG("Invalid apb_counter");
		return;
	}

	/* we dont need init the variable in counter structure */
	osal_spin_init(&apb_counter->lock);
#ifdef __linux__
	init_waitqueue_head(&apb_counter->irq_queue);
#endif

	return;
}

extern int32_t hb_apbtimer_alloc_chardev(counter_t* apb_counter, const char *name);
/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief probe function
 * @param[in] pdev: pointer to platform_device
 * @param[out] None
 * @retval 0:succeses, others:failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int32_t hb_apbtimer_probe(struct platform_device *pdev)
{
	int32_t ret = 0;
	uint32_t freq;
	counter_t* apb_counter;
	struct device* dev = &pdev->dev;
	struct device_node *node = pdev->dev.of_node;

	/* analysis the device tree */
	apb_counter = hb_apbtimer_pre_init(pdev, node);
	if (ret != 0) {
		pr_err("Filed to pre init\n");
	}

	/* init counter structure */
	counter_init(apb_counter);

	ret = hb_apbtimer_irq_init(pdev, apb_counter);
	if (ret != 0)
		return -EINVAL;

	ret = of_property_read_u32(node, "clock-frequency", &freq);
	if (ret != 0) {
		pr_err("Filed to get clock-frequency\n");
		return ret;
	}
	apb_counter->freq = freq;

#if 0
	/* set clock */
	apb_counter->clk_counter = devm_clk_get(&pdev->dev, "clk_apt");
	if (!IS_ERR_OR_NULL((void*)apb_counter->clk_counter)) {
		ret = clk_prepare_enable(apb_counter->clk_counter);
		if (ret != 0) {
			pr_err("Enable clock failed.\n");
			return ret;
		}
		clk_set_rate(apb_counter->clk_counter, freq);
		apb_counter->freq = (uint32_t)clk_get_rate(apb_counter->clk_counter);
	} else {
		pr_warn("Get clock failed.\n");
		apb_counter->clk_counter = NULL;
		apb_counter->freq = 0;
		return -1;
	}
#endif

	/* create char device */
	ret = hb_apbtimer_alloc_chardev(apb_counter, apb_counter->name);
	if (ret != 0) {
		pr_err("Failed to alloc chardev\n");
		return ret;
	}

#if 0
	/* create sysfs */
	ret = device_create_file(dev, &dev_attr_resource_show);
	if (ret != 0) {
		pr_err("Failed to create file\n");
		device_remove_file(&pdev->dev, &dev_attr_resource_show);
		return ret;
	}
#endif

	/* there is a new counter has been register */
	dev_set_drvdata(dev, (void*)apb_counter);
	platform_set_drvdata(pdev, (void*)apb_counter);
	return 0;
}

extern void hb_apbtimer_free_chardev(counter_t* apb_counter);
/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief remove function
 * @param[in] pdev: pointer to platform_device
 * @param[out] None
 * @retval 0:succeses, others:failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_apbtimer_remove(struct platform_device *pdev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	counter_t* apb_counter =(counter_t*)platform_get_drvdata(pdev);

	if (IS_ERR_OR_NULL((void*)apb_counter))
		return -EINVAL;

	/* free the resources which are registered in init period, but not need consider devm */
	//device_remove_file(&pdev->dev, &dev_attr_resource_show);
	hb_apbtimer_free_chardev(apb_counter);

	return 0;
}

