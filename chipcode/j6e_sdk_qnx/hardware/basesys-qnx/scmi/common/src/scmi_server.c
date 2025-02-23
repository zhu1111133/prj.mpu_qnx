#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <poll.h>
#include <unistd.h>
#include <devctl.h>
#include <string.h>
#include <osal_log_ctx.h>
#include <osal.h>

#include "hb_hwctrl_ioctl.h"
#include "../include/scmi_common.h"
#include "../include/hb_scmi.h"
#include "../scmi_inter.h"

static int32_t hb_scmi_server_open(resmgr_context_t *ctp,
	io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra)
{
	int ret;
	struct hb_scmi_attr *attr = (struct hb_scmi_attr *)handle;
	struct hb_scmi_server *server = attr->scmi_server;
	iofunc_ocb_t *ocb;

	ocb = (iofunc_ocb_t *)calloc(1, sizeof(iofunc_ocb_t));
	if (ocb == NULL) {
		osal_pr_err("%s can't alloc ocb mem.\n", __func__);
		return -ENOMEM;
	}

	ocb->reserved = (void *)server;
	ret = iofunc_ocb_attach(ctp, msg, ocb, &attr->attr_base, NULL);
	if (ret != 0) {
		osal_pr_err("%s iofunc_ocb_attach error.\n", __func__);
		free(ocb);
		return ret;
	}

	return 0;
}

int32_t hb_scmi_server_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb)
{
	return -EIO;
}

int32_t hb_scmi_server_write(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb)
{
	return -EIO;
}

int32_t hb_scmi_server_close(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
	iofunc_ocb_detach(ctp, ocb);
	free(ocb);

	return 0;
}

int32_t hb_scmi_server_devctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
	uint16_t d_size = 0;
	int32_t ret = 0, proto_id;
	struct scmi_protocol *scmi_proto;
	struct hb_scmi_server *server = (struct hb_scmi_server *)ocb->reserved;
	struct scmi_drv *scmi_drv = server->scmi_drv;
	int32_t cmd = msg->i.dcmd;

	ret = iofunc_devctl_default(ctp, msg, ocb);
	if (ret != _RESMGR_DEFAULT) {
		osal_pr_err("<%s:%d> Fail to do devctl(%d).\n", __FUNCTION__, __LINE__, ret);
		return ret;
	}

	switch (cmd) {
		case HB_HWCTRL_CLOCK_CFG: {
			struct hb_hwctrl_clk_setting clk_setting;

			memcpy(&clk_setting, _DEVCTL_DATA(msg->i), IOCPARM_LEN(msg->i.dcmd));

			proto_id = SCMI_PROTOCOL_CLOCK - SCMI_PROTOCOL_BASE;
			scmi_proto = &scmi_drv->proto[proto_id];
			ret = scmi_proto_clock_handle(scmi_proto, &clk_setting);

			memcpy(_DEVCTL_DATA(msg->i), &clk_setting, IOCPARM_LEN(msg->i.dcmd));
			d_size = sizeof(clk_setting);
			break;
		}
		case HB_HWCTRL_RESET_CFG: {
			struct hb_hwctrl_reset_setting reset_setting;

			memcpy(&reset_setting, _DEVCTL_DATA(msg->i), IOCPARM_LEN(msg->i.dcmd));

			proto_id = SCMI_PROTOCOL_RESET - SCMI_PROTOCOL_BASE;
			scmi_proto = &scmi_drv->proto[proto_id];
			ret = scmi_proto_reset_handle(scmi_proto, &reset_setting);

			memcpy(_DEVCTL_DATA(msg->i), &reset_setting, IOCPARM_LEN(msg->i.dcmd));
			d_size = sizeof(reset_setting);
			break;
		}
		case HB_HWCTRL_PD_CFG: {
			struct hb_hwctrl_pd_setting pd_setting;

			memcpy(&pd_setting, _DEVCTL_DATA(msg->i), IOCPARM_LEN(msg->i.dcmd));

			proto_id = SCMI_PROTOCOL_POWER - SCMI_PROTOCOL_BASE;
			scmi_proto = &scmi_drv->proto[proto_id];
			ret = scmi_proto_pd_handle(scmi_proto, &pd_setting);

			memcpy(_DEVCTL_DATA(msg->i), &pd_setting, IOCPARM_LEN(msg->i.dcmd));
			d_size = sizeof(pd_setting);
			break;
		}
		case HB_HWCTRL_PERF_CFG: {
			struct hb_hwctrl_perf_setting perf_setting;
			struct hb_hwctrl_perf_setting *data = NULL;

			//coverity[overrun:SUPPRESS]
			data = (struct hb_hwctrl_perf_setting *)_DEVCTL_DATA(msg->i);

			memcpy(&perf_setting, data, IOCPARM_LEN(msg->i.dcmd));

			proto_id = SCMI_PROTOCOL_PERF - SCMI_PROTOCOL_BASE;
			scmi_proto = &scmi_drv->proto[proto_id];
			ret = scmi_proto_perf_handle(scmi_proto, &perf_setting);

			memcpy(data, &perf_setting, IOCPARM_LEN(msg->i.dcmd));
			d_size = sizeof(perf_setting);
			break;
		}
		case HB_HWCTRL_SENSOR_CFG: {
			struct hb_hwctrl_sensor_setting sensor_setting;
			struct hb_hwctrl_sensor_setting *data = NULL;

			//coverity[overrun:SUPPRESS]
			data = (struct hb_hwctrl_sensor_setting *)_DEVCTL_DATA(msg->i);

			memcpy(&sensor_setting, data, IOCPARM_LEN(msg->i.dcmd));

			proto_id = SCMI_PROTOCOL_SENSOR - SCMI_PROTOCOL_BASE;
			scmi_proto = &scmi_drv->proto[proto_id];
			ret = scmi_proto_sensor_handle(scmi_proto, &sensor_setting);

			memcpy(data, &sensor_setting, IOCPARM_LEN(msg->i.dcmd));
			d_size = sizeof(sensor_setting);
			break;
		}
		default:
			ret = -ENOEXEC;
			d_size = 0;
			break;
	}

	memset(&msg->o, 0, sizeof(msg->o));
	msg->o.ret_val = ret;
	msg->o.nbytes = d_size;

	return(_RESMGR_PTR(ctp, &msg->o, sizeof(msg->o) + d_size));
}

