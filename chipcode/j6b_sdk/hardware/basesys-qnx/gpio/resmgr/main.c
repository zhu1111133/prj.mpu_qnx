/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2021 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <atomic.h>
#include <unistd.h>
#include <ioctl.h>

#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include "./gpio_resmgr.h"
#include "./gpio_interface.h"
#include "osal_log_ctx.h"
#include "osal.h"
#include "pinctrl-client.h"

extern atomic_int g_gpio_suspend;

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
static gpio_res_t *from_num_to_res(uint32_t gpio_num, uint32_t *gpio)
{
	osal_list_head_t *pos, *pos_n;
	gpio_res_t *gpio_res;
	uint32_t num = 512u - gpio_num;

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	osal_list_for_each_safe_reverse(pos, pos_n, &g_gpio_list) {
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		gpio_res = (gpio_res_t *)osal_list_entry(pos, gpio_res_t, list);
		if (gpio_res != NULL) {
			if (num <= gpio_res->gpio_nr) {
				*gpio = gpio_res->gpio_nr - num;
				return gpio_res;
			}
		else
			num = num - gpio_res->gpio_nr;
		}
	}
	return NULL;
}

static uint32_t from_res_to_num(gpio_res_t *gpio_res, uint32_t gpio)
{
	uint32_t num = 0;
	osal_list_head_t *pos, *pos_n;
	gpio_res_t *res;
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	osal_list_for_each_safe_reverse(pos, pos_n, &g_gpio_list) {
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		res = (gpio_res_t *)osal_list_entry(pos, gpio_res_t, list);
		num += res->gpio_nr;
		if (res == gpio_res)
			break;
	}
	return (512u - num + gpio);
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t gpio_devctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{

	int32_t            status = 0;
	int32_t            dcmd;
	uint32_t           nbytes = 0;

	gpio_file_t		*gpio_file = NULL;
	gpio_head_t     *gpio_head = NULL;
	gpio_res_t      *gpio_res = NULL;
	gpio_packet_t      *packet;
	uint32_t 		ngpio;
	gpio_ops_t		*gpio_ops = NULL;

	if (atomic_load(&g_gpio_suspend) != 0) {
		osal_pr_err("can not set gpio when suspend\n");
		return -ENODEV;
	}
	if (ocb == NULL) {
		GPIO_ALOGE("ocb NULL pointer\n");
		status = -EFAULT;
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto exit;
	}
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gpio_file = (gpio_file_t *)ocb->reserved;
	if (gpio_file == NULL) {
		GPIO_ALOGE("gpio_cdev NULL pointer\n");
		status = -EFAULT;
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto exit;
	}
	gpio_head = (gpio_head_t *)gpio_file->cdev->gpio_head;
	if ((gpio_head == NULL)) {
		GPIO_ALOGE("gpio_head or gpio_res NULL pointer\n");
		status = -EFAULT;
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto exit;
	}
	gpio_head->gpio_requested_head = &gpio_file->cdev->request_list_h;
	status = iofunc_devctl_default(ctp, msg, ocb);
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	unsigned int reg = _RESMGR_DEFAULT;
	if (status != (int)reg) {
		GPIO_ALOGE("error, status: %d\n", status);
		return status;
	}
	dcmd = msg->i.dcmd;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	packet = (gpio_packet_t*)_DEVCTL_DATA(msg->i);
	gpio_res = from_num_to_res(packet->gpio, &ngpio);
	if (gpio_res == NULL) {
		GPIO_ALOGE("gpio_res NULL pointer\n");
		status = -ENOSYS;
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto exit;
	}
	gpio_ops = gpio_res->ops;
	if (gpio_ops == NULL)
		return -EFAULT;
	switch (dcmd) {
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		case DCMD_GPIO_GET_DIRECTION:
			if (gpio_ops->get_direction != NULL)
				status = gpio_ops->get_direction(gpio_res, ngpio);
			break;
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		case DCMD_GPIO_GET_VALUE:
			if (gpio_ops->get_value != NULL)
				status = gpio_ops->get_value(gpio_res, ngpio);
			break;
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		case DCMD_GPIO_SET_VALUE:
			if (gpio_ops->set_value != NULL)
				status = gpio_ops->set_value(gpio_res, ngpio, packet->val);
			break;
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		case DCMD_GPIO_DIRECTION_IN:
			if (gpio_ops->direction_input != NULL)
				status = gpio_ops->direction_input(gpio_res, ngpio);
			break;
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		case DCMD_GPIO_DIRECTION_OUT:
			if (gpio_ops->direction_output != NULL)
				status = gpio_ops->direction_output(gpio_res, ngpio, packet->val);
			break;
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		case DCMD_GPIO_INTR_TRIGGER_MODE_CFG:
			if (gpio_ops->intr_trigger_mode_cfg != NULL)
				status = gpio_ops->intr_trigger_mode_cfg(gpio_res, ngpio, packet->val);
			break;
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		case DCMD_GPIO_INTR_ENABLE:
			if (gpio_ops->intr_enable != NULL)
				status = gpio_ops->intr_enable(gpio_res, ngpio, packet->val);
			break;
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		case DCMD_GPIO_INTRNUM_GET:
			if (gpio_ops->intrnum_get != NULL)
				status = gpio_ops->intrnum_get(gpio_res, packet->gpio);
			break;
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		case DCMD_GPIO_REQUEST:
			status = j6_gpio_request(gpio_res, ngpio, (void *)gpio_head);
			if (status == 0)
				status = gpio_pinctrl_request(packet->gpio);
			break;
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		case DCMD_GPIO_FREE:
			status = j6_gpio_free(gpio_res, ngpio, (void *)gpio_head);
			if (status == 0)
				gpio_pinctrl_free(packet->gpio);
			break;
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		case DCMD_GPIO_CLEAR_INTR:
			status = j6_gpio_intr_clear(gpio_res, ngpio);
			break;
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		case DCMD_GPIO_IRQ_STATUS:
			status = j6_gpio_irq_status(gpio_res, ngpio);
			break;
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		case DCMD_GPIO_ATTACH:
			status = j6_attach_connect(gpio_res, ngpio, packet->gpio, packet->val, gpio_file);
			break;
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		case DCMD_GPIO_DEATTACH:
			status = j6_attach_disconnect(gpio_res, ngpio, packet->val, gpio_file);
			break;
		default:
			status = -ENOSYS;
	}
exit:
	nbytes = msg->i.nbytes;
	memset(&msg->o, 0, sizeof(msg->o));
	msg->o.nbytes = nbytes;
	msg->o.ret_val = status;
//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	return (_RESMGR_PTR(ctp, &msg->o, sizeof(msg->o) + nbytes));
}

/*
 * resolve register addresses and interrupt numbers
 */
static int32_t get_gpio_resource(gpio_cdev_t *j6_gpio_cdev, int argc, char* argv[])
{
	int32_t c, ret = EOK;

	while ((c = getopt(argc, argv, "vV:")) != -1) {
		switch (c) {
			case (int)'V':
//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[cert_err33_c_violation:SUPPRESS]
	j6_gpio_cdev->qnx_dev.version = (unsigned int)strtoul(optarg, NULL, 0);
	break;
			default:
	ret = -1;
	GPIO_ALOGE("invalid parameter: 0x%x\n", c);
	return ret;
		}
	}
	ret = gpio_init();
	return ret;
}

static int32_t gpio_close_irq(gpio_irq_t *gpio_irq_p)
{
	int32_t i;
	for (i = 0; i < MAX_RETRIES; i++) {
		if (gpio_irq_p->res->gpio_coid[gpio_irq_p->gpio_num][i] > 0) {
			break;
		}
	}
	if (i == MAX_RETRIES) {
		GPIO_ALOGI("close gpio_request->gpio %d\n",gpio_irq_p->gpio_num);
		gpio_irq_p->res->ops->intr_enable(gpio_irq_p->res, gpio_irq_p->gpio_num, INTR_DISABLE);
	}
	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t gpio_close_ocb(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{

	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
	gpio_requested_t *gpio_request_p, *n;
	gpio_irq_t *gpio_irq_p, *gpio_irq_next;
	gpio_file_t *gpio_file;
	gpio_cdev_t *gpio_cdev;
	gpio_res_t *res;

	if (ocb->reserved == NULL)
		return 0;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gpio_file = (gpio_file_t *)ocb->reserved;
	gpio_cdev = (gpio_cdev_t *)gpio_file->cdev;
	osal_atomic_dec(&gpio_cdev->usr_cnt);
	if (gpio_cdev->usr_cnt == 0) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		osal_list_for_each_entry_safe(gpio_request_p, n, &gpio_cdev->request_list_h, list) {
			res = gpio_request_p->res;
			if (res->gpio_requested_flag[gpio_request_p->gpio] > 0u) {
				res->gpio_requested_flag[gpio_request_p->gpio] = 0;
				GPIO_ALOGI("free %d pinctrl, res nr %d, gpio %d.\n",
						from_res_to_num(res, gpio_request_p->gpio), res->gpio_nr, gpio_request_p->gpio);
				gpio_pinctrl_free(from_res_to_num(res, gpio_request_p->gpio));
				osal_list_del(&gpio_request_p->list);
			}
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
		osal_list_for_each_entry_safe(gpio_irq_p, gpio_irq_next, &gpio_cdev->irq_list_h, list) {
			if(gpio_irq_p->res->gpio_coid[gpio_irq_p->gpio_num][gpio_irq_p->index] > 0) {
				name_close(gpio_irq_p->res->gpio_coid[gpio_irq_p->gpio_num][gpio_irq_p->index]);
				gpio_irq_p->res->gpio_coid[gpio_irq_p->gpio_num][gpio_irq_p->index] = -1;
				osal_list_del(&gpio_irq_p->list);
			}
			gpio_close_irq(gpio_irq_p);
		}
	}

	osal_kfree(gpio_file);
	iofunc_ocb_detach(ctp, ocb);
//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(ocb);
	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t gpio_open(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra)
{
	iofunc_ocb_t *ocb;
	int32_t ret;
	gpio_cdev_t *gpio_cdev = ((gpio_attr_t *)handle)->cdev;

	gpio_file_t *gpio_file;
	ThreadCtl(_NTO_TCTL_IO_PRIV, NULL);
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	ocb = (iofunc_ocb_t *)calloc(1, sizeof(iofunc_ocb_t));
	if (ocb == NULL) {
		GPIO_ALOGE("can't alloc ocb mem.\n");
		return -ENOMEM;
	}

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gpio_file = osal_kzalloc(sizeof(gpio_file_t), OSAL_KMALLOC_KERNEL);
	if (gpio_file == NULL) {
		GPIO_ALOGE("can't alloc gpio_file mem.\n");
//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(ocb);
		return -ENOMEM;
	}
	gpio_file->cdev = gpio_cdev;
	ocb->reserved = (void *)gpio_file;
	ret = iofunc_ocb_attach(ctp, msg, ocb, &gpio_cdev->qnx_dev.hdr, NULL);
	if (ret != 0) {
		GPIO_ALOGE("iofunc_ocb_attach error.\n");
//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(ocb);

		return ret;
	}
	osal_atomic_inc(&gpio_cdev->usr_cnt);
	return 0;
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int main(int argc, char *argv[])
{
	int32_t status;

	gpio_attr_t *gpio_attr = NULL;
	gpio_cdev_t *gpio_cdev = NULL;

	gpio_head_t *gpio_head;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	gpio_attr = (gpio_attr_t *)calloc(1, sizeof(gpio_attr_t));/*PRQA S ALL*/
	if (gpio_attr == NULL) {
		GPIO_ALOGE("gpio attr malloc failed!\n");/*PRQA S ALL*/
		return -1;
	}

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	gpio_cdev = (gpio_cdev_t*)malloc(sizeof(gpio_cdev_t));
	if (gpio_cdev == NULL) {
//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(gpio_attr);
		GPIO_ALOGE("gpio cdev malloc failed!\n");
		return -1;
	}
	memset(gpio_cdev, 0, sizeof(gpio_cdev_t));
	gpio_cdev->exit_flag = 0U;

	status = get_gpio_resource(gpio_cdev, argc, argv);
	if (status) {
//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(gpio_cdev->gpio_res);
//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(gpio_cdev);
//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(gpio_attr);
		GPIO_ALOGE("get gpio resource fail\n");
		return -1;
	}
	osal_list_head_init(&gpio_cdev->request_list_h);
	osal_list_head_init(&gpio_cdev->irq_list_h);
	osal_mutex_init(&gpio_cdev->irq_list_lock);
	/*
	 * Intialize the connect functions and I/O functions tables to
	 * their defaults and then override the defaults with the
	 * functions that we are providing.
	 */
	iofunc_func_init((int)_RESMGR_CONNECT_NFUNCS, &gpio_cdev->qnx_dev.co_funcs,
		(int)_RESMGR_IO_NFUNCS, &gpio_cdev->qnx_dev.io_funcs);

	/* use our own devctl */
	gpio_cdev->qnx_dev.co_funcs.open = gpio_open;
	gpio_cdev->qnx_dev.io_funcs.devctl = gpio_devctl;
	gpio_cdev->qnx_dev.io_funcs.close_ocb = gpio_close_ocb;
	gpio_cdev->qnx_dev.name ="gpio";
	gpio_attr->cdev = gpio_cdev;
	status = register_gpio_dev(gpio_attr);
	if (status) {
//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(gpio_cdev->gpio_res);
//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(gpio_cdev);
//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(gpio_attr);
		GPIO_ALOGE("get gpio resource fail\n");
		return -1;
	}

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	gpio_head = (gpio_head_t *)calloc(1, sizeof(gpio_head_t));
	if (gpio_head == NULL) {
		GPIO_ALOGE("can't alloc gpio_head mem.\n");
		return -ENOMEM;
	}
	pthread_spin_init(&gpio_head->lock, PTHREAD_PROCESS_SHARED);
	gpio_cdev->gpio_head = gpio_head;
	/* config wakeup io */
	// wakeio_intr_config(gpio_cdev->gpio_res);

	/* Start the resource manager loop */
	while (gpio_cdev->exit_flag == 0U) {
		if (gpio_cdev->qnx_dev.ctp == dispatch_block(gpio_cdev->qnx_dev.ctp)) {
			dispatch_handler(gpio_cdev->qnx_dev.ctp);
		} else {
			gpio_cdev->exit_flag = 1U;
		}
	}

	// osal_list_for_each_entry_safe(gpio_request, n, &gpio_head->gpio_requested_head, list) {
	// 	osal_list_del(&gpio_request->list);
	// 	res = gpio_request->res;
	// 	res->gpio_requested_flag[res->gpio] = 0;
	// }
	pthread_spin_destroy(&gpio_head->lock);
//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(gpio_head);
	gpio_head = NULL;

	// status = release_gpio_resource(&cdev->qnx_dev);
	// if (status) {
	// 	GPIO_ALOGE("release_gpio_resource fail\n");
	// }
	status = unregister_gpio_dev(gpio_attr);
	if (status) {
		GPIO_ALOGE("unregister_gpio_dev fail\n");
	}
//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(gpio_cdev->gpio_res);
//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(gpio_cdev);
//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(gpio_attr);
	GPIO_ALOGE("gpio driver abnormal exit\n");
	return -EXIT_FAILURE;
}

