/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/

/**
 * @file ipc_os.c
 *
 * @NO{S17E09C06U}
 * @ASIL{B}
 */
#if defined(IPC_LINUX_KERNEL)
#include <linux/ioport.h>
#include <linux/io.h>
#include <linux/interrupt.h>
#include <linux/of_irq.h>
#include <linux/of_address.h>
#include <linux/version.h>
#include <linux/platform_device.h>
#include <linux/mailbox_client.h>
#include <linux/mailbox_controller.h>
#include <linux/mutex.h>
#include <linux/spinlock.h>

#include "mbox_platform.h"
#include "osal.h"
#include "ipc_shm.h"
#elif defined(IPC_XOS)
#include <stdlib.h>
#include "osal_mutex.h"
#include "osal_alloc.h"
#elif defined(IPC_FREERTOS)
#include <stdlib.h>
#include "osal_lantin.h"
#include "bpu_ipc.h"
#elif defined(IPC_UBOOT)
#include <common.h>
#include <dm.h>
#include <mailbox.h>
#include <malloc.h>
#include <asm/io.h>
#include <dm/device-internal.h>
#include <dm/device.h>
#include <dm/uclass-internal.h>
#include <asm/global_data.h>
#include <fdt_support.h>
#elif defined(__QNX__)
#include <osal.h>
#include <of_fdt.h>
#include <mbox_os.h>
#include "mbox_platform.h"
#include "hb_powman.h"
#endif

#include "ipc_os.h"

#define NODE_NAME_MAX_LEN	(32)
#define DEFAULT_TIMEOUT		(1)
#define NUM_DATA		(7)/**< data number*/
#define DEFAULT_POOL_NUM	(1)/**< pool number*/
#if defined(__QNX__)
#define ioremap_wc		osal_iomap
#endif

/**
 * @struct ipc_priv_dev_data
 * Define the descriptor of IPC shm parameters
 * @NO{S17E09C06}
 */
struct ipc_priv_dev_data {
	int32_t instance;/**< instance id*/
	struct ipc_instance_cfg ipc_shm_info;/**< ipc instance information*/
	struct ipc_instance_info def_shm_info;/**< ipc dts information*/
	int32_t state;/**< state to indicate whether instance is initialized*/
#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
	struct device *dev;/**< deivce pointer*/
	struct mbox_client mclient;/**< mailbox client data*/
	struct mbox_chan *mchan;/**< mailbox channel pointer*/
	osal_spinlock_t notify_spin_lock;/**< notify spin lock*/
	uint8_t *ctrldump;/**< ctrl share memory dump*/
#elif defined(IPC_XOS) || defined(IPC_FREERTOS)
	struct ipc_platform_device *pdev;/**<ipc device*/
	uint8_t ipcm_id;/**<ipcm id*/
	uint8_t chan_id;/**<channel id*/
#elif defined(IPC_UBOOT)
	struct mbox_chan mchan;/**< mailbox channel pointer*/
	struct udevice *pdev;/**<uboot ipc device*/
#endif
#if defined(IPC_LINUX_KERNEL) || defined(IPC_XOS) || defined(IPC_FREERTOS) || defined(__QNX__)
	uint32_t sync_flag;/**< sync flag*/
	uint32_t spin_flag;/**< spin wait flag*/
	osal_mutex_t notify_mutex_lock;/**< notify mutex lock*/
#endif
	int32_t (*rx_cb)(int32_t instance, int32_t budget);/**< upper layer Rx callback function*/
#if defined(__QNX__)
	struct hb_powman *powman;
#endif
};

/**
 * @struct ipc_priv_dev_data
 * Define the global instance pointer of private data
 * @NO{S17E09C06}
 */
static struct ipc_priv_dev_data* g_ipc_local_inst[INS_ENABLE_NUM];/**< private data pointer of per instance*/


#if defined(__QNX__)
static int32_t hb_ipc_suspend(struct device *dev);
static int32_t hb_ipc_resume(struct device *dev);
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct hb_powman_pm_ops ipc_pm_ops = {
	.suspend = hb_ipc_suspend,
	.resume = hb_ipc_resume,
};
#endif

#if defined(__QNX__)
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
bool is_instance_enabled(int32_t instance)
{
	if ((instance >= INS_ENABLE_NUM) || (instance < 0 )) {
		return false;
	}

	if (g_ipc_local_inst[instance] != NULL) {
		return true;
	}

	return false;
}
#endif

#if defined(IPC_LINUX_KERNEL) ||defined(IPC_XOS) || defined(IPC_FREERTOS) || defined(__QNX__)
/* sotfirq routine for deferred interrupt handling */
static void ipc_shm_softirq(int32_t arg)
{
	unsigned long budget = IPC_SOFTIRQ_BUDGET;
	int32_t instance = arg;
	struct ipc_priv_dev_data *priv_ipc_data;

	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	priv_ipc_data = g_ipc_local_inst[instance];
	if (priv_ipc_data == NULL || priv_ipc_data->state != IPC_SHM_INSTANCE_ENABLED) {
		ipc_warn("instance %d is offline.\n", instance);
		return;
	}

	(void)priv_ipc_data->rx_cb(instance, budget);
}

#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
static void ipc_os_handler(struct mbox_client *cl, void *mssg)
#elif defined(IPC_XOS) || defined(IPC_FREERTOS)
static void ipc_os_handler(void *cb_arg, uint8_t ipcm_id,
				uint8_t chan_id, void *data)
#endif
{
	int32_t *inst_ptr;
#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct ipc_priv_dev_data *ipc_dev = dev_get_drvdata(cl->dev);

	inst_ptr = &ipc_dev->instance;
#elif defined(IPC_XOS) || defined(IPC_FREERTOS)
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	inst_ptr = (int32_t*)cb_arg;
	(void)ipcm_id;
	(void)chan_id;
	(void)data;
#endif
#if defined(IPC_FREERTOS)
	if (bpu_ipc_check_update(EXT_CPU_INS, data, NUM_DATA) > 0) {
		return;
	}
#endif
	ipc_shm_softirq(*inst_ptr);
}
#endif

