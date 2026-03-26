#ifndef _HOBOT_PTP_H_
#define _HOBOT_PTP_H_

#include "osal.h"
#include "ptp_private.h"
#include "clk.h"
#include <regmap.h>
#include <sys/mman_peer.h>

#ifndef UL
#define UL (unsigned long)
#endif
#ifndef BITS_PER_LONG
#define BITS_PER_LONG   (64UL)
#endif
#undef GENMASK
#define GENMASK(h, l) \
	(((~UL(0)) - (UL(1) << (l)) + 1UL) & \
	 (~UL(0) >> (BITS_PER_LONG - 1UL - (h))))

#define PTP_TCR     0x0 /* Timestamp Control Reg */
#define PTP_SSIR    0x4 /* Sub-Second Increment Reg */
#define PTP_STSR    0x8 /* System Time Seconds Regr */
#define PTP_STNSR   0xc /* System Time Nanoseconds Reg */
#define PTP_STSUR   0x10 /* System Time Seconds Update Reg */
#define PTP_STNSUR  0x14 /* System Time Nanoseconds Update Reg */
#define PTP_TAR     0x18    /* Timestamp Addend Reg */
#define PTP_SSIR_SSINC_MAX      0xffU

#define PTP_STNSUR_ADDSUB_SHIFT 31U
#define PTP_DIGITAL_ROLLOVER_MODE   0x3B9ACA00U /* 10e9-1 ns */
#define PTP_BINARY_ROLLOVER_MODE    0x80000000U /* ~0.466 ns */

#define PTP_SSIR_SSINC_MASK     0xffU
#define PTP_SSIR_SNSINC_MASK        0xffU
#define GMAC4_PTP_SSIR_SSINC_SHIFT  16U
#define GMAC4_PTP_SSIR_SNSINC_SHIFT 8U

#define MAC_PPS_CONTROL     0x70U
#define PPS_MAXIDX(x)       (((UL(x) + 1UL)*8UL) - 1UL)
#define PPS_MINIDX(x)       (UL(x) * 8UL)

#define PPSx_MASK(x)            GENMASK(PPS_MAXIDX(x), PPS_MINIDX(x))
#define PPSCMDx(x,val)          GENMASK(PPS_MINIDX(x) + 3UL, PPS_MINIDX(x)) & (UL(val) << PPS_MINIDX(x))
#define TRGTMODSELx(x,val)      GENMASK(PPS_MAXIDX(x) - 1UL, PPS_MAXIDX(x) - 2UL) & (UL(val) << (PPS_MAXIDX(x) - 2UL))
#define PPSCMD_START_SINGLE     0x1 //start single plus flexible pps output
#define PPSCMD_START_TRAIN      0x2 //start Pulse Train flexible pps output
#define PPSCMD_CANCEL           0x5 //Cancel flexible pps output
#define TRGTMODSEL_INT_ST       0x2 //interrupt and pps out mode
#define TRGTMODSEL_ONLY_ST      0x3 //pps out mode
#define PPS_1HZ             0x1U

#define MAC_TS_STATUS 0x20 /* Timestamp Status register */
#define ATSSTN0     BIT(16) /* Auxiliary trigger 0 -- rtc give time*/
#define ATSSTN1     BIT(17) /* Auxiliary trigger 1 -- gps pps*/
#define ATSSTN2     BIT(18) /* Auxiliary trigger 2 -- lidar*/
#define ATSSTN3     BIT(19) /* Auxiliary trigger 3 -- ap*/
#define TSTARGT3    BIT(8) /* Timestamp Target Time Reached PPS3 */
#define TSTARGT2 BIT(6) /* Timestamp Target Time Reached PPS2 */
#define TSTARGT1 BIT(4) /* Timestamp Target Time Reached PPS1 */
#define AUXTSTRIG BIT(2) /* Auxiliary Timestamp Trigger Snapshot */
#define TSTARGT0 BIT(1) /* Timestamp Target Time Reached PPS0 */
#define ATSNS   0x3e000000U//GENMASK(29, 25) /* Number of Auxiliary Timestamp Snapshots */
#define MAC_AUX_CONTROL 0x40 /* The Auxiliary Timestamp Control register */
#define ATSEN3 BIT(7) /* Auxiliary Snapshot 3 Enable */
#define ATSEN2 BIT(6) /* Auxiliary Snapshot 2 Enable */
#define ATSEN1 BIT(5) /* Auxiliary Snapshot 1 Enable */
#define ATSEN0 BIT(4) /* Auxiliary Snapshot 0 Enable */
#define ATSFC BIT(0) /* Auxiliary Snapshot FIFO Clear */
#define MAC_AUX_TS_SECOND 0x4c /*Auxiliary Timestamp Seconds register */
#define MAC_AUX_TS_NANOSECOND  0x48 /*Auxiliary Timestamp nanoseconds register */

