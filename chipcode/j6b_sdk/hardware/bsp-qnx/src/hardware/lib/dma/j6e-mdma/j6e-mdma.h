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
#include <stdint.h>

#define DWC_DMA1_BASE                   (0x35500000ul)
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#define DWC_DMA2_BASE                   (0x25840000ul)
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
#define DWC_DMA2_BASE                   (0x2a2e1000ul)
#endif
#define DWC_DMA3_BASE                   (0x35520000ul)
#define DWC_DMA4_BASE                   (0x35530000ul)
#define DWC_DMA5_BASE                   (0x35540000ul)
#define DWC_DMA6_BASE                   (0x35550000ul)
#define DWC_DMA7_BASE                   (0x35560000ul)
#define DWC_DMA8_BASE                   (0x35570000ul)

#define DWC_DMAC_SIZE                   (0x10000)
#define DWC_NUM_BYTE_REGISTERS          (0x1000)

/* bit define for channel config reg */
#define SRC_TR_WIDTH_SHIFT              (8)
#define DST_TR_WIDTH_SHIFT              (11)
#define SRC_MSIZE_SHIFT                 (14)
#define DST_MSIZE_SHIFT                 (18)
#define RELEASED                        (1)
#define VALID_WIDTH_ENCODED             (4)
#define DWC_DMA_MUX1_BASE               (0x301E0000ul)
#define DWC_DMA_MUX2_BASE               (0x30440000ul)
#define DWC_DMA_MUX3_BASE               (0x30450000ul)
#define DWC_DMA_MUX4_BASE               (0x30460000ul)
#define DWC_DMA_MUX5_BASE               (0x30470000ul)
#define DWC_DMA_MUX6_BASE               (0x30480000ul)
#define DWC_DMA_MUX7_BASE               (0x30490000ul)
#define DWC_DMA_MUX8_BASE               (0x304A0000ul)

#define DWC_DMA_MUX_SIZE                (0x10000ul)

#ifndef MAX_DESCRIPTORS
#define MAX_DESCRIPTORS                 (256)
#endif

/** xDMA driver description string */
#ifndef SEM_XDMA_DESCRIPTION_STR
    #define SEM_XDMA_DESCRIPTION_STR    "J6 MDMA Controller driver"
#endif

#define XDMA_CHANNEL_NUM                (4)
#define XDMA_FIRST_CHANNEL              (0)
#define XDMA_LAST_CHANNEL               (3)
#define XDMA_MAX_TRANS_SIZE             (0x10000)
#define XDMA_UPPER_LIMIT                (0xFFFFFFFFFFFFFFFFul)
#define XDMA_LOWER_LIMIT                (0)

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#define XDMA_FIRST_INTERRUPT            (16+32)
#define XDMA_DMAC_AP_NUM                (1)
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
#define XDMA_FIRST_INTERRUPT            (330+32)
#define XDMA_DMAC_AP_NUM                (2)
#endif
#define DW_DMAC_CHANNEL_NUMB            (2)
#define IST_THREAD_PRIORITY             (50)
#define DATA_WIDTH_BITS                 (128u)

typedef struct dma_lli {
    uint64_t sar; //source address
    uint64_t dsr; //dest address
    uint32_t block_size;
    uint32_t reserved1;
    uint64_t llp; //linked_list_pointer
    uint64_t ctl;
    uint32_t sstat_write_back;
    uint32_t dstat_write_back;
    uint64_t llp_status;
    uint64_t reserved2;
} dma_lli_t __attribute__((__aligned__(64)));

typedef struct dmac_ch {
    volatile uint32_t sar_l;        // Source Address Register
    volatile uint32_t sar_h;
    volatile uint32_t dar_l;        // Destination Address Register
    volatile uint32_t dar_h;
    volatile uint64_t blk_ts;       // block-size.
    volatile uint64_t ctl;          // Control Register
    volatile uint64_t cfg;          // Configuration Register
    volatile uint64_t llp;          // Linked List Pointer register.
    volatile uint64_t status;       // Channelx Status Register
    volatile uint64_t swhssrc;      // Channelx Software handshake Source Register.
    volatile uint64_t swhsdst;      // Channelx Software handshake Destination Register.
    volatile uint64_t blk_tr_resume_req; // Channelx Block Transfer Resume Request Register.
    volatile uint64_t axi_id;       // Channelx AXI ID Register.
    volatile uint64_t axi_qos;      // Channelx AXI QOS Register.
    volatile uint64_t sstat;
    volatile uint64_t dstat;
    volatile uint64_t sstatar;      // Channelx Source Status Fetch Register.
    volatile uint64_t dstatar;      // Channelx Destination Status Fetch Register.
    volatile uint64_t int_stat_en;  // CHx_INTSTATUS_ENABLEREG
    volatile uint64_t int_stat;     // Channelx Interrupt Status Register captures the Channelx specific interrupts
    volatile uint64_t int_sig_en;   // This register contains fields that are used to enable the generation of port level interrupt at the channel
    volatile uint64_t int_clr;      // Writing 1 to specific field will clear the corresponding field in Channelx Interrupt Status Register
    volatile uint64_t rsvd[12];
} dmac_ch_t;