int scmi_server_init(const char *dev_name, const char *compatible, scmi_setup_callback callback)
{
	int ret = 0;
	struct platform_device *pdev;
	struct hb_scmi_server *scmi_server;
	struct hb_scmi_attr *scmi_attr;
	thread_pool_attr_t pool_attr;
	thread_pool_t *tpp;

	scmi_attr = (struct hb_scmi_attr *)calloc(1, sizeof(struct hb_scmi_attr));
	if (scmi_attr == NULL) {
		osal_pr_err("<%s:%d> Fail to allocate mem_attr.\n", __FUNCTION__, __LINE__);
		return -ENOMEM;
	}

	scmi_server = (struct hb_scmi_server *)calloc(1, sizeof(struct hb_scmi_server));
	if (scmi_server == NULL) {
		osal_pr_err("<%s:%d> Fail to allocate mem_server.\n", __FUNCTION__, __LINE__);
		ret = -ENOMEM;
		goto free_attr;
	}

	ThreadCtl(_NTO_TCTL_IO, 0);
	scmi_server->dev.dpp = dispatch_create();
	if (scmi_server->dev.dpp == NULL) {
		osal_pr_err("<%s:%d> Fail to dispatch handle.\n", __FUNCTION__, __LINE__);
		ret = -EINVAL;
		goto free_server;
	}

	memset(&scmi_server->dev.resmgr_attr, 0x00, sizeof(scmi_server->dev.resmgr_attr));
	scmi_server->dev.resmgr_attr.nparts_max = 1;
	scmi_server->dev.resmgr_attr.msg_max_size = 2048;

	iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &scmi_server->dev.connect_funcs,
					_RESMGR_IO_NFUNCS, &scmi_server->dev.io_funcs);
	scmi_server->dev.connect_funcs.open = hb_scmi_server_open;
	scmi_server->dev.io_funcs.devctl = hb_scmi_server_devctl;
	scmi_server->dev.io_funcs.read = hb_scmi_server_read;
	scmi_server->dev.io_funcs.write = hb_scmi_server_write;
	scmi_server->dev.io_funcs.close_ocb = hb_scmi_server_close;

	iofunc_attr_init(&scmi_server->dev.attr_base, S_IFNAM | 0666, 0, 0);
	scmi_server->dev.attr_base.nbytes = 2048;
	scmi_server->dev.run_in_irq = false;

	scmi_attr->scmi_server = scmi_server;
	scmi_server->dev.id = resmgr_attach(scmi_server->dev.dpp, &scmi_server->dev.resmgr_attr,
				dev_name, _FTYPE_ANY, 0,
				&scmi_server->dev.connect_funcs, &scmi_server->dev.io_funcs, (struct _iofunc_attr *)scmi_attr);
	if (scmi_server->dev.id < 0) {
		osal_pr_err("<%s:%d> Fail to attach resmgr.\n", __FUNCTION__, __LINE__);
		ret = -EINVAL;
		goto destory_dispatch;
	}

	memset(&pool_attr, 0, sizeof pool_attr);
	pool_attr.handle = scmi_server->dev.dpp;
	pool_attr.context_alloc = (void *) dispatch_context_alloc;
	pool_attr.block_func = (void *) dispatch_block;
	pool_attr.unblock_func = (void *) dispatch_unblock;
	pool_attr.handler_func = (void *) dispatch_handler;
	pool_attr.context_free = (void *) dispatch_context_free;
	pool_attr.lo_water = 2;
	pool_attr.hi_water = 4;
	pool_attr.increment = 1;
	pool_attr.maximum = 50;
	pool_attr.tid_name = "hb_scmi_thread_pool";

	if((tpp = thread_pool_create(&pool_attr, POOL_FLAG_EXIT_SELF)) == NULL) {
		osal_pr_err("<%s:%d> Fail to initialize thread pool.\n", __FUNCTION__, __LINE__);
		ret = -EINVAL;
		goto resmgr_detach;
	}

	pdev = qnx_drv_register_device(NULL, compatible, scmi_drv_init);
	if (!pdev) {
		osal_pr_err("Can not find scmi node\n");
		goto thread_destroy;
	}

	scmi_server->scmi_drv = platform_get_drvdata(pdev);

	if (callback)
		callback(scmi_server);

	osal_pr_info("<%s:%d> Success to initialize hb scmi server.\n", __FUNCTION__, __LINE__);

	/* Never returns */
	thread_pool_start(tpp);

	return 0;

thread_destroy:
	thread_pool_destroy(tpp);
resmgr_detach:
	resmgr_detach(scmi_server->dev.dpp, scmi_server->dev.id, 0);
destory_dispatch:
	dispatch_destroy(scmi_server->dev.dpp);
free_server:
	free(scmi_server);
free_attr:
	free(scmi_attr);
	return ret;
}