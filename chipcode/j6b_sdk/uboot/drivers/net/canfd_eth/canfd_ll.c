#include <common.h>
#include <linux/types.h>
#include <linux/errno.h>
#include <linux/printk.h>
#include <linux/delay.h>
#include <asm/io.h>
#include <stdint.h>
#include "canfd_ll.h"

//#define  DUMP_DATA
/* ------------------------------------------------------------------------
 * Raw MMIO helpers using uintptr_t to avoid pointer truncation warnings.
 * ------------------------------------------------------------------------ */
static inline u32 can_readl_raw(uintptr_t addr)
{
	return *(volatile u32 *)addr;
}

static inline void can_writel_raw(uintptr_t addr, u32 val)
{
	*(volatile u32 *)addr = val;
}

/*todo: optimize later*/
#undef readl
#undef writel
#define readl(c)        can_readl_raw((uintptr_t)(c))
#define writel(v, c)    can_writel_raw((uintptr_t)(c), (u32)(v))

/* ------------------------------------------------------------------------
 * Common debug helper: hexdump (debug level) for CAN/ETH frames.
 * By default it is disabled by an early return.
 * ------------------------------------------------------------------------ */
void canfd_eth_dump_hex(const char *tag, const u8 *buf, int len)
{
    #if defined DUMP_DATA
	int i, j;

	if (!buf || len <= 0)
		return;

	printf("%s len=%d\n", tag, len);

	for (i = 0; i < len; i += 16) {
		char line[128];
		int pos = 0;

		pos += snprintf(line + pos, sizeof(line) - pos,
				"%s %04x:", tag, i);
		for (j = 0; j < 16 && i + j < len; j++)
			pos += snprintf(line + pos, sizeof(line) - pos,
					" %02x", buf[i + j]);
		printf("%s\n", line);
	}
    #endif
}

/* ------------------------------------------------------------------------
 * J6B FlexCAN-FD low-level definitions (reduced to what we need).
 * ------------------------------------------------------------------------ */

/* PHY / IO pins for external CAN PHY (currently unused, kept for reference) */
#define J6B_CAN_PHY1043_EN_PIN              (30u)
#define J6B_CAN_PHY1043_STB_PIN             (22u)
#define J6B_CAN_PHY1043_ERR_PIN             (31u)

#define PWM0_IOMUX_REG          0x204800B8   /* TGA1145_STB_REG */
#define PWM0_IOCFG_REG          0x20490068
#define PWM0_DIR_REG            0x20450004
#define SPI3_SCLK_IOMUX_REG     0x204800D8   /* TGA1145_EN_REG */
#define SPI3_SCLK_IOCFG_REG     0x20490088
#define SPI3_SCLK_DIR_REG       0x20450004
#define SPI3_MISO_IOMUX_REG     0x204800DC   /* TGA1145_ERR_REG */
#define SPI3_MISO_IOCFG_REG     0x2049008C
#define SPI3_MISO_DIR_REG       0x20450004
#define CAN1_TX_IOMUX_REG       0x204800EC
#define CAN1_TX_IOCFG_REG       0x2049009C
#define CAN1_TX_DIR             0x20460004
#define CAN1_RX_IOMUX_REG       0x201480B0
#define CAN1_RX_IOCFG_REG       0x20148004
#define CAN1_RX_DIR             0x20145004

/* FlexCAN base address and message buffer indices */
#define FLEXCAN_BASE            0x20510000u
#define FLEXCAN_TX_MB_IDX       0u
#define FLEXCAN_RX_MB_IDX       1u
#define FLEXCAN_MAX_MB_INDEX    27u

#ifndef FLEXCAN_RXIMR_COUNT
#define FLEXCAN_RXIMR_COUNT     128
#endif

/* DLC helpers */
static inline u8 len_to_dlc(u32 len)
{
	if (len <= 8)
		return (u8)len;
	if (len <= 12)
		return 9;
	if (len <= 16)
		return 10;
	if (len <= 20)
		return 11;
	if (len <= 24)
		return 12;
	if (len <= 32)
		return 13;
	if (len <= 48)
		return 14;
	return 15;
}

static inline u32 dlc_to_len(u8 dlc)
{
	static const u8 map[16] = {
		0, 1, 2, 3, 4, 5, 6, 7,
		8, 12, 16, 20, 24, 32, 48, 64
	};

	return map[dlc & 0xF];
}

/* CAN IDs */
#define CAN_SFF_MASK               0x7FFu
#define CAN_EFF_MASK               0x1FFFFFFFu
#define CAN_ID_STD(x)              ((u32)(x) << 18)

