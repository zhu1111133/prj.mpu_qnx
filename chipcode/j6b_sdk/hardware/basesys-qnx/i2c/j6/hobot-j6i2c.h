/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2018 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef HOBOT_J6I2C_H
#define HOBOT_J6I2C_H

#include "osal.h"
#include <proto.h>
#include <errno.h>
#include "pinctrl-client.h"
#include "hobot-j6i2c-recovery.h"

#define HOBOT_J6I2C_TIMEOUT		10000000*100 /* wait interrupt timeout 10ms*100 */

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
#define HOBOT_J6I2C_DEFAULT_APBCLK 240000000
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define HOBOT_J6I2C_DEFAULT_APBCLK 200000000
#endif


#ifndef BIT
#define BIT(x)              (1 << x)
#endif
struct i2c_bus_recovery_info;

/*
 * Create a contiguous bitmask starting at bit position @l and ending at
 * position @h. For example
 * GENMASK_ULL(39, 21) gives us the 64bit vector 0x000000ffffe00000.
 */
#define GENMASK(h, l) \
	(((~0UL) - (1UL << (l)) + 1UL) & (~0UL >> (BITS_PER_LONG - 1 - (h))))

#ifdef ARRAY_SIZE
#undef ARRAY_SIZE	/* PRQA S 0841 */
#endif
#define ARRAY_SIZE(x) 			(sizeof(x) / sizeof((x)[0]))


/*
 * Registers offset
 */
#define DW_IC_CON		0x00u
#define DW_IC_TAR		0x04u
#define DW_IC_SAR		0x08u
#define DW_IC_HS_MADDR		0x0cu
#define DW_IC_DATA_CMD		0x10u
#define DW_IC_SS_SCL_HCNT	0x14u
#define DW_IC_SS_SCL_LCNT	0x18u
#define DW_IC_FS_SCL_HCNT	0x1cu
#define DW_IC_FS_SCL_LCNT	0x20u
#define DW_IC_HS_SCL_HCNT	0x24u
#define DW_IC_HS_SCL_LCNT	0x28u
#define DW_IC_INTR_STAT		0x2cu
#define DW_IC_INTR_MASK		0x30u
#define DW_IC_RAW_INTR_STAT	0x34u
#define DW_IC_RX_TL		0x38u
#define DW_IC_TX_TL		0x3cu
#define DW_IC_CLR_INTR		0x40u
#define DW_IC_CLR_RX_UNDER	0x44u
#define DW_IC_CLR_RX_OVER	0x48u
#define DW_IC_CLR_TX_OVER	0x4cu
#define DW_IC_CLR_RD_REQ	0x50u
#define DW_IC_CLR_TX_ABRT	0x54u
#define DW_IC_CLR_RX_DONE	0x58u
#define DW_IC_CLR_ACTIVITY	0x5cu
#define DW_IC_CLR_STOP_DET	0x60u
#define DW_IC_CLR_START_DET	0x64u
#define DW_IC_CLR_GEN_CALL	0x68u
#define DW_IC_ENABLE		0x6cu
#define DW_IC_STATUS		0x70u
#define DW_IC_TXFLR		0x74u
#define DW_IC_RXFLR		0x78u
#define DW_IC_SDA_HOLD		0x7cu
#define DW_IC_TX_ABRT_SOURCE	0x80u
#define DW_IC_SLV_DATA_NACK_ONLY 0x84u
#define DW_IC_DMA_CR		0x88u
#define DW_IC_DMA_TDLR		0x8cu
#define DW_IC_DMA_RDLR		0x90u
#define DW_IC_SDA_SETUP		0x94u
#define DW_IC_ACK_GENERAL_CALL	0x98u
#define DW_IC_ENABLE_STATUS	0x9cu
#define DW_IC_FS_SPKLEN		0xa0u
#define DW_IC_HS_SPKLEN		0xa4u
#define DW_IC_CLR_RESTART_DET	0xa8u
#define DW_IC_SCL_STUCK_AT_LOW_TIMEOUT	0xacu
#define DW_IC_SDA_STUCK_AT_LOW_TIMEOUT	0xb0u
#define DW_IC_CLR_SCL_STUCK_DET		0xb4u
#define DW_IC_DEVICE_ID			0xb8u
#define DW_IC_SMBUS_CLK_LOW_SEXT	0xbcu
#define DW_IC_SMBUS_CLK_LOW_MEXT	0xc0u
#define DW_IC_SMBUS_THIGH_MAX_IDLE_COUTN 0xc4u
#define DW_IC_SMBUS_INTR_STAT		0xc8u
#define DW_IC_SMBUS_INTR_MASK		0xccu
#define DW_IC_SMBUS_RAW_INTR_STAT	0xd0u
#define DW_IC_CLR_SMBUS_INTR		0xd4u
#define DW_IC_OPTIONAL_SAR		0xd8u
#define DW_IC_SMBUS_UDID_LSB		0xdcu
#define DW_IC_SMBUS_UDID_WORD0		0xdcu
#define DW_IC_SMBUS_UDID_WORD1		0xe0u
#define DW_IC_SMBUS_UDID_WORD2		0xe4u
#define DW_IC_SMBUS_UDID_WORD3		0xe8u
#define DW_IC_RESERVE			0xecu
#define DW_IC_REG_TIMEOUT_RST		0xf0u
#define DW_IC_COMP_PARAM_1		0xf4u
#define DW_IC_COMP_VERSION		0xf8u
#define DW_IC_SDA_HOLD_MIN_VERS		0x3131312Au
#define DW_IC_COMP_TYPE			0xfcu
#define DW_IC_COMP_TYPE_VALUE		0x44570140u
#define DW_IC_COMP_TYPE_MASK		0xffffu