#define ETH0_PPS_SRC_SEL_MASK   0xf  /* bit[3:0] */
#define ETH1_PPS_SRC_SEL_MASK   0xf0 /* bit[7:4] */
#define ETH1_PPS_SRC_SEL_OFFSET 0x4
#define HSI_TIME_SRC_SEL        0x80
#define ETH_PPS_SRC_SEL_MAX     0x10U /* support 16 */

#define PPSEN0  BIT(4) //Flexible PPS Output Mode Enable, include 0-3
#define MAC_PPSx_TARGET_TIME_SEC(x) (0x0000080U + ((x)*0x10U))
#define MAC_PPSx_TARGET_TIME_NSEC(x)    (0x0000084U + ((x)*0x10U))
#define TRGTBUSY0   BIT(31)
#define MAC_PPSx_INTERVAL(x)        (0x0000088U + ((x)*0x10U))
#define MAC_PPSx_WIDTH(x)       (0x000008cU + ((x)*0x10U))

/* PTP Timestamp control register defines */
#define PTP_TCR_TSENA       BIT(0)  /* Timestamp Enable */
#define PTP_TCR_TSCFUPDT    BIT(1)  /* Timestamp Fine/Coarse Update */
#define PTP_TCR_TSINIT      BIT(2)  /* Timestamp Initialize */
#define PTP_TCR_TSUPDT      BIT(3)  /* Timestamp Update */
#define PTP_TCR_TSTRIG      BIT(4)  /* Timestamp Interrupt Trigger Enable */
#define PTP_TCR_TSADDREG    BIT(5)  /* Addend Reg Update */
#define PTP_TCR_TSENALL     BIT(8)  /* Enable Timestamp for All Frames */
#define PTP_TCR_TSCTRLSSR   BIT(9)  /* Digital or Binary Rollover Control */
/* Enable PTP packet Processing for Version 2 Format */
#define PTP_TCR_TSVER2ENA   BIT(10)
/* Enable Processing of PTP over Ethernet Frames */
#define PTP_TCR_TSIPENA     BIT(11)
/* Enable Processing of PTP Frames Sent over IPv6-UDP */
#define PTP_TCR_TSIPV6ENA   BIT(12)
/* Enable Processing of PTP Frames Sent over IPv4-UDP */
#define PTP_TCR_TSIPV4ENA   BIT(13)
/* Enable Timestamp Snapshot for Event Messages */
#define PTP_TCR_TSEVNTENA   BIT(14)
/* Enable Snapshot for Messages Relevant to Master */
#define PTP_TCR_TSMSTRENA   BIT(15)
/* Select PTP packets for Taking Snapshots */
#define PTP_TCR_SNAPTYPSEL_1    BIT(16)
#define PTP_TCR_SNAPTYPSEL_2    BIT(17)
#define PTP_GMAC4_TCR_SNAPTYPSEL_1  0x00030000U //GENMASK(17, 16)
/* Enable MAC address for PTP Frame Filtering */
#define PTP_TCR_TSENMACADDR BIT(18)
/* Enable MAC address for PTP Frame Filtering */
#define PTP_TCR_CSC     BIT(19)

#define PTP_TRIG_SRC_SEL 0x4
#define PTP_PPS_INVERT 0x120

/*mac clk*/
#define CLOCK_125M          125000000
#define CLOCK_25M           25000000
#define CLOCK_2_5M          2500000
#define CLOCK_62_5M         62500000

#define PTP_XGMAC_OFFSET    0xd00
#define PTP_GMAC_OFFSET     0xb00

#define GMAC_HW_FEATURE0            0x0000011c
#define GMAC_HW_FEATURE1            0x00000120
#define GMAC_HW_FEATURE2            0x00000124
#define GMAC_HW_FEATURE3            0x00000128

