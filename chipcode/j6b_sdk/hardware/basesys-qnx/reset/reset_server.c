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
#include <osal_log_ctx.h>

#include "reset_driver.h"
#include "hb_reset.h"

static int32_t hb_reset_server_open(resmgr_context_t *ctp,
	io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra)
{
	int ret;
	struct hb_reset_attr *attr = (struct hb_reset_attr *)handle;
	struct hb_reset_server *server = attr->reset_server;
	iofunc_ocb_t *ocb;
	/*coverity[misra_c_2012_rule_21_3_violation:SUPPRESS]##violation reason SYSSW_V_21.3_02 */
	/*coverity[misra_c_2012_rule_11_5_violation:SUPPRESS]##violation reason SYSSW_V_11.5_03 */
	ocb = (iofunc_ocb_t *)calloc(1, sizeof(iofunc_ocb_t));
	if (ocb == NULL) {
		osal_pr_err("%s can't alloc ocb mem.\n", __func__);
		return -ENOMEM;
	}

	ocb->reserved = (void *)server;
	ret = iofunc_ocb_attach(ctp, msg, ocb, &attr->attr_base, NULL);
	if (ret != 0) {
		osal_pr_err("%s iofunc_ocb_attach error.\n", __func__);
		/*coverity[misra_c_2012_rule_21_3_violation:SUPPRESS]##violation reason SYSSW_V_21.3_02 */
		free(ocb);
		return ret;
	}

	return 0;
}

static int32_t hb_reset_server_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb)
{
	return -EIO;
}

static int32_t hb_reset_server_write(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb)
{
	return -EIO;
}

static int32_t hb_reset_server_close(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
	iofunc_ocb_detach(ctp, ocb);
	/*coverity[misra_c_2012_rule_21_3_violation:SUPPRESS]##violation reason SYSSW_V_21.3_02 */
	free(ocb);

	return 0;
}

static int32_t hb_reset_server_devctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
	uint16_t d_size = 0;
	int32_t ret = 0;
	struct hb_hwctrl_reset_setting reset_setting;
	/*coverity[misra_c_2012_rule_11_5_violation:SUPPRESS]##violation reason SYSSW_V_11.5_02 */
	struct hb_reset_server *server = (struct hb_reset_server *)ocb->reserved;
	struct j6x_reset_data *data = server->data;
	int32_t cmd = msg->i.dcmd;

	if (cmd != HB_HWCTRL_RESET_CFG) {
		osal_pr_err("%s err, not support this cmd %d\n", __func__, cmd);
		return -ENOSYS;
	}

	ret = iofunc_devctl_default(ctp, msg, ocb);
	/* coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01 */
	if (ret != _RESMGR_DEFAULT) {
		osal_pr_err("<%s:%d> Fail to do devctl(%d).\n", __FUNCTION__, __LINE__, ret);
		return ret;
	}

	//osal_pr_err("%s, %d, cmd %d\n", __func__, __LINE__, cmd & 0xff);
	/* coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01 */
	/* coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01 */
	memcpy((void *)&reset_setting, (void *)_DEVCTL_DATA(msg->i), IOCPARM_LEN((size_t)msg->i.dcmd));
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
	/* coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01 */
	return(_RESMGR_PTR(ctp, &msg->o, sizeof(msg->o) + d_size));
}