#define DW_IC_CON_MASTER		0x1u
#define DW_IC_CON_SPEED_STD		0x2u
#define DW_IC_CON_SPEED_FAST		0x4u
#define DW_IC_CON_SPEED_HIGH		0x6u
#define DW_IC_CON_SPEED_MASK		0x6u
#define DW_IC_CON_10BITADDR_SLAVE	0x8u
#define DW_IC_CON_10BITADDR_MASTER	0x10u
#define DW_IC_CON_RESTART_EN		0x20u
#define DW_IC_CON_SLAVE_DISABLE		0x40u
#define DW_IC_CON_STOP_DET_IFADDRESSED	0x80u
#define DW_IC_CON_TX_EMPTY_CTRL		0x100u
#define DW_IC_CON_RX_FIFO_FULL_HLD_CTRL	0x200u

#define DW_IC_TAR_10BITADDR_MASTER BIT(12)

#define DW_IC_DATA_CMD_READ	BIT(8)
#define DW_IC_DATA_CMD_STOP	BIT(9)
#define DW_IC_DATA_CMD_RESTART	BIT(10)

#define DW_IC_INTR_RX_UNDER	0x001u
#define DW_IC_INTR_RX_OVER	0x002u
#define DW_IC_INTR_RX_FULL	0x004u
#define DW_IC_INTR_TX_OVER	0x008u
#define DW_IC_INTR_TX_EMPTY	0x010u
#define DW_IC_INTR_RD_REQ	0x020u
#define DW_IC_INTR_TX_ABRT	0x040u
#define DW_IC_INTR_RX_DONE	0x080u
#define DW_IC_INTR_ACTIVITY	0x100u
#define DW_IC_INTR_STOP_DET	0x200u
#define DW_IC_INTR_START_DET	0x400u
#define DW_IC_INTR_GEN_CALL	0x800u
#define DW_IC_INTR_RESTART_DET	0x1000u
#define DW_IC_INTR_DEFAULT_MASK	(DW_IC_INTR_RX_FULL | DW_IC_INTR_TX_ABRT | DW_IC_INTR_STOP_DET)
#define DW_IC_INTR_MASTER_MASK	(DW_IC_INTR_DEFAULT_MASK | DW_IC_INTR_TX_EMPTY)
#define DW_IC_INTR_SLAVE_MASK	(DW_IC_INTR_DEFAULT_MASK | DW_IC_INTR_RX_UNDER | DW_IC_INTR_RD_REQ)

#define DW_IC_STATUS_ACTIVITY		0x1u
#define DW_IC_STATUS_TFE		BIT(2)
#define DW_IC_STATUS_MASTER_ACTIVITY	BIT(5)
#define DW_IC_STATUS_SLAVE_ACTIVITY	BIT(6)
#define DW_IC_STATUS_SLAVE_ACTIVITY_SHIFT	(6)

#define DW_IC_SDA_HOLD_RX_SHIFT		16
#define DW_IC_SDA_HOLD_RX_MASK		GENMASK(23, DW_IC_SDA_HOLD_RX_SHIFT)

