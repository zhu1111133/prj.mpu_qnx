/*
 * Copyright (c) 2024, BlackBerry Limited.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#ifndef J6_DMA_H
#define J6_DMA_H
#include <stdbool.h>
#include <stdint.h>
#include <hw/dma.h>
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#define DWC_PDMA_BASE                   (0x2501E000ul)
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
#define DWC_PDMA_BASE                   (0x39090000ul)
#endif
#define DWC_PDMA_OFFSET_CHAN            (0x1000ul)
#define DWC_DMAC_SIZE                   (0x10000ul)
#define DWC_NUM_BYTE_REGISTERS          (0x1000ul)
#define PDMA_OFFSET_PER_CHAN            (0x1000ul)
#define PDMA_CHC_SIZE                   (0x300ul)
#ifndef MAX_DESCRIPTORS
#define MAX_DESCRIPTORS                 (256)
#endif

/** xDMA driver description string */
#ifndef SEM_XDMA_DESCRIPTION_STR
    #define SEM_XDMA_DESCRIPTION_STR    "J6B PDMA Controller driver"
#endif

#define XDMA_CHANNEL_NUM                (7u)
#define XDMA_FIRST_CHANNEL              (0)
#define XDMA_LAST_CHANNEL               (6)
#define XDMA_MAX_TRANS_SIZE             (0x10000)
#define XDMA_UPPER_LIMIT                (0xFFFFFFFFFFFFFFFFul)
#define XDMA_LOWER_LIMIT                (0)
#define RELEASED                        (1)

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#define DMA_INTERRUPT                   (106+32)
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
#define DMA_INTERRUPT                   (177+32)
#endif
#define XDMA_DMAC_AP_NUM                (2)
#define MAX_BLOCK_SIZE                  (0x1000)
#define EVENT_VALID                     (1)
#define EVENT_INVALID                   (0)
#define LLI_MODE                        (4)
#define IST_THREAD_DEFAULT_PRIORITY     (10)
#define BIT(b)                          ((1u)<<(b))
#define UPPER_32_SHIFT                  (4u)
#define DMA_MAX_ERR_NUM                 (20)
#define HOBOT_DMAC_LLI_LAST             ((1u)<<(0))
#define HOBOT_DMAC_LLI_VALID            ((1u)<<(1))
#define HOBOT_DMAC_LLI_BLKTFR           ((1u)<<(2))
#define lower_32_bits(x)                ((uint32_t)((x) & 0xFFFFFFFF))
#define upper_32_bits(x)                ((uint32_t)(((x) >> 32) & 0xFFFFFFFF))
#define iowrite32(val, port)            (*((volatile uint32_t *)(port)) = (val))
#define ioread32(port)                  (*((volatile uint32_t *)(port)))
/* Maximum buffer fragment */
#define MAX_DESCRIPTORS                 (256)
#define ADDR_64_ALIGN                   (0xffffffffffffffc0ul)
#define MASK_ALL_BITS                   (0xfffffffffffffffful)
#define INVALID_INT_STATUS_MASK         (~0x4ul)
#define SHADOWREG_OR_LLI_LAST           (1u)
#define TRANSFER_SIZE_MASK              ((1u << 12) - 1)
#define INVALID_CHAN_NUM                (XDMA_CHANNEL_NUM)
#define BURST_SIZE                      (1)
#define COMMON_REG_LEN                  (0x1000U)
#define DEV_REG_LEN                     (0x1000U)
#define CHAN_REG_LEN                    (0x100U)