/* MCR / CTRL1 / CTRL2 bits */
#define FLEXCAN_MCR_MDIS           BIT(31)
#define FLEXCAN_MCR_FRZ            BIT(30)
#define FLEXCAN_MCR_FEN            BIT(29)
#define FLEXCAN_MCR_HALT           BIT(28)
#define FLEXCAN_MCR_FRZ_ACK        BIT(24)
#define FLEXCAN_MCR_SUPV           BIT(23)
#define FLEXCAN_MCR_SRX_DIS        BIT(17)
#define FLEXCAN_MCR_IRMQ           BIT(16)
#define FLEXCAN_MCR_FDEN           BIT(11)
#define FLEXCAN_MCR_MAXMB(x)       ((x) & 0x7F)
#define FLEXCAN_MCR_IDAM_C         (0x2u << 8)

#define FLEXCAN_CTRL_CLK_SRC       BIT(13)
#define FLEXCAN_CTRL_LPB           BIT(12)
#define FLEXCAN_CTRL_TWRN_MSK      BIT(11)
#define FLEXCAN_CTRL_RWRN_MSK      BIT(10)
#define FLEXCAN_CTRL_BOFF_MSK      BIT(15)
#define FLEXCAN_CTRL_ERR_MSK       BIT(14)
#define FLEXCAN_CTRL_BOFF_REC      BIT(6)
#define FLEXCAN_CTRL_ERR_ALL       (FLEXCAN_CTRL_BOFF_MSK | \
				     FLEXCAN_CTRL_ERR_MSK |  \
				     FLEXCAN_CTRL_TWRN_MSK | \
				     FLEXCAN_CTRL_RWRN_MSK)

#define FLEXCAN_CTRL2_ECRWRE       BIT(29)
#define FLEXCAN_CTRL2_WRMFRZ       BIT(28)
#define FLEXCAN_CTRL2_ISOCANFDEN   BIT(12)
#define FLEXCAN_CTRL2_BT_EN        BIT(13)

/* FDCTRL / FDCBT (data phase) */
#define FDCTRL_OFF                 0xC00u
#define FDCBT_OFF                  0xC04u
static inline void fd_writel(u32 v, uintptr_t base_off)
{
	writel(v, FLEXCAN_BASE + base_off);
}
static inline u32 fd_readl(uintptr_t base_off)
{
	return readl(FLEXCAN_BASE + base_off);
}

#define FLEXCAN_FDCTRL_FDRATE      BIT(31)
#define FLEXCAN_FDCTRL_MBDSR0(x)   (((x) & 0x3) << 16)
#define FLEXCAN_FDCTRL_MBDSR1(x)   (((x) & 0x3) << 19)
#define FLEXCAN_FDCTRL_MBDSR2(x)   (((x) & 0x3) << 22)
#define FLEXCAN_FDCTRL_MBDSR3(x)   (((x) & 0x3) << 25)

#define FLEXCAN_EPRS_EDPRESDIV(x)  (((x) & 0x3ff) << 16)
#define FLEXCAN_EPRS_ENPRESDIV(x)  (((x) & 0x3ff) << 0)
#define FLEXCAN_ENCBT_NRJW(x)      (((x) & 0x7f) << 22)
#define FLEXCAN_ENCBT_NTSEG2(x)    (((x) & 0x7f) << 12)
#define FLEXCAN_ENCBT_NTSEG1(x)    (((x) & 0xff) << 0)
#define FLEXCAN_EDCBT_DRJW(x)      (((x) & 0xf) << 22)
#define FLEXCAN_EDCBT_DTSEG2(x)    (((x) & 0xf) << 12)
#define FLEXCAN_EDCBT_DTSEG1(x)    (((x) & 0x1f) << 0)

#define EPRS_OFF   0xbf0
#define ENCBT_OFF  0xbf4
#define EDCBT_OFF  0xbf8
#define ETDC_OFF   0xbfc

/* MB CS bits */
#define FLEXCAN_MB_CNT_EDL         BIT(31)
#define FLEXCAN_MB_CNT_BRS         BIT(30)
#define FLEXCAN_MB_CNT_ESI         BIT(29)
#define FLEXCAN_MB_CNT_SRR         BIT(22)
#define FLEXCAN_MB_CNT_IDE         BIT(21)
#define FLEXCAN_MB_CNT_RTR         BIT(20)
#define FLEXCAN_MB_CNT_LENGTH(x)   (((x) & 0xF) << 16)