#define DW_IC_ENABLE_STATUS_ENABLE	BIT(0)

#define DW_IC_COMP_PARAM_1_SPEED_MODE_HIGH	(BIT(2) | BIT(3))
#define DW_IC_COMP_PARAM_1_SPEED_MODE_MASK	GENMASK(3, 2)

#define DW_IC_ERR_TX_ABRT	0x1u

/*
 * status codes
 */
#define STATUS_IDLE			0x0u
#define STATUS_WRITE_IN_PROGRESS	0x1u
#define STATUS_READ_IN_PROGRESS		0x2u

#define TIMEOUT		20u	/* ms */
#define WAIT_TIMES	100u

#define SLEEP_25US	25u
#define SLEEP_250US	250u
#define SLEEP_1000US	1000u
#define SLEEP_1100US	1100u
#define DELAY_1000MS	1000

#define DEFAULT_FALLING_TIME	300u	/* ns */

#define TIME_130NS		130
#define TIME_160NS		160
#define TIME_500NS		500
#define TIME_600NS		600
#define TIME_900NS		900
#define TIME_1300NS		1300
#define TIME_4000NS		4000
#define TIME_4700NS		4700
#define TIME_5000NS		5000

#define FREQ_1MHZ		1000000u

#define ACCESS_SWAP		0x00000001u
#define ACCESS_16BIT		0x00000002u
#define ACCESS_INTR_MASK	0x00000004u

#define MODEL_CHERRYTRAIL	0x00000100u

#define IC_CLK_TOLERANCE	500000u
#define IC_CLK_MHZ		1000000u
#define SCL_1CNT		1u
#define SCL_3CNT		3u
#define SCL_8CNT		8u

#define I2C_FIFO_MIN_LEN	(2u)
#define I2C_FIFO_LEN_DIV	(2u)
#define I2C_KHZ_DIV		(1000u)

#define I2C_SPEED_STANDARD_MODE		(100000u)
#define I2C_SPEED_FAST_MODE		(400000u)
#define I2C_SPEED_FAST_PULS_MODE	(1000000u)
#define I2C_SPEED_HIGH_MODE		(3400000u)

#define I2C_LEFT_16BIT		(16u)
#define I2C_LEFT_8BIT		(8u)
#define I2C_MASK_8BIT		(0xffu)

#define SDA_HOLD_TIME_UP	(500000u)
#define SDA_HOLD_TIME_DIV	(1000000u)

#define I2C_RETRIES_TIMES	(3)
#define I2C_DELAY_TIMES		(10u)

/*
 * operation modes
 */
#define DW_IC_MASTER		0
#define DW_IC_SLAVE		1

/*
 * Hardware abort codes from the DW_IC_TX_ABRT_SOURCE register
 *
 * Only expected abort codes are listed here
 * refer to the datasheet for the full list
 */
#define ABRT_7B_ADDR_NOACK	0
#define ABRT_10ADDR1_NOACK	1
#define ABRT_10ADDR2_NOACK	2
#define ABRT_TXDATA_NOACK	3
#define ABRT_GCALL_NOACK	4
#define ABRT_GCALL_READ		5
#define ABRT_RESERVE_6		6
#define ABRT_SBYTE_ACKDET	7
#define ABRT_RESERVE_8		8
#define ABRT_SBYTE_NORSTRT	9
#define ABRT_10B_RD_NORSTRT	10
#define ABRT_MASTER_DIS		11
#define ARB_LOST		12
#define ABRT_SLAVE_FLUSH_TXFIFO	13
#define ABRT_SLAVE_ARBLOST	14
#define ABRT_SLAVE_RD_INTX	15
#define ABRT_NUM		16