/**
 * @ASIL{B}
 * @brief open mailbox
 *
 * @param[in] instance: instance id
 *
 * @retval "0": success
 * @retval "!0": error code
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t ipc_os_mbox_open(struct ipc_priv_dev_data *data)
{
	int32_t ret;
#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
	struct mbox_client *pmclient = &data->mclient;
	struct mbox_chan *mchan;
	uint32_t sync_flag = (uint32_t)data->ipc_shm_info.trans_flags & (uint32_t)SYNC_TRANS;
	uint32_t spin_flag = (uint32_t)data->ipc_shm_info.trans_flags & (uint32_t)SPIN_WAIT;
#elif defined(IPC_XOS) || defined(IPC_FREERTOS)
	struct user_chan_cfg ucfg;
#endif
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	ipc_dbg("instance %d mbox open start\n", data->instance);

#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
	if (sync_flag > 0U && spin_flag == 0U) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		pmclient->tx_block = true;
	} else {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		pmclient->tx_block = false;
	}

	if (data->ipc_shm_info.timeout == 0) {
		pmclient->tx_tout = DEFAULT_TIMEOUT;
	} else {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		pmclient->tx_tout = data->ipc_shm_info.timeout;
	}

	pmclient->rx_callback = ipc_os_handler;
	pmclient->tx_prepare = NULL;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	pmclient->knows_txdone = false;
	pmclient->tx_done = NULL;

	mchan = mbox_request_channel(pmclient, 0);
	if (IS_ERR(mchan)) {
		ipc_err("instance %d ipc get mailbox channel failed: %ld\n",
			data->instance, PTR_ERR(mchan));
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		return PTR_ERR(mchan);
	}

	data->mchan = mchan;
	ret = hb_mbox_cfg_trans_flags(mchan, data->ipc_shm_info.trans_flags);
	if (ret < 0) {
		ipc_err("instance %d ipc config transfer flags %d failed: %d\n",
			data->instance, data->ipc_shm_info.trans_flags, ret);
		return ret;
	}
#elif defined(IPC_XOS) || defined(IPC_FREERTOS)
	ucfg.timeout = (uint32_t)data->ipc_shm_info.timeout;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ucfg.trans_flags = data->ipc_shm_info.trans_flags;
	ucfg.rx_cb = ipc_os_handler;
	ucfg.rx_cb_arg = (void *)&data->instance;
	ucfg.cdev = data->pdev->mcdev;
	ret = hb_mbox_open_chan(data->ipcm_id, data->chan_id, &ucfg);
	if (ret < 0) {
		ipc_err("instance %d mbox open failed: %d\n", data->instance, ret);
		return ret;
	}
#elif defined(IPC_UBOOT)
	ret = mbox_get_by_index(data->pdev, 0, &data->mchan);
	if (ret < 0){
		ipc_err("ipc instance %d ipc get mailbox channel failed %d\n", data->instance, ret);
		return ret;
	}
#endif
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
	ipc_dbg("instance %d mbox open success\n", data->instance);

	return 0;
}

/**
 * @ASIL{B}
 * @brief close mailbox
 *
 * @param[in] instance: instance id
 *
 * @retval "0": success
 * @retval "!0": error code
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ipc_os_mbox_close(struct ipc_priv_dev_data *data)
{
	int32_t ret = 0;

#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
	struct mbox_chan *mchan = data->mchan;
	struct mbox_chan_cfg *chancfg;

	if (mchan == NULL) {
		ipc_err("instance %d chan is NULL\n", data->instance);
		return -EINVAL;
	}

	if (mchan->con_priv == NULL) {
		ipc_err("ipc instance %d mchan->con_priv is NULL\n",
			data->instance);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	chancfg = (struct mbox_chan_cfg *)mchan->con_priv;
	osal_mutex_lock(&chancfg->client_lock);
	mbox_free_channel(mchan);
	osal_mutex_unlock(&chancfg->client_lock);
	data->mchan = NULL;
#elif defined(IPC_XOS) || defined(IPC_FREERTOS)
	ret = hb_mbox_close_chan(data->ipcm_id, data->chan_id);
	if (ret < 0) {
		ipc_err("instance %d mbox close failed: %d\n", data->instance, ret);
		return ret;
	}
	data->ipcm_id = 0;
	data->chan_id = 0;
#elif defined(IPC_UBOOT)
	mbox_free(&data->mchan);
#endif

	return ret;
}

/**
 * @ASIL{B}
 * @brief OS specific initialization code
 *
 * @param[in] instance: instance id
 * @param[in] cfg: configuration parameters
 * @param[in] rx_cb: Rx callback to be called from Rx softirq
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t ipc_os_init(int32_t instance, const struct ipc_instance_cfg *cfg,
		int32_t (*rx_cb)(int32_t, int32_t))
{
	int32_t ret = 0;
	struct ipc_priv_dev_data *priv_ipc_data;
	uint64_t virt_addr;
#if defined(IPC_UBOOT)
	struct udevice *dev;
	char node_name[NODE_NAME_MAX_LEN];
#endif

	if (cfg == NULL) {
		ipc_err("instance %d is cfg is NULL\n", instance);
		return -EINVAL;
	}

	/* check parameter */
	if (rx_cb == NULL) {
		ipc_err("Instance %d rx_cb is NULL\n", instance);
		return -EINVAL;
	}
#if defined(IPC_UBOOT)
	/*load ipc driver, matching with device*/
	memset(node_name, '\0', sizeof(node_name));
	ret = snprintf(node_name, NODE_NAME_MAX_LEN, "ipc_instance%d", instance);
	if (ret < 0){
		ipc_err("ipc instance %d node name generate failed %d\n", instance, ret);
		return ret;
	}

	ret = uclass_get_device_by_name(UCLASS_MAILBOX, node_name, &dev);
	if (ret != 0) {
		ipc_err("ipc instance %d get devcie failed with %d\n", instance, ret);
		return ret;
	}
	g_ipc_local_inst[instance]->pdev = dev;
#endif
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	priv_ipc_data = g_ipc_local_inst[instance];
	if (priv_ipc_data == NULL || priv_ipc_data->state == IPC_SHM_INSTANCE_ENABLED) {
		ipc_err("instance %d has opened\n", instance);
		return -EINVAL;
	}

	priv_ipc_data->ipc_shm_info = *cfg;

#if defined(IPC_XOS)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	priv_ipc_data->ipcm_id = instance / INS_ENABLE_NUM;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	priv_ipc_data->chan_id = instance % INS_ENABLE_NUM;
#elif defined(IPC_FREERTOS)
	priv_ipc_data->ipcm_id = instance;
	priv_ipc_data->chan_id = 0;
#endif

	ret = ipc_os_mbox_open(priv_ipc_data);
	if (ret < 0) {
		ipc_err("instance %d ipc mbox open failed: %d\n", instance, ret);
		return ret;
	}

#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
	/* request and map local physical shared memory */
	if (!ipc_os_check_bpuins(instance)) {
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
		if (instance == MCU_FUSA_CF_INS || instance == MCU_FUSA_NCF_INS) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			virt_addr = (uint64_t)osal_iomap(cfg->custom_cfg.data_local_addr,
										cfg->custom_cfg.data_size);
		} else {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			virt_addr = (uint64_t)ioremap_wc(cfg->custom_cfg.data_local_addr,
										cfg->custom_cfg.data_size);
		}
#else
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		virt_addr = (uint64_t)ioremap_wc(cfg->custom_cfg.data_local_addr,
									cfg->custom_cfg.data_size);
#endif
		if (virt_addr == 0UL) {
			ipc_err("instance %d data local share memory ioremap failed\n", instance);
			ret = -ENOMEM;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_data_local;
		}
		priv_ipc_data->ipc_shm_info.custom_cfg.data_local_addr = virt_addr;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
		if (instance == MCU_FUSA_CF_INS || instance == MCU_FUSA_NCF_INS) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			virt_addr = (uint64_t)osal_iomap(cfg->custom_cfg.data_remote_addr,
											cfg->custom_cfg.data_size);
		} else {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			virt_addr = (uint64_t)ioremap_wc(cfg->custom_cfg.data_remote_addr,
											cfg->custom_cfg.data_size);
		}
#else
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		virt_addr = (uint64_t)ioremap_wc(cfg->custom_cfg.data_remote_addr,
										cfg->custom_cfg.data_size);
#endif
		if (virt_addr == 0UL)
		{
			ipc_err("instance %d data remote share memory ioremap failed\n", instance);
			ret = -ENOMEM;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_data_remote;
		}
		priv_ipc_data->ipc_shm_info.custom_cfg.data_remote_addr = virt_addr;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		virt_addr = (uint64_t)osal_iomap(cfg->custom_cfg.ctrl_local_addr,
									cfg->custom_cfg.ctrl_size);
		if (virt_addr == 0UL) {
			ipc_err("instance %d ctrl local share memory ioremap failed\n", instance);
			ret = -ENOMEM;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_ctrl_local;
		}
		priv_ipc_data->ipc_shm_info.custom_cfg.ctrl_local_addr = virt_addr;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		virt_addr = (uint64_t)osal_iomap(cfg->custom_cfg.ctrl_remote_addr,
									cfg->custom_cfg.ctrl_size);
		if (virt_addr == 0UL)
		{
			ipc_err("instance %d ctrl remote share memory ioremap failed\n", instance);
			ret = -ENOMEM;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_ctrl_remote;
		}
		priv_ipc_data->ipc_shm_info.custom_cfg.ctrl_remote_addr = virt_addr;
	}