#define FLEXCAN_MB_CODE_MASK       (0xFu << 24)
#define FLEXCAN_MB_CODE_RX_EMPTY   (0x4u << 24)
#define FLEXCAN_MB_CODE_RX_FULL    (0x2u << 24)
#define FLEXCAN_MB_CODE_RX_OVERRUN (0x6u << 24)
#define FLEXCAN_MB_CODE_TX_INACTIVE (0x8u << 24)
#define FLEXCAN_MB_CODE_TX_DATA     (0xCu << 24)

/* IFLAG */
#define FLEXCAN_IFLAG_MB(n)        (1u << ((n) & 31))

/* ------------------------------------------------------------------------
 * Register map (simplified)
 * ------------------------------------------------------------------------ */
typedef volatile struct {
	u32 MCR;       /* 0x000 */
	u32 CTRL1;     /* 0x004 */
	u32 TIMER;     /* 0x008 */
	u8  _rsvd0[4];
	u32 RXMGMASK;  /* 0x010 */
	u32 RX14MASK;  /* 0x014 */
	u32 RX15MASK;  /* 0x018 */
	u32 ECR;       /* 0x01C */
	u32 ESR1;      /* 0x020 */
	u32 IMASK2;    /* 0x024 */
	u32 IMASK1;    /* 0x028 */
	u32 IFLAG2;    /* 0x02C */
	u32 IFLAG1;    /* 0x030 */
	u32 CTRL2;     /* 0x034 */
	u32 ESR2;      /* 0x038 */
	u8  _rsvd1[8];
	u32 CRCR;      /* 0x044 */
	u32 RXFGMASK;  /* 0x048 */
	u32 RXFIR;     /* 0x04C */
	u32 CBT;       /* 0x050 */
	u8  _rsvd2[20];
	u32 IMASK4;    /* 0x068 */
	u32 IMASK3;    /* 0x06C */
	u32 IFLAG4;    /* 0x070 */
	u32 IFLAG3;    /* 0x074 */
	u8  _rsvd3[2056];
	u32 RXIMR[FLEXCAN_RXIMR_COUNT]; /* 0x880 */
} flexcan_regs_t;

static flexcan_regs_t * const g_can =
	(flexcan_regs_t *)(uintptr_t)FLEXCAN_BASE;

/* ------------------------------------------------------------------------
 * ESR1: Error and Status Register
 * ------------------------------------------------------------------------ */

/* Upper part: FAST domain + warn/interrupt flags */
#define FLEXCAN_ESR1_BIT1ERR_FAST   BIT(31)
#define FLEXCAN_ESR1_BIT0ERR_FAST   BIT(30)
#define FLEXCAN_ESR1_CRCERR_FAST    BIT(28)
#define FLEXCAN_ESR1_FRMERR_FAST    BIT(27)
#define FLEXCAN_ESR1_STFERR_FAST    BIT(26)
#define FLEXCAN_ESR1_ERROVR         BIT(21)  /* Error counter overflow */
#define FLEXCAN_ESR1_ERRINT_FAST    BIT(20)
#define FLEXCAN_ESR1_BOFFDONEINT    BIT(19)
#define FLEXCAN_ESR1_SYNCH          BIT(18)
#define FLEXCAN_ESR1_TWRNINT        BIT(17)
#define FLEXCAN_ESR1_RWRNINT        BIT(16)

/* Lower part: regular CAN errors + state + interrupt flags */
#define FLEXCAN_ESR1_BIT1ERR        BIT(15)
#define FLEXCAN_ESR1_BIT0ERR        BIT(14)
#define FLEXCAN_ESR1_ACKERR         BIT(13)
#define FLEXCAN_ESR1_CRCERR         BIT(12)
#define FLEXCAN_ESR1_FRMERR         BIT(11)
#define FLEXCAN_ESR1_STFERR         BIT(10)
#define FLEXCAN_ESR1_TXWRN          BIT(9)
#define FLEXCAN_ESR1_RXWRN          BIT(8)
#define FLEXCAN_ESR1_IDLE           BIT(7)
#define FLEXCAN_ESR1_TX             BIT(6)
#define FLEXCAN_ESR1_FLTCONF_MASK   (0x3U << 4)  /* [5:4] */
#define FLEXCAN_ESR1_FLTCONF_SHIFT  4
#define FLEXCAN_ESR1_RX             BIT(3)
#define FLEXCAN_ESR1_BOFFINT        BIT(2)
#define FLEXCAN_ESR1_ERRINT         BIT(1)
#define FLEXCAN_ESR1_WAKINT         BIT(0)

/*
 * Check ESR1/ECR before each send/receive:
 *  - If there are any errors/warnings/interrupt flags, print a summary
 *    followed by more detailed reasons.
 *  - Clear W1C bits (INT/WARN flags) to avoid repeated logs for the
 *    same frame.
 */
