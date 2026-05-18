/*
 * Copyright (c) 2020-2024, BlackBerry Limited. All rights reserved.
 *
 * BlackBerry Limited and its licensors retain all intellectual property and
 * proprietary rights in and to this software and related documentation. Any
 * use, reproduction, disclosure or distribution of this software and related
 * documentation without an express license agreement from BlackBerry Limited
 * is strictly prohibited.
 */


#ifndef __IF_DWCVAR_H__
#define __IF_DWCVAR_H__

// #include <dev/mii/miivar.h>
#include "miivar.h"

/*
 * Driver data and defines.
 */
#define RX_DESC_COUNT   1024
#define RX_DESC_SIZE	(sizeof(struct dwceqos_hwdesc) * RX_DESC_COUNT)
#define TX_DESC_COUNT   1024
#define TX_MAP_BUFFER_LEN 1024 /* should be <= TX_DESC_COUNT */
#define TX_MAX_DMA_SEGS 40
#define TX_DESC_SIZE	(sizeof(struct dwceqos_hwdesc) * TX_DESC_COUNT)
#define TX_DWC_MAX_SIZE		65535
#define TX_DWC_SEG_SIZE		16384

#define PTP_RX_TS_LIST_SIZE		32
#define PTP_TX_HDR_LIST_SIZE		32
#define PTP_TIMESTAMP_BUF_SZ		32
#define PTP_MSG_TYPE_MASK		(0x0F << 0)

#define MMC_COUNTER_ARRAY_OFFSET(val)	((val) / sizeof(uint32_t))
#define MMC_NUM_COUNTERS		MMC_COUNTER_ARRAY_OFFSET((MAC_L3_L4_CTRL(0) - TX_OCTET_COUNT_GB))

#define DWCEQOS_MAX_IRQ_NUM		2

enum dwceqos_device_type {
	DEVICE_TYPE_DEFAULT = 0,
	DEVICE_TYPE_S32G2   = 1,
	DEVICE_TYPE_IMX     = 2,
	DEVICE_TYPE_PCI_EHL = 3,
	DEVICE_TYPE_S32G3   = 4,
	DEVICE_TYPE_HJ6     = 5,
	DEVICE_TYPE_MAX
};

struct dwceqos_bufmap {
	bus_dmamap_t			map;
	struct mbuf			*mbuf;
	int				last_desc;
};

/* TODO: Should separate pci and mmio defines next */
typedef enum dwceqos_pci_intr_mode_e{
	DWCEQOS_PCI_INTR_LEGACY,
	DWCEQOS_PCI_INTR_MSI,
	DWCEQOS_PCI_INTR_MSIX
} dwceqos_pci_intr_mode;

typedef enum dwceqos_clk_type_e {
	DWCEQOS_MAC_CLK = 0,
	DWCEQOS_MAC_PTP_CLK,
} dwceqos_clk_type;

struct dwceqos_softc {
	struct resource			*res;
	struct resource			*irq_res[DWCEQOS_MAX_IRQ_NUM];
	device_t			dev;
	int				device_type;
	int				mii_clk;
	device_t			miibus;
	struct mii_data *		mii_softc;
	struct ifnet			*ifp;
	int				if_flags;
	struct mtx			mtx;
	void *				intr_cookie[DWCEQOS_MAX_IRQ_NUM];
	struct callout			dwceqos_callout;
	boolean_t			link_is_up;
	boolean_t			is_attached;
	boolean_t			is_detaching;
	int				tx_watchdog_count;
	mii_contype_t			phy_mode;
	int				fixed_link;
	int				media_rate;
	int				duplex;
	int				phynum;
	struct ifmedia			fixed_ifmedia;

	/* RX */
	bus_dma_tag_t			rxdesc_tag;
	bus_dmamap_t			rxdesc_map;
	struct dwceqos_hwdesc		*rxdesc_ring;
	bus_addr_t			rxdesc_ring_paddr;
	bus_dma_tag_t			rxbuf_tag;
	struct dwceqos_bufmap		rxbuf_map[RX_DESC_COUNT];
	uint32_t			rx_idx;
	bus_addr_t			rxdesc_bkup_paddr[RX_DESC_COUNT];

