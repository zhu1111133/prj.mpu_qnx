#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <poll.h>
#include <unistd.h>
#include <devctl.h>
#include <string.h>
#include <stdint.h>
#include <sys/ioctl.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include <hb_hwctrl_ioctl.h>
#include <osal.h>

#include "reset_driver.h"
#include "hb_reset.h"

static int32_t hb_reset_server_open(resmgr_context_t *ctp,
	io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra)
{
	int ret;
	struct hb_reset_attr *attr = (struct hb_reset_attr *)handle;
	struct hb_reset_server *server = attr->reset_server;
	iofunc_ocb_t *ocb;

	ocb = (iofunc_ocb_t *)calloc(1, sizeof(iofunc_ocb_t));
	if (ocb == NULL) {
		printf("%s can't alloc ocb mem.\n", __func__);
		return -ENOMEM;
	}

	ocb->reserved = (void *)server;
	ret = iofunc_ocb_attach(ctp, msg, ocb, &attr->attr_base, NULL);
	if (ret != 0) {
		printf("%s iofunc_ocb_attach error.\n", __func__);
		free(ocb);
		return ret;
	}

	return 0;
}

int32_t hb_reset_server_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb)
{
	return -EIO;
}

int32_t hb_reset_server_write(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb)
{
	return -EIO;
}

int32_t hb_reset_server_close(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
	iofunc_ocb_detach(ctp, ocb);
	free(ocb);

	return 0;
}

int32_t hb_reset_server_devctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
	uint16_t d_size = 0;
	int32_t ret = 0;
	struct hb_hwctrl_reset_setting reset_setting;
	struct hb_reset_server *server = (struct hb_reset_server *)ocb->reserved;
	struct j6x_reset_data *data = server->data;
	int32_t cmd = msg->i.dcmd;

	if (cmd != HB_HWCTRL_RESET_CFG) {
		printf("%s err, not support this cmd %d\n", __func__, cmd);
		return -ENOSYS;
	}

	ret = iofunc_devctl_default(ctp, msg, ocb);
	if (ret != _RESMGR_DEFAULT) {
		printf("<%s:%d> Fail to do devctl(%d).\n", __FUNCTION__, __LINE__, ret);
		return ret;
	}

	//printf("%s, %d, cmd %d\n", __func__, __LINE__, cmd & 0xff);

	memcpy(&reset_setting, _DEVCTL_DATA(msg->i), IOCPARM_LEN(msg->i.dcmd));
	switch (reset_setting.cmd) {
		case HB_HWCTRL_RESET_CMD_RESET:
			ret = j6x_reset_reset(data, reset_setting.id);
			break;
		case HB_HWCTRL_RESET_CMD_ASSERT:
			ret = j6x_reset_assert(data, reset_setting.id);
			break;
		case HB_HWCTRL_RESET_CMD_DEASSERT:
			ret = j6x_reset_deassert(data, reset_setting.id);
			break;
		default:
			return -ENOSYS;
	}

	memset(&msg->o, 0, sizeof(msg->o));
	msg->o.ret_val = ret;
	msg->o.nbytes = d_size;

	return(_RESMGR_PTR(ctp, &msg->o, sizeof(msg->o) + d_size));
}