/* pDMA channel registers offset */
#define PDMA_CHX_CFG0                   (0x00U)
#define PDMA_CHX_CFG1                   (0x04U)
#define PDMA_CHX_CFG2                   (0x08U)
#define PDMA_CHX_CFG3                   (0x0CU)
#define PDMA_CHX_DEV_AR_CRC(tx)         ((tx) ? 0x18U : 0x10U)
#define PDMA_CHX_DEV_AR(tx)             ((tx) ? 0x1cU : 0x14U)
#define PDMA_CHX_MEM_AR_HI(tx)          ((tx) ? 0x10U : 0x18U)
#define PDMA_CHX_MEM_AR_LO(tx)          ((tx) ? 0x14U : 0x1CU)
#define PDMA_CHX_CTRL                   (0x20U)
#define PDMA_CHX_LLP_HI                 (0x24U)
#define PDMA_CHX_LLP_LO                 (0x28U)
#define PDMA_CHX_STATUS0                (0x2CU)
#define PDMA_CHX_STATUS1                (0x30U)
#define PDMA_CHX_BLK_TFR_RESUMEREQ      (0x34U)
#define PDMA_CHX_FLOWCTRL_CNT           (0x38U)
#define PDMA_INTERRUPT_EN               (0x3CU)
#define PDMA_INTERRUPT_CLR              (0x40U)
#define PDMA_INTERRUPT_STATUS           (0x44U)
#define RX_FLOWCTRL_EN                  ((1u)<<(10))
#define PDMA_INT_ALL_STATUS             (PDMA_INT_BLK_DONE | PDMA_INT_TIME_OUT | PDMA_INT_ALL_BLK_DONE | PDMA_INT_ALL_ERR)
#define PDMA_CHX_MEM_AR_HI_MAKS         (0xffULL)
#define PDMA_CHX_LLP_HI_HI_MAKS         (0xffULL)
#define PDMA_TYPE_SHADOW_REG            (0)
#define PDMA_TYPE_LLI                   (1u)
#define CTL_SH_OR_LLI_VLID              (1U<<6)
#define CTL_SH_OR_LLI_LAST              (1U<<5)
#define CTL_BLOCK_TS_MASK               (0xfffu)
#define CTL_BLOCK_TS_SHIFT              (10U)
#define CTL_INT_COMPLETE_BLOCK          (1U<<4)
#define CTL_AXI_BURST_LEN_MASK          (0x3u)
#define CFG0_CH_EN                      (0x1u)
#define CFG0_CH_DISABLE                 (1U<<2)
#define CFG1_APB_VALID_BYTE_SHIFT       (5U)
#define CFG1_APB_VALID_BYTE_MASK        (0x3u)
#define CFG1_ACK_CNT_SHIFT              (2U)
#define CFG1_ACK_EN_SHIFT               (4U)

// interrupt status register
#define PDMA_INT_BLK_DONE               ((1u)<<(0))
#define PDMA_INT_TIME_OUT               ((1u)<<(1))
#define PDMA_INT_ALL_BLK_DONE           ((1u)<<(2))
#define PDMA_INT_CH_SUSPEND             ((1u)<<(3))
#define PDMA_INT_SEC_ERR                ((1u)<<(4))
#define PDMA_INT_APB_RSP_ERR            ((1u)<<(5))
#define PDMA_INT_AXI_RSP_ERR            ((1u)<<(6))
#define PDMA_INT_LLI_RD_RSP_ERR         ((1u)<<(7))
#define PDMA_INT_TX_STORE_BYTE          ((1u)<<(8))
#define PDMA_INT_LLI_WR_RSP_ERR         ((1u)<<(8))
#define PDMA_INT_RX_STORE_BYTE          ((1u)<<(9))
#define PDMA_INT_ALL_ERR                (PDMA_INT_CH_SUSPEND | PDMA_INT_APB_RSP_ERR |PDMA_INT_AXI_RSP_ERR | PDMA_INT_LLI_RD_RSP_ERR | PDMA_INT_LLI_WR_RSP_ERR)
#define PDMA_INT_ALL_ERR_EN             (0x78)
#define PDMA_CLR_ALL_ERR                (PDMA_INT_ALL_ERR_EN)

/* dma control reg */
#define PDMA_CFG_REG                    (0x0U)
#define PDMA_ARBITER_REQMAP             (0x4U)
#define PDMA_INT_MASK_0                 (0x400U)
#define PDMA_INT_MASK_1                 (0x420U)
#define PDMA_INT_MASK_2                 (0x440U)
#define PDMA_INT_MASK_3                 (0x460U)
#define PDMA_INT_MASK_4                 (0x480U)
#define PDMA_INT_MASK_5                 (0x4A0U)
#define PDMA_INT_STATUS                 (0x4C0U)
#define PDMA_DISABLE_TIMEOUT_CNT        (200)
#define PDMA_DISABLE_TIMEOUT_UNIT       (5U)
#define PDMA_COM_IGNORE_RSP_ERR_OFFSET  (24U)
#define PDMA_COM_OUTSTANDING_OFFSET     (19U)
#define PDMAC_ENABLE                    (0x7ffffU | (0u << PDMA_COM_OUTSTANDING_OFFSET) | (1u << PDMA_COM_IGNORE_RSP_ERR_OFFSET))
#define PDMAC_IRQ_ENABLE                (0x7ffffU)

#define PDMA_TIME_BASE	(8U)