/* MAC HW features2 bitmap */
#define GMAC_HW_FEAT_PPSOUTNUM      0x07000000U //GENMASK(26, 24)
#define GMAC_HW_FEAT_TXCHCNT        0x003c0000U //GENMASK(21, 18)
#define GMAC_HW_FEAT_RXCHCNT        0xf000U //GENMASK(15, 12)
#define GMAC_HW_FEAT_TXQCNT     0x03c0U //GENMASK(9, 6)
#define GMAC_HW_FEAT_RXQCNT     0x000fU //GENMASK(3, 0)

#define SZ_0                0x0U
#define SZ_3                0x3U
#define SZ_5                0x5U
#define SZ_6                0x6U
#define SZ_7                0x7U
#define SZ_9                0x9U
#define SZ_10               0xaU
#define SZ_11               0xbU
#define SZ_12               0xcU
#define SZ_13               0xdU
#define SZ_14               0xeU
#define SZ_15               0xfU
#define SZ_17               0x11U
#define SZ_18               0x12U
#define SZ_19               0x13U
#define SZ_20               0x14U
#define SZ_21               0x15U
#define SZ_22               0x16U
#define SZ_23               0x17U
#define SZ_24               0x18U
#define SZ_25               0x19U
#define SZ_26               0x1aU
#define SZ_27               0x1bU
#define SZ_28               0x1cU
#define SZ_29               0x1dU
#define SZ_30               0x1eU
#define SZ_31               0x1fU
#define SZ_1000U            1000U
#define SZ_465U             465U
#define SZ_256U             256U
#define SZ_4968             4968

#define GMAC_INT_EN         0x000000b4
#define GMAC_INT_TS_EN          BIT(12)

/*bit offset*/
#define BIT_INDEX_0         0U
#define BIT_INDEX_1         1U
#define BIT_INDEX_2         2U
#define BIT_INDEX_3         3U
#define BIT_INDEX_4         4U
#define BIT_INDEX_5         5U
#define BIT_INDEX_6         6U
#define BIT_INDEX_7         7U
#define BIT_INDEX_8         8U
#define BIT_INDEX_10            10U
#define BIT_INDEX_12            12U
#define BIT_INDEX_13            13U
#define BIT_INDEX_14            14U
#define BIT_INDEX_16            16U
#define BIT_INDEX_17            17U
#define BIT_INDEX_18            18U
#define BIT_INDEX_20            20U
#define BIT_INDEX_24            24U
#define BIT_INDEX_26            26U
#define BIT_INDEX_27            27U
#define BIT_INDEX_28            28U
#define BIT_INDEX_32            32U

#define PER_SEC_NS      1000000000ULL

#define GMAC_INT_STATUS 0x000000b0
#define TIME_STAMP_IRQ	0x00001000

#define PPS_MAX 16
struct pps_cfg {
    bool available;
    struct timespec start;
    struct timespec period;
};

struct plat_config_data {
	u32 clk_ptp_rate;
	struct clk *clk_ptp_ref;
    u32 pps_mode; /* pps mode; 0==flex mode, 1==fix mode */
    s32 module_index;
};

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
struct hsis_xpcs_resource {
	struct regmap *sys_reg_regmap;
};
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
struct emac_resource {
	void __iomem *emac_ioaddr;
};
#endif

struct hobot_priv {
	void __iomem *ioaddr;
	void __iomem *ptp_ioaddr;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct device *device;
    struct plat_config_data *plat;
	u32 default_addend;
	s32 irq;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct ptp_clock *ptp_clock;
	struct ptp_clock_info ptp_clock_ops;
	osal_spinlock_t  ptp_lock;
	osal_spinlock_t  aux_ts_lock;
	u32 sub_second_inc;
	u32 systime_flags;
	struct pps_cfg pps[PPS_MAX];
	struct hsis_xpcs_resource * hsis_res;
	struct resource *res;
};

static inline u32 ioreadl(const void __iomem *ioaddr, u32 offset)
{
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
    return readl(ioaddr + offset);
}
static inline void iowritel(u32 value, void __iomem *ioaddr, u32 offset)
{
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
    writel(value, ioaddr + offset);
}

#endif
