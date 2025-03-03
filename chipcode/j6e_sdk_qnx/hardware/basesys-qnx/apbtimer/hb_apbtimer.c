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
uint32_t g_counter_num = APBTIMER_MAX;
/* restore the counter information */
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
	counter_t* counter;
	void __iomem* address;

	if (counter_index >= (uint32_t)COUNTER_NUM) {
		DEBUG("Invalid counter index: %u\n", counter_index);
		return NULL;
	}

	if (offset > (uint32_t)REG_OFFSET_MAX) {
		DEBUG("Invalid address offset: 0X%x\n", offset);
		return NULL;
	}

	counter = get_counter(counter_index);
	if (IS_ERR_OR_NULL((void*)counter)) {
		DEBUG("Invalid counter");
		return NULL;
	}

	address = counter->base + offset;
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

	address = get_address(counter_index, TIMER_LOAD_COUNT(part_index));
	if (IS_ERR_OR_NULL(address)) {
		DEBUG("Invalid address\n");
		return -EINVAL;
	}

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

	address = get_address(counter_index, TIMER_CURRENT_VALUE(part_index));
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

	if (check_counter(counter_index, part_index) != 0) {
		DEBUG("Invalid counter index or part index\n");
		return -EINVAL;
	}

	address = get_address(counter_index, TIMER_CONTROL_REG(part_index));
	if (IS_ERR_OR_NULL(address)) {
		DEBUG("Invalid address\n");
		return -EINVAL;
	}

	val = readl(address);
	val = (enable == ENABLE) ? (val | TIMER_ENABLE) : (val & (~TIMER_ENABLE));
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

	if (check_counter(counter_index, part_index) != 0) {
		DEBUG("Invalid counter index or part index\n");
		return -EINVAL;
	}

	address = get_address(counter_index, TIMER_CONTROL_REG(part_index));
	if (IS_ERR_OR_NULL(address)) {
		DEBUG("Invalid address\n");
		return -EINVAL;
	}

	val = readl(address);
	val = (enable == ENABLE) ? (val | TIMER_USER_MODE) : (val & (~TIMER_USER_MODE));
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

	if (check_counter(counter_index, part_index) != 0) {
		DEBUG("Invalid counter index or part index\n");
		return -EINVAL;
	}

	address = get_address(counter_index, TIMER_CONTROL_REG(part_index));
	if (IS_ERR_OR_NULL(address)) {
		DEBUG("Invalid address\n");
		return -EINVAL;
	}

	val = readl(address);
	val = (enable == DISABLE) ? (val | TIMER_INTERRUPT_MASK) : (val & (~TIMER_INTERRUPT_MASK));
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

	if (part_index != 0) {
		DEBUG("Invalid part index: %u\n", part_index);
		return -EINVAL;
	}

	address = get_address(counter_index, TIMER_CONTROL_REG(part_index));
	if (IS_ERR_OR_NULL(address)) {
		DEBUG("Invalid address\n");
		return -EINVAL;
	}

	val = readl(address);
	val = (enable == ENABLE) ? (val | TIMER_64_MODE) : (val & (~TIMER_64_MODE));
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

	if (check_counter(counter_index, part_index) != 0) {
		DEBUG("Invalid counter index or part index\n");
		return -EINVAL;
	}

	address = get_address(counter_index, TIMER_EOI(part_index));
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

	if (check_counter(counter_index, part_index) != 0) {
		DEBUG("Invalid counter index or part index\n");
		return -EINVAL;
	}

	address = get_address(counter_index, TIMER_INT_STATUS(part_index));
	if (IS_ERR_OR_NULL(address)) {
		DEBUG("Invalid address\n");
		return -EINVAL;
	}

	return readl(address) & INTERRPUT_STATUS;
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
uint64_t tick_to_us(uint64_t freq, uint64_t tick)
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

	counter_t* counter = get_counter(counter_index);

	if (IS_ERR_OR_NULL((void*)counter)) {
		DEBUG("Invalid counter");
		return -EINVAL;
	}

	/* when the counter is uninitialized or running, we can't set count */
	if ((counter->status & INITIALIZED) == UNINITIALIZED ||
			(counter->status & RUNNING) == RUNNING) {
		DEBUG("Invalid status");
		return -EINVAL;
	}

	max32_usecs = tick_to_us(counter->freq, MAX_32_BIT);
	max64_usecs = tick_to_us(counter->freq, MAX_64_BIT);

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
				us_to_tick(counter->freq, usecs % max32_usecs));
		if (ret != 0) {
			DEBUG("Set count failed!\n");
			return -1;
		}
		DEBUG("High tick:%llu Low tick:%llu",
                (long long unsigned int)(usecs / max32_usecs),
                (long long unsigned int)us_to_tick(counter->freq, usecs % max32_usecs));
	}

	counter->usecs = usecs;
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
int32_t hb_apbtimer_set_function(uint32_t counter_index, void (*function)(void*), void* data)
{
	counter_t* counter = get_counter(counter_index);

	if (IS_ERR_OR_NULL((void*)counter)) {
		DEBUG("Invalid counter");
		return -EINVAL;
	}

	/* when kernel user use counter, it must be initialized */
	counter->status = INITIALIZED;

	/* when the counter is uninitialized or running, we can't set function */
	if ((counter->status & INITIALIZED) == UNINITIALIZED ||
			(counter->status & RUNNING) == RUNNING) {
		DEBUG("Invalid status");
		return -EINVAL;
	}

	/* we will operate this function when entering into irq handler, now just record this function */
	counter->data = data;
	counter->function = function;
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
static int32_t hb_apbtimer_set_counter_config(uint32_t counter_index, timerconfig_t* config)
{
	int32_t ret;
	uint32_t enable;
	uint64_t usecs;
	uint32_t user_space;
	counter_t* counter = get_counter(counter_index);

	/* let's get the time in usecs */
	usecs = config->timeval.tv_sec * USEC_PER_SEC + config->timeval.tv_usec;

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
	counter->interrput_mode = config->interrupt_mode;

	/* Step3: Bit[0] = 0, userdefined mode; Bit[0] = 1, freerunning mode */
	enable = (config->running_mode & BIT(0)) ^ BIT(0);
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
	counter->user_mode = enable;

	/* Step4: Bit[1] = 0, oneshot mode; Bit[1] = 1, peridoc mode */
	counter->oneshot_mode = ((config->running_mode & BIT(1)) ^ BIT(1)) >> 1;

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
	user_space = counter->status & USER_SPACE;
	counter->status = user_space | RUNNING | INITIALIZED;

	DEBUG("Start counter%d successfully, user_mode:%d, oneshot_mode:%d, usecs:%llu",
		counter->counter_index, counter->user_mode, counter->oneshot_mode, (long long unsigned int)counter->usecs);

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
int32_t hb_apbtimer_start_counter(uint32_t counter_index, timerconfig_t* config)
{
	int32_t ret;
#ifdef __linux__
	uint32_t enable;
	uint64_t usecs;
	uint32_t user_space;
#endif
	unsigned long flags;

	counter_t* counter = get_counter(counter_index);

	/* clear irq_flag */
	counter->irq_flag = 0;

	osal_spin_lock_irqsave(&counter->lock, &flags);

	if (IS_ERR_OR_NULL((void*)counter) || IS_ERR_OR_NULL((void*)config)) {
		DEBUG("Invalid parament");
		osal_spin_unlock_irqrestore(&counter->lock, &flags);
		return -EINVAL;
	}

	/* when the counter is uninitialized or running, we can't start counter */
	if ((counter->status & INITIALIZED) == UNINITIALIZED || (counter->status & RUNNING) == RUNNING) {
		DEBUG("Invalid status");
		osal_spin_unlock_irqrestore(&counter->lock, &flags);
		return -EINVAL;
	}

	ret = hb_apbtimer_set_counter_config(counter_index, config);
	if (ret != 0)
	{
		DEBUG("Set counter config failed\n");
		return -1;
	}

	osal_spin_unlock_irqrestore(&counter->lock, &flags);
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
int32_t hb_apbtimer_get_elapsedtime(uint32_t counter_index, uint64_t* usecs)
{
	int32_t ret;
	uint32_t cycle = 0;
	unsigned long flags;
	uint64_t high_tick, low_tick, tmp_tick, cur_usecs;
	/* More precisely, rate is 0xFFFFFFFF + 1 */
	uint64_t rate = MAX_32_BIT + 1;

	counter_t* counter = get_counter(counter_index);

	osal_spin_lock_irqsave(&counter->lock, &flags);

	if (IS_ERR_OR_NULL((void*)counter)) {
		DEBUG("Invalid counter");
		osal_spin_unlock_irqrestore(&counter->lock, &flags);
		return -EINVAL;
	}

	/* when the counter is uninitialized, we can't try to get time */
	if ((counter->status & INITIALIZED) == UNINITIALIZED) {
		DEBUG("Invalid status");
		osal_spin_unlock_irqrestore(&counter->lock, &flags);
		return -EINVAL;
	}

	/* let's get tick value of both counters when considering timer64 */
	do {
		ret = get_count(counter_index, HIGHER_COUNTER_INDEX, &high_tick);
		if (ret != 0) {
			DEBUG("Get count failed!\n");
			osal_spin_unlock_irqrestore(&counter->lock, &flags);
			return -1;
		}
		ret = get_count(counter_index, LOWER_COUNTER_INDEX, &low_tick);
		if (ret != 0) {
			DEBUG("Get count failed!\n");
			osal_spin_unlock_irqrestore(&counter->lock, &flags);
			return -1;
		}
		ret = get_count(counter_index, HIGHER_COUNTER_INDEX, &tmp_tick);
		if (ret != 0) {
			DEBUG("Get count failed!\n");
			osal_spin_unlock_irqrestore(&counter->lock, &flags);
			return -1;
		}
		cycle++;
	} while ((high_tick != tmp_tick) && (cycle < TIMER64_CYCLE_COUNT));

	cur_usecs = tick_to_us(counter->freq, high_tick * rate + low_tick);
	DEBUG("cur_usecs:%ld, high tick:%ld low tick:%ld\n", cur_usecs, high_tick, low_tick);

	/* wrong situation */
	if (counter->usecs < cur_usecs) {
		*usecs = 0;
		DEBUG("Wrong usecs!\n");
		osal_spin_unlock_irqrestore(&counter->lock, &flags);
		return -EINVAL;
	} else {
		*usecs = counter->usecs - cur_usecs;
	}

	osal_spin_unlock_irqrestore(&counter->lock, &flags);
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
int32_t hb_apbtimer_get_remainingtime(uint32_t counter_index, uint64_t *usecs)
{
	int32_t ret;
	uint64_t elapsed_time;
	counter_t* counter = get_counter(counter_index);

	if (IS_ERR_OR_NULL((void*)counter)) {
		DEBUG("Invalid counter");
		return -EINVAL;
	}

	/* when the counter is uninitialized, we can't try to get time */
	if ((counter->status & INITIALIZED) == UNINITIALIZED) {
		DEBUG("Invalid status");
		return -EINVAL;
	}

	/* just call elapsedtime api~ */
	ret = hb_apbtimer_get_elapsedtime(counter_index, &elapsed_time);
	if (ret != 0) {
		DEBUG("Failed to get elapsedtime\n");
		return -EINVAL;
	}

	*usecs = counter->usecs - elapsed_time;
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
int32_t hb_apbtimer_stop_counter(uint32_t counter_index)
{
	int32_t ret;
	uint32_t user_space;
	unsigned long flags;
	counter_t* counter = get_counter(counter_index);

	osal_spin_lock_irqsave(&counter->lock, &flags);

	if (IS_ERR_OR_NULL((void*)counter)) {
		DEBUG("Invalid counter");
		osal_spin_unlock_irqrestore(&counter->lock, &flags);
		return -EINVAL;
	}

	/* when the counter is not running, we can't stop it */
	if ((counter->status & RUNNING) != RUNNING) {
		DEBUG("Invalid status");
		osal_spin_unlock_irqrestore(&counter->lock, &flags);
		return -EINVAL;
	}

	user_space = counter->status & USER_SPACE;
	counter->status = user_space | STOPPED | INITIALIZED;

	ret = enable_counter(counter_index, LOWER_COUNTER_INDEX, DISABLE);
	if (ret != 0) {
		DEBUG("Enable counter failed!\n");
		osal_spin_unlock_irqrestore(&counter->lock, &flags);
		return -1;
	}

	osal_spin_unlock_irqrestore(&counter->lock, &flags);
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
int32_t hb_apbtimer_release_counter(uint32_t counter_index)
{
	int32_t ret;
	uint32_t part_index;
	counter_t* counter = get_counter(counter_index);

	if (IS_ERR_OR_NULL((void*)counter)) {
		DEBUG("Invalid counter");
		return -EINVAL;
	}

	/* when we are running, but call close in userspace, we need to release this counter */
	if ((counter->status & INITIALIZED) == UNINITIALIZED) {
		DEBUG("Invalid status, counter->status:%d", counter->status);
		return -EINVAL;
	}

	counter->status = UNINITIALIZED;

	/*  64mode is only in low counter */
	ret = enable_64mode(counter_index, LOWER_COUNTER_INDEX, DISABLE);
	if (ret != 0) {
		DEBUG("Enable 64mode failed!\n");
		return -1;
	}

	for (part_index = 0; part_index < PART_NUM; part_index++) {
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
		ret = set_count(counter_index, part_index, 0);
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
 * @param[in] inode: pointer to struct inode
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
static int32_t hb_apbtimer_open(struct inode *inode, struct file *filp)
{
	counter_t* counter;
	unsigned long flags;
	struct comm_irq_param_s *irq_param = NULL;

	if (IS_ERR_OR_NULL((void*)inode)) {
		DEBUG("Invalid inode");
		return -EINVAL;
	}

	if (IS_ERR_OR_NULL((void*)filp)) {
		DEBUG("Invalid file pointer");
		return -EINVAL;
	}

	counter = container_of(inode->i_cdev, counter_t, cdev);

	if (IS_ERR_OR_NULL((void*)counter)) {
		DEBUG("Invalid counter");
		return -EINVAL;
	}

	osal_spin_lock_irqsave(&counter->lock, &flags);
	/* we can't register a used counter */
	if ((counter->status & INITIALIZED) == INITIALIZED) {
		DEBUG("Counter has been used\n");
		osal_spin_unlock_irqrestore(&counter->lock, &flags);
		return -1;
	}

	/* let's set the userspace flags */
	counter->status = USER_SPACE | INITIALIZED;
	osal_spin_unlock_irqrestore(&counter->lock, &flags);

	/* When we release counter, we have disabled counter,
	   so we need reopen counter in open function.
	   notice: we can't enable irq in osal_spin_lock_irqsave. */
	irq_param = find_irq_param(counter->irq);
	if (IS_ERR_OR_NULL(irq_param)) {
		DEBUG("Failed to find irq param\n");
		return -EINVAL;
	}
	osal_enable_irq(counter->irq);
	filp->private_data = (void*)counter;
	IOFUNC_NOTIFY_INIT(counter->notify);
	DEBUG("Counter%u opened.", counter->counter_index);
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
static int32_t hb_apbtimer_release(struct inode *inode, struct file *filp)
{
	int32_t ret = -1;
	counter_t* counter;
	unsigned long flags;

	if (IS_ERR_OR_NULL((void*)filp) || IS_ERR_OR_NULL((void*)inode)) {
		DEBUG("Invalid inode or filp");
		return -EINVAL;
	}

	counter = filp->private_data;

	osal_spin_lock_irqsave(&counter->lock, &flags);

	/* make sure this counter has userspace flags */
	if ((counter->status & USER_SPACE) == USER_SPACE) {
		/* irqsave can only close local irq, we need disable this irq to gic */
		osal_disable_irq(counter->irq);
		DEBUG("Release counter in close situation");
		ret = hb_apbtimer_release_counter(counter->counter_index);
		if (ret != 0)
			DEBUG("Release counter failed");
	}
	osal_spin_unlock_irqrestore(&counter->lock, &flags);

	return ret;
}

/**
 * @NO{S17E04C02I}
 * @ASIL{B}
 * @brief driver poll function
 * @param[in] file: pointer to struct file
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
static __poll_t hb_apbtimer_poll(struct file *file, struct poll_table_struct *wait)
{
	int32_t ret;
	__poll_t mask = 0;
	counter_t* counter;

	if (IS_ERR_OR_NULL((void*)file)) {
		DEBUG("Invalid file pointer");
		return mask;
	}

	if (IS_ERR_OR_NULL((void*)wait)) {
		DEBUG("Invalid wait argument");
		return mask;
	}

	/* get this counter info */
	counter = (counter_t*)file->private_data;

	/* check irq flags */
	if (counter->irq_flag != 0) {
		mask |= POLLIN;
	}

	ret = iofunc_notify(wait->ctp, wait->msg, counter->notify, mask, NULL, NULL);
	if (ret != -1) {
		DEBUG("Iofunc notify failed\n");
	}

	/* clear irq_flag */
	counter->irq_flag = 0;

	return ret;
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
	counter_t* counter = filp->private_data;

	if ((_IOC_TYPE(cmd) != MAGIC_NUM )|| (IS_ERR_OR_NULL((void*)filp))) {
		DEBUG("Invalid Input");
		return -EINVAL;
	}

	switch (cmd) {
		case START_COUNTER:
			ret = copy_from_user(&config, (timerconfig_t *)args, sizeof(timerconfig_t));
			if (ret != 0) {
				DEBUG("Copy from user failed");
				return -EFAULT;
			}
			ret = hb_apbtimer_start_counter(counter->counter_index, &config);
			if (ret != 0) {
				DEBUG("Start counter failed");
				return -EFAULT;
			}
			break;

		case GET_ELAPSEDTIME:
			ret = hb_apbtimer_get_elapsedtime(counter->counter_index, &real_usecs);
			if (ret != 0) {
				DEBUG("Get elapsed time failed");
				return -EFAULT;
			}
			elapsed_time.tv_sec  = div_u64_rem(real_usecs, USEC_PER_SEC,
				(uint32_t*)(&elapsed_time.tv_usec));
			ret = copy_to_user((void __user *)args, &elapsed_time, sizeof(elapsed_time));
			if (ret < 0) {
				DEBUG("copy to user failed");
				return -EFAULT;
			}
			break;

		case GET_REMAININGTIME:
			ret = hb_apbtimer_get_remainingtime(counter->counter_index, &real_usecs);
			if (ret != 0) {
				DEBUG("Get remaining time failed");
				return -EFAULT;
			}
			remaining_time.tv_sec  = div_u64_rem(real_usecs, USEC_PER_SEC,
				(uint32_t*)(&remaining_time.tv_usec));
			ret = copy_to_user((void __user *)args, &remaining_time, sizeof(remaining_time));
			if (ret < 0) {
				DEBUG("copy to user failed");
				return -EFAULT;
			}
			break;

		case STOP_COUNTER:
			ret = hb_apbtimer_stop_counter(counter->counter_index);
			if (ret != 0) {
				DEBUG("Stop counter failed");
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
 * @param[in] counter: pointer to counter
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_apbtimer_irq_sub_handler(counter_t* counter)
{
	int32_t ret;
	uint32_t user_space;

	/* operate the function registeted by kernel module */
	if (counter->function != NULL)
		counter->function(counter->data);

	/* in one-shot mode, we need disable counter */
	if (counter->oneshot_mode == (uint32_t)ONESHOT_MODE) {
		user_space = counter->status & USER_SPACE;
		counter->status = user_space | EXPIRED | INITIALIZED;
		ret = enable_counter(counter->counter_index, 0, DISABLE);
		if (ret != 0) {
			DEBUG("Enable counter failed!\n");
			return -1;
		}

		DEBUG("Counter Index:%u has entered oneshot mode.\n", counter->counter_index);
	}

#ifdef __linux__
	/* start tasklet */
	counter->tasklet.data = (uint64_t)counter;
	tasklet_schedule(&counter->tasklet);
#endif
#ifdef __QNX__
	/* iofunc notify trigger */
	counter->irq_flag = 1;
	iofunc_notify_trigger(counter->notify, 1, IOFUNC_NOTIFY_INPUT);
#endif

	/* clear interrupt status for next interrupt */
	ret = clear_interrupt_status(counter->counter_index, 0);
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
	uint32_t ret;
	counter_t* counter = (counter_t* )data;

	/* make sure we has interrupt status */
	ret = read_interrupt_status(counter->counter_index, 0);
	if (ret == 0) {
		DEBUG("Counter Index:%u, interrupt status is wrong.\n", counter->counter_index);
		return IRQ_NONE;
	}

	ret = hb_apbtimer_irq_sub_handler(counter);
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
	counter_t* counter;
	struct resource* res;

	/* parse alias node */
	id = of_alias_get_id(node, "counter");
	if (id < 0) {
		pr_err("Get id of counter:%d is err!\n", id);
		return NULL;
	}

	/* get counter structure info */
	counter = get_counter((uint32_t)id);
	if (IS_ERR_OR_NULL((void*)counter)) {
		pr_err("Get pointer of counter:%d fail.\n", id);
		return NULL;
	}
	counter->counter_index = id;

	/* get counter device name */
	(void)snprintf(counter->name, sizeof(counter->name), "%s%d", HOBOT_TIMER_NAME, id);

	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	pr_info("resource: 0x%llx-0x%llx\n", (long long unsigned int)res->start, (long long unsigned int)res->end);

	/* do ioremap operation */
	counter->size = res->end - res->start;
#ifdef __linux__
	counter->base = devm_ioremap_resource(&pdev->dev, res);
#endif
#ifdef __QNX__
	counter->base = (void *)mmap_device_io(counter->size, (uint64_t)res->start);
#endif
	if (IS_ERR_OR_NULL(counter->base)) {
		pr_err("base address error\n");
		return NULL;
	}
	
	pr_info("iomap base: 0x%pK\n", counter->base);

	return counter;
}

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief timer irq-init function
 * @param[in] pdev: pointer to platform_device
 * @param[in] counter: pointer to counter_t
 * @param[out] None
 * @retval 0:succeses, others:failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_apbtimer_irq_init(struct platform_device *pdev, counter_t* counter)
{
	int32_t ret;

	counter->irq = platform_get_irq(pdev, 0);
	if (counter->irq == 0) {
		pr_err("IRQ map failed\n");
		return -EINVAL;
	}

#ifdef __linux__
	ret = devm_request_irq(&pdev->dev, counter->irq,
		hb_apbtimer_irq_handler, IRQF_NO_THREAD, pdev->name, (void*)counter);
#endif
#ifdef __QNX__
	ret = qnx_drv_start_irqthread(counter->irq, pdev->name, hb_apbtimer_irq_handler, (void*)counter);
#endif
	if (ret != 0) {
		pr_err("unable to request IRQ %d\n", counter->irq);
		return ret;
	}

	/* counter0 and counter1 is used for
	 * monitoring arch timer of each cluster.
	 * if counter is used for userspace,
	 * we need disable irq for irq balance */
#ifdef __linux__
	if ((counter->counter_index == 0) || (counter->counter_index == 1)) {
		counter->status = INITIALIZED;
		irq_set_affinity(counter->irq, cpumask_of(counter->counter_index * 4));
	} else {
#endif
		osal_msleep(1000);
		osal_disable_irq(counter->irq);
#ifdef __linux__
	}
#endif

	pr_info("IRQ num: %d\n", counter->irq);

	/* do part of work during tasklet */
#ifdef __linux__
	tasklet_init(&counter->tasklet, hb_counter_tasklet, 0);
#endif

	return ret;
}

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief timer init function
 * @param[in] counter: potiner to struct counter
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void counter_init(counter_t* counter)
{
	if (IS_ERR_OR_NULL((void*)counter)) {
		DEBUG("Invalid counter");
		return;
	}

	/* we dont need init the variable in counter structure */
	osal_spin_init(&counter->lock);
#ifdef __linux__
	init_waitqueue_head(&counter->irq_queue);
#endif

	return;
}

extern int32_t hb_apbtimer_alloc_chardev(counter_t* counter, const char *name);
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
int32_t hb_apbtimer_probe(struct platform_device *pdev)
{
	int32_t ret = 0;
	uint32_t freq;
	counter_t* counter;
	struct device* dev = &pdev->dev;
	struct device_node *node = pdev->dev.of_node;

	/* analysis the device tree */
	counter = hb_apbtimer_pre_init(pdev, node);
	if (ret != 0) {
		pr_err("Filed to pre init\n");
	}

	/* init counter structure */
	counter_init(counter);

	ret = hb_apbtimer_irq_init(pdev, counter);
	if (ret != 0)
		return -EINVAL;

	ret = of_property_read_u32(node, "clock-frequency", &freq);
	if (ret != 0) {
		pr_err("Filed to get clock-frequency\n");
		return ret;
	}
	counter->freq = freq;

#if 0
	/* set clock */
	counter->clk_counter = devm_clk_get(&pdev->dev, "clk_apt");
	if (!IS_ERR_OR_NULL((void*)counter->clk_counter)) {
		ret = clk_prepare_enable(counter->clk_counter);
		if (ret != 0) {
			pr_err("Enable clock failed.\n");
			return ret;
		}
		clk_set_rate(counter->clk_counter, freq);
		counter->freq = (uint32_t)clk_get_rate(counter->clk_counter);
	} else {
		pr_warn("Get clock failed.\n");
		counter->clk_counter = NULL;
		counter->freq = 0;
		return -1;
	}
#endif

	/* create char device */
	ret = hb_apbtimer_alloc_chardev(counter, counter->name);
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
	dev_set_drvdata(dev, (void*)counter);
	platform_set_drvdata(pdev, (void*)counter);
	return 0;
}

extern void hb_apbtimer_free_chardev(counter_t* counter);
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
int32_t hb_apbtimer_remove(struct platform_device *pdev)
{
	counter_t* counter =(counter_t*)platform_get_drvdata(pdev);

	if (IS_ERR_OR_NULL((void*)counter))
		return -EINVAL;

	/* free the resources which are registered in init period, but not need consider devm */
	//device_remove_file(&pdev->dev, &dev_attr_resource_show);
	hb_apbtimer_free_chardev(counter);

	return 0;
}

