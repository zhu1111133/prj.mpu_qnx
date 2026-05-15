/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file hb_hardware_cfg.h
 *
 * @NO{S05E03C02}
 * @ASIL{B}
 */
#ifndef HB_HARDWARE_CFG_H
#define HB_HARDWARE_CFG_H

#include "hb_hardware_info.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* clk config */
#ifdef CONFIG_J6X_SPARKLER
#  if defined CONFIG_ARCH_HOBOT_SOC_SIGIP
#    define DSP_FREQ (18000000UL)
#  else
#    define DSP_FREQ (12000000UL)
#  endif
#else /*CONFIG_J6X_SPARKLER end*/
#  if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#    define DSP_FREQ (800000000UL)
#  else
#    define DSP_FREQ (1000000000UL)
#  endif
#endif

/* 10ms a tick */
#define TICK_CYCLES (xos_get_clock_freq()/100U)

/* mem config */
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define VDSP_TCM_BASE_DEV_ADDR				(0x23000000U)
#else
#define VDSP_TCM_BASE_DEV_ADDR				(0x08000000U)
#endif

#define VDSP_TCM_BASE_ADDR				(VDSP_TCM_BASE_DEV_ADDR)

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define ARM_RESERVED_PA_DDR				(0xB2400000)
#else
#define ARM_RESERVED_PA_DDR				(0xB0000000)
#endif

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define VDSP_TCM_SIZE               			(0x100000U)
#else
#define VDSP_TCM_SIZE               			(0x90000U)
#endif

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define VDSP_DTCM_SIZE               			(0x80000U)
#else
#define VDSP_DTCM_SIZE               			(0x40000U)
#endif

#define DRAM0_BASE_ADDR					(VDSP_TCM_BASE_DEV_ADDR)
#define DRAM0_SIZE					(VDSP_DTCM_SIZE)
#define DRAM1_BASE_ADDR					(DRAM0_BASE_ADDR + DRAM0_SIZE)
#define DRAM1_SIZE					(VDSP_DTCM_SIZE)

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define VDSP_RESERVED_IOVA_DDR				(0xB2400000)
#else
#define VDSP_RESERVED_IOVA_DDR				(0xF0000000)
#endif

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define ARM_RESERVED_SIZE				(0x1c00000)
#else
#define ARM_RESERVED_SIZE				(0x4000000)
#endif

/* IPC share mem config */
#define VDSP_IPC_MEM_ADDR_PA				(0xB3FDE000)
#define VDSP_IPC_MEM_ADDR_ACORE				(VDSP_IPC_MEM_ADDR_PA + xthal_get_prid() * 0x08000000)
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define VDSP_IPC_MEM_ADDR_VDSP				(VDSP_IPC_MEM_ADDR_PA)
#else
#define VDSP_IPC_MEM_ADDR_VDSP				(0xF3FDE000)
#endif

/* uart config */
#define UART0_BASE					(CPU_UART0_REG_BASE)
#define UART1_BASE					(CPU_UART1_REG_BASE)
#define UART2_BASE					(CPU_UART1_REG_BASE)
#define UART3_BASE					(CPU_UART1_REG_BASE)
#define UART4_BASE					(CPU_UART1_REG_BASE)
#define UART_BASE					UART1_BASE
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIP
// J6P
#define UART_CLK_SRC					(18000000UL)
#define UART_BAUDRATE					(576000U)
#else
// J6E
#define UART_CLK_SRC					(200000000UL)
#define UART_BAUDRATE					(115200U)
#endif

#if defined CONFIG_J6X_SPARKLER
/* open this macro when vdsp use uart only, generally acore uart already init when boot */
// #define CONFIG_UART_INIT_BY_VDSP
#endif