#define DW_IC_TX_ABRT_7B_ADDR_NOACK	(1UL << ABRT_7B_ADDR_NOACK)
#define DW_IC_TX_ABRT_10ADDR1_NOACK	(1UL << ABRT_10ADDR1_NOACK)
#define DW_IC_TX_ABRT_10ADDR2_NOACK	(1UL << ABRT_10ADDR2_NOACK)
#define DW_IC_TX_ABRT_TXDATA_NOACK	(1UL << ABRT_TXDATA_NOACK)
#define DW_IC_TX_ABRT_GCALL_NOACK	(1UL << ABRT_GCALL_NOACK)
#define DW_IC_TX_ABRT_GCALL_READ	(1UL << ABRT_GCALL_READ)
#define DW_IC_TX_ABRT_SBYTE_ACKDET	(1UL << ABRT_SBYTE_ACKDET)
#define DW_IC_TX_ABRT_SBYTE_NORSTRT	(1UL << ABRT_SBYTE_NORSTRT)
#define DW_IC_TX_ABRT_10B_RD_NORSTRT	(1UL << ABRT_10B_RD_NORSTRT)
#define DW_IC_TX_ABRT_MASTER_DIS	(1UL << ABRT_MASTER_DIS)
#define DW_IC_TX_ARB_LOST		(1UL << ARB_LOST)
#define DW_IC_RX_ABRT_SLAVE_RD_INTX	(1UL << ABRT_SLAVE_RD_INTX)
#define DW_IC_RX_ABRT_SLAVE_ARBLOST	(1UL << ABRT_SLAVE_ARBLOST)
#define DW_IC_RX_ABRT_SLAVE_FLUSH_TXFIFO	(1UL << ABRT_SLAVE_FLUSH_TXFIFO)

#define DW_IC_TX_ABRT_NOACK		(DW_IC_TX_ABRT_7B_ADDR_NOACK | DW_IC_TX_ABRT_10ADDR1_NOACK | \
					 DW_IC_TX_ABRT_10ADDR2_NOACK | DW_IC_TX_ABRT_TXDATA_NOACK | \
					 DW_IC_TX_ABRT_GCALL_NOACK)
#define DW_IC_ABRT_NOSLAVE		(DW_IC_TX_ABRT_7B_ADDR_NOACK | DW_IC_TX_ABRT_10ADDR1_NOACK | \
					 DW_IC_TX_ABRT_10ADDR2_NOACK |  DW_IC_TX_ABRT_GCALL_NOACK)

#define DW_IC_DEFAULT_FUNCTIONALITY (I2C_FUNC_I2C | I2C_FUNC_SMBUS_BYTE | I2C_FUNC_SMBUS_BYTE_DATA |	\
					I2C_FUNC_SMBUS_WORD_DATA | I2C_FUNC_SMBUS_BLOCK_DATA | \
					I2C_FUNC_SMBUS_I2C_BLOCK)


/**
 * hobot_j6i2c_t - private i2c-designware data
 * @dev: driver model device node
 * @base: IO registers pointer
 * @cmd_complete: tx completion indicator
 * @dma_tx_complete: dma tx completion indicator
 * @dma_rx_complete: dma rx completion indicator
 * @clk: input reference clock
 * @slave: represent an I2C slave device
 * @cmd_err: run time hadware error code
 * @msgs: points to an array of messages currently being transferred
 * @msgs_num: the number of elements in msgs
 * @msg_write_idx: the element index of the current tx message in the msgs
 *	array
 * @tx_buf_len: the length of the current tx buffer
 * @tx_buf: the current tx buffer
 * @msg_read_idx: the element index of the current rx message in the msgs
 *	array
 * @rx_buf_len: the length of the current rx buffer
 * @rx_buf: the current rx buffer
 * @msg_err: error status of the current transfer
 * @status: i2c master status, one of STATUS_*
 * @abort_source: copy of the TX_ABRT_SOURCE register
 * @irq: interrupt number for the i2c master
 * @adapter: i2c subsystem adapter node
 * @slave_cfg: configuration for the slave device
 * @tx_fifo_depth: depth of the hardware tx fifo
 * @rx_fifo_depth: depth of the hardware rx fifo
 * @rx_outstanding: current master-rx elements in tx fifo
 * @clk_freq: bus clock frequency
 * @ss_hcnt: standard speed HCNT value
 * @ss_lcnt: standard speed LCNT value
 * @fs_hcnt: fast speed HCNT value
 * @fs_lcnt: fast speed LCNT value
 * @fp_hcnt: fast plus HCNT value
 * @fp_lcnt: fast plus LCNT value
 * @hs_hcnt: high speed HCNT value
 * @hs_lcnt: high speed LCNT value
 * @pm_qos: pm_qos_request used while holding a hardware lock on the bus
 * @acquire_lock: function to acquire a hardware lock on the bus
 * @release_lock: function to release a hardware lock on the bus
 * @pm_disabled: true if power-management should be disabled for this i2c-bus
 * @disable: function to disable the controller
 * @disable_int: function to disable all interrupts
 * @init: function to initialize the I2C hardware
 * @mode: operation mode - DW_IC_MASTER or DW_IC_SLAVE
 *
 * HCNT and LCNT parameters can be used if the platform knows more accurate
 * values than the one computed based only on the input clock frequency.
 * Leave them to be %0 if not used.
 */
