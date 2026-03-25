/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/

#include <string.h>
#include <stdlib.h>
#include <xtensa/xos.h>
#include <xtensa/xtutil.h>
#include <xtensa/xos_common.h>
#include "hb_vdsp_common.h"
#include "hb_vdsp_log.h"
#include "hb_mbox.h"
#include "mbox_platform.h"
#include "mbox_common.h"
#include "ipc_os.h"
#include "hb_hardware_cfg.h"
#include "rpmsg_env.h"
#include "hb_time_sync.h"
#include "wwdt.h"
#include "stl_utils.h"
#include "dsp_log.h"

static uint32_t g_write_index = 0;
static uint32_t g_mbox_log_inited = 0U;
static XosEvent g_event_sync;
static XosMutex g_mbox_boot_lock;
static XosMutex g_mbox_log_lock;

static void xthal_mpu_set_region_attribute_with_rc_check(
	void* vaddr, uint32_t size, uint32_t accessRights, uint32_t memoryType, uint32_t flags, int32_t log_en, int32_t line_num)
{
	int32_t err = 0;

	err = xthal_mpu_set_region_attribute(vaddr, size, accessRights, memoryType, flags);
	if (err != 0) {
		if (log_en != 0) {
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
			printf("%s()[%d] mpu set failed, err=%d, addr=0x%x, size=0x%x, line=%d\n",
				__func__, __LINE__, err, (uint32_t)vaddr, size, line_num);
		}
		hb_stl_inject_pfatal();
	}
}

#undef xthal_mpu_set_region_attribute
#define xthal_mpu_set_region_attribute(...) xthal_mpu_set_region_attribute_with_rc_check(__VA_ARGS__)

/**
 * Hardware diff comments:
 *   1. mpu entry number: J6E,J6P->32 | J6B->16
 * MPU Config NOTES:
 *   1. XTHAL_CAFLAG_EXACT: need size align with 4096 otherwise set API return -2
 */
void config_reg_mpu_region_attr(void)
{
	/* config mpu region attr for mcu uart0 */
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	xthal_mpu_set_region_attribute((void*)MCU_UART0_REG_BASE, MCU_UART0_REG_LENGTH, XTHAL_AR_RWXrwx, XTHAL_MEM_DEVICE, XTHAL_CAFLAG_EXACT, 0, __LINE__);
	/* config mpu region attr for mcu uart1 */
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	xthal_mpu_set_region_attribute((void*)MCU_UART1_REG_BASE, MCU_UART1_REG_LENGTH, XTHAL_AR_RWXrwx, XTHAL_MEM_DEVICE, XTHAL_CAFLAG_EXACT, 0, __LINE__);
	/* config mpu region attr for cpu uart0 */
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	xthal_mpu_set_region_attribute((void*)CPU_UART0_REG_BASE, CPU_UART0_REG_LENGTH, XTHAL_AR_RWXrwx, XTHAL_MEM_DEVICE, XTHAL_CAFLAG_EXACT, 0, __LINE__);
	/* config mpu region attr for cpu uart1 */
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	xthal_mpu_set_region_attribute((void*)CPU_UART1_REG_BASE, CPU_UART1_REG_LENGTH, XTHAL_AR_RWXrwx, XTHAL_MEM_DEVICE, XTHAL_CAFLAG_EXACT, 0, __LINE__);
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIP
	/* config mpu region attr for cpu mbox0 */
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	xthal_mpu_set_region_attribute((void*)CPU_MBOX0_REG_BASE, CPU_MBOX0_REG_LENGTH, XTHAL_AR_RWXrwx, XTHAL_MEM_DEVICE, XTHAL_CAFLAG_EXACT, 1, __LINE__);
#endif
	/* config mpu region attr for cpu mbox1 */
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	xthal_mpu_set_region_attribute((void*)CPU_MBOX1_REG_BASE, CPU_MBOX1_REG_LENGTH, XTHAL_AR_RWXrwx, XTHAL_MEM_DEVICE, XTHAL_CAFLAG_EXACT, 1, __LINE__);
#if !defined CONFIG_ARCH_HOBOT_SOC_SIGIB
	/* config mpu region attr for cpu RTC */
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	xthal_mpu_set_region_attribute((void*)CPU_RTC_REG_BASE, CPU_RTC_REG_LENGTH, XTHAL_AR_RWXrwx, XTHAL_MEM_DEVICE, XTHAL_CAFLAG_EXACT, 1, __LINE__);
#endif
	/* config mpu region attr for cpu hwspinlock ins0 */
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	xthal_mpu_set_region_attribute((void*)CPU_HWSPINLOCK_INS0_REG_BASE, CPU_HWSPINLOCK_INS0_REG_LENGTH, XTHAL_AR_RWXrwx, XTHAL_MEM_DEVICE, XTHAL_CAFLAG_EXACT, 1, __LINE__);
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIP || defined CONFIG_ARCH_HOBOT_SOC_SIGIE
	/* config mpu region attr for cpu hwspinlock ins1 */
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	xthal_mpu_set_region_attribute((void*)CPU_HWSPINLOCK_INS1_REG_BASE, CPU_HWSPINLOCK_INS1_REG_LENGTH, XTHAL_AR_RWXrwx, XTHAL_MEM_DEVICE, XTHAL_CAFLAG_EXACT, 1, __LINE__);
#endif
	/* config mpu region attr for cpusys router */
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	xthal_mpu_set_region_attribute((void*)CPUSYS_ROUTER_REG_BASE, CPUSYS_ROUTER_REG_LENGTH, XTHAL_AR_RWXrwx, XTHAL_MEM_DEVICE, XTHAL_CAFLAG_EXACT, 1, __LINE__);
}