static void flexcan_check_and_log_status(const char *where)
{
	u32 esr1 = g_can->ESR1;
	u32 ecr  = g_can->ECR;
	u32 fltconf;
	u32 err_bits;
	u32 int_bits;

	/* Real error bits (frame/protocol level) */
	err_bits = esr1 & (FLEXCAN_ESR1_BIT1ERR_FAST |
			   FLEXCAN_ESR1_BIT0ERR_FAST |
			   FLEXCAN_ESR1_CRCERR_FAST  |
			   FLEXCAN_ESR1_FRMERR_FAST  |
			   FLEXCAN_ESR1_STFERR_FAST  |
			   FLEXCAN_ESR1_BIT1ERR      |
			   FLEXCAN_ESR1_BIT0ERR      |
			   FLEXCAN_ESR1_ACKERR       |
			   FLEXCAN_ESR1_CRCERR       |
			   FLEXCAN_ESR1_FRMERR       |
			   FLEXCAN_ESR1_STFERR       |
			   FLEXCAN_ESR1_ERROVR);

	/* Various interrupt / warning flags */
	int_bits = esr1 & (FLEXCAN_ESR1_ERRINT_FAST  |
			   FLEXCAN_ESR1_BOFFDONEINT |
			   FLEXCAN_ESR1_TWRNINT     |
			   FLEXCAN_ESR1_RWRNINT     |
			   FLEXCAN_ESR1_BOFFINT     |
			   FLEXCAN_ESR1_ERRINT      |
			   FLEXCAN_ESR1_WAKINT);

	fltconf = (esr1 & FLEXCAN_ESR1_FLTCONF_MASK) >> FLEXCAN_ESR1_FLTCONF_SHIFT;

	if (!err_bits && !int_bits &&
	    !(esr1 & (FLEXCAN_ESR1_TXWRN | FLEXCAN_ESR1_RXWRN)) &&
	    fltconf == 0U) {
		/* Completely clean status, skip logging */
		return;
	}

	pr_err("[canfd] ESR1 status at %s: ESR1=0x%08x ECR=0x%08x\n",
	       where, esr1, ecr);

	/* Show detailed reasons to help debug stuff errors and similar issues */
	if (err_bits) {
		if (esr1 & (FLEXCAN_ESR1_BIT1ERR_FAST | FLEXCAN_ESR1_BIT0ERR_FAST |
			    FLEXCAN_ESR1_BIT1ERR      | FLEXCAN_ESR1_BIT0ERR))
			pr_err("[canfd]  - Bit error detected\n");

		if (esr1 & (FLEXCAN_ESR1_CRCERR_FAST | FLEXCAN_ESR1_CRCERR))
			pr_err("[canfd]  - CRC error\n");

		if (esr1 & (FLEXCAN_ESR1_FRMERR_FAST | FLEXCAN_ESR1_FRMERR))
			pr_err("[canfd]  - Form error\n");

		if (esr1 & (FLEXCAN_ESR1_STFERR_FAST | FLEXCAN_ESR1_STFERR))
			pr_err("[canfd]  - Stuff error\n");

		if (esr1 & FLEXCAN_ESR1_ACKERR)
			pr_err("[canfd]  - ACK error (no dominant ACK bit)\n");

		if (esr1 & FLEXCAN_ESR1_ERROVR)
			pr_err("[canfd]  - Error counter overflow\n");
	}

	if (esr1 & FLEXCAN_ESR1_TXWRN)
		pr_err("[canfd]  - TX warning (TEC >= warn limit)\n");
	if (esr1 & FLEXCAN_ESR1_RXWRN)
		pr_err("[canfd]  - RX warning (REC >= warn limit)\n");

	if (fltconf)
		pr_err("[canfd]  - Fault confinement state: FLTCONF=%u\n",
		       fltconf);

	if (int_bits)
		pr_err("[canfd]  - INT/WARN flags set: 0x%08x\n", int_bits);

	/*
	 * Clear W1C bits: only write 1 to known W1C fields.
	 * Documented W1C bits:
	 *  - Upper part: ERROVR, ERRINT_FAST, BOFFDONEINT, TWRNINT, RWRNINT
	 *  - Lower part: BOFFINT, ERRINT, WAKINT
	 */
	g_can->ESR1 = esr1 & (FLEXCAN_ESR1_ERROVR       |
			      FLEXCAN_ESR1_ERRINT_FAST  |
			      FLEXCAN_ESR1_BOFFDONEINT  |
			      FLEXCAN_ESR1_TWRNINT      |
			      FLEXCAN_ESR1_RWRNINT      |
			      FLEXCAN_ESR1_BOFFINT      |
			      FLEXCAN_ESR1_ERRINT       |
			      FLEXCAN_ESR1_WAKINT);
}