struct _hobot_j6i2c_t {
	struct device		dev;
    uint32_t			physbase;
    uintptr_t           regbase;
    int32_t				regsize;
    int32_t				sysctl_size;
    uint32_t			slave_addr;
    i2c_addrfmt_t       slave_addr_fmt;
    int32_t				intr;
    //coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
	int32_t				verbose;
	struct clk			*i2c_pclk; /* peripheral clock */
	struct reset_control *i2c_rst;
	uint32_t			(*get_clk_rate_khz) (const struct _hobot_j6i2c_t *dev);
	uint32_t			cmd_err;
	struct i2c_msg		*msgs;
	int32_t				msgs_num;
	int32_t				msg_write_idx;
	uint32_t			tx_buf_len;
	uint8_t				*tx_buf;
	int32_t				msg_read_idx;
	uint32_t			rx_buf_len;
	uint8_t				*rx_buf;
	int32_t				msg_err;
	uint32_t			status;
	uint32_t			abort_source;
	uint32_t			flags;
	uint32_t			functionality;
	uint32_t			master_cfg;
	uint32_t			slave_cfg;
	uint32_t			tx_fifo_depth;
	uint32_t			rx_fifo_depth;
	uint32_t			rx_outstanding;
	uint32_t			clk_freq;
	uint32_t			curr_freq;
	uint32_t			sda_hold_time;
	uint32_t			sda_falling_time;
	uint32_t			scl_falling_time;
	uint16_t			ss_hcnt;
	uint16_t			ss_lcnt;
	uint16_t			fs_hcnt;
	uint16_t			fs_lcnt;
	uint16_t			fp_hcnt;
	uint16_t			fp_lcnt;
	uint16_t			hs_hcnt;
	uint16_t			hs_lcnt;
	mtx_t				lock;
	void				(*disable)(const struct _hobot_j6i2c_t *dev);
	void				(*disable_int)(const struct _hobot_j6i2c_t *dev);
	int32_t				(*init)(struct _hobot_j6i2c_t *dev);
	uint32_t			mode;
	int16_t				bus_num;
	uint64_t			to;
	uint32_t			irq;
	bool				is_suspend;
	struct sigevent     intrevent;		/**< i2c interrupt event */
	struct i2c_bus_recovery_info rinfo;
#ifdef CONFIG_I2C_DEBUG
    struct dentry       *debugfs;
    int32_t					reldump_en;
    int32_t                 fifodump_en;
    struct osal_fifo        msgs_kfifo;
    mtx_t			kfifo_mutex;
    uint64_t             whitelist_low;
    uint64_t             whitelist_high;
#endif
#ifdef CONFIG_I2C_STL
    u32 module_id;
    osal_spinlock_t i2c_stl_spinlock;
    bool is_assert;
#endif
#ifdef CONFIG_I2C_BUSLOCK
	struct i2clock_cdev  *lock_cdev;
#endif
};

/**
 * hobot_j6i2c_readl - read the i2c register
 * @dev: the data point of hobot_j6i2c_t
 * @offset: the offset of i2c register
 */
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
uint32_t hobot_j6i2c_readl(const hobot_j6i2c_t *dev, uint32_t offset);

/**
 * hobot_j6i2c_writel - write the i2c register
 * @dev: the data point of hobot_j6i2c_t
 * @b: the value will be write to the register
 * @offset: the offset of i2c register
 */
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
void hobot_j6i2c_writel(const hobot_j6i2c_t *dev, uint32_t val, uint32_t offset);

/**
 * hobot_j6i2c_scl_hcnt - calculdata the count of ic_clk when i2c scl high
 *
 * For detail "2.15 IC_CLK Frequency Configuration"
 */
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
uint32_t hobot_j6i2c_scl_hcnt(uint32_t ic_clk, uint32_t tSYMBOL, uint32_t tf, uint32_t cond, uint32_t offset);

/**
 * hobot_j6i2c_scl_lcnt - calculdata the count of ic_clk when i2c scl low
 *
 * For detail "2.15 IC_CLK Frequency Configuration"
 */
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
uint32_t hobot_j6i2c_scl_lcnt(uint32_t ic_clk, uint32_t tLOW, uint32_t tf, uint32_t offset);