/* get ipcm base*/
static inline uint32_t get_ipcmbase(void)
{
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIP
	return CPU_IPCM0_BASE + xthal_get_prid() * IPCM_SIZE;
#else
	return CPU_IPCM1_BASE;
#endif
}

/* mbox for boot*/
static void mbox_rxcb_handler_boot(void *cb_arg, uint8_t ipcm_id, uint8_t chan_id, void *data)
{
	if (ipcm_id == MBOX_BOOT_IPCM && chan_id == MBOX_BOOT_CHAN) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		timesync_handler((timesync_event*)data);
	}
	(void)cb_arg;
	(void)data;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mbox_config_chan_boot(void)
{
	/*mbox channel information*/
	struct mbox_chan_dev mbox_boot_cdev = {
		.send_mbox_id = MBOX_BOOT_SEND_MBOX,
		.recv_mbox_id = MBOX_BOOT_RECV_MBOX,
		.local_id = MBOX_BOOT_LOCAL_ID,
		.remote_id = MBOX_BOOT_REMOTE_ID,
		.local_ack_link_mode = 0,
		.irq = MBOX_BOOT_IRQ,
	};

	struct user_chan_cfg mbox_boot_ucfg = {
		.timeout = MBOX_BOOT_TIMEOUT,
		.trans_flags = MBOX_BOOT_TRANS_FLGAS,
		.rx_cb = mbox_rxcb_handler_boot,
		.rx_cb_arg = NULL,
		.cdev = &mbox_boot_cdev,
	};
	int32_t ret;

	ret = hb_mbox_open_chan(MBOX_BOOT_IPCM, MBOX_BOOT_CHAN, &mbox_boot_ucfg);
	if (ret < 0)
		DSP_ERR("%s[%d]:err: hb_mbox_open_chan failed: %d\n",
						__func__, __LINE__, ret);
	(void)xos_mutex_create(&g_mbox_boot_lock, 0, 0);
}

void mbox_deconfig_chan_boot(void)
{
	uint32_t ipcm_base = get_ipcmbase();

	(void)xos_mutex_delete(&g_mbox_boot_lock);
	(void)hb_mbox_close_chan(MBOX_BOOT_IPCM, MBOX_BOOT_CHAN);
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	(void)com_clear_src((uint8_t *)ipcm_base, MBOX_BOOT_SEND_MBOX, MBOX_BOOT_LOCAL_ID);
}

static int32_t mbox_send_notify_boot(uint32_t reason)
{
	uint32_t tmp_data[NUM_DATA_PER_IPCM] = {0, 0, 0, 0, 0, 0, NUM_DATA_PER_IPCM};
	int32_t ret = 0;

	(void)xos_mutex_lock(&g_mbox_boot_lock);
	ret = hb_mbox_send(MBOX_BOOT_IPCM, MBOX_BOOT_CHAN, (void *)tmp_data);
	if (ret < 0) {
		printf("%s[%d]: hb_mbox_send failed: %d\n",
						__func__, __LINE__, ret);
		(void)xos_mutex_unlock(&g_mbox_boot_lock);
		return ret;
	}
	ret = hb_mbox_flush(MBOX_BOOT_IPCM, MBOX_BOOT_CHAN, MBOX_BOOT_TIMEOUT);
	if (ret < 0) {
		printf("%s[%d]:hb_mbox_flush failed: %d\n",
						__func__, __LINE__, ret);
		(void)xos_mutex_unlock(&g_mbox_boot_lock);
		return ret;
	}
	(void)xos_mutex_unlock(&g_mbox_boot_lock);

	return 0;
}