	/* TX */
	bus_dma_tag_t			txdesc_tag;
	bus_dmamap_t			txdesc_map;
	struct dwceqos_hwdesc		*txdesc_ring;
	bus_addr_t			txdesc_ring_paddr;
	bus_dma_tag_t			txbuf_tag;
	struct dwceqos_bufmap		txbuf_map[TX_MAP_BUFFER_LEN];
	struct bus_dma_segment 		seg[TX_MAX_DMA_SEGS];
	uint32_t			tx_idx_head;
	uint32_t			tx_idx_tail;
	uint32_t			txbuf_idx_head;
	uint32_t			txbuf_idx_tail;
	int				txcount;
	uint32_t			tx_frames_since_irq;	/* Counter for TX interrupt coalescing */
	struct mtx			tx_mtx;
	struct buf_ring			*br;
	struct taskqueue		*tq;
	struct task			tx;
	struct taskqueue		*rq;
	struct task			rx;
	unsigned long			vco;
	boolean_t			mac_rgmii_txclk_supports_auto_adj;

	/* PCIe */
	struct resource			*sc_irq;  // see irq_res[2] above
	dwceqos_pci_intr_mode		pci_irq_mode;
	void				*sc_ih;

	/* HW Features */
	uint32_t			tqs;
	uint32_t			rqs;
	uint32_t			hash_regs;
	uint32_t			hash_shift;
	uint16_t			tso_supported;
	uint16_t			tx_csum_supported;
	uint16_t			rx_csum_supported;

	/* PTP */
	struct ptp_ctx			*ptp;
	uint32_t			addend;
	unsigned long			ptp_clk_rate;
	uint32_t			csrclk;
	uint32_t			ssync;
	device_t			mdio_dev;
	bool				is_mii_bus_server;
};

/*
 * List of models supported by this Marvell PHY(s) NDA driver bundle
 */
#define	MII_OUI_xxMARVELL	        0x000ac2	/* Marvell Semiconductor OUI */
#define	MII_MODEL_xxMARVELL_EA1512	0x001d
#define	MII_STR_xxMARVELL_EA1512	"Marvell 88EA1512 Gigabit PHY"

#define COPPER_PAGE                            0x00
#define FIBER_PAGE                             0X01
#define MSCR_PAGE                              0x02
#define LED_PAGE                               0x03
#define TEST_PAGE                              0x06
#define GEN_CTRL_PAGE                          0x12
#define PHY_PAGE                               0x16

/*----------------------------------------  Page 0/1: Copper/Fiber_page ----------------------------------------------*/
/* Copper/Fiber Control Register @Page_00/01, Register_00 */
#define CTRL_REG                               0x00
#define CTRL_REG_RESET                         ( 1<<15 )    // Software reset
#define CTRL_REG_ANEG_ENA                      ( 1<<12 )    // Auto-Negotiation Enable
#define CTRL_REG_RESTART_ANEG                  ( 1<<9 )     // Restart Copper Auto-Negotiation
#define CTRL_REG_FULL_DUP                      ( 1<<8 )     // Duplex Mode
#define CTRL_REG_SPD_MASK                      0x2040       // Speed Select (bit 6,13)
#define CTRL_REG_SPD_1000                      0x0040       // 1000 Mbps
#define CTRL_REG_SPD_100                       0x2000       // 100 Mbps
#define CTRL_REG_SPD_10                        0x0000       // 10 Mbps

/* Copper AN Advertisement Register @Page_00, Register_04 */
#define AR_REG                                 0x04
#define AR_REG_SELECTOR_FIELD                  0x0001       // Selector field
#define AR_REG_10T                             0x0020       // 10Base-T HDX
#define AR_REG_10T_FD                          0x0040       // 10Base-T FDX
#define AR_REG_100TX                           0x0080       // 100Base-TX HDX
#define AR_REG_100TX_FD                        0x0100       // 100Base-TX HDX
#define AR_REG_100T4                           0x0200       // 100Base-T4 HDX
#define AR_REG_PAUSE                           0x0400       // MAC pause implemented
#define AR_REG_ASM_DIR                         0x0800       // Asymmetric pause implemented