/* ------------------------------------------------------------------------
 * Message buffer address helpers (64B payload)
 * ------------------------------------------------------------------------ */
#define MB_BASE_OFFSET_BYTES   0x80u
#define MB_STRIDE_WORDS_64B    (2u + 16u) /* CS,ID + 16 data words */

static inline uintptr_t mb_word_addr(u32 mb, u32 word)
{
	return FLEXCAN_BASE + MB_BASE_OFFSET_BYTES +
	       ((mb * MB_STRIDE_WORDS_64B) + word) * 4u;
}

static inline void wr_mb(u32 mb, u32 word, u32 v)
{
	writel(v, mb_word_addr(mb, word));
}

static inline u32 rd_mb(u32 mb, u32 word)
{
	return readl(mb_word_addr(mb, word));
}

/* ------------------------------------------------------------------------
 * SRAM initialization for FlexCAN-TCM
 * ------------------------------------------------------------------------ */
static inline void writel32(u32 v, uintptr_t a)
{
	writel(v, a);
}

static void canfd_sram_init(uintptr_t base)
{
	uintptr_t addr;

	for (addr = base + 0x1000; addr < (base + 0x1800); addr += 4)
		writel32(0, addr);
	for (addr = base + 0x2000; addr < (base + 0x2A00); addr += 4)
		writel32(0, addr);
	for (addr = base + 0x3000; addr < (base + 0x3200); addr += 4)
		writel32(0, addr);
	for (addr = base + 0x0C20; addr < (base + 0x0C28); addr += 4)
		writel32(0, addr);
	for (addr = base + 0x0C30; addr < (base + 0x0E30); addr += 4)
		writel32(0, addr);
	for (addr = base + 0x0080; addr < (base + 0x0AB0); addr += 4)
		writel32(0, addr);
	for (addr = base + 0x0F28; addr < (base + 0x1000); addr += 4)
		writel32(0, addr);
}

/* ------------------------------------------------------------------------
 * Debug register dump
 * ------------------------------------------------------------------------ */
static void dump_regs(const char *tag)
{
	pr_err("[%s] MCR=0x%08x CTRL1=0x%08x CTRL2=0x%08x CBT=0x%08x\n",
	       tag, g_can->MCR, g_can->CTRL1, g_can->CTRL2, g_can->CBT);
	pr_err("[%s] FDCTRL=0x%08x FDCBT=0x%08x ESR1=0x%08x ECR=0x%08x TIMER=0x%08x\n",
	       tag, fd_readl(FDCTRL_OFF), fd_readl(FDCBT_OFF),
	       g_can->ESR1, g_can->ECR, g_can->TIMER);
	pr_err("[%s] IFLAG1=0x%08x IMASK1=0x%08x IFLAG2=0x%08x IMASK2=0x%08x RXMGMASK=0x%08x\n",
	       tag, g_can->IFLAG1, g_can->IMASK1,
	       g_can->IFLAG2, g_can->IMASK2, g_can->RXMGMASK);
}

/* ------------------------------------------------------------------------
 * Bit-timing structures and initialization
 * ------------------------------------------------------------------------ */
struct can_bittiming {
	unsigned int bitrate;
	unsigned int sample_point;
	unsigned int tq;
	unsigned int prop_seg;
	unsigned int phase_seg1;
	unsigned int phase_seg2;
	unsigned int sjw;
	unsigned int brp;
};