#endif
	virt_addr = priv_ipc_data->ipc_shm_info.custom_cfg.ctrl_local_addr;

	/* only clear ctrl state info, reserved write and read index for re-opened*/
#if defined(IPC_LINUX_KERNEL)
	for (uint32_t i = 0; i < sizeof(uint64_t); i++) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		memset_io((void *)(virt_addr + i), 0, sizeof(uint8_t));
	}
#elif defined(__QNX__)
	for (uint32_t i = 0; i < sizeof(uint64_t); i++) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		iowrite8(0u, (void *)(virt_addr + i));
	}
#elif defined(IPC_XOS) || defined(IPC_FREERTOS)
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	memset((void *)virt_addr, 0, sizeof(uint64_t));
#elif defined(IPC_UBOOT)
	for (int32_t i = 0; i < sizeof(uint64_t); i++) {
		iowrite8(0, (void *)(virt_addr + i));
	}
#ifdef IPC_UBOOT_DCACHE
	flush_dcache_range((unsigned long)virt_addr, (unsigned long)(virt_addr + sizeof(uint64_t)));
#elif defined(IPC_FREERTOS)
	osal_dma_cache_clean((const void *)virt_addr, sizeof(uint64_t));
#endif
#endif
#if defined(IPC_LINUX_KERNEL) || defined(IPC_XOS) || defined(IPC_FREERTOS) || defined(__QNX__)
	priv_ipc_data->sync_flag = (uint32_t)priv_ipc_data->ipc_shm_info.trans_flags & (uint32_t)SYNC_TRANS;
	priv_ipc_data->spin_flag = (uint32_t)priv_ipc_data->ipc_shm_info.trans_flags & (uint32_t)SPIN_WAIT;
#endif
	priv_ipc_data->instance = instance;
	priv_ipc_data->rx_cb = rx_cb;
	priv_ipc_data->state = IPC_SHM_INSTANCE_ENABLED;

	return 0;

#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
err_ctrl_remote:
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	osal_iounmap((void *)cfg->custom_cfg.ctrl_local_addr);
err_ctrl_local:
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	osal_iounmap((void *)cfg->custom_cfg.data_remote_addr);
err_data_remote:
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	osal_iounmap((void *)cfg->custom_cfg.data_local_addr);
err_data_local:
	ipc_os_mbox_close(priv_ipc_data);

	return ret;
#endif
}

/**
 * @ASIL{B}
 * @brief free OS specific resources
 *
 * @param[in] instance: instance id
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t ipc_os_free(int32_t instance)
{
	int32_t ret = 0;
	struct ipc_priv_dev_data *priv_ipc_data;
	uint64_t virt_addr;

	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	priv_ipc_data = g_ipc_local_inst[instance];
	if (priv_ipc_data == NULL || priv_ipc_data->state == IPC_SHM_INSTANCE_DISABLED) {
		ipc_err("instance %d ipc mbox has been closed\n", instance);
		return -EINVAL;
	}

	/* only clear ctrl state info, reserved write and read index for re-opened*/
	virt_addr = priv_ipc_data->ipc_shm_info.custom_cfg.ctrl_local_addr;
#if defined(IPC_LINUX_KERNEL)
	for (uint32_t i = 0; i < sizeof(uint64_t); i++) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		memset_io((void *)(virt_addr + i), 0, sizeof(uint8_t));
	}
#elif defined(__QNX__)
	for (uint32_t i = 0; i < sizeof(uint64_t); i++) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		iowrite8(0u, (void *)(virt_addr + i));
	}
#elif defined(IPC_XOS) || defined(IPC_FREERTOS)
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	memset((void *)virt_addr, 0, sizeof(uint64_t));
#elif defined(IPC_UBOOT)
	for (int32_t i = 0; i < sizeof(uint64_t); i++) {
		iowrite8(0, (void *)(virt_addr + i));
	}
#endif
#ifdef IPC_UBOOT_DCACHE
	flush_dcache_range((unsigned long)virt_addr, (unsigned long)(virt_addr + sizeof(uint64_t)));
#elif defined(IPC_FREERTOS)
	osal_dma_cache_clean((const void *)virt_addr, sizeof(uint64_t));
#endif
	ret = ipc_os_mbox_close(priv_ipc_data);
	if (ret < 0) {
		ipc_err("instance %d ipc mbox close failed: %d\n", instance, ret);
		return ret;
	}

#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
	if (!ipc_os_check_bpuins(instance)) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		osal_iounmap((void *)priv_ipc_data->ipc_shm_info.custom_cfg.ctrl_local_addr);
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		osal_iounmap((void *)priv_ipc_data->ipc_shm_info.custom_cfg.ctrl_remote_addr);
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		osal_iounmap((void *)priv_ipc_data->ipc_shm_info.custom_cfg.data_local_addr);
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		osal_iounmap((void *)priv_ipc_data->ipc_shm_info.custom_cfg.data_remote_addr);
	}
#endif
	memset(&priv_ipc_data->ipc_shm_info, 0x00, sizeof(priv_ipc_data->ipc_shm_info));
#if defined(IPC_LINUX_KERNEL) || defined(IPC_XOS) || defined(IPC_FREERTOS) || defined(__QNX__)
	priv_ipc_data->sync_flag = 0;
	priv_ipc_data->spin_flag = 0;
#endif
	priv_ipc_data->instance = -1;
	priv_ipc_data->rx_cb = NULL;
	priv_ipc_data->state = IPC_SHM_INSTANCE_DISABLED;

	return ret;
}

/**
 * @ASIL{B}
 * @brief get data local shared mem address
 *
 * @param[in] instance: instance id
 *
 * @return data local shared mem address pointer
 *
 * @callgraph
 * @callergraph
 * @design
 */
uint64_t ipc_os_get_data_local_shm(int32_t instance)
{
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	return g_ipc_local_inst[instance]->ipc_shm_info.custom_cfg.data_local_addr;
}

/**
 * @ASIL{B}
 * @brief get data remote shared mem address
 *
 * @param[in] instance: instance id
 *
 * @return data remote shared mem address pointer
 *
 * @callgraph
 * @callergraph
 * @design
 */
uint64_t ipc_os_get_data_remote_shm(int32_t instance)
{
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	return g_ipc_local_inst[instance]->ipc_shm_info.custom_cfg.data_remote_addr;
}

/**
 * @ASIL{B}
 * @brief get ctrl local shared mem address
 *
 * @param[in] instance: instance id
 *
 * @return ctrl local shared mem address pointer
 *
 * @callgraph
 * @callergraph
 * @design
 */
uint64_t ipc_os_get_ctrl_local_shm(int32_t instance)
{
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	return g_ipc_local_inst[instance]->ipc_shm_info.custom_cfg.ctrl_local_addr;
}

/**
 * @ASIL{B}
 * @brief get crtl remote shared mem address
 *
 * @param[in] instance: instance id
 *
 * @return ctrl remote shared mem address pointer
 *
 * @callgraph
 * @callergraph
 * @design
 */