/* 1000Base-T Control Register @Page_00, Register_09 */
#define CTRL_1G_REG                            0x09
#define CTRL_1G_REG_1000T                      0x0100        // 1000Base-T HDX
#define CTRL_1G_REG_1000T_FD                   0x0200        // 1000Base-T FDX
#define CTRL_1G_REG_MS_VALUE                   0x0800        // Maunual configure as master
#define CTRL_1G_REG_MS_ENABLE                  0x1000        // Master/Slave Maunual Configure Enable

/* 1000Base-T Status Register @Page_00, Register_10 */
#define STAT_1G_REG                            0x0A
#define STAT_1G_REG_MS_CONFIG_RES              0x4000        // Local PHY configuration resolved to MASTER


/* Copper Specific Status Register_1 @Page_00, Register_17 */
#define SPEC_STAT_REG1                         0x11
#define SPEC_STAT_REG1_SPD_MASK                0xC000
#define SPEC_STAT_REG1_SPD_1000                0x8000        // 1000 Mbps
#define SPEC_STAT_REG1_SPD_100                 0x4000        // 100 Mbps
#define SPEC_STAT_REG1_SPD_10                  0x0000        // 10 Mbps
#define SPEC_STAT_REG1_FULL_DUP                0x2000        // Full-duplex
#define SPEC_STAT_REG1_SPD_DPLX_RESOLVED       0x0800        // Speed and Duplex Resolved
#define SPEC_STAT_REG1_LINK_UP                 0x0400        // Link Up(realtime)

/* Copper Specific Control Register_3 @Page_00, Register_26 */
#define SPEC_CTRL_REG3                        0x1A
#define SPEC_CTRL_REG3_DIS_1000               ( 1<<14 )      // Disable 1000BASE-T

/*----------------------------------------  Page 1: Fiber_page -------------------------------------------------------*/
/* Fiber Specific Control Register 2 @Page_01, Reg_26 */
#define FIBER_SPEC_CTRL_REG2                  0x1A
#define FIBER_SPEC_CTRL_REG2_SGMII_AMP        0x0007         // 700 mV

/*----------------------------------------  PAGE 2: MSCR_PAGE --------------------------------------------------------*/
/* MAC Specific Control Register_2 @Page_02, Register_21 */
#define MAC_SPEC_CTRL_REG2                    0x15
#define RGMII_TX_TIME_CTRL_ENA                ( 1<<4 )       // Transmit clock internally delayed

#define MAC_REG_SPD_MASK                      0x2040         // Speed Select (bit 6,13)
#define MAC_REG_SPD_1000                      0x0040         // 1000 Mbps
#define MAC_REG_SPD_100                       0x2000         // 100 Mbps
#define MAC_REG_SPD_10                        0x0000         // 10 Mbps

/*----------------------------------------  Page 3: LED_PAGE ---------------------------------------------------------*/
/* LED[2:0] Function Control Register @Page_03, Register_16 */
#define LED_FUNC_CTRL_REG                      0x10
#define PHY_LED_DEF                            0x1177

/*---------------------------------------- Page 18: GEN_CTRL_PAGE ----------------------------------------------------*/
/* General Control Register_1 @Page_18, Register_20 */
#define GEN_CTRL_REG1                          0x14
#define GEN_CTRL_REG1_RST                     ( 1<<15 )      // sw RST
#define GEN_CTRL_REG1_MODE_SGMIITOCOPPER       0x0001        // SGMII (System mode) to Copper
#define GEN_CTRL_REG1_MODE_RGMIITOSGMII        0x0004        // RGMII (System mode) to SGMII (Media mode)

#endif  /* __IF_DWCVAR_H__ */
