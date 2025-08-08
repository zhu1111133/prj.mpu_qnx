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
#ifdef CONFIG_J6E_SPARKLER
#define DSP_FREQ					(12000000UL)
#else
#define DSP_FREQ					(1000000000UL)
#endif
#define TICK_CYCLES					(xos_get_clock_freq()/100U)		/* 10ms a tick */

/* mem config */
#define VDSP_TCM_BASE_ADDR				(0x08000000)
#define VDSP_TCM_SIZE               			(0x90000)
#define VDSP_DTCM_SIZE               			(0x40000U)

#define VDSP_RESERVED_IOVA_DDR				(0xF0000000)
#ifdef CONFIG_VDSP0
#define ARM_RESERVED_PA_DDR				(0xB0000000)
#define ARM_RESERVED_SIZE               		(0x4000000)
#elif CONFIG_VDSP1
#define ARM_RESERVED_PA_DDR				(0xB0000000)
#define ARM_RESERVED_SIZE               		(0x4000000)
#else
#endif

/* IPC share mem config */
#define VDSP_IPC_MEM_ADDR_ACORE				(0xB3FDE000)
#define VDSP_IPC_MEM_ADDR_VDSP				(0xF3FDE000)

/* uart config */
#define UART0_BASE					(CPU_UART0_REG_BASE)
#define UART1_BASE					(CPU_UART1_REG_BASE)
#define UART2_BASE					(CPU_UART1_REG_BASE)
#define UART3_BASE					(CPU_UART1_REG_BASE)
#define UART4_BASE					(CPU_UART1_REG_BASE)
#define UART_BASE					UART1_BASE
#define UART_CLK_SRC					(200000000UL)
#define UART_BAUDRATE					(115200U)
/* open this macro when vdsp use uart only */
//#define CONFIG_UART_INIT_BY_VDSP

/* mailbox config */
#define MBOX_RPMSG_IPCM					(0U)/**< mbox ipcm id for rpmsg */
#define MBOX_RPMSG_CHAN					(9U)/**< mbox channel id for rpmsg */
#define MBOX_RPMSG_SEND_MBOX				(15)/**< send mbox id for rpmsg */
#define MBOX_RPMSG_RECV_MBOX				(31)/**< recv mbox id for rpmsg */
#define MBOX_RPMSG_LOCAL_ID				(15)/**< mbox local id for rpmsg */
#define MBOX_RPMSG_REMOTE_ID				(31)/**< mbox remote id for rpmsg */
#define MBOX_RPMSG_IRQ					(9)/**< mbox irq for rpmsg */
#define MBOX_RPMSG_TIMEOUT				(1)/**< mbox timeout for rpmsg */
#define MBOX_RPMSG_TRANS_FLGAS				(0x0)/**< mbox trans_flags for rpmsg */

#define MBOX_BOOT_IPCM					(0U)/**< mbox ipcm id for rpmsg */
#define MBOX_BOOT_CHAN					(8U)/**< mbox channel id for rpmsg */
#define MBOX_BOOT_SEND_MBOX				(14)/**< send mbox id for rpmsg */
#define MBOX_BOOT_RECV_MBOX				(30)/**< recv mbox id for rpmsg */
#define MBOX_BOOT_LOCAL_ID				(14)/**< mbox local id for rpmsg */
#define MBOX_BOOT_REMOTE_ID				(30)/**< mbox remote id for rpmsg */
#define MBOX_BOOT_IRQ					(8)/**< mbox irq for rpmsg */
#define MBOX_BOOT_TIMEOUT				(1)/**< mbox timeout for rpmsg */
#define MBOX_BOOT_TRANS_FLGAS				(0x5)/**< mbox trans_flags for rpmsg */

#define MBOX_LOG_IPCM					(0U)/**< mbox ipcm id for rpmsg */
#define MBOX_LOG_CHAN					(7U)/**< mbox channel id for rpmsg */
#define MBOX_LOG_SEND_MBOX				(13)/**< send mbox id for rpmsg */
#define MBOX_LOG_RECV_MBOX				(29)/**< recv mbox id for rpmsg */
#define MBOX_LOG_LOCAL_ID				(13)/**< mbox local id for rpmsg */
#define MBOX_LOG_REMOTE_ID				(29)/**< mbox remote id for rpmsg */
#define MBOX_LOG_IRQ					(7)/**< mbox irq for rpmsg */
#define MBOX_LOG_TIMEOUT				(1)/**< mbox timeout for rpmsg */
#define MBOX_LOG_TRANS_FLGAS				(0x5)/**< mbox trans_flags for rpmsg */

#define MBOX_IPC_IPCM  					(0U)

/* dsp log config */
#define DSP_LOG_SIZE					(0x2000U)

#define HW_SPINLOCK_ID_VDSP0_SHM_LOG			(144)
#define HW_SPINLOCK_ID_VDSP1_SHM_LOG			(145)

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
#define CPU_TRIG_VDSP_INTERRUPT0			(10U)
#define CPU_TRIG_VDSP_INTERRUPT1			(11U)
#define CPU_TRIG_VDSP_INTERRUPT2			(12U)
#define CPU_TRIG_VDSP_INTERRUPT3			(13U)

/* stl poll config */
// TODO
#define CONFIG_STL_THREAD
#define STL_THREAD_TEST_PERIOD				(133U)


/* test config */
// #define CONFIG_STRESS_TEST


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