uint64_t ipc_os_get_ctrl_remote_shm(int32_t instance)
{
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	return g_ipc_local_inst[instance]->ipc_shm_info.custom_cfg.ctrl_remote_addr;
}

/**
 * @ASIL{B}
 * @brief notify remote device by mailbox
 *
 * @param[in] instance: instance id
 *
 * @retval "0": success
 * @retval "!0": error code
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ipc_os_mbox_notify(int32_t instance)
{
	int32_t ret = 0;
#if defined(IPC_LINUX_KERNEL) || defined(IPC_UBOOT) || defined(__QNX__)
	uint32_t tmp_data[NUM_DATA] = {0, 0, 0, 0, 0, 0, NUM_DATA};
#endif
#if defined(IPC_LINUX_KERNEL) || defined(IPC_XOS) || defined(IPC_FREERTOS) || defined(__QNX__)
	uint32_t sync_flag, spin_flag;
#endif
	struct ipc_priv_dev_data *priv_ipc_data;

	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	priv_ipc_data = g_ipc_local_inst[instance];
	if (priv_ipc_data == NULL || priv_ipc_data->state != IPC_SHM_INSTANCE_ENABLED) {
		ipc_warn("instance %d is offline.\n", instance);
		return -EINVAL;
	}
#if defined(IPC_LINUX_KERNEL) || defined(IPC_XOS) || defined(IPC_FREERTOS) || defined(__QNX__)
	sync_flag = priv_ipc_data->sync_flag;
	spin_flag = priv_ipc_data->spin_flag;
#endif
#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
	/*sync and sleep wait mode*/
	if (sync_flag > 0U && spin_flag == 0U) {
		osal_mutex_lock(&priv_ipc_data->notify_mutex_lock);
		ret = mbox_send_message(priv_ipc_data->mchan, tmp_data);
		if (ret < 0) {
			ipc_err("ipc instance %d: mailbox notify failed: ret=%d sync_flag=%d spin_flag=%d\n",
				instance, ret, sync_flag, spin_flag);
		}
		osal_mutex_unlock(&priv_ipc_data->notify_mutex_lock);
	} else {
		osal_spin_lock(&priv_ipc_data->notify_spin_lock);
		ret = mbox_send_message(priv_ipc_data->mchan, tmp_data);
		if (ret < 0) {
			ipc_err("ipc instance %d: mailbox notify failed: ret=%d sync_flag=%d spin_flag=%d\n",
				instance, ret, sync_flag, spin_flag);
			osal_spin_unlock(&priv_ipc_data->notify_spin_lock);
			return ret;
		}

		/*async mode*/
		if (sync_flag == 0U) {
			mbox_chan_txdone(priv_ipc_data->mchan, 0);
		} else {
			/*sync and spin wait mode*/
			ret = mbox_flush(priv_ipc_data->mchan, (uint32_t)priv_ipc_data->ipc_shm_info.timeout);
			if (ret < 0) {
				ipc_err("ipc instance %d: mailbox no ack : %d\n", instance, ret);
			}
		}
		osal_spin_unlock(&priv_ipc_data->notify_spin_lock);
	}
#elif defined(IPC_XOS) || defined(IPC_FREERTOS)
	osal_mutex_lock(&priv_ipc_data->notify_mutex_lock);
	ret = hb_mbox_send(priv_ipc_data->ipcm_id, priv_ipc_data->chan_id,
			(void *)&(priv_ipc_data->ipc_shm_info.mbox_chan_idx));
	if (ret < 0) {
		osal_mutex_unlock(&priv_ipc_data->notify_mutex_lock);
		ipc_err("ipc instance %d: mailbox notify failed: ret=%d sync_flag=%d spin_flag=%d\n",
			instance, ret, sync_flag, spin_flag);
		return ret;
	}

	if (sync_flag > 0U && spin_flag > 0U) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = hb_mbox_flush(priv_ipc_data->ipcm_id, priv_ipc_data->chan_id, priv_ipc_data->ipc_shm_info.timeout);
		if (ret < 0) {
			ipc_err("ipc instance %d: mailbox no ack : %d\n", instance, ret);
		}
	}
	osal_mutex_unlock(&priv_ipc_data->notify_mutex_lock);
#elif defined(IPC_UBOOT)
	ret = mbox_send(&priv_ipc_data->mchan, tmp_data);
	if (ret < 0) {
		ipc_err("ipc instance %d: mailbox notify failed: %d\n", instance, ret);
	}
#endif

	return ret;
}

/**
 * @ASIL{B}
 * @brief get dts shared mem information
 *
 * @param[in] instance: instance id
 *
 * @return dts shared mem information
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ipc_os_get_def_shm_info(int32_t instance, struct ipc_instance_info *def_shm_info)
{
	int32_t ret = 0;
	struct ipc_priv_dev_data* priv_ipc_data;;
#if defined(IPC_UBOOT)
	struct udevice *dev;
	char node_name[NODE_NAME_MAX_LEN];
#endif

#if defined(IPC_UBOOT)
	/*load ipc driver, matching with device*/
	memset(node_name, '\0', sizeof(node_name));
	ret = snprintf(node_name, NODE_NAME_MAX_LEN, "ipc_instance%d", instance);
	if (ret < 0){
		ipc_err("ipc instance %d node name generate failed %d\n", instance, ret);
		return ret;
	}

	ret = uclass_get_device_by_name(UCLASS_MAILBOX, node_name, &dev);
	if (ret != 0) {
		ipc_err("ipc instance %d get devcie failed with %d\n", instance, ret);
		return ret;
	}
#endif
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	priv_ipc_data = g_ipc_local_inst[instance];
	if (priv_ipc_data == NULL) {
		ipc_err("ipc ins[%d] priv ipc data is null\n", instance);
		return -EINVAL;
	}
	*def_shm_info = priv_ipc_data->def_shm_info;

	return ret;
}

