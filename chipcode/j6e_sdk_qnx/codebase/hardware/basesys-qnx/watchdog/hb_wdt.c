/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file hb_wdt.c
 *
 * @NO{S17E05C01}
 * @ASIL{B}
 */

#include "hb_wdt.h"
#include "hb_wdt_stl.h"
#include "osal_debug.h"

#define WDT_CLK_RATE (26000000U)

/* The array to store the device pointer of wdt */
static struct hb_wdt *g_hb_wdt_ptr_array[WDT_MAX_NUM];

#ifdef __linux__
#ifdef CONFIG_HOBOT_STL_WATCHDOG
#define WDT_FUSA_FIFO_SIZE 32

struct hb_wdt_stl_fifo_info {
	struct hb_wdt	 *hb_wdt_ptr;
	struct fchm_info *fchm_info_ptr;
};

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEFINE_KFIFO(hb_wdt_stl_fifo, struct hb_wdt_stl_fifo_info,
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		    WDT_FUSA_FIFO_SIZE);

static struct task_struct *g_hb_wdt_stl_task;

#endif
#endif

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Enable the watchdog.
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device.
 * @param[out] hb_wdt_ptr: Pointer to hobot watchdog device.
 *
 * @retval none
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hb_wdt_enable(struct hb_wdt *hb_wdt_ptr)
{
	hb_wdt_hw_enable(&hb_wdt_ptr->hw);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	osal_set_bit(HB_WDT_STARTED, &hb_wdt_ptr->status);
}


/**
 * @NO{S17E05C01I}
 * @ASIL{B}
 * @brief Set the watchdog's timeout value (milliseconds).
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device.
 * @param[in] top_ms Timout period value (milliseconds) passed by user
              range: [0, 4294967295]
 * @param[out] hb_wdt_ptr: Linux watchdog device
 *
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hb_wdt_set_timeout_ms(struct hb_wdt *hb_wdt_ptr, uint32_t top_ms)
{
	hb_wdt_hw_set_timeout_ms(&hb_wdt_ptr->hw, top_ms);
}

/**
 * @NO{S17E05C01I}
 * @ASIL{B}
 * @brief Get the watchdog's remaining time (milliseconds) of the current timeout period.
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device.
 *
 * @retval The watchdog's remaining time (milliseconds) of the current timeout period.
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t hb_wdt_get_timeleft_ms(struct hb_wdt *hb_wdt_ptr)
{
	return hb_wdt_hw_get_timeleft_ms(&hb_wdt_ptr->hw);
}

/**
 * @NO{S17E05C01I}
 * @ASIL{B}
 * @brief Pause the watchdog.
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device.
 * @param[out] hb_wdt_ptr: Pointer to hobot watchdog device.
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_wdt_pause(struct hb_wdt *hb_wdt_ptr)
{
	int32_t ret = 0;

	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	if (IS_ERR_OR_NULL((void *)hb_wdt_ptr->pause)) {
		(void)pr_err("watchdog pause setting error.\n");
		return -EFAULT;
	}

	/*
	 * Since the pause interface is called before watchdog enable,
	 * in this scenario, the actual pause operation will not be performed
	 */
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (osal_test_bit(HB_WDT_PAUSED, &hb_wdt_ptr->status))
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto exit;

	//coverity[misra_c_2012_rule_2_1_violation:FALSE], ## violation reason SYSSW_V_2.1_00
	ret = reset_control_assert(hb_wdt_ptr->pause);
	if (0 != ret) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto exit;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	set_bit(HB_WDT_PAUSED, &hb_wdt_ptr->status);
exit:
	return ret;
}

/**
 * @NO{S17E05C01I}
 * @ASIL{B}
 * @brief Proceed the watchdog.
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device.
 * @param[out] hb_wdt_ptr: Pointer to hobot watchdog device.
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_wdt_proceed(struct hb_wdt *hb_wdt_ptr)
{
	int32_t ret = 0;

	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	if (IS_ERR_OR_NULL((void *)hb_wdt_ptr->pause)) {
		(void)pr_err("watchdog pause setting error.\n");
		return -EFAULT;
	}

	/*
	 * Since the proceed interface is called before watchdog enable,
	 * in this scenario, the actual proceed operation will not be
	 * performed
	 */
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (!osal_test_bit(HB_WDT_PAUSED, &hb_wdt_ptr->status))
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto exit;

	ret = reset_control_deassert(hb_wdt_ptr->pause);
	if (0 != ret) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto exit;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	osal_clear_bit(HB_WDT_PAUSED, &hb_wdt_ptr->status);
exit:
	return ret;
}

/**
 * @NO{S17E05C01I}
 * @ASIL{B}
 * @brief Start the watchdog.
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device.
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_wdt_start(struct hb_wdt *hb_wdt_ptr)
{
	int32_t ret = 0;
	/*
	* We have ensured that the watchdog is in the pause state before
	* starting, so we proceed before starting
	*/
	ret = hb_wdt_proceed(hb_wdt_ptr);
	if (ret < 0) {
		dev_err(hb_wdt_ptr->dev, "watchdog proceed failed.\n");
		return ret;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_02
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (0U == (uint32_t)osal_test_bit(HB_WDT_STARTED, &hb_wdt_ptr->status)) {
		/* set timeout must before enable */
		(void)hb_wdt_set_timeout_ms(hb_wdt_ptr, hb_wdt_ptr->hw.timeout);
		hb_wdt_enable(hb_wdt_ptr);
	}
	return ret;
}