struct hobot_pdma_lli1 {
	uint32_t mem_adr_lo;         //0x0
	uint32_t mem_adr_hi:8;       //0x4
	uint32_t reserve_8_31:24;    //0x4
	uint32_t ch_ctrl;            //0x8
	uint32_t sar_crc:16;         //0xc
	uint32_t dar_crc:16;         //0xc
	uint32_t llp_lo;             //0x10
	uint32_t llp_hi:8;           //0x14
	uint32_t llp_reserve:24;
	uint32_t rx_bytes;           //0x18
	uint32_t reserve3;           //0x1c
}__attribute__((__aligned__(64)));


struct hobot_pdma_lli {
	uint32_t mem_adr_lo;      //0x0
	uint32_t mem_adr_hi;      //0x4
	uint32_t ch_ctrl;         //0x8
	uint32_t crc;             //0xc
	uint32_t llp_lo;          //0x10
	uint32_t llp_hi;          //0x14
	uint32_t rx_bytes;        //0x18
	uint32_t reserve3;        //0x1c
}__attribute__((__aligned__(64)));

enum hobot_dmac_bus_master {
	HOBOT_DMAC_BUS_MASTER = 0,
	HOBOT_DMAC_BUS_SLAVE = 1
};

enum {
	HOBOT_DMAC_ADDR_INC = 0,
	HOBOT_DMAC_ADDR_NOINC
};

enum hobot_dma_mode {
	SINGLE_BLOCK,
	CONTIGUOUS,
	RELOADING,
	SHADOW,
	LLI,
};

#define DEV_TO_MEM (0u)
#define MEM_TO_DEV (1u)

enum dma_transfer_direction {
DMA_MEM_TO_MEM,
DMA_MEM_TO_DEV,
DMA_DEV_TO_MEM,
DMA_DEV_TO_DEV,
DMA_TRANS_NONE,
};

union pdma_ch_ctrl {
	struct {
		uint32_t axi_burst_len     :2; //[0,1]
		uint32_t reserved_2_3      :2; //[2,3]
		uint32_t ioc_blk_tfr       :1; //[4] interrupt on completion of block transfer
		uint32_t shdreg_or_lli_last:1; //[5]
		uint32_t shdreg_or_lli_vlid:1; //[6]  RW < HW
		uint32_t reserved_7_9      :3; //[7,9]
		uint32_t block_ts          :12;//[10,21]
		uint32_t reserved_22_31    :10;//[22,31]
	} bits;
	uint32_t val;
};

union pdma_ch_cfg0 {
	struct {
		uint32_t ch_en          :1;  //[0]
		uint32_t ch_suspend_en  :1;  //[1]
		uint32_t ch_disable     :1;  //[2]
		uint32_t ch_abort       :1;  //[3]
		uint32_t cmp_trans_en   :1;  //[4]
		uint32_t reserved_5_31   :27;//[5,31]
	} bits;
	uint32_t val;
};

union pdma_ch_cfg1 {
	struct {
		uint32_t tfr_type       :1; //[0] 0:shadow reg, 1:link list
		uint32_t tt_fc          :1; //[1] reserved
		uint32_t ack_cnt        :2; //[2,3]
		uint32_t ack_en         :1; //[4]
		uint32_t apb_valid_byte :2; //[5,6]
		uint32_t reserved_7_16  :10;//[7,16]
		uint32_t cpu_read       :1; //[17]
		uint32_t store_byte     :12;//[18,29]
		uint32_t store_byte_en  :1; //[30]
		uint32_t reserved_31    :1; //[31]
	} bits;
	uint32_t val;
};

typedef struct {
	uint32_t dev_id;
	uint32_t handshake;
	const char *dev_name;
	uint32_t tx;

} PDMA_Channel;

struct hobot_xfer_params {
	uint64_t sar;
	uint64_t dar;
	uint64_t block_ts;
	uint64_t llp;
	uint32_t dir;
	uint32_t dst_master;
	uint32_t src_master;
	uint32_t dst_msize;
	uint32_t src_msize;
	uint32_t dst_width;
	uint32_t src_width;
	uint32_t dst_inc;
	uint32_t src_inc;
	uint32_t xfer_status;
	uint32_t status;
	uint32_t bus_max_burst;
	void *lli_vddr;
	uint64_t lli_paddr;
};

struct hobot_xfer_chan_param
{
	struct hobot_xfer_params    param[MAX_DESCRIPTORS];
	struct hobot_pdma_lli*      llp_buffer;	    /* Address of llp array, used for scatter/gather.*/
	paddr_t                     llp_array_phy;  /* Physical address of llp array, used for scatter/gather */
	struct smmu_object*         sop;            /* SMMU object */
	uint64_t                    error_status;   /* Channel error status */
	uint32_t                    chn_irq;        /* Channel IRQ number */
	int                         chn_int_id;     /* Value returned by InterruptAttach() method */
	uint32_t                    chn_number;     /* Channel number */
	uint32_t                    llp_cnt;        /* Number of llp used */
	int                         tpmfd;          /* Typed memory file descriptor */
	int                         release_flag;   /*to release IST*/
	int                         event_flag;
	int                         reserve;
	dma_attach_flags            attach_flags;   /* Channel attache flags */
	struct sigevent             event;          /* Channel event structure pointer */
};