#if defined(IPC_UBOOT)
/**
 * @ASIL{B}
 * @brief poll the channels for available messages to process
 *
 * @param[in] instance: instance id
 *
 * @retval ">=0": number of messages processed
 * @retval "<0": error code
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ipc_os_poll_channels(int32_t instance)
{
	uint32_t tmp_data[NUM_DATA];
	int32_t ret = 0;
	struct ipc_priv_dev_data *priv_ipc_data;

	priv_ipc_data = g_ipc_local_inst[instance];

	if (priv_ipc_data == NULL || priv_ipc_data->state == IPC_SHM_INSTANCE_DISABLED) {
		ipc_err("instance %d ipc mbox has been closed\n", instance);
		return -EINVAL;
	}

	ret = mbox_recv(&priv_ipc_data->mchan, (void *)tmp_data, 0);
	if (ret < 0) {
		return 0;//no message, no log
	}

	return priv_ipc_data->rx_cb(instance, IPC_SOFTIRQ_BUDGET);
}
#endif

#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
static int32_t check_ipc_shm_addr(struct ipc_priv_dev_data *ipc_dev)
{
	struct device_node *res_root_node;
	struct device_node *res_soc_node;
	struct device_node *ipc_mcu_ddr_node;
	struct device_node *ipc_oth_ddr_node;
	struct device_node *ipc_sram_node;
	const char* status;
	struct resource ipc_mcu_res = {.start = 0llu, .end = 0llu};
	struct resource ipc_oth_res = {.start = 0llu, .end = 0llu};
	struct resource ipc_sram_res = {.start = 0llu, .end = 0llu};
	struct ipc_instance_info *def_shm_info = &ipc_dev->def_shm_info;

	if (!ipc_os_check_bpuins(ipc_dev->instance)) {
		res_root_node = of_find_node_by_path("/reserved-memory");
		if (res_root_node == NULL) {
			ipc_err("ipc can't find reserved mem for heaps\n");
			return -ENODEV;
		}

		ipc_mcu_ddr_node = of_find_compatible_node(res_root_node, NULL, "ipc_mcu_ddr");
		if (ipc_mcu_ddr_node != NULL) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			status = of_get_property(ipc_mcu_ddr_node, "status", NULL);
			if ((status == NULL) || (strcmp(status, "okay") == 0)
				|| (strcmp(status, "ok") == 0)) {
				if (of_address_to_resource(ipc_mcu_ddr_node, 0, &ipc_mcu_res) == 0) {
					//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
					//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
					//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
					ipc_dbg("Reserverd ipc_mcu_ddr start 0x%llx, size 0x%llx\n",
							(long long unsigned int)ipc_mcu_res.start,
							(long long unsigned int)resource_size(&ipc_mcu_res));
				}
			} else {
				ipc_dbg("Reserverd ipc_mcu_ddr node is disabled, please enable it\n");
				ipc_mcu_res.start = 0llu;
				ipc_mcu_res.end = 0llu;
			}
			of_node_put(ipc_mcu_ddr_node);
		} else {
			ipc_dbg("Reserverd ipc_mcu_ddr node not found, please add it\n");
			ipc_mcu_res.start = 0llu;
			ipc_mcu_res.end = 0llu;
		}

		ipc_oth_ddr_node = of_find_compatible_node(res_root_node, NULL, "ipc_oth_ddr");
		if (ipc_oth_ddr_node != NULL) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			status = of_get_property(ipc_oth_ddr_node, "status", NULL);
			if ((status == NULL) || (strcmp(status, "okay") == 0)
				|| (strcmp(status, "ok") == 0)) {
				if (of_address_to_resource(ipc_oth_ddr_node, 0, &ipc_oth_res) == 0) {
					//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
					//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
					//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
					ipc_dbg("Reserverd ipc_oth_ddr start 0x%llx, size 0x%llx\n",
						(long long unsigned int)ipc_oth_res.start,
						(long long unsigned int)resource_size(&ipc_oth_res));
				}
			} else {
				ipc_dbg("Reserverd ipc_oth_ddr node is disabled, please enable it\n");
				ipc_oth_res.start = 0llu;
				ipc_oth_res.end = 0llu;
			}
			of_node_put(ipc_oth_ddr_node);
		} else {
			ipc_dbg("Reserverd ipc_oth_ddr node not found, please add it\n");
			ipc_oth_res.start = 0llu;
			ipc_oth_res.end = 0llu;
		}
		of_node_put(res_root_node);
		res_soc_node = of_find_node_by_path("/soc");
		if (res_soc_node == NULL) {
			ipc_err("ipc can't find soc node\n");
			of_node_put(ipc_sram_node);
			return -ENODEV;
		}
		ipc_sram_node = of_find_compatible_node(res_soc_node, NULL, "ipc_sram");
		if (ipc_sram_node != NULL) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			status = of_get_property(ipc_sram_node, "status", NULL);
			if ((status == NULL) || (strcmp(status, "okay") == 0)
				|| (strcmp(status, "ok") == 0)) {
				if (of_address_to_resource(ipc_sram_node, 0, &ipc_sram_res) == 0) {
					//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
					//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
					//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
					ipc_dbg("reserved ipc_sram start 0x%llx, size 0x%llx\n",
						(long long unsigned int)ipc_sram_res.start,
						(long long unsigned int)resource_size(&ipc_sram_res));
				}
			} else {
				ipc_dbg("reserved ipc_sram node is disabled\n");
				ipc_sram_res.start = 0llu;
				ipc_sram_res.end = 0llu;
			}
			of_node_put(ipc_sram_node);
		} else {
			ipc_dbg("reserved ipc_sram node not found\n");
			ipc_sram_res.start = 0llu;
			ipc_sram_res.end = 0llu;
		}
		of_node_put(res_soc_node);

		if ((((def_shm_info->data_local_addr >= ipc_mcu_res.start) &&
		(def_shm_info->data_local_addr + def_shm_info->data_size <= ipc_mcu_res.end + 1ull)) ||
		((def_shm_info->data_local_addr >= ipc_oth_res.start) &&
		(def_shm_info->data_local_addr + def_shm_info->data_size <= ipc_oth_res.end + 1ull)) ||
		((def_shm_info->data_local_addr >= ipc_sram_res.start) &&
		(def_shm_info->data_local_addr + def_shm_info->data_size <= ipc_sram_res.end + 1ull))) &&
		(((def_shm_info->data_remote_addr >= ipc_mcu_res.start) &&
		(def_shm_info->data_remote_addr + def_shm_info->data_size <= ipc_mcu_res.end + 1ull)) ||
		((def_shm_info->data_remote_addr >= ipc_oth_res.start) &&
		(def_shm_info->data_remote_addr + def_shm_info->data_size <= ipc_oth_res.end + 1ull)) ||
		((def_shm_info->data_remote_addr >= ipc_sram_res.start) &&
		(def_shm_info->data_remote_addr + def_shm_info->data_size <= ipc_sram_res.end + 1ull)))) {
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			ipc_dbg("ipc instance[%d] ddr check ok\n", ipc_dev->instance);
		} else {
			ipc_err("ipc instance[%d] ddr check failed\n", ipc_dev->instance);
			ipc_err("error reserved shm addr:\n\
				data_local_addr[0x%llx]\n\
				data_remote_addr[0x%llx]\n\
				data_size[0x%x]\n\
				ctrl_local_addr[0x%llx]\n\
				ctrl_remote_addr[0x%llx]\n\
				ctrl_size[0x%x]\n\
				ipc_mcu_res.start[0x%llx]\n\
				ipc_mcu_res.end[0x%llx]\n\
				ipc_oth_res.start[0x%llx]\n\
				ipc_oth_res.end[0x%llx]\n\
				ipc_oth_res.start[0x%llx]\n\
				ipc_oth_res.end[0x%llx]\n",
				(long long unsigned int)def_shm_info->data_local_addr,
				(long long unsigned int)def_shm_info->data_remote_addr,
				def_shm_info->data_size,
				(long long unsigned int)def_shm_info->ctrl_local_addr,
				(long long unsigned int)def_shm_info->ctrl_remote_addr,
				def_shm_info->ctrl_size,
				(long long unsigned int)ipc_mcu_res.start,
				(long long unsigned int)ipc_mcu_res.end,
				(long long unsigned int)ipc_oth_res.start,
				(long long unsigned int)ipc_oth_res.end,
				(long long unsigned int)ipc_sram_res.start,
				(long long unsigned int)ipc_sram_res.end
			);
			return -EFAULT;
		}
	}

	return 0;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
uint32_t ipc_os_get_ins_irq(int32_t instance)
{
	struct mbox_chan_cfg *chancfg;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	chancfg = (struct mbox_chan_cfg *)g_ipc_local_inst[instance]->mchan->con_priv;
	return chancfg->irq;
}
#endif

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
static int32_t get_ipc_def_shm_resource(struct platform_device *pdev,
				struct ipc_priv_dev_data *ipc_dev)
#elif defined(IPC_XOS) || defined(IPC_FREERTOS)
static int32_t get_ipc_def_shm_resource(struct ipc_platform_device *pdev,
				struct ipc_priv_dev_data *ipc_dev)
#elif defined(IPC_UBOOT)
static int32_t get_ipc_def_shm_resource(struct udevice *pdev,
				struct ipc_priv_dev_data *ipc_dev)
#endif
{
#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
	int32_t ret = 0;
#endif
	struct ipc_instance_info *def_shm_info;
#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
	struct device_node *ipc_node;
#elif defined(IPC_UBOOT)
	uint64_t ipc_ddr_start, ipc_ddr_end;
#endif

	if (pdev == NULL || ipc_dev == NULL) {
		ipc_err("ipc dev invalid parameter\n");
		return -EINVAL;
	}
#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
	if ((pdev->dev.of_node) == NULL) {
		ipc_err("ipc of_node invalid parameter\n");
		return -EINVAL;
	}
	ipc_node = pdev->dev.of_node;
#endif

	/*instance info*/
	def_shm_info = &ipc_dev->def_shm_info;