/* mbox for log*/
uint32_t mbox_log_get_idx(void)
{
	return g_write_index;
}

void mbox_log_set_idx(uint32_t widx)
{
	g_write_index = widx;
}

uint32_t mbox_log_ready(void)
{
	return g_mbox_log_inited;
}

void mbox_log_enable(void)
{
	g_mbox_log_inited = 1U;
}

void mbox_log_disable(void)
{
	g_mbox_log_inited = 0U;
}

static void mbox_rxcb_handler_log(void *cb_arg, uint8_t ipcm_id, uint8_t chan_id, void *data)
{
	if (ipcm_id == MBOX_LOG_IPCM && chan_id == MBOX_LOG_CHAN) {
		DSP_INFO("mbox_rxcb_handler_log.\n");
	}
	(void)cb_arg;
	(void)data;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mbox_config_chan_log(void)
{
	/*mbox channel information*/
	struct mbox_chan_dev mbox_log_cdev = {
		.send_mbox_id = MBOX_LOG_SEND_MBOX,
		.recv_mbox_id = MBOX_LOG_RECV_MBOX,
		.local_id = MBOX_LOG_LOCAL_ID,
		.remote_id = MBOX_LOG_REMOTE_ID,
		.local_ack_link_mode = 0,
		.irq = MBOX_LOG_IRQ,
	};

	struct user_chan_cfg mbox_log_ucfg = {
		.timeout = MBOX_LOG_TIMEOUT,
		.trans_flags = MBOX_LOG_TRANS_FLGAS,
		.rx_cb = mbox_rxcb_handler_log,
		.rx_cb_arg = NULL,
		.cdev = &mbox_log_cdev,
	};
	int32_t ret;

	ret = hb_mbox_open_chan(MBOX_LOG_IPCM, MBOX_LOG_CHAN, &mbox_log_ucfg);
	if (ret < 0)
		DSP_ERR("%s[%d]:err: hb_mbox_open_chan failed: %d\n",
						__func__, __LINE__, ret);
	(void)xos_mutex_create(&g_mbox_log_lock, 0, 0);
}

void mbox_deconfig_chan_log(void)
{
	uint32_t ipcm_base = get_ipcmbase();

	(void)xos_mutex_delete(&g_mbox_log_lock);
	mbox_log_disable();
	(void)hb_mbox_close_chan(MBOX_LOG_IPCM, MBOX_LOG_CHAN);
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	(void)com_clear_src((uint8_t *)ipcm_base, MBOX_LOG_SEND_MBOX, MBOX_LOG_LOCAL_ID);
}

static int32_t mbox_send_notify_log(uint32_t reason)
{
	uint32_t tmp_data[NUM_DATA_PER_IPCM] = {0, 0, 0, 0, 0, 0, NUM_DATA_PER_IPCM};
	int32_t ret = 0;

	tmp_data[1] = g_write_index;

	(void)xos_mutex_lock(&g_mbox_log_lock);
	ret = hb_mbox_send(MBOX_LOG_IPCM, MBOX_LOG_CHAN, (void *)tmp_data);
	if (ret < 0) {
		printf("%s[%d]: hb_mbox_send failed: %d\n",
						__func__, __LINE__, ret);
		(void)xos_mutex_unlock(&g_mbox_log_lock);
		return ret;
	}
	ret = hb_mbox_flush(MBOX_LOG_IPCM, MBOX_LOG_CHAN, MBOX_LOG_TIMEOUT);
	if (ret < 0) {
		printf("%s[%d]:hb_mbox_flush failed: %d\n",
						__func__, __LINE__, ret);
		(void)xos_mutex_unlock(&g_mbox_log_lock);
		return ret;
	}
	(void)xos_mutex_unlock(&g_mbox_log_lock);

	return 0;
}

static void mbox_rxcb_handler_rpmsg(void *cb_arg, uint8_t ipcm_id, uint8_t chan_id, void *data)
{
	if (ipcm_id == MBOX_RPMSG_IPCM && chan_id == MBOX_RPMSG_CHAN) {
		env_isr(0);
		env_isr(1);
	}
	(void)cb_arg;
	(void)data;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void mbox_config_chan_rpmsg(void)
{
	/*mbox channel information*/
	struct mbox_chan_dev rpmsg_cdev = {
		.send_mbox_id = MBOX_RPMSG_SEND_MBOX,
		.recv_mbox_id = MBOX_RPMSG_RECV_MBOX,
		.local_id = MBOX_RPMSG_LOCAL_ID,
		.remote_id = MBOX_RPMSG_REMOTE_ID,
		.local_ack_link_mode = 0,
		.irq = MBOX_RPMSG_IRQ,
	};

	struct user_chan_cfg rpmsg_ucfg = {
		.timeout = MBOX_RPMSG_TIMEOUT,
		.trans_flags = MBOX_RPMSG_TRANS_FLGAS,
		.rx_cb = mbox_rxcb_handler_rpmsg,
		.rx_cb_arg = NULL,
		.cdev = &rpmsg_cdev,
	};
	int32_t ret;

	ret = hb_mbox_open_chan(MBOX_RPMSG_IPCM, MBOX_RPMSG_CHAN, &rpmsg_ucfg);
	if (ret < 0)
		DSP_ERR("%s[%d]:err: hb_mbox_open_chan failed: %d\n",
						__func__, __LINE__, ret);
}

void mbox_deconfig_chan_rpmsg(void)
{
	uint32_t ipcm_base = get_ipcmbase();

	(void)hb_mbox_close_chan(MBOX_RPMSG_IPCM, MBOX_RPMSG_CHAN);
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	(void)com_clear_src((uint8_t *)ipcm_base, MBOX_RPMSG_SEND_MBOX, MBOX_RPMSG_LOCAL_ID);
}

int32_t mbox_send_notify_rpmsg(void)
{
	uint32_t tmp_data[NUM_DATA_PER_IPCM] = {1, 2, 3, 5,6, 9, NUM_DATA_PER_IPCM};
	int32_t ret = 0;

	ret = hb_mbox_send(MBOX_RPMSG_IPCM, MBOX_RPMSG_CHAN, (void *)tmp_data);
	if (ret < 0) {
		printf("%s[%d]:err: hb_mbox_send failed: %d\n",
						__func__, __LINE__, ret);
		return ret;
	}

	return 0;
}

int32_t vdsp_vic_int_to_acore(uint32_t dsp_id, uint32_t reason)
{
	int32_t  ret = 0;

	if (NUM_VDSP0 == dsp_id || NUM_VDSP1 == dsp_id) {
		if (IPI_REASON_RPMSG == reason) {
			ret = mbox_send_notify_rpmsg();
		} else if (IPI_REASON_BOOT_SYNC == reason) {
			ret = mbox_send_notify_boot(reason);
		} else if (IPI_REASON_LOG == reason) {
			ret = mbox_send_notify_log(reason);
		} else {
			//other reason
		}
	} else {
		printf("%s: invalid dsp id %d", __func__, dsp_id);
		return VDSP_ERR_INVALID_PARAMS;
	}

	return ret;
}

void mbox_deconfig_chan_ipc(void)
{
	uint32_t ipcm_base = get_ipcmbase();

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (uint8_t i = 0; i < INS_ENABLE_NUM; i++) {
		(void)hb_mbox_close_chan(MBOX_IPC_IPCM, i);
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		(void)com_clear_src((uint8_t *)ipcm_base, g_mcdev[i].send_mbox_id, g_mcdev[i].local_id);
	}
}

// vdsp server sync to acore
int32_t vdsp_server_wait_inited(void)
{
	int32_t  ret = VDSP_OK;

	DSP_DBG("%s entry.\n", __func__);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = xos_event_create(&g_event_sync, BOOT_COMPLETE_EVENT_MASK_BIT, 0);
	if (ret != XOS_OK) {
		DSP_ERR("%s: g_event_sync create fail=%d.\n", __func__, ret);
		return VDSP_ERR_FAULT;
	}

	return ret;
}

int32_t vdsp_server_ready(uint32_t bits)
{
	int32_t  ret = VDSP_OK;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (bits > BOOT_COMPLETE_EVENT_MASK_BIT) {
		DSP_ERR("%s: invalid bits-0x%x.", __func__, bits);
		return VDSP_ERR_INVALID_PARAMS;
	}

	DSP_DBG("%s entry.\n", __func__);
	ret = xos_event_set(&g_event_sync, bits);
	if (ret != XOS_OK) {
		DSP_ERR("%s: g_event_sync set fail=%d.\n", __func__, ret);
		return VDSP_ERR_FAULT;
	}

	return ret;
}

int32_t vdsp_server_waitall_timeout(uint64_t msecs)
{
	int32_t  ret = VDSP_OK;
	uint64_t cycles = xos_msecs_to_cycles(msecs);

	DSP_DBG("%s entry.\n", __func__);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = xos_event_wait_all_timeout(&g_event_sync, BOOT_COMPLETE_EVENT_MASK_BIT, cycles);
	if (ret != XOS_OK) {
		DSP_ERR("%s: g_event_sync wait_all fail=%d.\n", __func__, ret);
		return VDSP_ERR_FAULT;
	}

	return ret;
}

// trigger a interrupt to acore
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void hb_vdsp_sync_stop(void)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	*(volatile uint32_t *)(CPUSYS_ROUTER_REG_BASE + CPUSYS_ROUTER_TRIG_ACORE_OFFSET) = (1U);
}

// trigger vdsp trap to waiti via interrupt
void hb_vdsp_reginter_trig(uint32_t intidx)
{
	uint32_t retint_trigrreg = CPUSYS_ROUTER_REG_BASE + CPUSYS_ROUTER_TRIG_VDSP_OFFSET + (intidx - CPU_TRIG_VDSP_INTERRUPT0) * 4U;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	*(volatile uint32_t *)(retint_trigrreg) = (1U);
	DSP_UART_OUT("%s-%d intidx=%d trigrreg=0x%x.\n", __func__, __LINE__, intidx, retint_trigrreg);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void hb_vdsp_reginter_clear(uint32_t intidx)
{
	uint32_t retint_clearreg = CPUSYS_ROUTER_REG_BASE + CPUSYS_ROUTER_TRIG_VDSP_OFFSET + (intidx - CPU_TRIG_VDSP_INTERRUPT0) * 4U;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	*(volatile uint32_t *)(retint_clearreg) = (0U);
	DSP_UART_OUT("%s-%d intidx=%d clearreg=0x%x.\n", __func__, __LINE__, intidx, retint_clearreg);
}

//int handler: only use printf,
static void hb_vdsp_reginter_handler0(void * arg)
{
	uint32_t ps;

	int32_t irq = (int32_t)arg;
	DSP_UART_OUT("%s irq is %d.\n", __func__, irq);

	//1. clear reg interrupt
	hb_vdsp_reginter_clear(irq);

	//2. disable all interrupts
	DSP_UART_OUT("%s disable all interrupts.\n", __func__);
	ps = xos_disable_interrupts();

	DSP_UART_OUT("%s cache invalidate.\n", __func__);
	xthal_icache_all_invalidate();
	xthal_dcache_all_writeback_inv();

	//3. waiti and send intr to acore
	DSP_UART_OUT("%s sync stop to acore.\n", __func__);
	hb_vdsp_sync_stop();

	//4. force to waiti
	DSP_UART_OUT("%s force to waiti.\n", __func__);
	while(1) {
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
		XT_WAITI(0xF);
#else
		XT_WAITI(0x0);
#endif
	}
	DSP_UART_OUT("%s XT_WAITI 0xF exit.\n", __func__);//Should never get here.
}

int32_t hb_vdsp_reg_interrupt_for_waiti(void)
{
	int32_t ret = 0;
	uint32_t irq = 0;

#if !defined CONFIG_ARCH_HOBOT_SOC_SIGIB
	//CPU_TRIG_VDSP_INTERRUPT0
	irq = CPU_TRIG_VDSP_INTERRUPT0;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	ret = xos_register_interrupt_handler(irq, (XosIntFunc *)hb_vdsp_reginter_handler0, (void *)irq);
	if (ret != XOS_OK) {
		DSP_ERR("xos_register_interrupt %d failed\n", irq);
		return -1;
	}
	ret = xos_interrupt_enable(irq);
	if (ret != XOS_OK) {
		DSP_ERR("xos_interrupt_enable %d failed\n", irq);
		return -1;
	}
else
	// SIGIB trigger vdsp intr type is nmi and no need register handler
	// replaced by NMI_Handler(xthal weak function)
#endif

	DSP_DBG("%s ret is %d.\n", __func__, ret);

	return ret;
}

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
void NMI_Handler()
{
	DSP_UART_OUT("NMI_Handler WWDT_READ_COUNTDOWN=0x%x\n", WWDT_READ_COUNTDOWN());
	hb_vdsp_reginter_handler0((void*)CPU_TRIG_VDSP_INTERRUPT0);
}
#endif