typedef struct {
    volatile uint64_t   dmac_id;        // 0x0
    volatile uint32_t   dmac_comp_ver;  // 0x8 Component Version Register.
    volatile uint32_t   rsvd_0;         // 0xc
    volatile uint64_t   dmac_cfg;       // 0x10
    volatile uint64_t   dmac_ch_en;     // 0x18
    volatile uint64_t   dmac_ch_susp;   // 0x20 This is DW_axi_dmac Channel Suspend Register.
    volatile uint64_t   dmac_ch_abort;  // 0x28 Channel Abort Register.
    volatile uint64_t   dmac_int_stat;  // 0x30 DMAC Interrupt Status Register
    volatile uint64_t   dmac_comm_int_clr;  // 0x38 DMAC_COMMONREG_INTCLEARREG
    volatile uint64_t   dmac_comm_int_stat_en;  // 0x40 DMAC_COMMONREG_INTSTATUS_ENABLEREG
    volatile uint64_t   dmac_comm_int_sig_en;   // 0x48 MAC_COMMONREG_INTSIGNAL_ENABLEREG
    volatile uint64_t   dmac_comm_int_stat;     // 0x50 DMAC_COMMONREG_INTSTATUSREG
    volatile uint64_t   dmac_reset;     // 0x58 DMAC_RESETREG
    volatile uint64_t   dmac_low_pm_cfg;// 0x60 DMAC_LOWPOWER_CFGREG
    volatile uint64_t   rsvd_2[19];     // 0x68
    volatile dmac_ch_t  ch[DW_DMAC_CHANNEL_NUMB];
} dwc_dmac_t;

#define DMAC_MUX_CHANN_NUMB            (8)
typedef struct {
    volatile uint32_t   ch[DMAC_MUX_CHANN_NUMB];
    volatile uint32_t   en_reg;
} dmac_mux_t;

/* Maximum buffer fragment */
#define MAX_DESCRIPTORS                (256)

/* Helper macros defining number of bits */
#define DWC_DMA_NBITS_8                (8)
#define DWC_DMA_NBITS_16               (16)
#define DWC_DMA_NBITS_24               (24)
#define DWC_DMA_NBITS_32               (32)
#define DWC_DMA_NBITS_64               (64)
#define DWC_DMA_NBITS_128              (128)
#define DWC_DMA_NBITS_256              (256)
#define DWC_DMA_NBITS_512              (512)

#define BITS128_VAL                    (4ul)
#define SHADOW_OR_LLI_VALID            (1ul << 63)
#define ADDR_64_ALIGN                  (0xffffffffffffffc0ul)
#define CH_INT_STATUS_MASK             (0xfffffffful)
#define CH_INT_STATUS_EN               (0x27ffffe6ul)
#define CH_INT_SIGNAL_MASK             (0xfffffffful)
#define CH_INT_SIGNAL_EN               (0x7ffffe6ul) 
#define SRC_WIDTH_MASK                 (0x4ul << SRC_TR_WIDTH_SHIFT)
#define DST_WIDTH_MASK                 (0x4ul << DST_TR_WIDTH_SHIFT)
#define MASK_ALL_BITS                  (0xfffffffffffffffful)
#define SRC_OSR_SHIFT                  (32 + 23)
#define DST_OSR_SHIFT                  (32 + 27)
#define SRC_OSR_MASK                   (0xful << SRC_OSR_SHIFT)
#define DST_OSR_MASK                   (0xful << DST_OSR_SHIFT)
#define PRIO_HIGH                      (1ul)
#define RPIO_SHIFT                     (32 + 17)
#define INVALID_INT_STATUS_MASK        (0xffffffe0ul)
#define TRASFER_TYPE_M2M               (0ul)
#define TRASFER_TYPE_M2D               (1ul)
#define TRASFER_TYPE_D2D               (3ul)
#define TRASFER_TYPE_D2M               (2ul)
#define TRASFER_TYPE_SHIFT             (32 + 0)
#define HAND_SHAKE_SOFT                (1ul)
#define HAND_SHAKE_HARD                (0ul)
#define HAND_SHAKE_SHIFT_SRC           (32 + 3)
#define HAND_SHAKE_SHIFT_DST           (32 + 4)
#define PORT_SEL_SRC_SHIFT             (32 + 7)
#define PORT_SEL_DST_SHIFT             (32 + 12)
#define ENABLE_DMAC_INT                (3ul)
#define ENABLE_CH_EN_WRITE             (1ul << 8)
#define ENABLE_CH_EN                   (1ul << 0)
#define DISABLE_CH                     (0ul << 0)
#define INC                            (0ul)
#define NO_CHANGE                      (1ul)
#define SINC_SHIFT                     (4)
#define DINC_SHIFT                     (6)
#define BLOCK_INT_EN                   (1ul)
#define BLOCK_INT_SHIFT                (1ul)
#define SHADOWREG_OR_LLI_LAST          (1ul)
#define SHADOWREG_OR_LLI_LAST_SHIFT    (62)
#define AR_LEN_EN_SHIFT                (38)
#define AW_LEN_EN_SHIFT                (47)
#define AR_LEN_SHIFT                   (39)
#define AW_LEN_SHIFT                   (48)
#define AR_AW_LEN_VAL                  (16ul)
#define TRANSFER_SIZE_MASK             ((1ul << 22) - 1)
#define INVALID_CHAN_NUM               (XDMA_CHANNEL_NUM + 1)
#define PER_BURST_BYTES                (16u)
#define BURST_SIZE                     (1)
#define CHAN_INT_COMPLETE              (2)
#define AXI_MASTER2                    ((1ul << 0)|( 1ul<< 2))
#define MAX_BLOCK_SIZE                 (0x3FFFFFU+1U)
#define FIX_WIDTH_TO_BYTES             (16U)
#define AWR_CACHE_VALUE                 (0xFu)
#define AW_CACHE_SHIFT                  (26U)
#define AR_CACHE_SHIFT                  (22U)

#endif