#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
	ret = of_property_read_u64(ipc_node, "data_local_addr", &def_shm_info->data_local_addr);
	if (ret != 0) {
		ipc_err("ipc data_local_addr read failed %d\n", ret);
		return ret;
	}

	ret = of_property_read_u64(ipc_node, "data_remote_addr", &def_shm_info->data_remote_addr);
	if (ret != 0) {
		ipc_err("ipc data_remote_addr read failed %d\n", ret);
		return ret;
	}

	ret = of_property_read_u32(ipc_node, "data_size", &def_shm_info->data_size);
	if (ret != 0) {
		ipc_err("ipc shm_size read failed %d\n", ret);
		return ret;
	}

	ret = of_property_read_u64(ipc_node, "ctrl_local_addr", &def_shm_info->ctrl_local_addr);
	if (ret != 0) {
		ipc_err("ipc ctrl_local_addr read failed %d\n", ret);
		return ret;
	}

	ret = of_property_read_u64(ipc_node, "ctrl_remote_addr", &def_shm_info->ctrl_remote_addr);
	if (ret != 0) {
		ipc_err("ipc ctrl_remote_addr read failed %d\n", ret);
		return ret;
	}

	ret = of_property_read_u32(ipc_node, "ctrl_size", &def_shm_info->ctrl_size);
	if (ret != 0) {
		ipc_err("ipc ctrl_size read failed %d\n", ret);
		return ret;
	}

	ret = check_ipc_shm_addr(ipc_dev);
	if (ret < 0) {
		ipc_err("ipc check_ipc_shm_addr failed %d\n", ret);
		return ret;
	}
#elif defined(IPC_XOS) || defined(IPC_FREERTOS)
	def_shm_info->data_local_addr = pdev->data_local_addr;
	def_shm_info->data_remote_addr = pdev->data_remote_addr;
	def_shm_info->data_size = pdev->data_size;
	def_shm_info->ctrl_local_addr = pdev->ctrl_local_addr;
	def_shm_info->ctrl_remote_addr = pdev->ctrl_remote_addr;
	def_shm_info->ctrl_size = pdev->ctrl_size;
#elif defined(IPC_UBOOT)
	def_shm_info->data_local_addr = fdtdec_get_uint64(gd->fdt_blob, dev_of_offset(pdev), "data_local_addr", 0llu);
	if (def_shm_info->data_local_addr == 0llu) {
		ipc_err("ipc data_local_addr read failed\n");
		return -ENODEV;
	}

	def_shm_info->data_remote_addr = fdtdec_get_uint64(gd->fdt_blob, dev_of_offset(pdev), "data_remote_addr", 0llu);
	if (def_shm_info->data_remote_addr == 0llu) {
		ipc_err("ipc data_remote_addr read failed\n");
		return -ENODEV;
	}

	def_shm_info->data_size = (uint32_t)fdtdec_get_int(gd->fdt_blob, dev_of_offset(pdev), "data_size", 0);
	if (def_shm_info->data_size == 0u) {
		ipc_err("ipc shm_size read failed\n");
		return -ENODEV;
	}

	def_shm_info->ctrl_local_addr = fdtdec_get_uint64(gd->fdt_blob, dev_of_offset(pdev), "ctrl_local_addr", 0ull);
	if (def_shm_info->ctrl_local_addr == 0ull) {
		ipc_err("ipc ctrl_local_addr read failed\n");
		return -ENODEV;
	}

	def_shm_info->ctrl_remote_addr = fdtdec_get_uint64(gd->fdt_blob, dev_of_offset(pdev), "ctrl_remote_addr", 0ull);
	if (def_shm_info->ctrl_remote_addr == 0ull) {
		ipc_err("ipc ctrl_remote_addr read failed\n");
		return -ENODEV;
	}

	def_shm_info->ctrl_size = (uint32_t)fdtdec_get_int(gd->fdt_blob, dev_of_offset(pdev), "ctrl_size", 0);
	if (def_shm_info->ctrl_size == 0u) {
		ipc_err("ipc ctrl_size read failed\n");
		return -ENODEV;
	}

	ipc_ddr_start = fdtdec_get_uint64(gd->fdt_blob, fdt_path_offset(gd->fdt_blob, "/soc/ipc_mcu_ddr_reserved@B4000000"),
			"start", 0ull);
	if (ipc_ddr_start == 0ull) {
		ipc_err("ipc ipc_ddr_start read failed\n");
		return -ENODEV;
	}

	ipc_ddr_end = fdtdec_get_uint64(gd->fdt_blob, fdt_path_offset(gd->fdt_blob, "/soc/ipc_mcu_ddr_reserved@B4000000"),
			"end", 0ull);
	if (ipc_ddr_end == 0ull) {
		ipc_err("ipc ipc_ddr_end read failed\n");
		return -ENODEV;
	}

	if (((def_shm_info->data_local_addr >= ipc_ddr_start) &&
	    (def_shm_info->data_local_addr + def_shm_info->data_size <= ipc_ddr_end)) &&
	    ((def_shm_info->data_remote_addr >= ipc_ddr_start) &&
	    (def_shm_info->data_remote_addr + def_shm_info->data_size <= ipc_ddr_end))) {
		ipc_dbg("ipc instance[%d] ddr check ok\n", ipc_dev->instance);
	} else {
		ipc_err("ipc instance[%d] ddr check failed\n", ipc_dev->instance);
		ipc_err("data_local_addr[0x%llx]\n\
			data_remote_addr[0x%llx]\n\
			data_size[0x%x]\n\
			ctrl_local_addr[0x%llx]\n\
			ctrl_remote_addr[0x%llx]\n\
			ctrl_size[0x%x]\n\
			ipc_ddr_start[0x%llx]\n\
			ipc_ddr_end[0x%llx]\n",
			(long long unsigned int)def_shm_info->data_local_addr,
			(long long unsigned int)def_shm_info->data_remote_addr,
			def_shm_info->data_size,
			(long long unsigned int)def_shm_info->ctrl_local_addr,
			(long long unsigned int)def_shm_info->ctrl_remote_addr,
			def_shm_info->ctrl_size,
			(long long unsigned int)ipc_ddr_start,
			(long long unsigned int)ipc_ddr_end
		);
		return -EFAULT;
	}
#endif