static int flexcan_init(int loopback)
{
	unsigned int i;
	u32 v;
	unsigned int t;

	pr_info("[canfd] INIT base=0x%08x TX_MB=%u RX_MB=%u loopback=%d\n",
		FLEXCAN_BASE, (unsigned)FLEXCAN_TX_MB_IDX,
		(unsigned)FLEXCAN_RX_MB_IDX, loopback);

	/* Clock select + soft reset */
	g_can->MCR   |= FLEXCAN_MCR_MDIS;
	g_can->CTRL1 |= FLEXCAN_CTRL_CLK_SRC;
	g_can->MCR   &= ~FLEXCAN_MCR_MDIS;
	g_can->MCR   |= (1u << 25);
	for (i = 0; ; ++i) {
		udelay(1);
		if ((g_can->MCR & (1u << 25)) == 0)
			break;
		if (i >= 10000) {
			pr_err("[canfd] softreset timeout\n");
			dump_regs("INIT_SR");
			return -ETIMEDOUT;
		}
	}

	/* Enter freeze mode */
	g_can->MCR |= FLEXCAN_MCR_FRZ | FLEXCAN_MCR_HALT;
	for (i = 0; ; ++i) {
		udelay(1);
		if (g_can->MCR & FLEXCAN_MCR_FRZ_ACK)
			break;
		if (i >= 10000) {
			pr_err("[canfd] enter-freeze timeout\n");
			dump_regs("INIT_FRZ");
			return -ETIMEDOUT;
		}
	}

	/* Enable FD + ISO FD, mailbox masks, loopback flag */
	g_can->MCR |= FLEXCAN_MCR_FDEN | FLEXCAN_MCR_IRMQ | FLEXCAN_MCR_SUPV;
	g_can->MCR &= ~FLEXCAN_MCR_FEN;
	if (loopback)
		g_can->MCR &= ~FLEXCAN_MCR_SRX_DIS;
	else
		g_can->MCR |= FLEXCAN_MCR_SRX_DIS;

	g_can->CTRL2 |= FLEXCAN_CTRL2_BT_EN |
			FLEXCAN_CTRL2_ISOCANFDEN |
			FLEXCAN_CTRL2_ECRWRE |
			FLEXCAN_CTRL2_WRMFRZ;

	if (loopback)
		g_can->CTRL1 |= FLEXCAN_CTRL_LPB;
	else
		g_can->CTRL1 &= ~FLEXCAN_CTRL_LPB;

	g_can->CTRL1 &= ~FLEXCAN_CTRL_BOFF_REC;
	g_can->CTRL1 &= ~FLEXCAN_CTRL_ERR_ALL;

	/* Payload=64B for all MB groups + enable FD rate switch */
	v = FLEXCAN_FDCTRL_MBDSR0(3) |
	    FLEXCAN_FDCTRL_MBDSR1(3) |
	    FLEXCAN_FDCTRL_MBDSR2(3) |
	    FLEXCAN_FDCTRL_MBDSR3(3) |
	    FLEXCAN_FDCTRL_FDRATE;
	fd_writel(v, FDCTRL_OFF);

	/* Nominal/data bit timing: keep the original 1M/5M configuration */
	{
		struct can_bittiming bt = { 0 };
		struct can_bittiming dbt = { 0 };

		bt.sjw         = 3;
		bt.brp         = 1;
		bt.phase_seg2  = 3;
		bt.phase_seg1  = 14;
		/* 40M/2=20M, 20M/(1+15+4)=1M, (1+15)/(1+15+4)=80% */

		dbt.sjw        = 1;
		dbt.brp        = 0;
		dbt.phase_seg2 = 4;
		dbt.phase_seg1 = 1;
		/* 40M/1=40M, 40M/(1+5+2)=5M, (1+5)/(1+5+2)=75% */

		u32 etdc = 0x80000000 |
			   (((dbt.phase_seg1 + 2) * (dbt.brp + 1)) << 16);
		u32 eprs = FLEXCAN_EPRS_EDPRESDIV(dbt.brp) |
			   FLEXCAN_EPRS_ENPRESDIV(bt.brp);
		u32 encbt = FLEXCAN_ENCBT_NRJW(bt.sjw) |
			    FLEXCAN_ENCBT_NTSEG2(bt.phase_seg2) |
			    FLEXCAN_ENCBT_NTSEG1(bt.phase_seg1);
		u32 edcbt = FLEXCAN_EDCBT_DRJW(dbt.sjw) |
			    FLEXCAN_EDCBT_DTSEG2(dbt.phase_seg2) |
			    FLEXCAN_EDCBT_DTSEG1(dbt.phase_seg1);

		fd_writel(etdc, ETDC_OFF);
		fd_writel(eprs, EPRS_OFF);
		fd_writel(encbt, ENCBT_OFF);
		fd_writel(edcbt, EDCBT_OFF);
	}

	pr_info("[canfd] SRAM clear...\n");
	canfd_sram_init(FLEXCAN_BASE);

	/* Allow all IDs */
	for (i = 0; i < FLEXCAN_RXIMR_COUNT; ++i)
		g_can->RXIMR[i] = 0;
	g_can->RXMGMASK = 0;
	g_can->RX14MASK = 0;
	g_can->RX15MASK = 0;

	/* Configure MBs */
	g_can->MCR = (g_can->MCR & ~0x7Fu) |
		     FLEXCAN_MCR_MAXMB(FLEXCAN_MAX_MB_INDEX);
	g_can->MCR = (g_can->MCR & ~(0x3u << 8)) | FLEXCAN_MCR_IDAM_C;

	/* Disable all MBs except the selected TX/RX indices */
	for (i = 0; i <= FLEXCAN_MAX_MB_INDEX; ++i) {
		u32 w;

		if (i == FLEXCAN_RX_MB_IDX || i == FLEXCAN_TX_MB_IDX)
			continue;

		wr_mb(i, 0, FLEXCAN_MB_CODE_TX_INACTIVE);
		wr_mb(i, 1, 0);
		for (w = 0; w < 16; ++w)
			wr_mb(i, 2 + w, 0);
	}

	/* RX MB: empty FD frame */
	wr_mb(FLEXCAN_RX_MB_IDX, 0,
	      FLEXCAN_MB_CNT_EDL | FLEXCAN_MB_CODE_RX_EMPTY);
	wr_mb(FLEXCAN_RX_MB_IDX, 1, 0);
	for (i = 0; i < 16; ++i)
		wr_mb(FLEXCAN_RX_MB_IDX, 2 + i, 0);

	/* TX MB: inactive and cleared */
	wr_mb(FLEXCAN_TX_MB_IDX, 0, FLEXCAN_MB_CODE_TX_INACTIVE);
	wr_mb(FLEXCAN_TX_MB_IDX, 1, 0);
	for (i = 0; i < 16; ++i)
		wr_mb(FLEXCAN_TX_MB_IDX, 2 + i, 0);

	/* Clear flags */
	g_can->IFLAG1 = 0xFFFFFFFFu;
	g_can->IFLAG2 = 0xFFFFFFFFu;
	/* TX/RX MB interrupts are not used here, keep them masked */

	/* Exit freeze mode */
	g_can->MCR &= ~(FLEXCAN_MCR_HALT | FLEXCAN_MCR_FRZ);
	for (t = 0; ; ++t) {
		udelay(1);
		if ((g_can->MCR & FLEXCAN_MCR_FRZ_ACK) == 0)
			break;
		if (t >= 10000) {
			pr_err("[canfd] exit-freeze timeout\n");
			dump_regs("INIT_XFRZ");
			return -ETIMEDOUT;
		}
	}

	pr_info("[canfd] INIT OK FDCTRL=0x%08x FDCBT=0x%08x CBT=0x%08x CTRL1=0x%08x MCR=0x%08x\n",
		fd_readl(FDCTRL_OFF), fd_readl(FDCBT_OFF),
		g_can->CBT, g_can->CTRL1, g_can->MCR);
	return 0;
}