/**
 * @NO{S17E05C01I}
 * @ASIL{B}
 * @brief Stop the watchdog.
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device.
 * @param[out] hb_wdt_ptr: Pointer to hobot watchdog device.
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_wdt_stop(struct hb_wdt *hb_wdt_ptr)
{
	int32_t ret = 0;

	ret = hb_wdt_pause(hb_wdt_ptr);
	if (0 != ret)
		dev_err(hb_wdt_ptr->dev, "watchdog stop failed.\n");
	return ret;
}

/**
 * @NO{S17E05C01I}
 * @ASIL{B}
 * @brief Feed the watchdog, restart the watchdog timer counter.
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device.
 * @param[out] hb_wdt_ptr: Pointer to hobot watchdog device.
 *
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hb_wdt_restart(struct hb_wdt *hb_wdt_ptr)
{
	hb_wdt_ptr->touch_stat++;
	hb_wdt_hw_restart(&hb_wdt_ptr->hw);
}

/**
 * @NO{S17E05C01I}
 * @ASIL{B}
 * @brief Get the watchdog status
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device.
 *
 * @retval watchdog status
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t hb_wdt_get_status(struct hb_wdt *hb_wdt_ptr)
{
	return (uint32_t)hb_wdt_ptr->status;
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Reset the watchdog.
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device.
 *
 * @retval none
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hb_wdt_rst(struct hb_wdt *hb_wdt_ptr)
{
	(void)reset_control_assert(hb_wdt_ptr->rst);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	osal_udelay(10);
	(void)reset_control_deassert(hb_wdt_ptr->rst);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	osal_clear_bit(HB_WDT_STARTED, &hb_wdt_ptr->status);
}

/**
 * @NO{S17E05C01I}
 * @ASIL{B}
 * @brief Set the watchdog's mode.
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device.
 * @param[in] mode: The watchdog's mode
              range: {0x0U, 0x2U, 0x22U}
 * @param[out] hb_wdt_ptr: Linux watchdog device
 *
 * @retval none
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hb_wdt_set_mode(struct hb_wdt *hb_wdt_ptr, uint32_t mode)
{
	if ((mode != HW_RESET) && (mode != SW_RESET_NINT) &&
	    (mode != SW_RESET_INT)) {
		(void)pr_err("invalid mode: %x.\n", mode);
	} else {
		hb_wdt_hw_set_mode(&hb_wdt_ptr->hw, mode);
	}
	return;
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Specific interrupt handler for watchdog's first interrupt.
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device.
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_wdt_irq_handle(struct hb_wdt *hb_wdt_ptr)
{
	int32_t ret = 0;
	return ret;
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Interrupt function for the first interrupt registered by watchdog.
 *
 * @param[in] irq: Interrupt number.
 * @param[in] devid: Pointer to hobot watchdog device.
 * @param[out] devid: Pointer to hobot watchdog device.
 *
 * @retval "IRQ_NONE": Interrupt status was wrong.
 * @retval "IRQ_HANDLED": Interrupt status was right and the interrupt was handled.
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static irqreturn_t hb_wdt_irq(int32_t irq, void *devid)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_wdt *hb_wdt_ptr = (struct hb_wdt *)devid;

	hb_wdt_ptr->first_irq_stat++;
	if ((hb_wdt_hw_is_irq_stat(&hb_wdt_ptr->hw)) == 0U) {
		dev_err(hb_wdt_ptr->dev, "ERROR: Int status wrong.\n");
		return IRQ_NONE;
	}
	hb_wdt_hw_clear_irq_stat(&hb_wdt_ptr->hw);
	if (0 != hb_wdt_irq_handle(hb_wdt_ptr))
		return IRQ_NONE;

	return IRQ_HANDLED;
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Specific interrupt handler for watchdog's second interrupt.
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device.
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hb_wdt_second_irq_handle(struct hb_wdt *hb_wdt_ptr)
{

	return;
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Interrupt function for the second interrupt registered by watchdog.
 * @param[in] irq: Interrupt number.
 * @param[in] devid: Pointer to hobot watchdog structure.
 *
 * @retval "IRQ_HANDLED": The interrupt was handled.
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static irqreturn_t hb_wdt_second_irq(int32_t irq, void *devid)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_wdt *hb_wdt_ptr = (struct hb_wdt *)devid;
	hb_wdt_second_irq_handle(hb_wdt_ptr);
	return IRQ_HANDLED;
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Sysfs show function of status.
 * @param[in] dev: Pointer to hobot watchdog device.
 * @param[in] attr: device attribute.
 * @param[out] buf: buffer.
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_06
static ssize_t status_show(struct device *dev, struct device_attribute *attr,
			   char *buf)
{
	int	       ret = 0;
	//coverity[misra_c_2012_rule_2_2_violation:FALSE], ## violation reason SYSSW_V_2.2_00
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_wdt *hb_wdt_ptr = (struct hb_wdt *)dev_get_drvdata(dev);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (osal_test_bit(HB_WDT_STARTED, &hb_wdt_ptr->status)) {
		ret += sprintf(buf, "watchdog enabled\n");
	} else {
		ret += sprintf(buf, "watchdog disabled\n");
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (osal_test_bit(HB_WDT_PAUSED, &hb_wdt_ptr->status)) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		ret += sprintf(buf + ret, "watchdog paused\n");
	} else {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		ret += sprintf(buf + ret, "watchdog running\n");
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (!osal_test_bit(HB_WDT_STARTED, &hb_wdt_ptr->status) && !osal_test_bit(HB_WDT_PAUSED, &hb_wdt_ptr->status))
	{
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		ret += sprintf(buf + ret, "watchdog not used in this os\n");
	}
	return ret;
}

static DEVICE_ATTR_RO(status);

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Show top value.
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device.
 * @param[out] buf: buffer.
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t show_tops_value(struct hb_wdt *hb_wdt_ptr, char *buf)
{
	uint32_t i;
	int32_t	 ret = 0;
	for (i = HB_WDT_MIN_TOP; i <= HB_WDT_MAX_TOP; i++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		ret += snprintf(buf + ret, PAGE_SIZE, "    %d\n",
				hb_wdt_hw_top_in_ms(&hb_wdt_ptr->hw, i));
	}
	return ret;
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Sysfs show function of top.
 * @param[in] dev: Pointer to hobot watchdog device.
 * @param[in] attr: device attribute.
 * @param[out] buf: buffer.
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t tops_show(struct device *dev, struct device_attribute *attr,
			 char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_wdt *hb_wdt_ptr = (struct hb_wdt *)dev_get_drvdata(dev);
	return show_tops_value(hb_wdt_ptr, buf);
}

static DEVICE_ATTR_RO(tops);

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Sysfs show function of timeleft.
 * @param[in] dev: Pointer to hobot watchdog device.
 * @param[in] attr: device attribute.
 * @param[out] buf: buffer.
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t timeleft_show(struct device *dev, struct device_attribute *attr,
			     char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_wdt *hb_wdt_ptr = (struct hb_wdt *)dev_get_drvdata(dev);
	uint32_t       timeleft;

	timeleft = hb_wdt_get_timeleft_ms(hb_wdt_ptr);
	return sprintf(buf, "%d\n", timeleft);
}

static DEVICE_ATTR_RO(timeleft);

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Sysfs show function of timeout.
 * @param[in] dev: Pointer to hobot watchdog device.
 * @param[in] attr: device attribute.
 * @param[out] buf: buffer.
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t timeout_show(struct device *dev, struct device_attribute *attr,
			    char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_wdt *hb_wdt_ptr = (struct hb_wdt *)dev_get_drvdata(dev);

	return sprintf(buf, "%d\n", hb_wdt_ptr->hw.timeout);
}

static DEVICE_ATTR_RO(timeout);

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Sysfs show function of mode.
 * @param[in] dev: Pointer to hobot watchdog device.
 * @param[in] attr: device attribute.
 * @param[out] buf: buffer.
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t mode_show(struct device *dev, struct device_attribute *attr,
			 char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_wdt *hb_wdt_ptr = (struct hb_wdt *)dev_get_drvdata(dev);

	int32_t ret;

	if (hb_wdt_ptr->hw.mode == HW_RESET) {
		ret = sprintf(buf, "HW_RESET\n");
	} else if (hb_wdt_ptr->hw.mode == SW_RESET_NINT) {
		ret = sprintf(buf, "SW_RESET_NINT\n");
	} else {
		ret = sprintf(buf, "SW_RESET_INT\n");
	}
	return ret;
}

static DEVICE_ATTR_RO(mode);

static struct attribute *hb_wdt_attrs[] = {
	&dev_attr_status.attr,
	&dev_attr_tops.attr,
	&dev_attr_timeleft.attr,
	&dev_attr_mode.attr,
	&dev_attr_timeout.attr,
	NULL,
};

static const struct attribute_group hb_wdt_group = {
	.attrs = hb_wdt_attrs,
};


/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Prepare to initialize watchdog, get memory and clock information from the device.
 *
 * @param[in] pdev: Pointer to linux paltform device
 * @param[out] hb_wdt_ptr: Poniter to hobot watchdog structure
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_06
static int32_t hb_wdt_prepare_init(struct hb_wdt	  *hb_wdt_ptr,
				   struct platform_device *pdev)
{
	struct resource *mem;
	struct device	*dev = &pdev->dev;
	struct device_node *np = pdev->dev.of_node;
	int32_t		 ret = 0;
#ifdef CONFIG_HOBOT_STL_WATCHDOG
	uint32_t moduleid_offset;
#endif


	dev_set_drvdata(dev, (void *)hb_wdt_ptr);
	/* Look for a wdtN alias */
	hb_wdt_ptr->id = of_alias_get_id(np, "watchdog");
	if (hb_wdt_ptr->id < 0) {
		ret = -EINVAL;
		(void)pr_err("can't find watchdog id: %d\n", hb_wdt_ptr->id);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto exit;
	}