/* mailbox config */
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIP
#define HW_MBOX_BASE_ID					(7)
#define HW_MBOX_ID_OFFSET				(16)
#define HW_MBOX_IRQ_OFFSET				(27)
#define HW_MBOX_CHAN_OFFSET				(7U)
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define HW_MBOX_BASE_ID					(5)
#define HW_MBOX_ID_OFFSET				(8)
#define HW_MBOX_IRQ_OFFSET				(23)
#define HW_MBOX_CHAN_OFFSET				(3U)
#else
#define HW_MBOX_BASE_ID					(13)
#define HW_MBOX_ID_OFFSET				(16)
#define HW_MBOX_IRQ_OFFSET				(7)
#define HW_MBOX_CHAN_OFFSET				(7U)
#endif

#define MBOX_IPC_IPCM  					(0U)/**< mbox ipcm id */

#define MBOX_RPMSG_IPCM					(MBOX_IPC_IPCM)/**< mbox ipcm id for log */
#define MBOX_RPMSG_CHAN					(2U + HW_MBOX_CHAN_OFFSET)/**< mbox channel id for log */
#define MBOX_RPMSG_SEND_MBOX				(2 + HW_MBOX_BASE_ID)/**< send mbox id for log */
#define MBOX_RPMSG_RECV_MBOX				(2 + HW_MBOX_BASE_ID + HW_MBOX_ID_OFFSET)/**< recv mbox id for log */
#define MBOX_RPMSG_LOCAL_ID				(MBOX_RPMSG_SEND_MBOX)/**< mbox local id for log */
#define MBOX_RPMSG_REMOTE_ID				(MBOX_RPMSG_RECV_MBOX)/**< mbox remote id for log */
#define MBOX_RPMSG_IRQ					(2 + HW_MBOX_IRQ_OFFSET)/**< mbox irq for log */
#define MBOX_RPMSG_TIMEOUT				(10)/**< mbox timeout for log */
#define MBOX_RPMSG_TRANS_FLGAS				(0x0)/**< mbox trans_flags for log */

#define MBOX_BOOT_IPCM					(MBOX_IPC_IPCM)/**< mbox ipcm id for boot */
#define MBOX_BOOT_CHAN					(1U + HW_MBOX_CHAN_OFFSET)/**< mbox channel id for boot */
#define MBOX_BOOT_SEND_MBOX				(1 + HW_MBOX_BASE_ID)/**< send mbox id for boot */
#define MBOX_BOOT_RECV_MBOX				(1 + HW_MBOX_BASE_ID + HW_MBOX_ID_OFFSET)/**< recv mbox id for boot */
#define MBOX_BOOT_LOCAL_ID				(MBOX_BOOT_SEND_MBOX)/**< mbox local id for boot */
#define MBOX_BOOT_REMOTE_ID				(MBOX_BOOT_RECV_MBOX)/**< mbox remote id for boot */
#define MBOX_BOOT_IRQ					(1 + HW_MBOX_IRQ_OFFSET)/**< mbox irq for boot */
#define MBOX_BOOT_TIMEOUT				(10)/**< mbox timeout for boot */
#define MBOX_BOOT_TRANS_FLGAS				(0x5)/**< mbox trans_flags for boot */

#define MBOX_LOG_IPCM					(MBOX_IPC_IPCM)/**< mbox ipcm id for log */
#define MBOX_LOG_CHAN					(0U + HW_MBOX_CHAN_OFFSET)/**< mbox channel id for log */
#define MBOX_LOG_SEND_MBOX				(0 + HW_MBOX_BASE_ID)/**< send mbox id for log */
#define MBOX_LOG_RECV_MBOX				(0 + HW_MBOX_BASE_ID + HW_MBOX_ID_OFFSET)/**< recv mbox id for log */
#define MBOX_LOG_LOCAL_ID				(MBOX_LOG_SEND_MBOX)/**< mbox local id for log */
#define MBOX_LOG_REMOTE_ID				(MBOX_LOG_RECV_MBOX)/**< mbox remote id for log */
#define MBOX_LOG_IRQ					(0 + HW_MBOX_IRQ_OFFSET)/**< mbox irq for log */
#define MBOX_LOG_TIMEOUT				(10)/**< mbox timeout for log */
#define MBOX_LOG_TRANS_FLGAS				(0x5)/**< mbox trans_flags for log */