int main(int argc, char *argv[])
{
	int ret;
	struct platform_device *pdev = NULL;
	struct hb_reset_server *reset_server;
	struct hb_reset_attr *reset_attr;
	thread_pool_attr_t pool_attr;
	thread_pool_t *tpp;

	reset_attr = (struct hb_reset_attr *)calloc(1, sizeof(struct hb_reset_attr));
	if (reset_attr == NULL) {
		printf("<%s:%d> Fail to allocate reset_attr.\n", __FUNCTION__, __LINE__);
		return -ENOMEM;
	}

	reset_server = (struct hb_reset_server *)calloc(1, sizeof(struct hb_reset_server));
	if (reset_server == NULL) {
		printf("<%s:%d> Fail to allocate reset_server.\n", __FUNCTION__, __LINE__);
		ret = -ENOMEM;
		goto free_attr;
	}

	ThreadCtl(_NTO_TCTL_IO, 0);
	reset_server->dev.dpp = dispatch_create();
	if (reset_server->dev.dpp == NULL) {
		printf("<%s:%d> Fail to dispatch handle.\n", __FUNCTION__, __LINE__);
		ret = -EINVAL;
		goto free_server;
	}

	memset(&reset_server->dev.resmgr_attr, 0x00, sizeof(reset_server->dev.resmgr_attr));
	reset_server->dev.resmgr_attr.nparts_max = 1;
	reset_server->dev.resmgr_attr.msg_max_size = 2048;

	iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &reset_server->dev.connect_funcs,
					_RESMGR_IO_NFUNCS, &reset_server->dev.io_funcs);
	reset_server->dev.connect_funcs.open = hb_reset_server_open;
	reset_server->dev.io_funcs.devctl = hb_reset_server_devctl;
	reset_server->dev.io_funcs.read = hb_reset_server_read;
	reset_server->dev.io_funcs.write = hb_reset_server_write;
	reset_server->dev.io_funcs.close_ocb = hb_reset_server_close;

	iofunc_attr_init(&reset_server->dev.attr_base, S_IFNAM | 0666, 0, 0);
	reset_server->dev.attr_base.nbytes = 2048;
	reset_server->dev.run_in_irq = false;

	reset_attr->reset_server = reset_server;
	reset_server->dev.id = resmgr_attach(reset_server->dev.dpp, &reset_server->dev.resmgr_attr,
				"/dev/hb_reset", _FTYPE_ANY, 0,
				&reset_server->dev.connect_funcs,
				&reset_server->dev.io_funcs, (struct _iofunc_attr *)reset_attr);
	if (reset_server->dev.id < 0) {
		printf("<%s:%d> Fail to attach resmgr.\n", __FUNCTION__, __LINE__);
		ret = -EINVAL;
		goto destory_dispatch;
	}

	memset(&pool_attr, 0, sizeof pool_attr);
	pool_attr.handle = reset_server->dev.dpp;
	pool_attr.context_alloc = (void *) dispatch_context_alloc;
	pool_attr.block_func = (void *) dispatch_block;
	pool_attr.unblock_func = (void *) dispatch_unblock;
	pool_attr.handler_func = (void *) dispatch_handler;
	pool_attr.context_free = (void *) dispatch_context_free;
	pool_attr.lo_water = 2;
	pool_attr.hi_water = 4;
	pool_attr.increment = 1;
	pool_attr.maximum = 50;
	pool_attr.tid_name = "hb_reset_thread_pool";

	if((tpp = thread_pool_create(&pool_attr, POOL_FLAG_EXIT_SELF)) == NULL) {
		printf("<%s:%d> Fail to initialize thread pool.\n", __FUNCTION__, __LINE__);
		return -EINVAL;
		goto resmgr_detach;
	}

	pdev = qnx_drv_register_device("j6x_reset_f", "hobot,j6x-reset", j6x_reset_probe);
	if (NULL == pdev) {
		printf("Can not find reset node\n");
		goto thread_destroy;
	}
	reset_server->data = platform_get_drvdata(pdev);

	//printf("<%s:%d> Success to initialize hb reset server.\n", __FUNCTION__, __LINE__);

	/* Never returns */
	thread_pool_start(tpp);

	return 0;

thread_destroy:
	thread_pool_destroy(tpp);
resmgr_detach:
	resmgr_detach(reset_server->dev.dpp, reset_server->dev.id, 0);
destory_dispatch:
	dispatch_destroy(reset_server->dev.dpp);
free_server:
	free(reset_server);
free_attr:
	free(reset_attr);
	return ret;
}
