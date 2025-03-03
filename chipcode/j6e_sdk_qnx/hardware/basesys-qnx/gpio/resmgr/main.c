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

struct gpio_attr;
#define IOFUNC_ATTR_T struct gpio_attr

#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include "./gpio_resmgr.h"
#include "./gpio_interface.h"
#include "osal_log_ctx.h"
#include "osal.h"

static gpio_res_t *form_num_to_res(uint32_t gpio_num, uint32_t *gpio)
{
	osal_list_head_t *pos, *pos_n;
	gpio_res_t *gpio_res;
	int num = 512 - gpio_num;

	osal_list_for_each_safe_reverse(pos, pos_n, &g_gpio_list) {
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

	if (ocb == NULL) {
		GPIO_ALOGE("ocb NULL pointer\n");
		status = -EFAULT;
		goto exit;
	}
	gpio_file = (gpio_file_t *)ocb->reserved;
	if (gpio_file == NULL) {
		GPIO_ALOGE("gpio_cdev NULL pointer\n");
		status = -EFAULT;
		goto exit;
	}
	gpio_head = (gpio_head_t *)gpio_file->cdev->gpio_head;
	if ((gpio_head == NULL)) {
		GPIO_ALOGE("gpio_head or gpio_res NULL pointer\n");
		status = -EFAULT;
		goto exit;
	}
	gpio_head->gpio_requested_head = &gpio_file->list_h;
	status = iofunc_devctl_default(ctp, msg, ocb);
	if (status != _RESMGR_DEFAULT) {
		GPIO_ALOGE("error, status: %d\n", status);
		return status;
	}
	dcmd = msg->i.dcmd;
	packet = (gpio_packet_t*)_DEVCTL_DATA(msg->i);

	gpio_res = form_num_to_res(packet->gpio, &ngpio);
	if (gpio_res == NULL) {
		GPIO_ALOGE("gpio_res NULL pointer\n");
		status = -ENOSYS;
		goto exit;
	}
	gpio_ops = gpio_res->ops;
	if (gpio_ops == NULL)
		return -EFAULT;
	switch (dcmd) {
		case DCMD_GPIO_GET_DIRECTION:
			if (gpio_ops->get_direction != NULL)
				status = gpio_ops->get_direction(gpio_res, ngpio);
			break;
		case DCMD_GPIO_GET_VALUE:
			if (gpio_ops->get_value != NULL)
				status = gpio_ops->get_value(gpio_res, ngpio);
			break;
		case DCMD_GPIO_SET_VALUE:
			if (gpio_ops->set_value != NULL)
				status = gpio_ops->set_value(gpio_res, ngpio, packet->val);
			break;
		case DCMD_GPIO_DIRECTION_IN:
			if (gpio_ops->direction_input != NULL)
				status = gpio_ops->direction_input(gpio_res, ngpio);
			break;
		case DCMD_GPIO_DIRECTION_OUT:
			if (gpio_ops->direction_output != NULL)
				status = gpio_ops->direction_output(gpio_res, ngpio, packet->val);
			break;
		case DCMD_GPIO_INTR_TRIGGER_MODE_CFG:
			if (gpio_ops->intr_trigger_mode_cfg != NULL)
				status = gpio_ops->intr_trigger_mode_cfg(gpio_res, ngpio, packet->val);
			break;
		case DCMD_GPIO_INTR_ENABLE:
			if (gpio_ops->intr_enable != NULL)
				status = gpio_ops->intr_enable(gpio_res, ngpio, packet->val);
			break;
		case DCMD_GPIO_INTRNUM_GET:
			if (gpio_ops->intrnum_get != NULL)
				status = gpio_ops->intrnum_get(gpio_res, packet->gpio);
			break;
		case DCMD_GPIO_REQUEST:
			status = j6_gpio_request(gpio_res, ngpio, (void *)gpio_head);
			break;
		case DCMD_GPIO_FREE:
			status = j6_gpio_free(gpio_res, ngpio, (void *)gpio_head);
			break;
		case DCMD_GPIO_CLEAR_INTR:
			status = j6_gpio_intr_clear(gpio_res, ngpio);
			break;
		case DCMD_GPIO_IRQ_STATUS:
			status = j6_gpio_irq_status(gpio_res, ngpio);
			break;
		case DCMD_GPIO_ATTACH:
			status = j6_attach_connect(gpio_res, ngpio, packet->gpio);
			break;
		default:
			status = -ENOSYS;
	}
exit:
	nbytes = msg->i.nbytes;
	memset(&msg->o, 0, sizeof(msg->o));
	msg->o.nbytes = nbytes;
	msg->o.ret_val = status;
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
			case 'V':
				j6_gpio_cdev->qnx_dev.version = strtoul(optarg, NULL, 0);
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

static int32_t gpio_close_ocb(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{

	gpio_requested_t *gpio_request, *n;
	gpio_file_t *gpio_file = (gpio_file_t *)ocb->reserved;
	osal_list_head_t *gpio_requested_head;
	gpio_res_t *res ;
	if (ocb->reserved == NULL)
		return 0;
	gpio_requested_head = &gpio_file->list_h;

	osal_list_for_each_entry_safe(gpio_request, n, gpio_requested_head, list) {
		res = gpio_request->res;
		res->gpio_requested_flag[gpio_request->gpio] = 0;
		if (res->gpio_coid[gpio_request->gpio] != 0) {
			res->ops->intr_enable(res, gpio_request->gpio, INTR_DISABLE);
			name_close(res->gpio_coid[gpio_request->gpio]);
		}
		osal_list_del(&gpio_request->list);
	}
	iofunc_ocb_detach(ctp, ocb);
	free(ocb);
	return 0;
}

static int32_t gpio_open(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra)
{
	iofunc_ocb_t *ocb;
	int32_t ret;
	gpio_cdev_t *gpio_cdev = ((struct gpio_attr *)handle)->cdev;

	gpio_file_t *gpio_file;
	ThreadCtl(_NTO_TCTL_IO_PRIV, 0);
	ocb = (iofunc_ocb_t *)calloc(1, sizeof(iofunc_ocb_t));
	if (ocb == NULL) {
		GPIO_ALOGE("can't alloc ocb mem.\n");
		return -ENOMEM;
	}

	gpio_file = osal_kzalloc(sizeof(gpio_file_t), OSAL_KMALLOC_KERNEL);
	if (gpio_file == NULL) {
		GPIO_ALOGE("can't alloc gpio_file mem.\n");
		return -ENOMEM;
	}
	gpio_file->cdev = gpio_cdev;
	osal_list_head_init(&gpio_file->list_h);

	ocb->reserved = (void *)gpio_file;
	ret = iofunc_ocb_attach(ctp, msg, ocb, &gpio_cdev->qnx_dev.hdr, NULL);
	if (ret != 0) {
		GPIO_ALOGE("iofunc_ocb_attach error.\n");
		free(ocb);

		return ret;
	}
	return 0;
}


int main(int argc, char *argv[])
{
	int32_t status;
	struct gpio_attr *gpio_attr = NULL;
	gpio_cdev_t *cdev = NULL;

	gpio_head_t *gpio_head;
	gpio_attr = (struct gpio_attr *)calloc(1, sizeof(struct gpio_attr));/*PRQA S ALL*/
	if (gpio_attr == NULL) {
		GPIO_ALOGE("gpio attr malloc failed!\n");/*PRQA S ALL*/
		return -1;
	}

	cdev = (gpio_cdev_t*)malloc(sizeof(gpio_cdev_t));
	if (cdev == NULL) {
		free(gpio_attr);
		GPIO_ALOGE("gpio cdev malloc failed!\n");
		return -1;
	}
	memset(cdev, 0, sizeof(gpio_cdev_t));
	cdev->exit_flag = false;

	status = get_gpio_resource(cdev, argc, argv);
	if (status) {
		free(cdev->gpio_res);
		free(cdev);
		free(gpio_attr);
		GPIO_ALOGE("get gpio resource fail\n");
		return -1;
	}
	/*
	 * Intialize the connect functions and I/O functions tables to
	 * their defaults and then override the defaults with the
	 * functions that we are providing.
	 */
	iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &cdev->qnx_dev.co_funcs,
		_RESMGR_IO_NFUNCS, &cdev->qnx_dev.io_funcs);

	/* use our own devctl */
	cdev->qnx_dev.co_funcs.open = gpio_open;
	cdev->qnx_dev.io_funcs.devctl = gpio_devctl;
	cdev->qnx_dev.io_funcs.close_ocb = gpio_close_ocb;
	cdev->qnx_dev.name ="gpio";
	gpio_attr->cdev = cdev;
	status = register_gpio_dev(gpio_attr);
	if (status) {
		free(cdev->gpio_res);
		free(cdev);
		free(gpio_attr);
		GPIO_ALOGE("get gpio resource fail\n");
		return -1;
	}

	gpio_head = (gpio_head_t *)calloc(1, sizeof(gpio_head_t));
	if (gpio_head == NULL) {
		GPIO_ALOGE("can't alloc gpio_head mem.\n");
		return -ENOMEM;
	}
	pthread_spin_init(&gpio_head->lock, PTHREAD_PROCESS_SHARED);
	cdev->gpio_head = gpio_head;
	/* config wakeup io */
	// wakeio_intr_config(cdev->gpio_res);

	/* Start the resource manager loop */
	while (!cdev->exit_flag) {
		if (cdev->qnx_dev.ctp == dispatch_block(cdev->qnx_dev.ctp)) {
			dispatch_handler(cdev->qnx_dev.ctp);
		} else {
			cdev->exit_flag = true;
		}
	}

	// osal_list_for_each_entry_safe(gpio_request, n, &gpio_head->gpio_requested_head, list) {
	// 	osal_list_del(&gpio_request->list);
	// 	res = gpio_request->res;
	// 	res->gpio_requested_flag[res->gpio] = 0;
	// }
	pthread_spin_destroy(&gpio_head->lock);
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
	free(cdev->gpio_res);
	free(cdev);
	free(gpio_attr);
	GPIO_ALOGE("gpio driver abnormal exit\n");
	return -EXIT_FAILURE;
}