#if defined(IPC_XOS)
	if ((def_shm_info->data_local_addr >= ipc_vdsp_ddr_reserved.start) &&
	    (def_shm_info->data_local_addr + def_shm_info->data_size <= ipc_vdsp_ddr_reserved.end) &&
	    (def_shm_info->ctrl_local_addr >= ipc_vdsp_ddr_reserved.start) &&
	    (def_shm_info->ctrl_local_addr + def_shm_info->ctrl_size <= ipc_vdsp_ddr_reserved.end) &&
	    (def_shm_info->data_remote_addr >= ipc_vdsp_ddr_reserved.start) &&
	    (def_shm_info->data_remote_addr + def_shm_info->data_size <= ipc_vdsp_ddr_reserved.end) &&
	    (def_shm_info->ctrl_remote_addr >= ipc_vdsp_ddr_reserved.start) &&
	    (def_shm_info->ctrl_remote_addr + def_shm_info->ctrl_size <= ipc_vdsp_ddr_reserved.end)) {
		ipc_dbg("ipc instance[%d] ddr check ok\n", ipc_dev->instance);
	} else {
		ipc_err("ipc instance[%d] ddr check failed\n", ipc_dev->instance);
		ipc_err("data_local_addr[0x%llx]\n\
			data_remote_addr[0x%llx]\n\
			data_size[0x%x]\n\
			ctrl_local_addr[0x%llx]\n\
			ctrl_remote_addr[0x%llx]\n\
			ctrl_size[0x%x]\n\
			ipc_vdsp_ddr_reserved.start[0x%llx]\n\
			ipc_vdsp_ddr_reserved.end[0x%llx]\n",
			(long long unsigned int)def_shm_info->data_local_addr,
			(long long unsigned int)def_shm_info->data_remote_addr,
			def_shm_info->data_size,
			(long long unsigned int)def_shm_info->ctrl_local_addr,
			(long long unsigned int)def_shm_info->ctrl_remote_addr,
			def_shm_info->ctrl_size,
			(long long unsigned int)ipc_vdsp_ddr_reserved.start,
			(long long unsigned int)ipc_vdsp_ddr_reserved.end
		);
		return -EFAULT;
	}
#endif
	if ((def_shm_info->data_local_addr == 0UL) ||
	    (def_shm_info->data_remote_addr == 0UL) ||
	    (def_shm_info->ctrl_local_addr == 0UL) ||
	    (def_shm_info->ctrl_remote_addr == 0UL) ||
	    (def_shm_info->data_size == 0U) ||
	    (def_shm_info->ctrl_size == 0U)) {
		ipc_err("instance[%d] default dts infor invalid:\n\
			data_local_addr[0x%llx]\n\
			data_remote_addr[0x%llx]\n\
			data_size[0x%x]\n\
			ctrl_local_addr[0x%llx]\n\
			ctrl_remote_addr[0x%llx]\n\
			ctrl_size[0x%x]\n",
			ipc_dev->instance,
			(long long unsigned int)def_shm_info->data_local_addr,
			(long long unsigned int)def_shm_info->data_remote_addr,
			def_shm_info->data_size,
			(long long unsigned int)def_shm_info->ctrl_local_addr,
			(long long unsigned int)def_shm_info->ctrl_remote_addr,
			def_shm_info->ctrl_size
			);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
	ipc_dbg("instance[%d] default dts infor:\n\
			data_local_addr[0x%llx]\n\
			data_remote_addr[0x%llx]\n\
			data_size[0x%x]\n\
			ctrl_local_addr[0x%llx]\n\
			ctrl_remote_addr[0x%llx]\n\
			ctrl_size[0x%x]\n",
			ipc_dev->instance,
			(long long unsigned int)def_shm_info->data_local_addr,
			(long long unsigned int)def_shm_info->data_remote_addr,
			def_shm_info->data_size,
			(long long unsigned int)def_shm_info->ctrl_local_addr,
			(long long unsigned int)def_shm_info->ctrl_remote_addr,
			def_shm_info->ctrl_size
			);

	return 0;
}

#if defined(IPC_LINUX_KERNEL)
static int32_t hb_ipc_probe(struct platform_device *pdev)
#elif defined(__QNX__)
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int32_t hb_ipc_probe(struct platform_device *pdev)
#elif defined(IPC_XOS) || defined(IPC_FREERTOS)
int32_t hb_ipc_probe(struct ipc_platform_device *pdev)
#elif defined(IPC_UBOOT)
static int32_t hb_ipc_probe(struct udevice *pdev)
#endif
{
	int32_t ret;
	struct ipc_priv_dev_data *ipc_dev;
#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
	struct device *dev = &pdev->dev;
	struct device_node *ipc_node;// mailbox node
#endif
#if defined(__QNX__)
	struct hb_powman *powman;
	char name[NAME_MAX_LEN];
#endif
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
	ipc_dbg("ipc dev probe...\n");

#if defined(IPC_XOS)
	ipc_shm_clear_global_variables();
#endif

#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ipc_dev = osal_kzalloc(sizeof(*ipc_dev), OSAL_KMALLOC_KERNEL);
#elif defined(IPC_XOS) || defined(IPC_FREERTOS)
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ipc_dev = osal_malloc(sizeof(*ipc_dev));
#elif defined(IPC_UBOOT)
	ipc_dev = dev_get_priv(pdev);
#endif
	if (ipc_dev == NULL) {
		ipc_err("ipc dev alloc failed\n");
		return -ENOMEM;
	}

#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
	ipc_node = dev->of_node;
	ipc_dev->dev = dev;
	ret = of_property_read_s32(ipc_node, "instance", &ipc_dev->instance);
	if (ret != 0) {
		ipc_err("ipc instance read failed %d\n", ret);
		osal_kfree(ipc_dev);
		return ret;
	}
#elif defined(IPC_XOS) || defined(IPC_FREERTOS)
	memset(ipc_dev, 0x00, sizeof(*ipc_dev));
	ipc_dev->pdev = pdev;
	ipc_dev->instance = pdev->instance;
#elif defined(IPC_UBOOT)
	ipc_dev->pdev = pdev;
	ipc_dev->instance = fdtdec_get_int(gd->fdt_blob, dev_of_offset(pdev), "instance", MAX_NUM_INSTANCE);
	if (ipc_dev->instance == MAX_NUM_INSTANCE) {
		ipc_err("ipc instance read failed\n");
		return -ENODEV;
	}
#endif

#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
	osal_spin_init(&ipc_dev->notify_spin_lock);
#endif

#if defined(IPC_XOS) || defined(IPC_FREERTOS) || defined(IPC_LINUX_KERNEL) || defined(__QNX__)
	osal_mutex_init(&ipc_dev->notify_mutex_lock);
#endif
	if ((ipc_dev->instance < 0) || (ipc_dev->instance >= INS_ENABLE_NUM)) {
		ipc_err("instance %d is invalid, out of [%d, %d]\n",
			ipc_dev->instance, 0, INS_ENABLE_NUM);
#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
		osal_kfree(ipc_dev);
#elif defined(IPC_XOS) || defined(IPC_FREERTOS)
		osal_free(ipc_dev);
#endif
		return -EINVAL;
	}

	ret = get_ipc_def_shm_resource(pdev, ipc_dev);
	if (ret != 0) {
		ipc_err("ipc get_ipc_def_shm_resource failed %d\n", ret);
#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
		osal_kfree(ipc_dev);
#elif defined(IPC_XOS) || defined(IPC_FREERTOS)
		osal_free(ipc_dev);
#endif
		return ret;
	}

#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ipc_dev->ctrldump = (uint8_t *)osal_kzalloc(sizeof(uint64_t), OSAL_KMALLOC_KERNEL);
	if (ipc_dev->ctrldump == NULL) {
		ipc_err("ipc ctrldump alloc failed\n");
		osal_kfree(ipc_dev);
		return -ENOMEM;
	}
#endif

#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
	ipc_dev->mclient.dev = dev;
	dev_set_drvdata(dev, ipc_dev);
#endif
#if defined(IPC_XOS) || defined(IPC_FREERTOS) || defined(IPC_LINUX_KERNEL) || defined(__QNX__)
	ipc_shm_mutex_init();
#endif

#if defined(__QNX__)
	(void)snprintf(name, NAME_MAX_LEN, "%s_%d", dev_name(dev), getpid());
	powman = hb_powman_register(dev, name, (int32_t)HB_PM_PRIORITY_DEVICE_DRIVER_LOWEST + 92, &ipc_pm_ops);
	if (IS_ERR_OR_NULL(powman)) {
		ipc_err("Failed to register hobot power manangement\n");
		ret = (int32_t)PTR_ERR(powman);
		osal_kfree(ipc_dev->ctrldump);
		osal_kfree(ipc_dev);
		return ret;
	}
	ipc_dev->powman = powman;
#endif
	g_ipc_local_inst[ipc_dev->instance] = ipc_dev;
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	ipc_dbg("ipc dev ins[%d] probe end\n", ipc_dev->instance);

	return 0;
}