//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
int main(int argc, char *argv[])
{
	int ret = -EINVAL;
	struct platform_device *pdev = NULL;
	struct hb_reset_server *reset_server;
	struct hb_reset_attr *reset_attr;
	thread_pool_attr_t pool_attr;
	thread_pool_t *tpp;
	static pthread_attr_t pthread_default_attr;

	/*coverity[misra_c_2012_rule_21_3_violation:SUPPRESS]##violation reason SYSSW_V_21.3_02 */
	/*coverity[misra_c_2012_rule_11_5_violation:SUPPRESS]##violation reason SYSSW_V_11.5_03 */
	reset_attr = (struct hb_reset_attr *)calloc(1, sizeof(struct hb_reset_attr));
	if (reset_attr == NULL) {
		osal_pr_err("<%s:%d> Fail to allocate reset_attr.\n", __FUNCTION__, __LINE__);
		return -ENOMEM;
	}
	/*coverity[misra_c_2012_rule_21_3_violation:SUPPRESS]##violation reason SYSSW_V_21.3_02 */
	/*coverity[misra_c_2012_rule_11_5_violation:SUPPRESS]##violation reason SYSSW_V_11.5_03 */
	reset_server = (struct hb_reset_server *)calloc(1, sizeof(struct hb_reset_server));
	if (reset_server == NULL) {
		osal_pr_err("<%s:%d> Fail to allocate reset_server.\n", __FUNCTION__, __LINE__);
		ret = -ENOMEM;
		/* coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02 */
		goto free_attr;
	}

	ThreadCtl(_NTO_TCTL_IO, NULL);
	reset_server->dev.dpp = dispatch_create();
	if (reset_server->dev.dpp == NULL) {
		osal_pr_err("<%s:%d> Fail to dispatch handle.\n", __FUNCTION__, __LINE__);
		ret = -EINVAL;
		/* coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02 */
		goto free_server;
	}

	memset(&reset_server->dev.resmgr_attr, 0x00, sizeof(reset_server->dev.resmgr_attr));
	reset_server->dev.resmgr_attr.nparts_max = 1;
	reset_server->dev.resmgr_attr.msg_max_size = 2048;

	iofunc_func_init((int)_RESMGR_CONNECT_NFUNCS, &reset_server->dev.connect_funcs,
					(uint32_t)_RESMGR_IO_NFUNCS, &reset_server->dev.io_funcs);
	reset_server->dev.connect_funcs.open = hb_reset_server_open;
	reset_server->dev.io_funcs.devctl = hb_reset_server_devctl;
	reset_server->dev.io_funcs.read = hb_reset_server_read;
	reset_server->dev.io_funcs.write = hb_reset_server_write;
	reset_server->dev.io_funcs.close_ocb = hb_reset_server_close;

	iofunc_attr_init(&reset_server->dev.attr_base, (uint32_t)S_IFNAM | 0666U, NULL, 0);
	reset_server->dev.attr_base.nbytes = 2048;
	reset_server->dev.run_in_irq = false;

	reset_attr->reset_server = reset_server;
	reset_server->dev.id = resmgr_attach(reset_server->dev.dpp, &reset_server->dev.resmgr_attr,
				"/dev/hb_reset", _FTYPE_ANY, 0,
				&reset_server->dev.connect_funcs,
				&reset_server->dev.io_funcs, (struct _iofunc_attr *)reset_attr);
	if (reset_server->dev.id < 0) {
		osal_pr_err("<%s:%d> Fail to attach resmgr.\n", __FUNCTION__, __LINE__);
		ret = -EINVAL;
		/* coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02 */
		goto destory_dispatch;
	}

	memset(&pool_attr, 0, sizeof pool_attr);
	pool_attr.handle = reset_server->dev.dpp;
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS]##violation reason SYSSW_V_11.1_01
	pool_attr.context_alloc = (void *) dispatch_context_alloc;
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS]##violation reason SYSSW_V_11.1_01
	pool_attr.block_func = (void *) dispatch_block;
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS]##violation reason SYSSW_V_11.1_01
	pool_attr.unblock_func = (void *) dispatch_unblock;
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS]##violation reason SYSSW_V_11.1_01
	pool_attr.handler_func = (void *) dispatch_handler;
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS]##violation reason SYSSW_V_11.1_01
	pool_attr.context_free = (void *) dispatch_context_free;
	pool_attr.lo_water = 2;
	pool_attr.hi_water = 4;
	pool_attr.increment = 1;
	pool_attr.maximum = 50;
	pool_attr.tid_name = "hb_reset_thread_pool";
	pool_attr.attr = &pthread_default_attr;
	ret = pthread_attr_init(pool_attr.attr);
	if (ret != 0) {
		osal_pr_err("<%s:%d> Fail to init pthread attr.\n", __FUNCTION__, __LINE__);
		/* coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02 */
		goto resmgr_detach;
	}
	pthread_attr_setstacksize(pool_attr.attr, 32 * 1024);

	if((tpp = thread_pool_create(&pool_attr, POOL_FLAG_EXIT_SELF)) == NULL) {
		osal_pr_err("<%s:%d> Fail to initialize thread pool.\n", __FUNCTION__, __LINE__);
		ret = -EINVAL;
		/* coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02 */
		goto resmgr_detach;
	}

	pdev = qnx_drv_register_device("j6x_reset_f", "hobot,j6x-reset", j6x_reset_probe);
	if (NULL == pdev) {
		osal_pr_err("Can not find reset node\n");
		ret = -EINVAL;
		/* coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02 */
		goto thread_destroy;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS]##violation reason SYSSW_V_11.5_01
	reset_server->data = (struct j6x_reset_data *)platform_get_drvdata(pdev);

	//osal_pr_err("<%s:%d> Success to initialize hb reset server.\n", __FUNCTION__, __LINE__);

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
	/*coverity[misra_c_2012_rule_21_3_violation:SUPPRESS]##violation reason SYSSW_V_21.3_02 */
	free(reset_server);
free_attr:
	/*coverity[misra_c_2012_rule_21_3_violation:SUPPRESS]##violation reason SYSSW_V_21.3_02 */
	free(reset_attr);
	return ret;
}