#ifdef CONFIG_HOBOT_STL_WATCHDOG
	if (of_property_read_u32(np, "moduleid-ofst", &moduleid_offset) < 0) {
		ret = -EINVAL;
		dev_err(dev, "get moduleid_offset fail.\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto exit;
	}
	hb_wdt_ptr->hw.moduleid = ((uint16_t)ModuleId_Wwdt0 + (uint16_t)moduleid_offset);
	ret = diag_report_probe_sta(hb_wdt_ptr->hw.moduleid, MODULE_STATE_BEGIN);
	if (ret < 0) {
		dev_err(dev, "diag report probe status begin failed.\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto exit;
	}
#endif

	hb_wdt_ptr->dev = &pdev->dev;
	(void)snprintf(hb_wdt_ptr->wdt_name, HB_WDT_NAME_MAX, "watchdog%d",
		       hb_wdt_ptr->id % 100);
	hb_wdt_ptr->dev->init_name = hb_wdt_ptr->wdt_name;
	pdev->name = hb_wdt_ptr->wdt_name;

	mem = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	hb_wdt_ptr->hw.regs = devm_ioremap_resource(dev, mem);
	if (IS_ERR_OR_NULL(hb_wdt_ptr->hw.regs)) {
		dev_err(dev, "get watchdog register failed.\n");
		ret = -EPERM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto exit;
	}

	hb_wdt_ptr->map = syscon_ipc_node_to_regmap(pdev->dev.of_node, 0);
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	if (IS_ERR(hb_wdt_ptr->map)) {
		pr_err("failed to get regmap\n");
		ret = -EPERM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto exit;
	}
exit:
	return ret;
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Initialize watchdog reset and pause control.
 *
 * @param[in] pdev: Pointer to linux paltform device
 * @param[out] hb_wdt_ptr: Poniter to hobot watchdog structure
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_06
static int32_t hb_wdt_reset_control_init(struct hb_wdt		*hb_wdt_ptr,
					 struct platform_device *pdev)
{
	hb_wdt_ptr->pause = __devm_reset_control_get(&pdev->dev, NULL, 0, false, false, true);
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	if (IS_ERR_OR_NULL((void *)hb_wdt_ptr->pause)) {
		dev_err(hb_wdt_ptr->dev, "watchdog pause control failed.\n");
		return -EPERM;
	}
	/* clear */
	(void)reset_control_deassert(hb_wdt_ptr->pause);
	hb_wdt_ptr->rst = __devm_reset_control_get(&pdev->dev, NULL, 1, false, false, true);
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	if (IS_ERR_OR_NULL((void *)hb_wdt_ptr->rst)) {
		dev_err(hb_wdt_ptr->dev, "watchdog reset control failed.\n");
		return -EPERM;
	}
	/* clear */
	(void)reset_control_deassert(hb_wdt_ptr->rst);
	return 0;
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Get irq information from device tree and initialize watchdog irq
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device
 * @param[in] pdev: Pointer to linux platform device
 * @param[out] hb_wdt_ptr: Pointer to hobot watchdog device
 *
 * @retval none
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_06
static void hb_wdt_irq_init(struct hb_wdt *hb_wdt_ptr, struct platform_device *pdev)
{
	int32_t ret;
	hb_wdt_ptr->irq = platform_get_irq(pdev, 0);
	if (hb_wdt_ptr->irq > 0) {
		ret = devm_request_irq(hb_wdt_ptr->dev, (uint32_t)hb_wdt_ptr->irq,
				       hb_wdt_irq,
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				       IRQF_TRIGGER_HIGH | IRQF_NO_THREAD,
				       pdev->name, (void *)hb_wdt_ptr);
		if (ret < 0)
			dev_warn(hb_wdt_ptr->dev, "failed to request IRQ\n");
	}
	hb_wdt_ptr->second_irq = platform_get_irq(pdev, 1);
	if (hb_wdt_ptr->second_irq > 0) {
		ret = devm_request_irq(hb_wdt_ptr->dev,
				       (uint32_t)hb_wdt_ptr->second_irq,
				       hb_wdt_second_irq,
					   //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				       IRQF_TRIGGER_RISING | IRQF_NO_THREAD,
				       pdev->name, (void *)hb_wdt_ptr);
		if (ret)
			dev_warn(hb_wdt_ptr->dev, "failed to request second IRQ\n");
	}
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief The initialization work of the second stage of watchdog.
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device.
 * @param[in] hb_wdt_ptr: Pointer to linux watchdog device.
 * @param[in] pdev: Pointer to linux platform device.
 *
 * @retval none
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hb_wdt_sub_init(struct hb_wdt *hb_wdt_ptr, struct platform_device *pdev)
{
	platform_set_drvdata(pdev, (void *)hb_wdt_ptr);
	osal_mutex_init(&hb_wdt_ptr->ioctl_mutex);
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Watchdog character device's compatible ioctl function.
 *
 * @param[in] filp: file pointer.
 * @param[in] cmd: ioctl command.
 * @param[in] args: Pointer to read arguments provided by user.
 * @param[out] args: Pointer to send arguments to user.
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_06
static long hb_wdt_compat_ioctl(struct file *filp, uint32_t cmd, ulong args)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_wdt	*hb_wdt_ptr = filp->private_data;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	void __user	*p = (void __user *)args;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	uint32_t __user *userp = p;
	uint32_t	 val = 0;
	int32_t		 ret = 0;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (_IOC_TYPE(cmd) != WDT_MAGIC_NUM) {
		(void)pr_err("invaild MAGIC_NUM\n");
		return -EINVAL;
	}

	if (IS_ERR_OR_NULL((void *)hb_wdt_ptr)) {
		(void)pr_err("invaild hb wdt device pointer\n");
		return -ENODEV;
	}

	osal_mutex_lock(&hb_wdt_ptr->ioctl_mutex);

	switch (cmd) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case HB_WDT_START:
		ret = hb_wdt_start(hb_wdt_ptr);
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case HB_WDT_STOP:
		ret = hb_wdt_stop(hb_wdt_ptr);
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case HB_WDT_RESTART:
		hb_wdt_restart(hb_wdt_ptr);
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case HB_WDT_GETSTATUS:
		val = hb_wdt_get_status(hb_wdt_ptr);
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		ret = copy_to_user(userp, &val, sizeof(val));
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case HB_WDT_SETTIMEOUT:
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		if (copy_from_user(&val, userp, sizeof(val))) {
			ret = -EFAULT;
			break;
		}
		hb_wdt_set_timeout_ms(hb_wdt_ptr, val);
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case HB_WDT_GETTIMEOUT:
		val = hb_wdt_ptr->hw.timeout;
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		ret = copy_to_user(userp, &val, sizeof(val));
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case HB_WDT_GETTIMELEFT:
		val = hb_wdt_get_timeleft_ms(hb_wdt_ptr);
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		ret = copy_to_user(userp, &val, sizeof(val));
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case HB_WDT_GETMODE:
		val = hb_wdt_ptr->hw.mode;
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		ret = copy_to_user(userp, &val, sizeof(val));
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case HB_WDT_SETMODE:
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		if (copy_from_user(&val, userp, sizeof(val))) {
			ret = -EFAULT;
			break;
		}
		hb_wdt_set_mode(hb_wdt_ptr, val);
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case HB_WDT_PAUSE:
		ret = hb_wdt_pause(hb_wdt_ptr);
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case HB_WDT_PROCEED:
		ret = hb_wdt_proceed(hb_wdt_ptr);
		break;
	case WDIOC_KEEPALIVE:
		pr_info("%s: IOCTL WDIOC_KEEPALIVE function call", hb_wdt_ptr->wdt_name);
        hb_wdt_restart(hb_wdt_ptr);
        break;
    case WDIOC_SETTIMEOUT:
		pr_info("%s: IOCTL WDIOC_SETTIMEOUT function call", hb_wdt_ptr->wdt_name);
		if (copy_from_user(&val, userp, sizeof(val))) {
			ret = -EFAULT;
			break;
		}
		hb_wdt_set_timeout_ms(hb_wdt_ptr, val);
		pr_info("%s: set timeout to %d ms", hb_wdt_ptr->wdt_name, val);
        break;
    case WDIOC_GETTIMEOUT:
		pr_info("%s: IOCTL WDIOC_GETTIMEOUT function call", hb_wdt_ptr->wdt_name);
		val = hb_wdt_ptr->hw.timeout;
		pr_info("%s: get timeout %d ms", hb_wdt_ptr->wdt_name, val);
		ret = copy_to_user(userp, &val, sizeof(val));
		break;
    case WDIOC_GETTIMELEFT:
		pr_info("%s: IOCTL WDIOC_GETTIMELEFT function call", hb_wdt_ptr->wdt_name);
		val = hb_wdt_get_timeleft_ms(hb_wdt_ptr);
		pr_info("%s: get timeleft %d ms", hb_wdt_ptr->wdt_name, val);
		ret = copy_to_user(userp, &val, sizeof(val));
		break;
    case WDIOC_SETOPTIONS:
		if (copy_from_user(&val, userp, sizeof(val))) {
			ret = -EFAULT;
			break;
		}
		if (val == WDIOS_DISABLECARD)
		{
			pr_info("%s: IOCTL WDIOS_DISABLECARD function call", hb_wdt_ptr->wdt_name);
			ret = hb_wdt_stop(hb_wdt_ptr);
		}
		else if (val == WDIOS_ENABLECARD)
		{
			pr_info("%s: IOCTL WDIOS_ENABLECARD function call", hb_wdt_ptr->wdt_name);
			hb_wdt_set_mode(hb_wdt_ptr, HW_RESET);
			ret = hb_wdt_start(hb_wdt_ptr);
		}
		else
		{
			pr_err("%s: IOCTL WDIOC_SETOPTIONS function with invalid flag %d", hb_wdt_ptr->wdt_name, val);
			ret = -EINVAL;
		}
		break;
    // TODO: For unsupported features, add a corresponding API function call
	case WDIOC_GETSTATUS:
		ret = -ENOSYS;
		(void)pr_err("%s: WDIOC_GETSTATUS is not supported\n", hb_wdt_ptr->wdt_name);
		break;
	case WDIOC_GETBOOTSTATUS:
		ret = -ENOSYS;
		(void)pr_err("%s: WDIOC_GETBOOTSTATUS is not supported\n", hb_wdt_ptr->wdt_name);
		break;
	case WDIOC_GETTEMP:
		ret = -ENOSYS;
		(void)pr_err("%s: WDIOC_GETTEMP is not supported\n", hb_wdt_ptr->wdt_name);
		break;
	case WDIOC_SETPRETIMEOUT:
		ret = -ENOSYS;
		(void)pr_err("%s: WDIOC_SETPRETIMEOUT is not supported\n", hb_wdt_ptr->wdt_name);
		break;
	case WDIOC_GETPRETIMEOUT:
		ret = -ENOSYS;
		(void)pr_err("%s: WDIOC_GETPRETIMEOUT is not supported\n", hb_wdt_ptr->wdt_name);
		break;	
	default:
		ret = -EFAULT;
		(void)pr_err("%s: %d error cmd\n", hb_wdt_ptr->wdt_name, cmd);
		break;
	}
	osal_mutex_unlock(&hb_wdt_ptr->ioctl_mutex);
	return ret;
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Watchdog character device's unlocked ioctl function.
 *
 * @param[in] filp: file pointer.
 * @param[in] cmd: ioctl command.
 * @param[in] args: Pointer to read arguments provided by user.
 * @param[out] args: Pointer to send arguments to user.
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static long hb_wdt_unlocked_ioctl(struct file *filp, uint32_t cmd, ulong args)
{
	return hb_wdt_compat_ioctl(filp, cmd, args);
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Watchdog character device's open function.
 *
 * @param[in] inode: watchdog character device inode.
 * @param[in] filp: file pointer.
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int32_t hb_wdt_open(struct inode *inode, struct file *filp)
{
	struct hb_wdt *hb_wdt_ptr;

	if (IS_ERR_OR_NULL((void *)inode)) {
		(void)pr_err("Invaild inode.\n");
		return -ENOENT;
	}

	if (IS_ERR_OR_NULL((void *)filp)) {
		(void)pr_err("Invaild file pointer.\n");
		return -ENOENT;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	hb_wdt_ptr = container_of(inode->i_cdev, struct hb_wdt, wdt_cdev);
	filp->private_data = (void *)hb_wdt_ptr;
	return 0;
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Watchdog character device's release function.
 *
 * @param[in] inode: watchdog character device inode.
 * @param[in] filp: file pointer.
 *
 * @retval "= 0": success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int32_t hb_wdt_release(struct inode *inode, struct file *filp)
{
	return 0;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations fops = {
	.owner = THIS_MODULE,
	.open = hb_wdt_open,
	.release = hb_wdt_release,
	.unlocked_ioctl = hb_wdt_unlocked_ioctl,
	.compat_ioctl = hb_wdt_compat_ioctl,
};

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Alloc watchdog character device.
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device.
 * @param[in] name: name of watchdog charcter device.
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_wdt_alloc_chardev(struct hb_wdt *hb_wdt_ptr, const char *name)
{
	int32_t ret;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	dev_t devno = hb_wdt_ptr->id;

	ret =  qnx_drv_register_ops(&hb_wdt_ptr->wdt_cdev, name, devno, &fops);
	if (ret) {
		pr_err("Failed Register char device %s", name);
		return -1;
	}
	hb_wdt_ptr->devno = devno;

	return 0;
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief Free watchdog character device.
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device.
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hb_wdt_free_chardev(struct hb_wdt *hb_wdt_ptr)
{
	qnx_drv_unregister(&hb_wdt_ptr->wdt_cdev);
}

static inline int32_t qnx_init_device_sysfs(struct platform_device *pdev, char *path)
{
	int32_t ret = 0;
	struct device *dev;
	struct kobject *kobj;

	dev = &pdev->dev;
	kobj = &dev->kobj;
	kobj->dev = dev;
	ret = snprintf(kobj->sfs.path, sizeof(kobj->sfs.path), path);

	return ret <= 0 ? -1 : 0;
}

#ifdef CONFIG_HOBOT_STL_WATCHDOG
/**
 * @NO{S17E05C02}
 * @ASIL{D}
 * @brief Create Non-Window Feeding Dog error
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device.
 * @param[in] mode: Watchdog mode
 *
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hb_wdt_test_window_err(struct hb_wdt *hb_wdt_ptr, uint32_t mode)
{
	/* reset this wdt */
	hb_wdt_rst(hb_wdt_ptr);
	/* When doing error inject,
	 * the watchdog is likely to be in pause state,
	 * so let it proceed first.
	 */
#ifdef __linux__
	if (hb_wdt_ptr->usage == (uint32_t)DEFAULT_USAGE)
		hb_wdt_proceed(hb_wdt_ptr);
#endif
	/* config this wdt */
	(void)hb_wdt_hw_set_mode(&hb_wdt_ptr->hw, mode);
	(void)hb_wdt_hw_set_timeout_ms(&hb_wdt_ptr->hw, WDT_BIST_TEST_TIMEOUT);
	hb_wdt_hw_enable(&hb_wdt_ptr->hw);
	hb_wdt_hw_restart(&hb_wdt_ptr->hw);
}

/**
 * @NO{S17E05C02}
 * @ASIL{D}
 * @brief Watchdog bist
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device.
 *
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hb_wdt_stl_bist(struct hb_wdt *hb_wdt_ptr)
{
#ifdef __linux__
	int32_t ret = 0;
	dev_info(hb_wdt_ptr->dev, "wdt bist begin.\n");

	hb_wdt_ptr->test_bist = 1;
	hb_wdt_stl_set_answer_core((uint16_t)hb_wdt_ptr->id, (int8_t)ACORE_ANS);

	/* If rmod == 0, reset signal is send to FCHM if wdt not kick before timeout
	 * If rmod == 1, reset signal is send to FCHM if wdt kick before the internal INT
	 * and if wdt timeout at last.
	 */
	init_completion(&hb_wdt_ptr->injection_comp);
	/* Trigger wdt rst fchm error */
	hb_wdt_test_window_err(hb_wdt_ptr, SW_RESET_NINT);
	ret = (int32_t)wait_for_completion_timeout(
		&hb_wdt_ptr->injection_comp, msecs_to_jiffies(WDT_BIST_WAIT_TIME));
	if (0 == ret)
		dev_err(hb_wdt_ptr->dev, "bist when test wdt bist err fail\n");

	/* reset after test */
	hb_wdt_rst(hb_wdt_ptr);
#endif

	hb_wdt_stl_code_detect_switch((uint32_t)WDT_TIMEOUT_ERR,
					(uint16_t)hb_wdt_ptr->id,
					(int8_t)FCHM_INT_ON);
	hb_wdt_stl_code_detect_switch((uint32_t)WDT_INT_ERR,
					(uint16_t)hb_wdt_ptr->id,
					(int8_t)FCHM_INT_OFF);
	hb_wdt_stl_set_answer_core((uint16_t)hb_wdt_ptr->id, (int8_t)RCORE_ANS);
	/* The watchdog will be paused in clear callback,
	 * to make the pause count correct,
	 * we need to proceed here.
	 */
	hb_wdt_proceed(hb_wdt_ptr);

	return;
}

/**
 * @NO{S17E05C02}
 * @ASIL{D}
 * @brief Watchdog fusa handler callback, fit to diagnose frame.
 *
 * @param[in] dev: Pointer to hobot watchdog device.
 * @param[in] cb_info: Pointer to diagnose callback information structure.
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t wdt_stl_fusa_handler_cb(void *dev, struct diag_cb_info *cb_info)
{
	return 0;
}

/**
 * @NO{S17E05C02}
 * @ASIL{D}
 * @brief Watchdog fusa inject callback, fit to diagnose frame.
 *
 * @param[in] dev: Pointer to hobot watchdog device.
 * @param[in] cb_info: Pointer to diagnose callback information structure.
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t wdt_stl_inject_cb(void *dev, struct diag_cb_info *cb_info)
{
	int32_t	 ret = -1;
	uint16_t fchm_err_code;
	uint16_t	 err_source_id;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_wdt *hb_wdt_ptr = (struct hb_wdt *)dev;
	fchm_err_code = cb_info->fchm_err.fchm_err_code;
	err_source_id = cb_info->err_source_id;

	pr_info("fchm_err_code = %d, err_source_id = %d\n", fchm_err_code,
		err_source_id);

	if (hb_wdt_stl_check_timeout_err(fchm_err_code) == true) {
		switch (err_source_id) {
		case WDT_CPUSYS_SW_INT_WINDOW_ERR:
			hb_wdt_test_window_err(hb_wdt_ptr, SW_RESET_INT);
			ret = 0;
			break;
		case WDT_CPUSYS_SW_NINT_WINDOW_ERR:
			hb_wdt_test_window_err(hb_wdt_ptr, SW_RESET_NINT);
			ret = 0;
			break;
		default:
			dev_err(hb_wdt_ptr->dev, "Wrong error source id.\n");
			ret = -1;
			break;
		}
	}
	if (ret == -1)
		dev_err(hb_wdt_ptr->dev,
			"Fail to find the error to be injected.\n");
	return ret;
}

/**
 * @NO{S17E05C02}
 * @ASIL{D}
 * @brief Watchdog fusa selfcheck callback, fit to diagnose frame.
 *
 * @param[in] dev: Pointer to hobot watchdog device.
 * @param[in] cb_info: Pointer to diagnose callback information structure.
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t wdt_stl_selfcheck_cb(void *dev, struct diag_cb_info *cb_info)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_wdt *hb_wdt_ptr = (struct hb_wdt *)dev;
	hb_wdt_stl_bist(hb_wdt_ptr);
	return 0;
}

/**
 * @NO{S17E05C02}
 * @ASIL{D}
 * @brief Watchdog fusa clear callback, fit to diagnose frame.
 *
 * @param[in] dev: Pointer to hobot watchdog device.
 * @param[in] cb_info: Pointer to diagnose callback information structure.
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t wdt_stl_clear_cb(void *dev, struct diag_cb_info *cb_info)
{
#ifdef __linux__
	struct fchm_info	    info;
	int32_t			    ret = 0;
	struct hb_wdt_stl_fifo_info fifo_info;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_wdt		   *hb_wdt_ptr = (struct hb_wdt *)dev;
	info.fchm_id = cb_info->fchm_err.fchm_id;
	info.fchm_err_code = cb_info->fchm_err.fchm_err_code;
	info.fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;

	if (hb_wdt_stl_check_timeout_err(info.fchm_err_code) == false) {

		ret = diag_send_event_hardware(hb_wdt_ptr->hw.moduleid,
					       (uint16_t)EventId_CheckErr, (uint8_t)CF_LEVEL,
					       (uint8_t)EventStaFail, &info);
		return -1;
	}

	fifo_info.hb_wdt_ptr = hb_wdt_ptr;
	fifo_info.fchm_info_ptr = &info;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (kfifo_is_full(&hb_wdt_stl_fifo))
		return -1;

	//coverity[misra_c_2012_rule_2_1_violation:FALSE], ## violation reason SYSSW_V_2.1_00
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	kfifo_put(&hb_wdt_stl_fifo, fifo_info);

	return 1;
#else
	return 0;
#endif
}

/**
 * @NO{S17E05C02}
 * @ASIL{D}
 * @brief Watchdog fusa periodic check callback, fit to diagnose frame.
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device.
 * @param[in] cb_info: Pointer to diagnose callback information structure.
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t wdt_stl_periodic_check_cb(void		     *dev,
					 struct diag_cb_info *cb_info)
{
	return 0;
}

#ifdef __linux__
/**
 * @NO{S17E05C02}
 * @ASIL{D}
 * @brief Watchdog fusa clear thread function, deal with bottom half work of stl.
 *
 * @param[in] data: Private data.
 *
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static int32_t hb_wdt_stl_clear_threadfn(void *data)
{
	int32_t			    ret = 0;
	struct hb_wdt_stl_fifo_info fifo_info;
	struct hb_wdt		   *hb_wdt_ptr;
	struct fchm_info	   *info;

	while (!kthread_should_stop()) {
		/* check fifo */
		if (kfifo_is_empty(&hb_wdt_stl_fifo))
			continue;
		//coverity[misra_c_2012_rule_2_1_violation:FALSE], ## violation reason SYSSW_V_2.1_00
		//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		ret = kfifo_get(&hb_wdt_stl_fifo, &fifo_info);
		if (ret <= 0)
			continue;

		hb_wdt_ptr = fifo_info.hb_wdt_ptr;
		info = fifo_info.fchm_info_ptr;
		hb_wdt_pause(hb_wdt_ptr);
		if (hb_wdt_stl_check_err_status(hb_wdt_ptr) == false) {

			diag_send_event_hardware(hb_wdt_ptr->hw.moduleid,
						 (uint16_t)EventId_IrqErr, (uint8_t)CF_LEVEL,
						 (uint8_t)EventStaFail, info);
		}

		ret = hb_wdt_stl_clear_err_status(hb_wdt_ptr);
		if (ret < 0) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto exit;
		}
		if (1U != hb_wdt_ptr->test_bist)
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto exit;

		dev_info(hb_wdt_ptr->dev, "wdt bist success\n");
		complete(&hb_wdt_ptr->injection_comp);
		hb_wdt_ptr->test_bist = 0;
	}
exit:
	return ret;
}

static int32_t hb_wdt_stl_kthread_init(void)
{
	/* we will get information from kfifo */
	g_hb_wdt_stl_task = kthread_run(hb_wdt_stl_clear_threadfn, NULL,
					"hb_wdt_stl_clear_threadfn");
	if (IS_ERR(g_hb_wdt_stl_task)) {
		pr_info("create kthread failed\n");
		return -1;
	}
	return 0;
}
#endif

#endif

/**
 * @NO{S17E05C02}
 * @ASIL{D}
 * @brief Watchdog stl init, fit to diagnose frame.
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device.
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_wdt_stl_init(struct hb_wdt *hb_wdt_ptr)
{
	int32_t ret = 0;
#ifdef CONFIG_HOBOT_STL_WATCHDOG
	struct diag_fusa_register register_info;

	register_info.module_id = hb_wdt_ptr->hw.moduleid;
	register_info.fusa_handler_cb = wdt_stl_fusa_handler_cb;
	register_info.inject_cb = wdt_stl_inject_cb;
	register_info.selfcheck_cb = wdt_stl_selfcheck_cb;
	register_info.clear_cb = wdt_stl_clear_cb;
	register_info.periodic_check_cb = wdt_stl_periodic_check_cb;
	register_info.data = (void *)hb_wdt_ptr;

	pr_info("watchdog begin stl init\n");
	(void)diag_set_stl_location(hb_wdt_ptr->hw.moduleid, (int8_t)KERNEL_SPACE_STL);
	ret = diag_fusa_func_register(&register_info);
	if (ret) {
		dev_err(hb_wdt_ptr->dev,
			"%s %d diag_fusa_func_register fail, ret:%d.\n",
			__func__, __LINE__, ret);
		return -1;
	}
#else
#ifdef __linux__
	hb_wdt_rst(hb_wdt_ptr);
#endif
#ifdef CONFIG_HOBOT_FCHM_FUSA
	hb_wdt_stl_set_answer_core((uint16_t)hb_wdt_ptr->id, (int8_t)ACORE_ANS);
	/* Open wdt rst fchm mask */
	hb_wdt_stl_switch_timeout_fchm_err_mask(hb_wdt_ptr, (int8_t)SYSRST_INT_ON);
	/* if hobot fusa is on and watchdog stl is off,
	 * close watchdog window interrupt fchm error detect.
	 */
	hb_wdt_stl_code_detect_switch((uint32_t)WDT_INT_ERR,
				      (uint16_t)hb_wdt_ptr->id,
				      (int8_t)FCHM_INT_OFF);
	hb_wdt_stl_set_answer_core((uint16_t)hb_wdt_ptr->id, (int8_t)RCORE_ANS);
#endif

#endif
	return ret;
}

/**
 * @NO{S17E05C02}
 * @ASIL{D}
 * @brief Watchdog stl deinit, fit to diagnose frame.
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device.
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_wdt_stl_deinit(struct hb_wdt *hb_wdt_ptr)
{
	int32_t ret = 0;
#ifdef CONFIG_HOBOT_STL_WATCHDOG
	/* In order to ensure that rmmod ko insmod again
	 * is consistent with the first isnmod state.
	 */
	(void)hb_wdt_stl_set_answer_core((uint16_t)hb_wdt_ptr->id, (int8_t)ACORE_ANS);
	ret = diag_fusa_func_unregister(hb_wdt_ptr->hw.moduleid);
#endif
	return ret;
}


/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief The watchdog driver probe function which completes the initialization of the watchdog driver.

 *
 * @param[in] pdev: Pointer to linux paltform device
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_06
//coverity[misra_c_2012_rule_22_1_violation:SUPPRESS], ## violation reason SYSSW_V_22.1_01
int32_t hb_wdt_drv_probe(struct platform_device *pdev)
{
	struct device	   *dev = &pdev->dev;
	struct hb_wdt	   *hb_wdt_ptr;
	int32_t		    ret = 0;
	char *wdt_sysfs_name[] = {"30100000.wdt", "30110000.wdt","30120000.wdt", "30130000.wdt","308e0000.wdt", "308f0000.wdt"};
	char path[50];

	hb_wdt_ptr =
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		(struct hb_wdt *)devm_kzalloc(&pdev->dev, sizeof(*hb_wdt_ptr), OSAL_KMALLOC_ATOMIC);
	if (IS_ERR_OR_NULL((void *)hb_wdt_ptr)) {
		dev_err(dev, "hb_wdt kzalloc failed.\n");
		//coverity[misra_c_2012_rule_22_1_violation:SUPPRESS], ## violation reason SYSSW_V_22.1_01
		return -ENOMEM;
	}
	ret = hb_wdt_prepare_init(hb_wdt_ptr, pdev);
	if (ret < 0)
		return ret;
	hb_wdt_ptr->hw.rate = WDT_CLK_RATE;
	if (0UL == hb_wdt_ptr->hw.rate) {
		dev_err(dev, "get watchdog clock rate failed.\n");
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto exit;
	}
	ret = hb_wdt_reset_control_init(hb_wdt_ptr, pdev);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto exit;
	}
	/* irq init must be before stl init,
	 * to be able to handle the irq caused by bist
	 */
	hb_wdt_irq_init(hb_wdt_ptr, pdev);
	hb_wdt_stl_init(hb_wdt_ptr);
	hb_wdt_ptr->hw.timeout = hb_wdt_hw_get_top_ms(&hb_wdt_ptr->hw);
	hb_wdt_sub_init(hb_wdt_ptr, pdev);
	ret = hb_wdt_alloc_chardev(hb_wdt_ptr, hb_wdt_ptr->wdt_name);
	if (ret < 0) {
		dev_err(dev, "watchdog register chardev failed.\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto exit;
	}

	snprintf(path, sizeof(path), "/sys/devices/platform/soc/%s", wdt_sysfs_name[hb_wdt_ptr->id]);
	ret = qnx_init_device_sysfs(pdev, path);
	if (ret) {
		pr_err("watchdog init_device_sysfs %s faild error: %d\n", path, ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto exit;
	}
	ret = sysfs_create_group(&pdev->dev.kobj, &hb_wdt_group);
	if (ret < 0) {
		dev_err(dev, "watchdog create sysfs group failed.\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_unregister_chardev;
	}
	dev_info(dev, "watchdog%d probe init ok, timeout %d mode %#x\n", hb_wdt_ptr->id,
		 hb_wdt_ptr->hw.timeout, hb_wdt_ptr->hw.mode);

#ifdef CONFIG_HOBOT_STL_WATCHDOG
	ret = diag_report_probe_sta(hb_wdt_ptr->hw.moduleid, MODULE_STATE_END);
	if (ret < 0) {
		dev_err(dev, "diag report probe status end failed.\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto exit;
	}
#endif

	g_hb_wdt_ptr_array[hb_wdt_ptr->id] = hb_wdt_ptr;
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
	goto exit;
err_unregister_chardev:
	hb_wdt_free_chardev(hb_wdt_ptr);
exit:
	return ret;
}

/**
 * @NO{S17E05C01U}
 * @ASIL{B}
 * @brief The watchdog driver remove function which completes the deinitialization of the watchdog driver.

 *
 * @param[in] pdev: Pointer to linux paltform device
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_wdt_drv_remove(struct platform_device *pdev)
{
	struct device *dev;
	int32_t	       ret;	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_wdt *hb_wdt_ptr = (struct hb_wdt *)platform_get_drvdata(pdev);
	if (IS_ERR_OR_NULL((void *)hb_wdt_ptr))
		return -ENODEV;

	dev = &pdev->dev;
	g_hb_wdt_ptr_array[hb_wdt_ptr->id] = NULL;

	/* Reset wdt to initial state. */
	hb_wdt_rst(hb_wdt_ptr);
	ret = hb_wdt_stl_deinit(hb_wdt_ptr);
	if (ret < 0)
		dev_err(dev, "watchdog stl deinit failed.\n");

	sysfs_remove_group(&pdev->dev.kobj, &hb_wdt_group);

	hb_wdt_free_chardev(hb_wdt_ptr);

	return 0;
}