/**
 * hobot_j6i2c_enable - enaable i2c
 * @dev: the data point of hobot_j6i2c_t
 * @enable: the flag of enable i2c
 *
 * if enable = 0 the i2c controller will be disabled
 * and if enable = 1 it will be enabled.
 */
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
void hobot_j6i2c_enable(const hobot_j6i2c_t *dev, uint32_t enable);

/**
 * hobot_j6i2c_enable_and_wait - enable i2c
 * @dev: the data point of hobot_j6i2c_t
 * @enable: the flag of enable i2c
 *
 * It is same to hobot_j6i2c_enable, but it will read i2c status
 * register to make sure the status.
 */
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
void hobot_j6i2c_enable_and_wait(const hobot_j6i2c_t *dev, uint32_t enable);

/**
 * hobot_j6i2c_clk_rate - get ic_clk in Khz
 * @dev: the data point of hobot_j6i2c_t
 *
 * It's is not i2c clk, it's i2c module clk.
 */
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
uint32_t hobot_j6i2c_clk_rate(const hobot_j6i2c_t *dev);


/**
 * hobot_j6i2c_prepare_clk - prepare the i2c clk
 * @dev: the data point of hobot_j6i2c_t
 * @prepare: true of false
 * It's is not i2c clk, it's i2c module clk.
 */
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int hobot_j6i2c_prepare_clk(const hobot_j6i2c_t *dev, bool prepare);

/**
 * hobot_j6i2c_wait_bus_not_busy - Waiting for bus not busy
 * @dev: the data point of hobot_j6i2c_t
 */
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t hobot_j6i2c_wait_bus_not_busy(const hobot_j6i2c_t *dev);

/**
 * hobot_j6i2c_handle_tx_abort - tx transfer abort
 * @dev: the data point of hobot_j6i2c_t
 *
 * Tx transfer abort and check the reason.
 */
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t hobot_j6i2c_handle_tx_abort(hobot_j6i2c_t *dev);

/**
 * hobot_j6i2c_disable - disable i2c
 * @dev: the data point of hobot_j6i2c_t
 *
 * Like hobot_j6i2c_enable_and_wait, but it will also clear interrupt
 */
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
void hobot_j6i2c_disable(const hobot_j6i2c_t *dev);

/**
 * hobot_j6i2c_disable_int - disable i2c interrupt
 * @dev: the data point of hobot_j6i2c_t
 */
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
void hobot_j6i2c_disable_int(const hobot_j6i2c_t *dev);

/**
 * hobot_j6i2c_read_comp_param - get i2c compat parameter
 * @dev: the data point of hobot_j6i2c_t
 */
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
uint32_t hobot_j6i2c_read_comp_param(const hobot_j6i2c_t *dev);

/**
 * hobot_j6i2c_wait_xfer_completion - wait xfer completeion
 * @dev: the data point of hobot_j6i2c_t
 */
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t hobot_j6i2c_wait_xfer_completion(hobot_j6i2c_t *dev);

/**
 * hobot_j6i2c_parse_options - parse i2c driver parameters
 * @dev: the data point of hobot_j6i2c_t
 */
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t hobot_j6i2c_parse_options(hobot_j6i2c_t *dev, int32_t argc, char *argv[]);

/**
 * hobot_j6i2c_xfer - i2c data xfer
 * @dev: the data point of hobot_j6i2c_t
 */
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t hobot_j6i2c_xfer(hobot_j6i2c_t *dev, struct i2c_msg *msg, int num);

/**
 * hobot_j6i2c_master_probe - init i2c master
 * @dev: the data point of hobot_j6i2c_t
 */
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t hobot_j6i2c_master_probe(hobot_j6i2c_t *dev);

/**
 * hobot_j6i2c_init i2c master
 * @dev: the data point of hobot_j6i2c_t
 */
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t hobot_j6i2c_init_master(hobot_j6i2c_t *dev);

/**
 * hobot_j6i2c_recover_bus
 * @dev: the data point of hobot_j6i2c_t
 */
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int hobot_j6i2c_recover_bus(const hobot_j6i2c_t *dev);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int hobot_j6i2c_isr(hobot_j6i2c_t *dev);


#endif  //HOBOT_J6I2C_H