/* dsp log config */
#define DSP_LOG_SIZE					(0x2000U)

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define HW_SPINLOCK_ID_VDSP0_SHM_LOG			(140)
#else
#define HW_SPINLOCK_ID_VDSP0_SHM_LOG			(144)
#endif
#define HW_SPINLOCK_ID_VDSP1_SHM_LOG			(176)

/* boot event mask */
#define BOOT_SERVER_WAIT_TIMEOUT_MS			(1000U) /* timeout ms */
#define LBIT(nr)					((uint32_t)1 << (nr))

#define BOOT_COMPLETE_EVENT_MASK_BIT0			LBIT(0) /* watchdog */
#ifdef CONFIG_TEST_CASE
#define BOOT_COMPLETE_EVENT_MASK_BIT1			LBIT(1) /* rpmsg server rpmsg_op */
#define BOOT_COMPLETE_EVENT_MASK_BIT2			LBIT(2) /* rpmsg server rpmsg_bpu */
#else
#define BOOT_COMPLETE_EVENT_MASK_BIT1			(0x0U) /* rpmsg server rpmsg_op */
#define BOOT_COMPLETE_EVENT_MASK_BIT2			(0x0U) /* rpmsg server rpmsg_bpu */
#endif
#define BOOT_COMPLETE_EVENT_MASK_BIT3			LBIT(3) /* rpmsg server acore_diag_errcode */
#define BOOT_COMPLETE_EVENT_MASK_BIT4			(0x0U) /* rpmsg server acore_heart */
#define BOOT_COMPLETE_EVENT_MASK_BIT5			(0x0U) /* reserved */
#define BOOT_COMPLETE_EVENT_MASK_BIT6			(0x0U) /* reserved */
#define BOOT_COMPLETE_EVENT_MASK_BIT7			(0x0U) /* reserved */

#define BOOT_COMPLETE_EVENT_MASK_BIT			(BOOT_COMPLETE_EVENT_MASK_BIT0 \
	| BOOT_COMPLETE_EVENT_MASK_BIT1 \
	| BOOT_COMPLETE_EVENT_MASK_BIT2 \
	| BOOT_COMPLETE_EVENT_MASK_BIT3 \
	| BOOT_COMPLETE_EVENT_MASK_BIT4 \
	| BOOT_COMPLETE_EVENT_MASK_BIT5 \
	| BOOT_COMPLETE_EVENT_MASK_BIT6 \
	| BOOT_COMPLETE_EVENT_MASK_BIT7)

// For old app version compatibility purposes
#define BOOT_COMPLETE_EVNET_MASK_BIT BOOT_COMPLETE_EVENT_MASK_BIT
#define BOOT_COMPLETE_EVNET_MASK_BIT0 BOOT_COMPLETE_EVENT_MASK_BIT0
#define BOOT_COMPLETE_EVNET_MASK_BIT1 BOOT_COMPLETE_EVENT_MASK_BIT1
#define BOOT_COMPLETE_EVNET_MASK_BIT2 BOOT_COMPLETE_EVENT_MASK_BIT2
#define BOOT_COMPLETE_EVNET_MASK_BIT3 BOOT_COMPLETE_EVENT_MASK_BIT3
#define BOOT_COMPLETE_EVNET_MASK_BIT4 BOOT_COMPLETE_EVENT_MASK_BIT4
#define BOOT_COMPLETE_EVNET_MASK_BIT5 BOOT_COMPLETE_EVENT_MASK_BIT5
#define BOOT_COMPLETE_EVNET_MASK_BIT6 BOOT_COMPLETE_EVENT_MASK_BIT6
#define BOOT_COMPLETE_EVNET_MASK_BIT7 BOOT_COMPLETE_EVENT_MASK_BIT7

/* ipi reason */
#define IPI_REASON_RPMSG				(0x1U)
#define IPI_REASON_DIAG_ERR				(0x2U)
#define IPI_REASON_DIAG_HANDLE_STATUS			(0x4U)
#define IPI_REASON_BOOT_SYNC				(0x10U)
#define IPI_REASON_LOG					(0x20U)