/* ------------------------------------------------------------------------
 * FlexCAN data field uses BE inside each 32-bit word
 * ------------------------------------------------------------------------ */
static void bytes_to_words_flexcan_be(const u8 *src, u32 len_round, u32 out[16])
{
	u32 i;

	memset(out, 0, 16 * sizeof(u32));
	for (i = 0; i < len_round; i++)
		out[i >> 2] |= ((u32)src[i]) << (24u - ((i & 3u) * 8u));
}

static void words_to_bytes_flexcan_be(const u32 in[16], u8 *dst, u32 len)
{
	u32 i;

	for (i = 0; i < len; i++)
		dst[i] = (u8)((in[i >> 2] >>
			       (24u - ((i & 3u) * 8u))) & 0xFFu);
}

/* ------------------------------------------------------------------------
 * TX (STD ID, 0..64B, CAN FD data frame)
 * ------------------------------------------------------------------------ */
static int canfd_tx_std(u16 std_id, const u8 *payload, u32 len)
{
	u8 dlc;
	u32 len_round;
	u32 words[16];
	unsigned int i;
	unsigned int t;

	/* Check status before each transmission */
	flexcan_check_and_log_status("TX");

	if (len > 64)
		len = 64;

	dlc = len_to_dlc(len);
	len_round = dlc_to_len(dlc);

	bytes_to_words_flexcan_be(payload, len_round, words);

	for (i = 0; i < 16; ++i)
		wr_mb(FLEXCAN_TX_MB_IDX, 2 + i, words[i]);
	wr_mb(FLEXCAN_TX_MB_IDX, 1, CAN_ID_STD(std_id & CAN_SFF_MASK));

	/* Clear TX MB flag and trigger transmission */
	g_can->IFLAG1 = FLEXCAN_IFLAG_MB(FLEXCAN_TX_MB_IDX);
	wr_mb(FLEXCAN_TX_MB_IDX, 0,
	      FLEXCAN_MB_CNT_EDL | FLEXCAN_MB_CNT_BRS |
	      FLEXCAN_MB_CODE_TX_DATA |
	      FLEXCAN_MB_CNT_LENGTH(dlc));

	for (t = 0; ; ++t) {
		udelay(1);
		if (g_can->IFLAG1 & FLEXCAN_IFLAG_MB(FLEXCAN_TX_MB_IDX)) {
			g_can->IFLAG1 = FLEXCAN_IFLAG_MB(FLEXCAN_TX_MB_IDX);
			return 0;
		}
		if (t >= 5000) {
			pr_err("[canfd] TX timeout MB%u IFLAG1=0x%08x ESR1=0x%08x\n",
			       (unsigned)FLEXCAN_TX_MB_IDX,
			       g_can->IFLAG1, g_can->ESR1);
			dump_regs("TX_TO");
			return -ETIMEDOUT;
		}
	}
}