struct j6e_pdmac_com {
	int32_t id;
	int release_flag;
	void * regs_base;
	int ist_priority;
};

struct j6e_pdmac_chan {
	void *  regs_base;
	uint32_t id;
	uint32_t tx;
	uint32_t handshake;
	uint32_t mode;      // like Linked-list, Single Block, Reloading
	uint32_t direction; // like DMA_MEM_TO_MEM, DMA_MEM_TO_DEV, DMA_DEV_TO_MEM
	uint32_t priority;
	struct j6e_pdmac_com * hb_dmac;
	struct hobot_xfer_chan_param* chan_xfer_ptr;
	uint32_t fifo_timeout;
};

enum {
	PDMAC_TRANS_WIDTH_8     = 0,
	PDMAC_TRANS_WIDTH_24    = 1,
	PDMAC_TRANS_WIDTH_16    = 2,
	PDMAC_TRANS_WIDTH_32    = 3,
	PDMAC_TRANS_WIDTH_MAX   = 3
};

int32_t j6e_pdma_chan_disable(struct j6e_pdmac_chan *const j6e_chan);
void j6e_pdma_chan_enable(struct j6e_pdmac_chan *const j6e_chan);
int32_t j6e_pdma_chan_block_xfer_prepare(struct j6e_pdmac_chan *j6e_chan, const uint32_t handshake, const struct hobot_xfer_params * const params);
void j6e_pdma_set_lli(const struct j6e_pdmac_chan *const j6e_chan,const struct hobot_xfer_params * const params, void * const lli_addr);
bool j6e_pdma_chan_is_hw_enable(const struct j6e_pdmac_chan *const j6e_chan);
void j6e_pdma_chan_irq_clear(struct j6e_pdmac_chan *const j6e_chan, const uint32_t irq_mask);
void j6e_pdma_chan_irq_enable_mask(struct j6e_pdmac_chan *const j6e_chan, const uint32_t irq_mask);
int32_t j6e_pdma_chan_abort(struct j6e_pdmac_chan *const j6e_chan);
int32_t j6e_pdma_chan_set_ctrl(const struct hobot_xfer_params * const params, uint32_t * const ch_ctrl);
int dwc_dma_set_channel_timeout(void* const handle, int32_t timeout);
uint16_t hb_pdma_chan_crc_axi(uint64_t addr, uint32_t burst_length, uint32_t block_ts);
uint16_t hb_pdma_chan_crc_apb(uint64_t addr, uint32_t addr_fix, uint32_t apb_vld, uint32_t block_ts);
void j6e_pdma_chan_set_fifo_timeout(struct j6e_pdmac_chan *const j6e_chan,int32_t timeout);



//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
static inline void j6e_dmac_chan_iowrite32(struct j6e_pdmac_chan *const j6e_chan, const uint32_t reg, const uint32_t val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	iowrite32(val, j6e_chan->regs_base + reg);
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
static inline uint32_t j6e_dmac_chan_ioread32(const struct j6e_pdmac_chan *const j6e_chan, const uint32_t reg)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	return ioread32(j6e_chan->regs_base + reg);
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
static inline uint32_t j6e_pdma_chan_irq_read(const struct j6e_pdmac_chan *const j6e_chan)
{
	return j6e_dmac_chan_ioread32(j6e_chan, PDMA_INTERRUPT_STATUS) & (uint32_t)PDMA_INT_ALL_STATUS;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
static inline void j6e_pdma_chan_irq_disable_all(struct j6e_pdmac_chan * const j6e_chan)
{
	j6e_dmac_chan_iowrite32(j6e_chan, PDMA_INTERRUPT_EN, 0x0);
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
static inline uint16_t j6e_pdma_chan_crc_axi(const uint64_t addr, const uint32_t burst_length, const uint32_t block_ts)
{
	return hb_pdma_chan_crc_axi(addr, burst_length, block_ts);
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
static inline uint16_t j6e_pdma_chan_crc_apb(const uint64_t addr, const bool addr_fix, const uint32_t apb_vld, const uint32_t block_ts)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	return hb_pdma_chan_crc_apb(addr, addr_fix, apb_vld, block_ts);
}
#endif