/* devcontrol cmd */
#define DSP_SLEEP					"sleep"
#define DSP_LOGLEVEL					"loglevel"
#define DSP_THREAD_ON					"thread_on"
#define DSP_THREAD_OFF					"thread_off"
#define DSP_WWDT_ON					"wdt_on"
#define DSP_WWDT_OFF					"wdt_off"
#define DSP_UART_GETPARM				"uartgp"
#define DSP_UART_SWITCH					"uartsw"
#define DSP_CORRECTECC_INJECT				"correctecc_injection"
#define DSP_ARITHMETIC_INJECT				"arithmetic_injection"

// register interrupt for waiti
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIP
#define CPUSYS_ROUTER_TRIG_VDSP_OFFSET 		(0x1000U + (uint32_t)xthal_get_prid() * 8u)
#define CPUSYS_ROUTER_TRIG_ACORE_OFFSET 		(0x1010U + (uint32_t)xthal_get_prid() * 4u)
#define CPU_TRIG_VDSP_INTERRUPT0			(36U)
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIE
#define CPUSYS_ROUTER_TRIG_VDSP_OFFSET 		(0x7000U)
#define CPUSYS_ROUTER_TRIG_ACORE_OFFSET 		(0x400CU)
#define CPU_TRIG_VDSP_INTERRUPT0			(10U)
#define CPU_TRIG_VDSP_INTERRUPT1			(11U)
#define CPU_TRIG_VDSP_INTERRUPT2			(12U)
#define CPU_TRIG_VDSP_INTERRUPT3			(13U)
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define CPUSYS_ROUTER_TRIG_VDSP_OFFSET 		(0x6004U)
#define CPUSYS_ROUTER_TRIG_ACORE_OFFSET 		(0x4000U)
#define CPU_TRIG_VDSP_INTERRUPT0			(15U)
#else
#error "unsupport CONFIG_ARCH_HOBOT_SOC"
#endif

/* stl poll config */
#define CONFIG_STL_THREAD
#define STL_THREAD_TEST_PERIOD				(133U)

/* register mpu config */
void config_reg_mpu_region_attr(void);

/* mailbox config */
void mbox_config_chan_boot(void);
void mbox_deconfig_chan_boot(void);

uint32_t mbox_log_get_idx(void);
void mbox_log_set_idx(uint32_t widx);
uint32_t mbox_log_ready(void);
void mbox_config_chan_log(void);
void mbox_deconfig_chan_log(void);
void mbox_log_enable(void);
void mbox_log_disable(void);

void mbox_config_chan_rpmsg(void);
void mbox_deconfig_chan_rpmsg(void);
int32_t mbox_send_notify_rpmsg(void);
int32_t vdsp_vic_int_to_acore(uint32_t dsp_id, uint32_t reason);

void mbox_deconfig_chan_ipc(void);

// vdsp server sync to acore
int32_t vdsp_server_wait_inited(void);
int32_t vdsp_server_ready(uint32_t bits);
int32_t vdsp_server_waitall_timeout(uint64_t msecs);

// trigger a interrupt to acore
void hb_vdsp_sync_stop(void);

// register interrupt for waiti
void hb_vdsp_reginter_trig(uint32_t intidx);
void hb_vdsp_reginter_clear(uint32_t intidx);
int32_t hb_vdsp_reg_interrupt_for_waiti(void);

/**
 * @NO{S05E03C01I}
 * @ASIL{B}
 * @brief Default device thread for vdsp control
 *
 * @param[in] arg: arg of thread func
 * @param[in] unused: unused arg
 *
 * @retval "0": successful
 * @retval XOS_ERR_INTERNAL_ERROR: internal error
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t dev_thread_func(void * arg, int32_t unused);

/**
 * @NO{S05E02C06I}
 * @ASIL{B}
 * @brief Default stl thread
 *
 * @param[in] arg: arg of thread func
 * @param[in] unused: unused arg
 *
 * @retval "0": successful
 * @retval XOS_ERR_INTERNAL_ERROR: internal error
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t stl_thread_func(void * arg, int32_t unused);


#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* HB_HARDWARE_CFG_H */