static int canfd_rx_any(u32 *id, u8 *ide, u8 *brs, u8 *esi,
			u8 *dlc, u8 *data, u32 buf_sz, u32 *len_out)
{
	u32 cs;
	u32 idw;
	u8 is_fd;
	u8 is_brs;
	u8 is_esi;
	u8 is_ide;
	u8 rtr;
	u8 rdlc;
	u32 rlen;
	u32 words[16];
	unsigned int i;

	if (len_out)
		*len_out = 0;

	/* Check status before each receive attempt */
	flexcan_check_and_log_status("RX");

	/* Non-blocking poll: no RX flag means “no frame now” */
	if (!(g_can->IFLAG1 & FLEXCAN_IFLAG_MB(FLEXCAN_RX_MB_IDX)))
		return -ETIMEDOUT;

	cs  = rd_mb(FLEXCAN_RX_MB_IDX, 0);
	idw = rd_mb(FLEXCAN_RX_MB_IDX, 1);

	is_fd  = (cs & FLEXCAN_MB_CNT_EDL) ? 1u : 0u;
	is_brs = (cs & FLEXCAN_MB_CNT_BRS) ? 1u : 0u;
	is_esi = (cs & FLEXCAN_MB_CNT_ESI) ? 1u : 0u;
	is_ide = (cs & FLEXCAN_MB_CNT_IDE) ? 1u : 0u;
	rtr    = (cs & FLEXCAN_MB_CNT_RTR) ? 1u : 0u;
	rdlc   = (u8)((cs >> 16) & 0xF);
	rlen   = dlc_to_len(rdlc);

	for (i = 0; i < 16; ++i)
		words[i] = rd_mb(FLEXCAN_RX_MB_IDX, 2 + i);

	/* Clear flag and re-arm RX MB */
	g_can->IFLAG1 = FLEXCAN_IFLAG_MB(FLEXCAN_RX_MB_IDX);
	(void)g_can->TIMER;
	wr_mb(FLEXCAN_RX_MB_IDX, 0,
	      FLEXCAN_MB_CNT_EDL | FLEXCAN_MB_CODE_RX_EMPTY);

	if (id)
		*id = is_ide ? (idw & CAN_EFF_MASK) : (idw >> 18);
	if (ide)
		*ide = is_ide;
	if (brs)
		*brs = is_brs;
	if (esi)
		*esi = is_esi;
	if (dlc)
		*dlc = rdlc;

	if (rtr || !is_fd) {
		/*
		 * Only FD data frames are handled here.
		 * Other frame types are ignored.
		 */
		if (len_out)
			*len_out = 0;
		return 0;
	}

	if (data && buf_sz) {
		u32 cpy = (buf_sz < rlen) ? buf_sz : rlen;

		words_to_bytes_flexcan_be(words, data, cpy);
		if (len_out)
			*len_out = cpy;
	} else if (len_out) {
		*len_out = rlen;
	}

	return 0;
}


int canfd_ll_init(void)
{
	int ret;

	/* If you need external PHY later, call Can_PhyEn() here. */
	/* Can_PhyEn(); */

	ret = flexcan_init(0);
	if (ret)
		pr_err("canfd: flexcan_init failed %d\n", ret);
	else
		pr_info("canfd: flexcan_init done\n");
	return ret;
}


int canfd_ll_send(u16 std_id, const u8 *payload, u32 len)
{
	canfd_eth_dump_hex("TX CAN", payload, len);
	return canfd_tx_std(std_id, payload, len);
}

int canfd_ll_recv(u32 *id, u8 *data, u32 buf_sz, u32 *len_out)
{
	int ret;
	u8 ide = 0, brs = 0, esi = 0, dlc = 0;
	u32 len_tmp = 0;

	ret = canfd_rx_any(id, &ide, &brs, &esi, &dlc,
			   data, buf_sz, &len_tmp);
	if (ret)
		return ret;

	if (len_out)
		*len_out = len_tmp;

	if (len_tmp > 0)
		canfd_eth_dump_hex("RX CAN", data, (int)len_tmp);

	return 0;
}

    