#if defined(IPC_LINUX_KERNEL)
static int32_t hb_ipc_remove(struct platform_device *pdev)
#elif defined(__QNX__)
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_ipc_remove(struct platform_device *pdev)
#elif defined(IPC_XOS) || defined(IPC_FREERTOS)
int32_t hb_ipc_remove(struct ipc_platform_device *pdev)
#elif defined(IPC_UBOOT)
static int32_t hb_ipc_remove(struct udevice *pdev)
#endif
{
	struct ipc_priv_dev_data *ipc_dev;
	int32_t ret = 0;

#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ipc_dev = (struct ipc_priv_dev_data *)dev_get_drvdata(&pdev->dev);
#elif defined(IPC_XOS) || defined(IPC_FREERTOS)
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ipc_dev = g_ipc_local_inst[pdev->instance];
#elif defined(IPC_UBOOT)
	ipc_dev = dev_get_priv(pdev);
#endif

	if (ipc_dev == NULL) {
		ipc_err("Ipc_dev is NULL!\n");
		return -ENODEV;
	}

#ifdef __QNX__
	hb_powman_unregister(ipc_dev->powman);
#endif

#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
	osal_kfree(ipc_dev->ctrldump);
#endif
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	g_ipc_local_inst[ipc_dev->instance] = NULL;
	memset(ipc_dev, 0x00, sizeof(struct ipc_priv_dev_data));
#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
	osal_kfree(ipc_dev);
#elif defined(IPC_XOS) || defined(IPC_FREERTOS)
	osal_free(ipc_dev);
#endif

	return ret;
}

#if defined(IPC_LINUX_KERNEL) || defined(__QNX__)
static int32_t hb_ipc_suspend(struct device *dev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct ipc_priv_dev_data *ipc_dev = (struct ipc_priv_dev_data *)dev_get_drvdata(dev);
	void __iomem *virt_addr;

	if (ipc_dev == NULL) {
		ipc_err("Invalid dev, ipc_dev is null\n");
		return -EINVAL;
	}

	if (ipc_dev->ctrldump == NULL) {
		ipc_err("Invalid dev, ipc_dev->ctrldump is null\n");
		return -EINVAL;
	}

	if (ipc_os_check_mcuins(ipc_dev->instance)) {
		if (ipc_dev->state != IPC_SHM_INSTANCE_ENABLED) {
			return 0;
		}
		virt_addr = osal_iomap(ipc_dev->def_shm_info.ctrl_local_addr, sizeof(uint64_t));
		if (virt_addr == NULL) {
			ipc_err("instance %d ctrl local ioremap failed\n", ipc_dev->instance);
			return -ENOMEM;
		}
		disable_irq(ipc_os_get_ins_irq(ipc_dev->instance));
		ipc_os_memcpy_fromio((void *)ipc_dev->ctrldump, virt_addr, sizeof(uint64_t));
		osal_iounmap(virt_addr);
	}

	return 0;
}

static int32_t hb_ipc_resume(struct device *dev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct ipc_priv_dev_data *ipc_dev = (struct ipc_priv_dev_data *)dev_get_drvdata(dev);
	void __iomem *virt_addr;
	int32_t ret = 0;

	if (ipc_dev == NULL) {
		ipc_err("Invalid dev, ipc_dev is null\n");
		return -EINVAL;
	}

	if (ipc_dev->ctrldump == NULL) {
		ipc_err("Invalid dev, ipc_dev->ctrldump is null\n");
		return -EINVAL;
	}

	if (ipc_os_check_mcuins(ipc_dev->instance)) {
		if (ipc_dev->state != IPC_SHM_INSTANCE_ENABLED) {
			return 0;
		}
		ret = ipc_shm_resume_element(ipc_dev->instance);
		if (ret < 0) {
			return ret;
		}
		virt_addr = osal_iomap(ipc_dev->def_shm_info.ctrl_local_addr, sizeof(uint64_t));
		if (virt_addr == NULL) {
			ipc_err("instance %d ctrl local ioremap failed\n", ipc_dev->instance);
			return -ENOMEM;
		}
		ipc_os_memcpy_toio(virt_addr, (void *)ipc_dev->ctrldump, sizeof(uint64_t));
		enable_irq(ipc_os_get_ins_irq(ipc_dev->instance));
		osal_iounmap(virt_addr);
	}

	return ret;
}
#endif

#if defined(IPC_LINUX_KERNEL)
static const struct dev_pm_ops hb_ipc_pm_ops;
static SIMPLE_DEV_PM_OPS(hb_ipc_pm_ops, hb_ipc_suspend, hb_ipc_resume);

static const struct of_device_id hb_ipc_of_match[] = {
	{ .compatible = "hobot,hobot-ipc", },
	{/* end */}
};
MODULE_DEVICE_TABLE(of, hb_ipc_of_match);

static struct platform_driver hb_ipc_driver = {
	.driver = {
		.name = "hobot-ipc",
		.of_match_table = hb_ipc_of_match,
		.pm = &hb_ipc_pm_ops,
	},
	.probe = hb_ipc_probe,
	.remove = hb_ipc_remove,
};

static int __init hb_ipc_init(void)
{
	pr_info("hb_ipc_init...\n");
	return platform_driver_register(&hb_ipc_driver);
}

static void __exit hb_ipc_exit(void)
{
	pr_info("hb_ipc_exit\n");
	platform_driver_unregister(&hb_ipc_driver);
}

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
arch_initcall(hb_ipc_init);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
module_exit(hb_ipc_exit);

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(hb_ipc_open_instance);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(hb_ipc_close_instance);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(hb_ipc_acquire_buf);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(hb_ipc_release_buf);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(hb_ipc_send);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(hb_ipc_is_remote_ready);

MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("Hobot IPC Driver");
MODULE_VERSION("1.0.0");
MODULE_AUTHOR("HOBOT");
#elif defined(IPC_UBOOT)
static const struct udevice_id hb_ipc_ids[] = {
	{ .compatible = "hobot,hobot-ipc", },
	{/* end */}
};

/*creat a uboot driver for ipc*/
U_BOOT_DRIVER(hobot_ipc) = {
	.name = "hobot-ipc",
	.id = UCLASS_MAILBOX,
	.of_match = hb_ipc_ids,
	.probe = hb_ipc_probe,
	.remove = hb_ipc_remove,
	.priv_auto = sizeof(struct ipc_priv_dev_data),
};
#endif
