/*
 * pps-gpio.c -- PPS client driver using GPIO
 *
 * Copyright (C) 2020 Hobot Robotics. 
 *
 *   This program is free software; you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License as published by
 *   the Free Software Foundation; either version 2 of the License, or
 *   (at your option) any later version.
 *
 *   This program is distributed in the hope that it will be useful,
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *   GNU General Public License for more details.
 *
 *   You should have received a copy of the GNU General Public License
 *   along with this program; if not, write to the Free Software
 *   Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 */
#include "hobot-pps.h"
#define HOBOT_PPS_NAME "hobot-pps"
#ifdef __QNX__
#include "of_fdt.h"
#include "of_fdt_int.h"
#endif


/**
 * @NO{S21E02C03U}
 * @brief pps irq handler
 *
 * @param[in] irq: irq number
 * @param[in] *pps_dev_data: pps device data
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 *
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static irqreturn_t hobot_pps_irq_handler(int32_t irq, void *pps_dev_data)
{
	struct hobot_pps_device_data *data;
	struct pps_event_time ts;

	/* Get the time stamp first */
	pps_get_ts(&ts);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	data = (struct hobot_pps_device_data *)pps_dev_data;

	pps_event(data->pps, &ts, (int)PPS_CAPTUREASSERT, NULL);

	return IRQ_HANDLED;
}

/**
 * E1:There will be no errors, so no return value is required.
 */
/**
 * @NO{S21E02C03U}
 * @brief pps source info init
 *
 * @param[in] *pdev: pointer of platform_device
 * @param[in] *data: pointer of hobot_pps_device_data
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 *
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hobot_pps_source_info_init(const struct platform_device *pdev,
	struct hobot_pps_device_data *data)
{
	/* initialize PPS specific parts of the bookkeeping data structure. */
	data->info.mode = (int32_t)((uint32_t)PPS_CAPTUREASSERT | (uint32_t)PPS_OFFSETASSERT |
		(uint32_t)PPS_ECHOASSERT | (uint32_t)PPS_CANWAIT | (uint32_t)PPS_TSFMT_TSPEC);
	if (data->capture_clear) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		data->info.mode = (int32_t)((uint32_t)data->info.mode | (uint32_t)PPS_CAPTURECLEAR | (uint32_t)PPS_OFFSETCLEAR | (uint32_t)PPS_ECHOCLEAR);
	}
	data->info.owner = THIS_MODULE;
	(void)snprintf(data->info.name, PPS_MAX_NAME_LEN - 1, "%s", pdev->name);
}

/**
 * @NO{S21E02C03U}
 * @brief pps register source
 *
 * @param[in] *pdev: pointer of platform_device
 * @param[in] *data: pointer of hobot_pps_device_data
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 *
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hobot_pps_register_source(struct platform_device *pdev,
		struct hobot_pps_device_data *data)
{
	uint32_t pps_default_params;
	int32_t ret;
#ifdef CONFIG_PREEMPT_RT
	struct irq_desc *desc;
	struct irqaction *action;
	struct sched_param param = {.sched_priority = MAX_RT_PRIO - 1};
#endif

	pps_default_params = (uint32_t)PPS_CAPTUREASSERT | (uint32_t)PPS_OFFSETASSERT;
	if (data->capture_clear) {
		pps_default_params |= (uint32_t)PPS_CAPTURECLEAR | (uint32_t)PPS_OFFSETCLEAR;
	}
	data->pps = pps_register_source(&data->info, (int32_t)pps_default_params);
	if (data->pps == NULL) {
		pr_err("failed to register IRQ %d as PPS source\n",
			data->irq);
		return -EINVAL;
	}
	pr_info("register PPS source name:%s\n",data->info.name);

	/* register IRQ interrupt handler */
#ifdef __linux__
	ret = devm_request_irq(&pdev->dev, (uint32_t)data->irq, hobot_pps_irq_handler,
			IRQF_TRIGGER_RISING, data->info.name, (void *)data);
#endif
#ifdef __QNX__
    ret = qnx_drv_start_irqthread((uint32_t)data->irq, data->info.name, hobot_pps_irq_handler, (void *)data);
#endif
	if (ret != 0) {
		pps_unregister_source(data->pps);
		pr_err("failed to request IRQ %d\n", data->irq);
		return -EINVAL;
	}
#ifdef CONFIG_PREEMPT_RT
	desc = irq_to_desc((u32)data->irq);
	action = desc->action;
	if (action->thread != NULL) {
		ret = sched_setscheduler(action->thread, SCHED_FIFO, &param);
		if (ret < 0) {
			dev_err(&pdev->dev, "sched_setscheduler is fail(%d)\n", ret);
		}
	}
#endif
	return ret;
}

extern const struct attribute_group pps_group;
static int32_t pps_sysfs_create(struct platform_device *pdev, struct hobot_pps_device_data *data)
{
    int ret;
    struct kobject *kobj;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct device *dev = osal_malloc(sizeof (struct device));
	if (dev == NULL) {
		pr_err("osal_malloc error\n");
		return -ENOMEM;
	}
	memset((void *)dev, 0, sizeof(*dev));
	kobj = &dev->kobj;

    ret = snprintf(kobj->sfs.path, sizeof(kobj->sfs.path), "%s%s", "/sys/devices/virtual/pps/", data->pps->name);
    if (ret < 0) {
        return -1;
    }

    ret = sysfs_create_group(&dev->kobj, &pps_group);
    if (ret < 0) {
        return -1;
    }

	dev_set_drvdata(dev, (void *)data->pps);
	dev->kobj.dev = dev;

    return 0;
}

/**
 * @NO{S21E02C03U}
 * @brief pps probe
 *
 * @param[in] *pdev: pointer of platform_device
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 *
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int32_t hobot_pps_probe(struct platform_device *pdev)
{
	struct hobot_pps_device_data *data;
	int32_t ret;

	/* allocate space for device info */
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	data = (struct hobot_pps_device_data *)osal_malloc(sizeof(struct hobot_pps_device_data));
	if (data == NULL) {
		pr_err("osal_malloc error\n");
		return -ENOMEM;
	}
	memset((void *)data, 0, sizeof(*data));


	data->irq = platform_get_irq(pdev, 0);
	if (data->irq < 0) {
		pr_err("platform_get_irq error:%d\n", data->irq);
		int32_t tmp_irq = data->irq;
		osal_free(data);
		data = NULL;
		return tmp_irq;
	}

	hobot_pps_source_info_init(pdev, data);

	ret = hobot_pps_register_source(pdev, data);
	if (ret != 0) {
		pr_info("hobot_pps_register_source error\n");
	}

	platform_set_drvdata(pdev, (void *)data);
	pr_info("Registered IRQ %d as PPS source\n",
		 data->irq);

	ret = pps_sysfs_create(pdev, data);
	if (ret < 0) {
		pr_err("pps_sysfs_create error\n");
		osal_free(data);
		data = NULL;
		return ret;
	}

	return 0;
}

/**
 * @NO{S21E02C03U}
 * @brief pps remove
 *
 * @param[in] *pdev: pointer of platform_device
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 *
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hobot_pps_remove(struct platform_device *pdev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_pps_device_data *data = (struct hobot_pps_device_data *)platform_get_drvdata(pdev);

	pps_unregister_source(data->pps);
	pr_info("removed IRQ %d as PPS source\n", data->irq);
	return 0;
}
