/*
 * Copyright (c) 2020-2024, BlackBerry Limited. All rights reserved.
 *
 * BlackBerry Limited and its licensors retain all intellectual property and
 * proprietary rights in and to this software and related documentation. Any
 * use, reproduction, disclosure or distribution of this software and related
 * documentation without an express license agreement from BlackBerry Limited
 * is strictly prohibited.
 */

#include <sys/cdefs.h>
#include <sys/param.h>
#include <sys/systm.h>
#include <sys/bus.h>

#include <sys/kernel.h>
#include <sys/lock.h>
#include <sys/malloc.h>
#include <sys/mbuf.h>
#include <sys/module.h>
#include <sys/mutex.h>
#include <sys/rman.h>
#include <sys/socket.h>
#include <sys/sockio.h>
#include <sys/taskqueue.h>
#include <net/bpf.h>
#include <net/if.h>
#include <net/ethernet.h>
#include <net/if_dl.h>
#include <net/if_media.h>
#include <net/if_types.h>
#include <net/if_var.h>

#include <machine/bus.h>
#include <if_dwceqosvar.h>
#include <dev/mii/mii.h>
#include <dev/mii/miivar.h>

#include <qnx/qnx_modload.h>

#include "dwceqos.h"
#include "dwceqos_if.h"
#include "dwceqos_ptp.h"
#include "dwceqos_pinctrl.h"

#include "miibus_if.h"

#include <netinet/udp.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/ip6.h>
#include <netinet/tcp.h>

#include <assert.h>
#define static_assert _Static_assert

#include <sys/sysctl.h>
#include "phytool.h"

#define	MAC_RESET_TIMEOUT			100
#define	WATCHDOG_TIMEOUT_SECS			15
#define DWCEQOS_DEFAULT_TX_REAP_INTERVAL	8
#define DWCEQOS_RX_BATCH			250

struct nm_config_info {
	char a[20];
};

struct nm_bridge {
	char a[4256];
};

struct nmreq_header {
	char a[88];
};
struct netmap_lut {
	char a[24];
};

struct netmap_pipe_adapter {
	char a[888];
};

struct netmap_adapter {
    uint32_t magic;
    uint32_t na_flags;
    int active_fds;
    u_int num_rx_rings;
    u_int num_tx_rings;
    u_int num_host_rx_rings;
    u_int num_host_tx_rings;
    u_int num_tx_desc;
    u_int num_rx_desc;
    struct netmap_kring **tx_rings;
    struct netmap_kring **rx_rings;
    void *tailroom;
    char si[480];
    int si_users[2];
    void *pdev;
    int (*if_transmit)(struct ifnet *, struct mbuf *);
    void (*if_input)(struct ifnet *, struct mbuf *);
    struct ifnet *ifp;
    void (*nm_dtor)(struct netmap_adapter *);
    int (*nm_register)(struct netmap_adapter *, int);
    void (*nm_intr)(struct netmap_adapter *, int);
    int (*nm_txsync)(struct netmap_kring *, int);
    int (*nm_rxsync)(struct netmap_kring *, int);
    int (*nm_notify)(struct netmap_kring *, int);
    int (*nm_config)(struct netmap_adapter *, struct nm_config_info *);
    int (*nm_krings_create)(struct netmap_adapter *);
    void (*nm_krings_delete)(struct netmap_adapter *);
    int (*nm_bdg_attach)(const char *, struct netmap_adapter *, struct nm_bridge *);
    int (*nm_bdg_ctl)(struct nmreq_header *, struct netmap_adapter *);
    struct netmap_vp_adapter *na_vp;
    struct netmap_vp_adapter *na_hostvp;
    int na_refcount;
    struct netmap_mem_d *nm_mem;
    struct netmap_mem_d *nm_mem_prev;
    struct netmap_lut na_lut;
    void *na_private;
    struct netmap_pipe_adapter **na_pipes;
    int na_next_pipe;
    int na_max_pipes;
    u_int virt_hdr_len;
    unsigned int rx_buf_maxsize;
    char name[64];
    unsigned long monitor_id;
};

int (*nm_register_ori)(struct netmap_adapter *na, int onoff);


static int netmap_closed = 0;

static int nm_register_handler(struct netmap_adapter *na, int onoff)
{
	int error = 0;

	netmap_closed = 1;
	printf("%s called, onoff:%d\n", __func__, onoff);

	error = nm_register_ori(na, onoff);

	return error;
}


int drvr_ver = IOSOCK_VERSION_CUR;
SYSCTL_INT(_qnx_driver, OID_AUTO, dwceqos, CTLFLAG_RD, &drvr_ver, 0, "Version");

int32_t debug_ptp = 0;
int32_t debug_reg_dump = 0;
int g_tx_reap_interval = DWCEQOS_DEFAULT_TX_REAP_INTERVAL;
int g_enable_osf = 1;  /* Enable Operate on Second Frame (0=disabled, 1=enabled) */
int g_rx_desc_count = 1024;  /* RX descriptor ring size (default: 1024, max: 8192) */
int g_tx_desc_count = 1024;  /* TX descriptor ring size (default: 1024, max: 8192) */
static struct mtx g_harvest_stats_mtx;
struct dwceqos_mmc_counters mmc_counters;
int g_disable_iolevel_check;

#ifdef INVARIANTS
int32_t debug = DBG_LVL1;
#else
int32_t debug = DBG_OFF;
#endif
static SYSCTL_NODE(_hw, OID_AUTO, dwceqos, CTLFLAG_RD | CTLFLAG_MPSAFE, 0,
    "dwceqos driver parameters");
SYSCTL_INT(_hw_dwceqos, OID_AUTO, debug, CTLFLAG_RWTUN, &debug, 0,
    "Driver debug verbosity");
SYSCTL_INT(_hw_dwceqos, OID_AUTO, debug_ptp, CTLFLAG_RWTUN, &debug_ptp, 0,
    "Enable PTP debug");
SYSCTL_INT(_hw_dwceqos, OID_AUTO, debug_reg_dump, CTLFLAG_RWTUN,
    &debug_reg_dump, 0, "Enable PHY/MAC register dumps");
SYSCTL_INT(_hw_dwceqos, OID_AUTO, tx_reap_interval, CTLFLAG_RWTUN,
    &g_tx_reap_interval, 0, "Tx packet reap interval");
SYSCTL_INT(_hw_dwceqos, OID_AUTO, enable_osf, CTLFLAG_RWTUN,
    &g_enable_osf, 0, "Enable Operate on Second Frame for improved throughput (0=disabled, 1=enabled)");
SYSCTL_INT(_hw_dwceqos, OID_AUTO, rx_desc_count, CTLFLAG_RDTUN,
    &g_rx_desc_count, 0, "RX descriptor ring size (requires driver reload, default: 1024, max: 8192)");
SYSCTL_INT(_hw_dwceqos, OID_AUTO, tx_desc_count, CTLFLAG_RDTUN,
    &g_tx_desc_count, 0, "TX descriptor ring size (requires driver reload, default: 1024, max: 8192)");
SYSCTL_INT(_hw_dwceqos, OID_AUTO, disable_iolevel_check, CTLFLAG_RDTUN,
    &g_disable_iolevel_check, 0, "Disable iolevel check when setting clock mux on S32G3");

static void dwceqos_safety_feat_config(struct dwceqos_softc *sc, uint32_t enable_flag, uint32_t bus_clk)
{
	uint32_t clk_rate, time_value;
	uint64_t val_mtl_ecc, val_mtl_ecc_irq, val_dma_ecc_irq,
				val_mac_fsm, val_mtl_dpp, val_fsm_timer;

	val_mtl_ecc = READ4(sc, MTL_ECC_CONTROL);
	val_mtl_ecc_irq = READ4(sc, MTL_ECC_INT_ENABLE);
	val_dma_ecc_irq = READ4(sc, DMA_ECC_INT_ENABLE);
	val_mtl_dpp = READ4(sc, MTL_DPP_CONTROL);
	val_mac_fsm = READ4(sc, MAC_FSM_CONTROL);
	val_fsm_timer = READ4(sc, MAC_FSM_ACT_TIMER);
	if (enable_flag != 0U){
		/* 1. Enable Safety Features */
		val_mtl_ecc |= TSOEE; /* TSO ECC */
		val_mtl_ecc |= MESTEE; /* MTL EST ECC */
		val_mtl_ecc |= MRXEE; /* MTL RX FIFO ECC */
		val_mtl_ecc |= MTXEE; /* MTL TX FIFO ECC */

		/* 2. Enable MTL Safety Interrupts */
		val_mtl_ecc_irq |= ECEIE; /* EST Memory Correctable Error */
		val_mtl_ecc_irq |= RXCEIE; /* RX Memory Correctable Error */
		val_mtl_ecc_irq |= TXCEIE; /* TX Memory Correctable Error */

		/* 3. Enable DMA Safety Interrupts */
		val_dma_ecc_irq |= TCEIE; /* TSO Memory Correctable Error */

		/* 4. Enable Parity and Timeout for FSM */
		val_mac_fsm |= PRTYEN; /* FSM Parity Feature */
		val_mac_fsm |= TMOUTEN; /* FSM Timeout Feature */

		clk_rate = bus_clk;
		time_value = TMR(clk_rate/1000000U);
		val_fsm_timer |= NTMRMD(NTMRMD_64MS); /* FSM timeout value */
		val_fsm_timer |= (uint64_t)time_value;/* number of CSR clocks per us*/ /*PRQA S 1891*/

		/* 5. Enable Data Parity Protection */
		val_mtl_dpp |= EDPP;
	} else {
		/* 1. Disable Safety Features */
		val_mtl_ecc &= ~TSOEE; /* TSO ECC */
		val_mtl_ecc &= ~MRXPEE; /* MTL RX Parser ECC */
		val_mtl_ecc &= ~MESTEE; /* MTL EST ECC */
		val_mtl_ecc &= ~MRXEE; /* MTL RX FIFO ECC */
		val_mtl_ecc &= ~MTXEE; /* MTL TX FIFO ECC */

		/* 2. Disable MTL Safety Interrupts */
		val_mtl_ecc_irq &= ~RPCEIE; /* RX Parser Memory Correctable Error */
		val_mtl_ecc_irq &= ~ECEIE; /* EST Memory Correctable Error */
		val_mtl_ecc_irq &= ~RXCEIE; /* RX Memory Correctable Error */
		val_mtl_ecc_irq &= ~TXCEIE; /* TX Memory Correctable Error */

		/* 3. Disable DMA Safety Interrupts */
		val_dma_ecc_irq &= ~TCEIE; /* TSO Memory Correctable Error */

		/* 4. Disable Data Parity Protection */
		val_mtl_dpp &= ~EDPP;
		val_mtl_dpp &= ~EPSI;

		/* 5. disable Parity and Timeout for FSM */
		val_mac_fsm &= ~PRTYEN; /* FSM Parity Feature */
		val_mac_fsm &= ~TMOUTEN; /* FSM Timeout Feature */

		val_fsm_timer |= NTMRMD(0U);
		val_fsm_timer |= TMR(0U);
	}

	WRITE4(sc, MTL_ECC_CONTROL, (uint32_t)val_mtl_ecc);
	WRITE4(sc, MTL_ECC_INT_ENABLE, (uint32_t)val_mtl_ecc_irq);
	WRITE4(sc, DMA_ECC_INT_ENABLE, (uint32_t)val_dma_ecc_irq);
	WRITE4(sc, MTL_DPP_CONTROL, (uint32_t)val_mtl_dpp);
	WRITE4(sc, MAC_FSM_CONTROL, (uint32_t)val_mac_fsm);
	WRITE4(sc, MAC_FSM_ACT_TIMER, (uint32_t)val_fsm_timer);

	return;
}


static void
dump_mac_reg(struct dwceqos_softc *sc, char *name, uint32_t offset)
{
	uint32_t reg;

	reg = READ4(sc, offset);
	device_printf(sc->dev, "%18s: 0x%04x read: 0x%08x\n",
	    name, offset, reg);
}

static void dump_mac_regs(device_t dev)
{
	struct dwceqos_softc *sc;

	sc = device_get_softc(dev);

	device_printf(sc->dev, "   - MAC  Registers -\n");

	dump_mac_reg(sc, "mac_cfg", MAC_CFG);
	dump_mac_reg(sc, "mac_packet_filter", MAC_PACKET_FILTER);
	dump_mac_reg(sc, "mac_rxq_ctl0", MAC_RXQ_CTRL0);
	dump_mac_reg(sc, "mac_intr_sts", MAC_INTR_STATUS);
	dump_mac_reg(sc, "mac_intr_en", MAC_INTR_ENABLE);
	dump_mac_reg(sc, "mac_rx_tx_sts", MAC_RX_TX_STATUS);
	dump_mac_reg(sc, "mac_pmt_ctrl_sts", MAC_PMT_CTRL_STATUS);
	dump_mac_reg(sc, "mac_lpi_ctrl_sts", MAC_LPI_CTRL_STATUS);
	dump_mac_reg(sc, "mac_phyif_ctrl_sts", MAC_PHYIF_CTRL_STATUS);
	dump_mac_reg(sc, "mac_version", MAC_VERSION);
	dump_mac_reg(sc, "mac_hw_features0", MAC_HW_FEATURE0);
	dump_mac_reg(sc, "mac_hw_features1", MAC_HW_FEATURE1);
	dump_mac_reg(sc, "mac_hw_features2", MAC_HW_FEATURE2);
	dump_mac_reg(sc, "mac_hw_features3", MAC_HW_FEATURE3);
	dump_mac_reg(sc, "mac_addr0_high", MAC_ADDR0_HIGH);
	dump_mac_reg(sc, "mac_addr0_low", MAC_ADDR0_LOW);
	dump_mac_reg(sc, "mmc_ctrl", MMC_CONTROL);
	dump_mac_reg(sc, "mmc_rx_intr_mask", MMC_RX_INTR_MASK);
	dump_mac_reg(sc, "mac_timestamp_ctrl", MAC_TIMESTAMP_CTRL);
	dump_mac_reg(sc, "mac_pps_ctrl", MAC_PPS_CONTROL);
	dump_mac_reg(sc, "dma_mode", DMA_MODE);
	dump_mac_reg(sc, "dma_ch0_intr_en", DMA_CHi_INTR_EN(0));
	dump_mac_reg(sc, "dma_ch0_sts", DMA_CHi_STATUS(0));

}

/*
 * The hardware imposes alignment restrictions on various objects involved in
 * DMA transfers.  These values are expressed in bytes (not bits).
 */
#define	DWCEQOS_DESC_RING_ALIGN	2048

static void dwceqos_txfinish_locked(struct dwceqos_softc *sc);
static void dwceqos_rxfinish_locked(struct dwceqos_softc *sc);
static void dwceqos_setup_rxfilter(struct dwceqos_softc *sc);
static int dwceqos_parse_and_config_mac_filters(struct dwceqos_softc *sc);

static inline uint32_t
next_rxidx(uint32_t curidx)
{
	return ((curidx + 1) % RX_DESC_COUNT);
}

static inline uint32_t
next_txidx(uint32_t curidx)
{
	return ((curidx + 1) % TX_DESC_COUNT);
}

static inline uint32_t
next_txbufidx(uint32_t curidx) {
	return ((curidx + 1) % TX_MAP_BUFFER_LEN);
}

static void
dwceqos_get1paddr(void *arg, bus_dma_segment_t *segs, int nsegs, int error)
{
	if (error != 0)
		return;
	*(bus_addr_t *)arg = segs[0].ds_addr;
}

inline static void
dwceqos_setup_txdesc(struct dwceqos_softc *sc, int idx, struct dwceqos_hwdesc* hwdesc)
{
	sc->txdesc_ring[idx].des0 = hwdesc->des0;
	sc->txdesc_ring[idx].des1 = hwdesc->des1;
	sc->txdesc_ring[idx].des2 = hwdesc->des2;
	wmb();
	sc->txdesc_ring[idx].des3 = hwdesc->des3 | TDES3_OWN;
	bus_dmamap_sync(sc->txdesc_tag, sc->txdesc_map, BUS_DMASYNC_PREWRITE);
}

static void
dwceqos_txfinish_locked(struct dwceqos_softc *sc)
{
	struct dwceqos_bufmap *bmap;
	struct dwceqos_hwdesc *desc;
	struct ifnet *ifp;
	mtx_assert(&(sc)->tx_mtx, MA_OWNED);
	ifp = sc->ifp;
	bmap = &sc->txbuf_map[sc->txbuf_idx_tail];

	/* CHECK all the descriptors */
	while (sc->tx_idx_tail != sc->tx_idx_head) {
		desc = &sc->txdesc_ring[sc->tx_idx_tail];
		bus_dmamap_sync(sc->txdesc_tag, sc->txdesc_map, BUS_DMASYNC_POSTREAD);
		if ((desc->des3 & TDES3_OWN) != 0) {
			break;
		}
		--sc->txcount;

		/* check and handle if this is a PTP packet with a timestamp */
		if(dwceqos_ptp_tx_timestamp(desc)) {
			dwceqos_ptp_txfinish(sc, desc, bmap->mbuf);
		}

		/* FREE the mbufs */
		if (bmap->last_desc == sc->tx_idx_tail) {
			bmap->last_desc = -1;
			if (bmap->mbuf) {
				bus_dmamap_sync(sc->txbuf_tag, bmap->map,
				    BUS_DMASYNC_POSTWRITE);
				bus_dmamap_unload(sc->txbuf_tag, bmap->map);
				m_freem(bmap->mbuf);
				bmap->mbuf = NULL;
			}
			sc->txbuf_idx_tail = next_txbufidx(sc->txbuf_idx_tail);
			bmap = &sc->txbuf_map[sc->txbuf_idx_tail];
		}

		sc->tx_idx_tail = next_txidx(sc->tx_idx_tail);
	}

	/* If there are no buffers outstanding, muzzle the watchdog. */
	if (sc->tx_idx_tail == sc->tx_idx_head) {
		sc->tx_watchdog_count = 0;
	}
}

static int dwceqos_tso_setup(struct dwceqos_softc *sc, struct mbuf *m0,
    struct dwceqos_hwdesc *hwdesc)
{
	struct ether_header* eth_h;
	struct ip* ip_h;
	struct ip6_hdr* ip6_h;
	struct tcphdr* tcphdr_h;
	struct ifnet* ifp;
	int ip_hlen, tcp_hlen, tcp_plen, tx_network_header_len;
	uint16_t eth_type;

	ifp = sc->ifp;

	/* Ethernet header will always be in first frag */
	eth_h = mtod(m0, struct ether_header *);

	/* Get in host order */
	eth_type = ENDIAN_BE16(eth_h->ether_type);

	// how long is the ethernet mac headers?
	switch(eth_type) {
		case ETHERTYPE_IP:
			ip_h = (void *)(mtod(m0, caddr_t) + ETHER_HDR_LEN);
			ip_hlen = ip_h->ip_hl << 2;
			tcphdr_h = (void *)((char *)ip_h + ip_hlen);
			break;
		case ETHERTYPE_IPV6:
			ip6_h = (void *)(mtod(m0, caddr_t) + ETHER_HDR_LEN);
			ip_hlen = sizeof(struct ip6_hdr);
			tcphdr_h = (void *)((char *)ip6_h + ip_hlen);
			break;
		default:
			device_printf(sc->dev, "%s(): hw csum unsupported etype 0x%X\n", __func__, eth_type);
			return -1;
	}

	tcp_hlen = tcphdr_h->th_off << 2;
	tx_network_header_len = ETHER_HDR_LEN + ip_hlen + tcp_hlen;
	tcp_plen = m0->m_pkthdr.len - tx_network_header_len;

	/* Transmit Segmentation Offload setup, both IPv4 and IPv6 */
	hwdesc->des2 = tx_network_header_len & TDES2_HL_B1L_MASK;
	/*
	 * Enable TSE in Bit 18 of TDES3
	 * the TCP payload length in bits [17:0] of TDES3
	 * the TCP header length in bits [22:19] of TDES3
	 */
	hwdesc->des3 |= (TDES3_TSE |
	    tcphdr_h->th_off << TDES3_THL_SHIFT |
	    (tcp_plen & TDES3_TCP_PKT_PAYLOAD_MASK));


	return 0;
}

static uint64_t netmap_reopen_va_pa_offset = 0;

static void
dwceqos_transmit_locked(struct dwceqos_softc *sc)
{
	struct ifnet	*ifp;
	struct mbuf	*m0;
	struct mbuf	*m_temp;
	int		enqueued;
	int		i;
	int		tq_pkt_xbytes;
	int		nsegs;
	int		last_desc_idx = 0;
	uint32_t	flags_des2;
	int		error;
	int		remap;
	int		is_ptp_packet = 0;
	int		offload_flags;
	uint32_t	mss;
	struct dwceqos_hwdesc	hwdesc;
	static uint64_t netmap_va_pa_offset = 0;

	mtx_assert(&(sc)->tx_mtx, MA_OWNED);
	if (((if_getdrvflags(sc->ifp) & IFF_DRV_RUNNING) == 0) ||
	    !sc->link_is_up) {
		return;
	}

	ifp = sc->ifp;
	enqueued = 0;

	for (;;) {
		if ((sc->txcount == (TX_DESC_COUNT - 1)) ||
		    (sc->txbuf_map[sc->txbuf_idx_head].last_desc != -1)) {
			break;
		}
		m0 = drbr_peek(sc->ifp, sc->br);
		remap = 0;
		tq_pkt_xbytes = 0;
		if (m0 == NULL) {
			break;
		}
retry:
		if (sc->ifp->if_netmap != NULL) {
			struct netmap_adapter *na = sc->ifp->if_netmap;

			if (na->nm_register != nm_register_handler) {
				nm_register_ori = na->nm_register;
				na->nm_register = nm_register_handler;
				printf("netmap->nm_register:0x%p, nm_register_ori:%p\n", na->nm_register, nm_register_ori);
			}

			if (netmap_closed == 1) {
				printf("netmap closed detected\n");
				printf("netmap_va_pa_offset in close : 0x%lx\n", netmap_va_pa_offset);
				error = bus_dmamap_load_mbuf_sg(sc->txbuf_tag,
								sc->txbuf_map[sc->txbuf_idx_head].map, m0, sc->seg, &nsegs, 0);
				netmap_reopen_va_pa_offset = (uint64_t)m0->m_data - (uint64_t)sc->seg[0].ds_addr;
				printf("netmap_reopen_va_pa_offset in close : 0x%lx\n", netmap_reopen_va_pa_offset);
				netmap_va_pa_offset = netmap_reopen_va_pa_offset;
				netmap_closed = 0;
			} else if (netmap_va_pa_offset == 0) {
				error = bus_dmamap_load_mbuf_sg(sc->txbuf_tag,
								sc->txbuf_map[sc->txbuf_idx_head].map, m0, sc->seg, &nsegs, 0);
				netmap_va_pa_offset = (uint64_t)m0->m_data - (uint64_t)sc->seg[0].ds_addr;
			} else {
				assert(m0->m_next == NULL);
				nsegs = 1;
				sc->seg[0].ds_addr = (uint64_t)m0->m_data - netmap_va_pa_offset;
				sc->seg[0].ds_len = m0->m_len;
				error = 0;
			}
		} else {
			if (netmap_va_pa_offset != 0) {
				netmap_va_pa_offset = 0;
			}
			error = bus_dmamap_load_mbuf_sg(sc->txbuf_tag,
					sc->txbuf_map[sc->txbuf_idx_head].map, m0, sc->seg, &nsegs, 0);
		}
		if (error == EFBIG) {
			KASSERT((remap < 2), ("%s: what are we doing here", __func__));
			if (remap == 0) {
				m_temp = m_collapse(m0, M_NOWAIT, TX_MAX_DMA_SEGS);
				if (m_temp == NULL) {
					remap++;
				}
				else {
					m0 = m_temp;
				}
				goto retry;
			}
			if (remap == 1) {
				if ((m_temp = m_defrag(m0, M_NOWAIT)) == NULL) {
					device_printf(sc->dev, "%s Defrag failed\n",
					    __func__);
					drbr_putback(sc->ifp, sc->br, m0);
					break;
				}
			}
			m0 = m_temp;
			remap++;
			goto retry;
		}
		if (error != 0) {
			device_printf(sc->dev,
			    "Second attempt loading mbuf failed\n");
			drbr_putback(sc->ifp, sc->br, m0);
			break;
		}
		if ((sc->txcount + nsegs) > (TX_DESC_COUNT - 1)) {
			bus_dmamap_unload(sc->txbuf_tag,
			    sc->txbuf_map[sc->txbuf_idx_head].map);
			drbr_putback(sc->ifp, sc->br, m0);
			break;
		}
		bus_dmamap_sync(sc->txbuf_tag,
		    sc->txbuf_map[sc->txbuf_idx_head].map, BUS_DMASYNC_PREWRITE);
		sc->txbuf_map[sc->txbuf_idx_head].mbuf = m0;
		BPF_MTAP(ifp, m0);
		++enqueued;
		drbr_advance(sc->ifp, sc->br);
		m_temp = m0;

		offload_flags = m0->m_pkthdr.csum_flags &
		    (CSUM_IP | CSUM_IP_TCP | CSUM_IP_UDP | CSUM_TSO |
		    CSUM_IP6_TCP | CSUM_IP6_UDP);
		if (offload_flags & CSUM_TSO) {
			/* program the mss */
			mss = m0->m_pkthdr.tso_segsz;
			uint32_t reg = READ4(sc, DMA_CHi_CTRL(0));
			WRITE4(sc, DMA_CHi_CTRL(0), reg | (mss & MSS_MASK));
		}

		for (i=0; i < nsegs; i++) {
			memset((void*)&hwdesc, 0, sizeof(hwdesc));
			flags_des2 = 0;

			/*
			 * Refer to
			 * "[doc19531-Version1]DWC_ether_qos_databook.pdf"
			 * "19.5.1 Transmit Normal Descriptor (Read Format)"
			 * for more details
			 *          31                                                0
			 * TDES0    Header or Buffer 1 Address[31:0]
			 * TDES1    Buffer 2 Address[31:0] or Buffer 1 Address [63:32]
			 * TDES2    IOC|TTSE|Buffer 2 Length[29:16]|VTIR|Header or Buffer 1 Length[13:0]
			 * TDES3    OWN|Control[30:16]|Frame Length[14:0]
			 *          OR
			 *          OWN|Control[30:18]|Payload Length[17:0]
			 *
			 */
			hwdesc.des0 = sc->seg[i].ds_addr;
			hwdesc.des1 = sc->seg[i].ds_addr >> 32;

			/* First Descriptor of the packet */
			if (tq_pkt_xbytes == 0) {
				if (offload_flags & CSUM_TSO) {
					if (dwceqos_tso_setup(sc, m0, &hwdesc) == -1) {
						m_freem(m0);
						break;
					}
				} else {
					hwdesc.des2 = sc->seg[i].ds_len & TDES2_HL_B1L_MASK;
					hwdesc.des3 = m0->m_pkthdr.len & TDES3_FL_TPL_MASK;
					/* M_CSUM_IP */
					if ((offload_flags & (CSUM_IP | CSUM_IP_TCP | CSUM_IP_UDP |
					    CSUM_IP6_TCP | CSUM_IP6_UDP)) != 0) {
						hwdesc.des3 |= DES_IPPPCSUM;
					}
				}
				hwdesc.des3 |= TDES3_FD;

				/* check if this packet needs PTP processing */
				if (PTP_TX_TIMESTAMP(m_temp)) {
					is_ptp_packet = 1;
					flags_des2 |= TDES2_TTSE_TMWD;
				} else {
					is_ptp_packet = 0;
				}
			} else {
				hwdesc.des2 = sc->seg[i].ds_len & TDES2_HL_B1L_MASK;
				hwdesc.des3 = m0->m_pkthdr.len & TDES3_FL_TPL_MASK;
			}
			tq_pkt_xbytes += m_temp->m_len;

			/* Last Descriptor of the packet */
			if (m_temp->m_next == NULL || tq_pkt_xbytes >= m0->m_pkthdr.len) {
				hwdesc.des3 |= TDES3_LD;
				if (is_ptp_packet) {
					flags_des2 |= TDES2_IOC;
				}
			}

			/* put the PTP flags into DES_2 - which is set for Length */
			hwdesc.des2 |= flags_des2;

			/* configure the 4 Tx Descriptor fields */
			dwceqos_setup_txdesc(sc, sc->tx_idx_head, &hwdesc);
			++sc->txcount;
			last_desc_idx = sc->tx_idx_head;
			sc->tx_idx_head = next_txidx(sc->tx_idx_head);
			m_temp = m_temp->m_next;
		}

		/*
		 * Take the DMA out of SUSPEND mode:
		 * see "GMAC Subsystem RM" Rev.2, 03/2021
		 */
		WRITE4(sc, DMA_CHi_TXDESC_TAIL_PTR(0),
		    (uint32_t)(sc->txdesc_ring_paddr + (TX_DESC_SIZE)));
		sc->txbuf_map[sc->txbuf_idx_head].last_desc = last_desc_idx;
		sc->txbuf_idx_head = next_txbufidx(sc->txbuf_idx_head);
	}
	if (enqueued != 0) {
		sc->tx_watchdog_count = WATCHDOG_TIMEOUT_SECS;
	}
	if (!drbr_empty(sc->ifp, sc->br)) {
		taskqueue_enqueue(sc->tq, &sc->tx);
	}
	if (sc->txcount >= (TX_DESC_COUNT / 4)) {
		dwceqos_txfinish_locked(sc);
	}
}

static int
dwceqos_transmit(struct ifnet *ifp, struct mbuf *m)
{
	struct dwceqos_softc *sc;
	int error;

	sc = if_getsoftc(ifp);
	error = drbr_enqueue(ifp, sc->br, m);
	if (error != 0) {
		goto done;
	}
	if (mtx_trylock(&sc->tx_mtx)) {
		dwceqos_transmit_locked(sc);
		mtx_unlock(&sc->tx_mtx);
	} else {
		/* Wake up the task queue... */
		taskqueue_enqueue(sc->tq, &sc->tx);
	}
done:
	return error;
}

static void
dwceqos_tq_tx(void *arg, int pending)
{
	struct dwceqos_softc *sc;

	sc = arg;

	mtx_lock(&sc->tx_mtx);
	if (!drbr_empty(sc->ifp, sc->br)) {
		dwceqos_transmit_locked(sc);
	}
	mtx_unlock(&sc->tx_mtx);
}

static void
dwceqos_qflush(struct ifnet *ifp)
{
	struct dwceqos_softc *sc;
	struct mbuf		*m;

	sc = if_getsoftc(ifp);
	mtx_lock(&sc->tx_mtx);
	while ((m = buf_ring_dequeue_sc(sc->br)) != NULL) {
		m_freem(m);
	}
	mtx_unlock(&sc->tx_mtx);

	if_qflush(ifp);
}

static void
dwceqos_stop_locked(struct dwceqos_softc *sc)
{
	struct ifnet *ifp;
	uint32_t reg;

	DWCEQOS_ASSERT_LOCKED(sc);

	ifp = sc->ifp;
	ifp->if_drv_flags &= ~(IFF_DRV_RUNNING);
	sc->tx_watchdog_count = 0;

	callout_stop(&sc->dwceqos_callout);

	/* Stop DMA */
	reg = READ4(sc, MAC_CFG);
	reg &= ~(RE | TE);
	WRITE4(sc, MAC_CFG, reg);
}

static void
dwceqos_harvest_stats(struct dwceqos_softc *sc)
{
	struct ifnet *ifp;

	/* compile time assumptions check */
	static_assert(sizeof(struct dwceqos_mmc_counters) ==
	    (MMC_NUM_COUNTERS * sizeof(uint32_t)),
	    "Size of struct dwceqos_mmc_counters is not equal "
	    "to the size of memory for the MMC counters");

	ifp = sc->ifp;

	mtx_lock(&g_harvest_stats_mtx);

	bus_read_region_4(sc->res, TX_OCTET_COUNT_GB, (uint32_t *)(&mmc_counters), MMC_NUM_COUNTERS);

	if_inc_counter(ifp, IFCOUNTER_IPACKETS, mmc_counters.rx_pkt_count_gb);
	if_inc_counter(ifp, IFCOUNTER_IERRORS,
	    (mmc_counters.rx_alignment_error_pkts +
	    mmc_counters.rx_crc_error_pkts +
	    mmc_counters.rx_fifo_overflowpackets +
	    mmc_counters.rx_out_of_range_type_pkts +
	    mmc_counters.rx_length_error_pkts +
	    mmc_counters.rx_oversize_pkts_g +
	    mmc_counters.rx_jabber_error_pkts +
	    mmc_counters.rx_undersize_pkts_g +
	    mmc_counters.rx_runt_error_pkts +
	    mmc_counters.rx_watchdog_error +
	    mmc_counters.rx_receive_error));
	if_inc_counter(ifp, IFCOUNTER_OPACKETS, mmc_counters.tx_pkt_count_g);
	if_inc_counter(ifp, IFCOUNTER_OMCASTS,
	    (mmc_counters.tx_multicast_pkts_g +
	    mmc_counters.tx_broadcast_pkts_g));
	if_inc_counter(ifp, IFCOUNTER_OBYTES, mmc_counters.tx_octet_count_gb);
	if_inc_counter(ifp, IFCOUNTER_OERRORS,
	    (mmc_counters.tx_deferred_pkts +
	    mmc_counters.tx_underflow_error_pkts +
	    mmc_counters.tx_carrier_error_pkts +
	    mmc_counters.tx_excessive_deferral_error));
	if_inc_counter(ifp, IFCOUNTER_COLLISIONS,
	    (mmc_counters.tx_late_collision_pkts +
	    mmc_counters.tx_excessive_collision_pkts +
	    mmc_counters.tx_single_collision_g_pkts +
	    mmc_counters.tx_multiple_collision_g_pkts));

	mtx_unlock(&g_harvest_stats_mtx);
}

static void
dwceqos_tick(void *arg)
{
	struct dwceqos_softc *sc;
	struct ifnet *ifp;
	int link_was_up;

	sc = arg;

	DWCEQOS_ASSERT_LOCKED(sc);

	ifp = sc->ifp;

	if (!(ifp->if_drv_flags & IFF_DRV_RUNNING))
		return;

	/*
	 * Typical tx watchdog.  If this fires it indicates that we enqueued
	 * packets for output and never got a txdone interrupt for them.  Maybe
	 * it's a missed interrupt somehow, just pretend we got one.
	 */
	if (sc->tx_watchdog_count > 0) {
		if (--sc->tx_watchdog_count == 0) {
			/* dequeue successfully transmitted packets */
			mtx_lock(&sc->tx_mtx);
			dwceqos_txfinish_locked(sc);
			mtx_unlock(&sc->tx_mtx);
			taskqueue_enqueue(sc->tq, &sc->tx);
		}
	}

	/* Gather stats from hardware counters. */
	dwceqos_harvest_stats(sc);

	/* Check the media status. */
	link_was_up = sc->link_is_up;
	if (sc->mii_softc) {
		mii_tick(sc->mii_softc);
		if (sc->mii_softc->mii_media_status & IFM_ACTIVE) {
			sc->link_is_up = true;
		}
		else {
			sc->link_is_up = false;
		}
	}
	if (sc->link_is_up && !link_was_up)
		taskqueue_enqueue(sc->tq, &sc->tx);

	callout_reset(&sc->dwceqos_callout, hz, dwceqos_tick, sc);
}

static void dwceqos_set_rx_control(struct dwceqos_softc *sc, int enable)
{
	unsigned int reg;

	reg = READ4(sc, MAC_RX_FLOW_CTRL);
	if (enable) {
		reg |= RFE;
	} else {
		reg &= ~RFE;
	}

	WRITE4(sc, MAC_RX_FLOW_CTRL, reg);
}

static void dwceqos_set_tx_control(struct dwceqos_softc *sc, int enable)
{
	uint32_t reg;

	/* MTL */
	reg = READ4(sc, MTL_RXQi_OPERATION_MODE(0));
	if (enable) {
		reg |= EHFC;
	} else {
		reg &= ~EHFC;
	}

	WRITE4(sc, MTL_RXQi_OPERATION_MODE(0), reg);

	/* MAC */
	reg = READ4(sc, MAC_Qi_TX_FLOW_CTRL(0));
	if (enable) {
		reg |= TFE;
	} else {
		reg &= ~TFE;
	}

	WRITE4(sc, MAC_Qi_TX_FLOW_CTRL(0), reg);
}

static void dwceqos_hw_offload(struct dwceqos_softc* sc)
{
	struct ifnet *ifp = sc->ifp;
	uint32_t reg;

	/* hardware offload */
	ifp->if_hwassist = 0;
	if (ifp->if_capenable & IFCAP_TXCSUM) {
		ifp->if_hwassist |= (CSUM_IP | CSUM_IP_TCP | CSUM_IP_UDP);
	}
	if (ifp->if_capenable & IFCAP_TXCSUM_IPV6) {
		ifp->if_hwassist |= (CSUM_IP6_TCP | CSUM_IP6_UDP);
	}
	if (ifp->if_capenable & IFCAP_TSO4) {
		ifp->if_hwassist |= CSUM_IP_TSO;
	}
	if (ifp->if_capenable & IFCAP_TSO6) {
		ifp->if_hwassist |= CSUM_IP6_TSO;
	}

	if (ifp->if_capenable & (IFCAP_TSO | IFCAP_TSO6)) {
		reg = READ4(sc, DMA_CHi_TX_CTRL(0));
		WRITE4(sc, DMA_CHi_TX_CTRL(0), reg | TSE);
	} else {
		reg = READ4(sc, DMA_CHi_TX_CTRL(0));
		WRITE4(sc, DMA_CHi_TX_CTRL(0), reg & ~TSE);
	}

	if (ifp->if_capenable & (IFCAP_RXCSUM | IFCAP_RXCSUM_IPV6)) {
		reg = READ4(sc, MAC_CFG);
		WRITE4(sc, MAC_CFG, reg | IPC);
	} else {
		reg = READ4(sc, MAC_CFG);
		WRITE4(sc, MAC_CFG, reg & ~IPC);
	}

	return;
}

static void
dwceqos_init_locked(struct dwceqos_softc *sc)
{
	struct ifnet *ifp = sc->ifp;
	uint32_t reg;

	DWCEQOS_ASSERT_LOCKED(sc);

	if (ifp->if_drv_flags & IFF_DRV_RUNNING)
		return;

	ifp->if_drv_flags |= IFF_DRV_RUNNING;

	if (dwceqos_parse_and_config_mac_filters(sc) < 0) {
		device_printf(sc->dev, "Config src mac filters failed\n");
	}

	dwceqos_setup_rxfilter(sc);

	reg = READ4(sc, MAC_CFG);
	reg |= (RE | TE);
	WRITE4(sc, MAC_CFG, reg);

	/* Enable the DMA RX/TX interrupts */
	WRITE4(sc, DMA_CHi_INTR_EN(0), (NIE | AIE | RIE | TBUE | FBEE | TIE));

	/* Enable transmitters */
	reg = READ4(sc, MAC_CFG);
	reg |= (JD | ACS | BE);
	reg |= (TE | RE);

	if (sc->mii_softc == 0) {
		reg &= ~(FES | PS);
		reg |= (DM);
		dwceqos_set_tx_control(sc, 1);
		dwceqos_set_rx_control(sc, 1);
		sc->link_is_up = true;
	}
	WRITE4(sc, MAC_CFG, reg);

	/*
	 * Call mii_mediachg() which will call back into dwceqos_miibus_statchg()
	 * to set up the remaining MAC config registers based on current media.
	 */
	if (sc->mii_softc) {
		mii_mediachg(sc->mii_softc);
	}

	if (debug_reg_dump != 0) {
		if (debug_reg_dump >= DBG_LVL5) {
			DWCEQOS_DUMP_PHY_REGS(sc->dev);
		}
		dump_mac_regs(sc->dev);
	}

	callout_reset(&sc->dwceqos_callout, hz, dwceqos_tick, sc);
}

static void
dwceqos_init(void *if_softc)
{
	struct dwceqos_softc *sc = if_softc;

	DWCEQOS_LOCK(sc);
	dwceqos_init_locked(sc);
	DWCEQOS_UNLOCK(sc);
}

static struct mbuf *
dwceqos_alloc_mbufcl(struct dwceqos_softc *sc)
{
	struct mbuf *m;

	m = m_getcl(M_NOWAIT, MT_DATA, M_PKTHDR);
	if (m != NULL)
		m->m_pkthdr.len = m->m_len = m->m_ext.ext_size;

	return (m);
}

static struct mbuf *
dwceqos_rxprocess_one(struct dwceqos_softc *sc, struct dwceqos_hwdesc *desc,
	struct dwceqos_bufmap *map, struct mbuf **mh, struct mbuf **mt)
{
	struct ifnet *ifp;
	struct mbuf *m, *m0;
	int len;
	uint32_t rdesc1, rdesc3;

	struct dwceqos_hwdesc *rdesc_next;
	int context_idx;

	m = map->mbuf;

	ifp = sc->ifp;
	rdesc1 = desc->des1;
	rdesc3 = desc->des3;
	/* Validate descriptor. RDES3_OWN is checked prior to entry */
	if (rdesc3 & RDES3_ES) {
		/*
		 * Errored packet. Statistic counters are updated
		 * globally, so do nothing
		 */
		return (NULL);
	}

	len = (rdesc3 & RDES3_PL_MASK);

	if (len < 60) {
		/*
		 * Length is invalid, recycle old mbuf
		 * Probably impossible case
		 */
		device_printf(sc->dev,
		    "%s Length is invalid, recycle old mbuf len = %d\n",
		    __func__, len);
		return (NULL);
	}

	/* Allocate new buffer */
	m0 = dwceqos_alloc_mbufcl(sc);
	if (m0 == NULL) {
		/* no new mbuf available, recycle old */
		if_inc_counter(sc->ifp, IFCOUNTER_IQDROPS, 1);
		return (NULL);
	}
	/* Do dmasync for newly received packet */
	bus_dmamap_sync(sc->rxbuf_tag, map->map, BUS_DMASYNC_POSTREAD);
	bus_dmamap_unload(sc->rxbuf_tag, map->map);

	/* prepare the packet for handoff */
	m->m_pkthdr.rcvif = ifp;
	m->m_pkthdr.len = len;
	m->m_len = len;

	/*
	 * Check the next descriptor to see if we received a timestamp
	 * and if so handle it and re-initialize the descriptor mbuf
	 */
	context_idx = next_rxidx(sc->rx_idx);
	rdesc_next = &sc->rxdesc_ring[context_idx];
	if (dwceqos_ptp_rx_timestamp(rdesc_next)) {
		dwceqos_ptp_rx(sc, rdesc_next, m);
	}

	m->m_nextpkt = NULL;
	if (*mh == NULL)
		*mh = m;
	else
		(*mt)->m_nextpkt = m;
	*mt = m;

	/* Get the check sum error */
	if (ifp->if_capenable & (IFCAP_RXCSUM | IFCAP_RXCSUM_IPV6)) {
		if ((rdesc1 & RDES1_IPCB) == 0) {
			m->m_pkthdr.csum_flags = CSUM_IP_CHECKED;
			if ((rdesc1 & RDES1_IPHE) == 0) {
				m->m_pkthdr.csum_flags |=  CSUM_IP_VALID;
			}
			if ((rdesc1 & RDES1_IPCE) == 0) {
				if (((rdesc1 & DES_PT_MASK) == DES_PT_UDP) ||
				    ((rdesc1 & DES_PT_MASK) == DES_PT_TCP)) {
					m->m_pkthdr.csum_flags |= (CSUM_DATA_VALID | CSUM_PSEUDO_HDR);
					m->m_pkthdr.csum_data = htons(0xffff);
				}
			}
		}
	}

	return (m0);
}

static void
dwceqos_media_status(struct ifnet * ifp, struct ifmediareq *ifmr)
{
	struct dwceqos_softc *sc;
	struct mii_data *mii;
	sc = if_getsoftc(ifp);
	mii = sc->mii_softc;
	DWCEQOS_LOCK(sc);
	mii_pollstat(mii);
	ifmr->ifm_active = mii->mii_media_active;
	ifmr->ifm_status = mii->mii_media_status;
	DWCEQOS_UNLOCK(sc);
}

static int
dwceqos_media_change_locked(struct dwceqos_softc *sc)
{
	return (mii_mediachg(sc->mii_softc));
}

static int
dwceqos_media_change(struct ifnet * ifp)
{
	struct dwceqos_softc *sc;
	int error;

	sc = ifp->if_softc;
	DWCEQOS_LOCK(sc);
	error = dwceqos_media_change_locked(sc);
	DWCEQOS_UNLOCK(sc);
	return (error);
}

static const uint8_t nibbletab[] = {
	/* 0x0 0000 -> 0000 */  0x0,
	/* 0x1 0001 -> 1000 */  0x8,
	/* 0x2 0010 -> 0100 */  0x4,
	/* 0x3 0011 -> 1100 */  0xc,
	/* 0x4 0100 -> 0010 */  0x2,
	/* 0x5 0101 -> 1010 */  0xa,
	/* 0x6 0110 -> 0110 */  0x6,
	/* 0x7 0111 -> 1110 */  0xe,
	/* 0x8 1000 -> 0001 */  0x1,
	/* 0x9 1001 -> 1001 */  0x9,
	/* 0xa 1010 -> 0101 */  0x5,
	/* 0xb 1011 -> 1101 */  0xd,
	/* 0xc 1100 -> 0011 */  0x3,
	/* 0xd 1101 -> 1011 */  0xb,
	/* 0xe 1110 -> 0111 */  0x7,
	/* 0xf 1111 -> 1111 */  0xf, };
static uint8_t
bitreverse(uint8_t x)
{
	return (nibbletab[x & 0xf] << 4) | nibbletab[x >> 4];
}

struct dwceqos_hash_maddr_ctx {
	struct dwceqos_softc *sc;
	uint32_t hash[MAC_HASH_REGS];
};

static uint32_t
dwceqos_hash_maddr(void *arg, struct sockaddr_dl *sdl, u_int cnt)
{
	struct dwceqos_hash_maddr_ctx *ctx = arg;
	uint32_t crc, hashbit, hashreg;
	char *mac;
	uint8_t val;

	mac = LLADDR(sdl);
	crc = ether_crc32_le(mac, ETHER_ADDR_LEN);
	/*
	 * We want to reverse the crc and take the upper 8 bits.
	 * We will take the lower 8 bits and then reverse it.
	 */
	val = bitreverse(~crc & 0xff);

	val >>= ctx->sc->hash_shift; /* Take the upper 6, 7, or 8 bits */
	hashreg = (val >> 5);
	hashbit = (val & 31);
	ctx->hash[hashreg] |= (1 << hashbit);

	DEVPRINTF(ctx->sc->dev,
	    "%s - [%d] %02x:%02x:%02x:%02x:%02x:%02x "
	    "hash_regs:%d reg:%d bit:%d\n", __func__,
	    cnt, mac[0], mac[1], mac[2], mac[3], mac[4], mac[5],
	    ctx->sc->hash_regs, hashreg, hashbit);

	return (1);
}

typedef u_int iflladdr_cb_t(void *, struct sockaddr_dl *, u_int);

static void
dwceqos_set_mac_addr(struct dwceqos_softc *sc, unsigned char *addr, unsigned int i, bool src_filter)
{
	uint32_t data;

	data = (addr[5] << 8) | addr[4];
	if (src_filter) {
		WRITE4(sc, MAC_ADDRi_HIGH(i), data | ADDRi_HIGH_AE |  ADDRi_HIGH_SA);
	} else {
		WRITE4(sc, MAC_ADDRi_HIGH(i), data | ADDRi_HIGH_AE);
	}

	data = (addr[3] << 24) | (addr[2] << 16) | (addr[1] << 8) | addr[0];
	WRITE4(sc, MAC_ADDRi_LOW(i), data);
}

static int
dwceqos_parse_and_config_mac_filters(struct dwceqos_softc *sc)
{
	phandle_t node;
	void *prop_data = NULL;
	ssize_t prop_len;
	int num_macs;
	uint32_t cfg;

	node = ofw_bus_get_node(sc->dev);
	if (node == -1) {
		device_printf(sc->dev, "Failed to get FDT node for MAC filters\n");
		return (-1);
	}

	prop_len = OF_getproplen(node, "src-mac-filters");

	if (prop_len <= 0) {
		device_printf(sc->dev, "No valid src-mac-filters in FDT (or empty, skip config)\n");
		return (0);
	}

	if (prop_len % ETHER_ADDR_LEN != 0) {
		device_printf(sc->dev, "Invalid src-mac-filters length: %zd (not multiple of 6)\n", prop_len);
		return (-1);
	}

	prop_data = malloc(prop_len, M_DEVBUF, M_WAITOK | M_ZERO);
	if (prop_data == NULL) {
		device_printf(sc->dev, "Failed to allocate buffer for mac filter prop_data\n");
		return (-1);
	}

	if (prop_len != OF_getprop(node, "src-mac-filters", prop_data, prop_len)) {
		device_printf(sc->dev, "Failed to read src-mac-filters\n");
		free(prop_data, M_DEVBUF);
		return (-1);
	}

	num_macs = prop_len / ETHER_ADDR_LEN;
	device_printf(sc->dev, "Found %d source MAC addresses in FDT\n", num_macs);

	cfg = READ4(sc, MAC_PACKET_FILTER);
	cfg |= SAFE;
	WRITE4(sc, MAC_PACKET_FILTER, cfg);

	for (int i = 0; i < num_macs; i++) {
		if (i >= MAX_SRC_MAC_FILTERS) {
			device_printf(sc->dev, "Skip MAC %d (exceed hardware max: %d)\n", i, MAX_SRC_MAC_FILTERS);
			break;
		}

		uint8_t *single_mac = (uint8_t *)prop_data + (i * ETHER_ADDR_LEN);

		dwceqos_set_mac_addr(sc, single_mac, i + 1, true);
		device_printf(sc->dev, "Configured src MAC %d: %02x:%02x:%02x:%02x:%02x:%02x\n",
			i,
			single_mac[0], single_mac[1], single_mac[2],
			single_mac[3], single_mac[4], single_mac[5]);
	}

	free(prop_data, M_DEVBUF);
	prop_data = NULL;

	return (0);
}

static void
dwceqos_setup_rxfilter(struct dwceqos_softc *sc)
{
	uint32_t cfg;
	int i;
	struct ifnet *ifp;
	struct dwceqos_hash_maddr_ctx ctx;
	uint8_t *eaddr;

	DWCEQOS_ASSERT_LOCKED(sc);
	ifp = sc->ifp;

	cfg = READ4(sc, MAC_PACKET_FILTER);
	cfg &= ~(PR | PM | HMC);
	if (ifp->if_flags & IFF_PROMISC) {
		cfg |= PR;
	}

	if (sc->hash_regs == 0) {
		cfg |= PM;
		ifp->if_flags |= IFF_ALLMULTI;
	} else {

		if ((ifp->if_flags & IFF_ALLMULTI) != 0) {
			cfg |= PM;
			for (i = 0; i < sc->hash_regs; i++) {
				ctx.hash[i] = ~0;
			}
		} else {
			cfg |= HMC;
			for (i = 0; i < sc->hash_regs; i++)
				ctx.hash[i] = 0;
			ctx.sc = sc;
			if_foreach_llmaddr(ifp, dwceqos_hash_maddr, &ctx);
		}

		for (i = 0; i < sc->hash_regs; i++) {
			WRITE4(sc, MAC_HASH_TABLE_REGi(i), ctx.hash[i]);
		}
	}

	/*
	 * Set the primary address.
	 */
	eaddr = IF_LLADDR(ifp);
	dwceqos_set_mac_addr(sc, eaddr, 0, false);

	WRITE4(sc, MAC_PACKET_FILTER, cfg);
}

static int
dwceqos_ioctl_ifcap(struct ifnet *ifp, struct ifreq *ifr)
{
	int mask, reinit;

	struct dwceqos_softc *sc = if_getsoftc(ifp);
	mask = (ifr->ifr_reqcap & ifp->if_capabilities) ^ ifp->if_capenable;
	reinit = 0;

	DWCEQOS_LOCK(sc);

	if (mask & IFCAP_VLAN_MTU) {
		ifp->if_capenable ^= IFCAP_VLAN_MTU;
	}
	if (mask & IFCAP_TXCSUM) {
		ifp->if_capenable ^= IFCAP_TXCSUM;
	}
	if (mask & IFCAP_TXCSUM_IPV6) {
		ifp->if_capenable ^= IFCAP_TXCSUM_IPV6;
	}
	if (mask & IFCAP_TSO4) {
		ifp->if_capenable ^= IFCAP_TSO4;
		reinit = 1;
	}
	if (mask & IFCAP_TSO6) {
		ifp->if_capenable ^= IFCAP_TSO6;
		reinit = 1;
	}
	if (mask & IFCAP_RXCSUM) {
		ifp->if_capenable ^= IFCAP_RXCSUM;
	}
	if (mask & IFCAP_RXCSUM_IPV6) {
		ifp->if_capenable ^= IFCAP_RXCSUM_IPV6;
	}

	dwceqos_hw_offload(sc);

	DWCEQOS_UNLOCK(sc);
	return (0);
}

static int
dwceqos_ioctl(struct ifnet *ifp, u_long cmd, caddr_t data)
{
	struct dwceqos_softc *sc;
	struct ifreq *ifr;
	struct ifdrv *ifd;
	int error;

	sc = if_getsoftc(ifp);
	ifr = (struct ifreq *)data;
	error = 0;
	switch (cmd) {
	case SIOCSIFFLAGS:
		DWCEQOS_LOCK(sc);
		if (ifp->if_flags & IFF_UP) {
			if (ifp->if_drv_flags & IFF_DRV_RUNNING) {
				if ((ifp->if_flags ^ sc->if_flags) &
					(IFF_PROMISC | IFF_ALLMULTI)) {
					dwceqos_setup_rxfilter(sc);
				}
			} else {
				if (!sc->is_detaching) {
					dwceqos_init_locked(sc);
				}
			}
		} else {
			if (ifp->if_drv_flags & IFF_DRV_RUNNING)
				dwceqos_stop_locked(sc);
		}
		sc->if_flags = ifp->if_flags;
		DWCEQOS_UNLOCK(sc);
		break;
	case SIOCADDMULTI:
	case SIOCDELMULTI:
		if (ifp->if_drv_flags & IFF_DRV_RUNNING) {
			DWCEQOS_LOCK(sc);
			dwceqos_setup_rxfilter(sc);
			DWCEQOS_UNLOCK(sc);
		}
		break;
	case SIOCSIFMEDIA:
	case SIOCGIFMEDIA:
		if (sc->mii_softc) {
			error = ifmedia_ioctl(ifp, ifr, &sc->mii_softc->mii_media, cmd);
		} else {
			error = ifmedia_ioctl(ifp, ifr, &sc->fixed_ifmedia, cmd);
		}
		break;
	case SIOCSIFCAP:
		error = dwceqos_ioctl_ifcap(ifp, ifr);
		break;
	case SIOCSDRVSPEC:
		if(phytool_ioctl(ifp, data) == 0)
			return 0;
	case SIOCGDRVSPEC:
		ifd = (struct ifdrv *)data;
		error = dwceqos_ptp_ioctl(sc, ifd);
		break;
	default:
		error = ether_ioctl(ifp, cmd, data);
		break;
	}
	return (error);
}

inline static void
dwceqos_setup_rxdesc(struct dwceqos_softc *sc, int idx, bus_addr_t paddr)
{
	/* keep a copy to repair CTXT descriptors that are over-written */
	sc->rxdesc_bkup_paddr[idx] = paddr;
	sc->rxdesc_ring[idx].des0 = (uint32_t)paddr;
	sc->rxdesc_ring[idx].des1 = (uint32_t)(paddr >> 32);
	sc->rxdesc_ring[idx].des2 = 0;
	wmb();
	sc->rxdesc_ring[idx].des3 = (RDES3_OWN | RDES3_BUF1V | RDES3_IOC);
	bus_dmamap_sync(sc->rxdesc_tag, sc->rxdesc_map, BUS_DMASYNC_PREWRITE);

	return;
}

static int
dwceqos_setup_rxbuf(struct dwceqos_softc *sc, int idx, struct mbuf *m)
{
	struct bus_dma_segment dma_seg;
	int error, nsegs;

	m_adj(m, ETHER_ALIGN);

	error = bus_dmamap_load_mbuf_sg(sc->rxbuf_tag, sc->rxbuf_map[idx].map,
		m, &dma_seg, &nsegs, 0);
	if (error != 0)
		return (error);

	KASSERT(nsegs == 1, ("%s: %d segments returned!", __func__, nsegs));

	bus_dmamap_sync(sc->rxbuf_tag, sc->rxbuf_map[idx].map,
		BUS_DMASYNC_PREWRITE);

	sc->rxbuf_map[idx].mbuf = m;
	dwceqos_setup_rxdesc(sc, idx, dma_seg.ds_addr);

	return (0);
}

static void
dwceqos_rq_rx(void *arg, int pending)
{
	struct dwceqos_softc *sc;

	sc = arg;

	DWCEQOS_LOCK(sc);
	dwceqos_rxfinish_locked(sc);
	DWCEQOS_UNLOCK(sc);

}

static void
dwceqos_rxfinish_locked(struct dwceqos_softc *sc)
{
	struct mbuf *m;
	int error, idx, cnt = 0;
	struct dwceqos_hwdesc *desc;
	struct mbuf *mh = NULL;
	struct mbuf *mt = NULL;

	DWCEQOS_ASSERT_LOCKED(sc);
	for (;;) {
		idx = sc->rx_idx;
		desc = &sc->rxdesc_ring[idx];
		bus_dmamap_sync(sc->rxdesc_tag, sc->rxdesc_map, BUS_DMASYNC_POSTREAD);
		if ((desc->des3 & RDES3_OWN) != 0) {
			break;
		}
		/*
		 * In CTXT descriptor only the RDES3_CTXT bit is set
		 * - no packet received - reInitialize the descriptor
		 */
		if (dwceqos_ptp_rx_timestamp(desc)) {
			/* re-initialize the mbuf overridden by the timestamp */
			desc->des0 = (uint32_t)sc->rxdesc_bkup_paddr[idx];
			desc->des1 = (uint32_t)(sc->rxdesc_bkup_paddr[idx] >> 32);
			desc->des2 = 0;
			wmb();
			desc->des3 = (RDES3_OWN | RDES3_BUF1V | RDES3_IOC);
		} else {
			m = dwceqos_rxprocess_one(sc, desc, &(sc->rxbuf_map[idx]), &mh, &mt);
			cnt++;
			if (m == NULL) {
				desc->des3 = (RDES3_OWN | RDES3_BUF1V | RDES3_IOC);
			} else {
				/* We cannot create hole in RX ring */
				error = dwceqos_setup_rxbuf(sc, idx, m);
				if (error != 0) {
					panic("dwceqos_setup_rxbuf error: %d\n",
					    error);
				}
			}
			if (cnt == DWCEQOS_RX_BATCH) {
				DWCEQOS_UNLOCK(sc);
				sc->ifp->if_input(sc->ifp, mh);
				DWCEQOS_LOCK(sc);
				mh = mt = NULL;
				cnt = 0;
			}
		}

		sc->rx_idx = next_rxidx(sc->rx_idx);
	}
	if (mh != NULL) {
		DWCEQOS_UNLOCK(sc);
		sc->ifp->if_input(sc->ifp, mh);
		DWCEQOS_LOCK(sc);
	}
	/* take the DMA out of SUSPEND mode: see "GMAC Subsystem RM" Rev.2, 03/2021 */
	WRITE4(sc, DMA_CHi_RXDESC_TAIL_PTR(0),
	    (uint32_t)(sc->rxdesc_ring_paddr + RX_DESC_SIZE));
}

static void
dwceqos_mmc_interrupt(struct dwceqos_softc *sc, uint32_t status)
{
	uint32_t rxstatus = 0, txstatus = 0;

	if (status & MMCRXIS) {
		rxstatus = READ4(sc, MMC_RX_INTR);
	}
	if (status & MMCTXIS) {
		txstatus = READ4(sc, MMC_TX_INTR);
	}
	if (rxstatus || txstatus) {
		dwceqos_harvest_stats(sc);
	}
}

void
dwceqos_intr(void *arg)
{
	struct dwceqos_softc *sc;
	uint32_t status;
	uint32_t mac_status;

	sc = arg;

	status = READ4(sc, DMA_CHi_STATUS(0));
	mac_status = READ4(sc, MAC_INTR_STATUS);

	DEVPRINTFN(DBG_LVL9, sc->dev,
	    "%s DMA_CH0_STS:0x%x MAC_STS:0x%x\n", __func__, status, mac_status);

	do {

		if (status & RI) {
			WRITE4(sc, DMA_CHi_STATUS(0), RI );
			taskqueue_enqueue(sc->rq, &sc->rx);
		}

		if (status & TI) {
			/* dequeue sucessfully transmitted packets */
			WRITE4(sc, DMA_CHi_STATUS(0), TI);
			mtx_lock(&sc->tx_mtx);
			dwceqos_txfinish_locked(sc);
			mtx_unlock(&sc->tx_mtx);
		}

		if (mtx_trylock(&sc->tx_mtx)) {
			dwceqos_transmit_locked(sc);
			mtx_unlock(&sc->tx_mtx);
		}

		if (status & TBU) {
			WRITE4(sc, DMA_CHi_STATUS(0), TBU);
			if(sc->txcount > g_tx_reap_interval) {
				mtx_lock(&sc->tx_mtx);
				dwceqos_txfinish_locked(sc);
				mtx_unlock(&sc->tx_mtx);
			}
		}

		if (status & FBE) {
			/* Fatal bus error */
				WRITE4(sc, DMA_CHi_STATUS(0), (REB | TEB));
				device_printf(sc->dev,
					"DMA error, restarting controller.\n");
				DWCEQOS_LOCK(sc);
				dwceqos_stop_locked(sc);
				dwceqos_init_locked(sc);
				DWCEQOS_UNLOCK(sc);
		}
		/* TBU and RI need immediate handling. TI can wait a bit */
		status = READ4(sc, DMA_CHi_STATUS(0));
	} while (status & (TBU | RI));

	/* Clean other status */
	if (mac_status & MMCIS) {
		dwceqos_mmc_interrupt(sc, mac_status);
	}
	if (mac_status & RGSMIIIS) {
		uint32_t reg;
		reg = READ4(sc, MAC_PHYIF_CTRL_STATUS);
	}

	WRITE4(sc, DMA_CHi_STATUS(0), status);
	WRITE4(sc, MAC_INTR_STATUS, mac_status);
}

static bool
desc_paddr_is_valid(bool dma_32bit_mode, bus_addr_t desc_ring_paddr, uint64_t size)
{
	bool paddr_valid, paddr_range_valid;

	/*
	 * The descriptor address from the start to the end of the ring must
	 * not cross the 4GB boundary.
	 * See i.MX 8M Plus Applications Processor Reference Manual, Rev. 1, 06/2021
	 */
	paddr_valid = (!dma_32bit_mode) || (((uint32_t)(desc_ring_paddr >> 32)) == 0);
	paddr_range_valid =
	    ((((uint32_t)(desc_ring_paddr >> 32)) ^
	        ((uint32_t)((desc_ring_paddr + size) >> 32))) == 0);

	return (paddr_valid && paddr_range_valid);
}

/*
 * Set sc->tqs and sc->rqs
 * 1.4.312 MTL_TxQ0_Operation_Mode and 1.4.318 MTL_RxQ0_Operation_Mode
 * Queue = (TQS+1)*256 bytes.
 * Queue = (RQS+1)*256 bytes.
 *
 * Read value from the FDT and then fallback to 1.4.89 MAC_HW_Feature1
 * The S32G does not correctly program the HW Feature register for the
 * rx and tx fifo sizes. It has the correct value specified in the dtb.
 *
 */
static void
get_hw_features(struct dwceqos_softc *sc)
{
	int tx_fifo_sz, rx_fifo_sz;
	uint32_t hw_feature0;
	uint32_t hw_feature1;
	uint32_t hashtablesz;
#ifdef FDT
	phandle_t node;
	pcell_t dts_value[3];
	int len;

	node = ofw_bus_get_node(sc->dev);
	if ((len = OF_getproplen(node, "tx-fifo-depth")) > 0) {
		OF_getencprop(node, "tx-fifo-depth", dts_value, len);
		tx_fifo_sz = dts_value[0];
		sc->tqs = (tx_fifo_sz / 256) - 1;
		DEVPRINTF(sc->dev, "tx-fifo-size = %d tqs:0x%x\n",
		    tx_fifo_sz, sc->tqs);
	}
	if ((len = OF_getproplen(node, "rx-fifo-depth")) > 0) {
		OF_getencprop(node, "rx-fifo-depth", dts_value, len);
		rx_fifo_sz = dts_value[0];
		sc->rqs = (rx_fifo_sz / 256) - 1;
		DEVPRINTF(sc->dev, "rx-fifo-size = %d rqs:0x%x\n",
		    rx_fifo_sz, sc->rqs);
	}
#endif /* FDT */

	/* Get HW_FEATURE0 value for TX&RX CSUM */
	hw_feature0 = READ4(sc, MAC_HW_FEATURE0);

	 /* Get HW_FEATURE1 value for MTL TX/RX FIFO sizes */
	hw_feature1 = READ4(sc, MAC_HW_FEATURE1);

	if (sc->tqs == 0) {
		tx_fifo_sz = (hw_feature1 & TXFIFOSIZE_MASK) >> TXFIFOSIZE_SHIF;
		sc->tqs = (128 << tx_fifo_sz) / 256 - 1;
	}

	if (sc->rqs == 0) {
		rx_fifo_sz = (hw_feature1 & RXFIFOSIZE_MASK) >> RXFIFOSIZE_SHIF;
		sc->rqs = (128 << rx_fifo_sz) / 256 - 1;
	}

	hashtablesz = (hw_feature1 & HASHTBLSZ_MASK) >> HASHTBLSZ_SHFT;
	switch (hashtablesz) {
	case 0:
		sc->hash_regs = 0;
		break;
	case 1:
		sc->hash_regs = 2;
		sc->hash_shift = 2;
		break;
	case 2:
		sc->hash_regs = 4;
		sc->hash_shift = 1;
		break;
	case 3:
		sc->hash_regs = 8;
		sc->hash_shift = 0;
		break;
	}

	/* TSO, csum features are supoorted or not */
	if (hw_feature1 & TSOEN) {
		sc->tso_supported = 1;
	}
	if (hw_feature0 & TXCOESEL) {
		sc->tx_csum_supported = 1;
	}
	if (hw_feature0 & RXCOESEL) {
		sc->rx_csum_supported = 1;
	}

	DEVPRINTF(sc->dev,"Hash Table Width: "
	    "%d registers [0x%x]\n", sc->hash_regs, hashtablesz);
}

static int
setup_dma(struct dwceqos_softc *sc)
{
	struct mbuf *m;
	int error;
	int nidx;
	int idx;
	int pbl;
	uint32_t reg;
	uint32_t dma_skip;
	bus_addr_t lowaddr;
	bool dma_32bit_mode;
	uint8_t tx_desc_alloc_retry = 1, rx_desc_alloc_retry = 1;
	bus_dmamap_t txdesc_map_tmp = NULL, rxdesc_map_tmp = NULL;
	struct dwceqos_hwdesc *txdesc_ring_tmp = NULL, *rxdesc_ring_tmp = NULL;

	reg = READ4(sc, MAC_HW_FEATURE1);
	if (((reg & ADDR64_MASK) >> 14) == 0x00) {
		lowaddr = BUS_SPACE_MAXADDR_32BIT;
		dma_32bit_mode = true;
	} else {
		lowaddr = BUS_SPACE_MAXADDR;
		dma_32bit_mode = false;
	}

	/*
	 * Set up TX descriptor ring, descriptors, and dma maps.
	 */
	error = bus_dma_tag_create(
	    bus_get_dma_tag(sc->dev),    /* Parent tag. */
	    DWCEQOS_DESC_RING_ALIGN, 0,  /* alignment, boundary */
	    lowaddr,                     /* lowaddr */
	    BUS_SPACE_MAXADDR,           /* highaddr */
	    NULL, NULL,                  /* filter, filterarg */
	    TX_DESC_SIZE, 1,             /* maxsize, nsegments */
	    TX_DESC_SIZE,                /* maxsegsize */
	    0,                           /* flags */
	    NULL, NULL,                  /* lockfunc, lockarg */
	    &sc->txdesc_tag);
	if (error != 0) {
		device_printf(sc->dev,
		    "could not create TX ring DMA tag.\n");
		goto out;
	}

tx_desc_alloc:
	error = bus_dmamem_alloc(sc->txdesc_tag, (void**)&sc->txdesc_ring,
	    BUS_DMA_COHERENT | BUS_DMA_WAITOK | BUS_DMA_ZERO,
	    &sc->txdesc_map);
	if (error != 0) {
		device_printf(sc->dev,
		    "could not allocate TX descriptor ring.\n");
		goto out;
	}

	error = bus_dmamap_load(sc->txdesc_tag, sc->txdesc_map,
	    sc->txdesc_ring, TX_DESC_SIZE, dwceqos_get1paddr,
	    &sc->txdesc_ring_paddr, 0);
	if (error != 0) {
		device_printf(sc->dev,
		    "could not load TX descriptor ring map.\n");
		goto out;
	}

	DEVPRINTF(sc->dev,
	    "%s is enabled. TX desc ring phyical addresses 0x%lX to 0x%lX\n",
	    dma_32bit_mode? "32-Bit DMA Mode" : "64-Bit DMA Mode",
	    sc->txdesc_ring_paddr,
	    sc->txdesc_ring_paddr + TX_DESC_SIZE);

	if (!desc_paddr_is_valid(dma_32bit_mode, sc->txdesc_ring_paddr, TX_DESC_SIZE)) {
		if (tx_desc_alloc_retry == 0) {
			error = ENOMEM;
			goto out;
		}
		txdesc_map_tmp = sc->txdesc_map;
		txdesc_ring_tmp = sc->txdesc_ring;
		tx_desc_alloc_retry--;
		goto tx_desc_alloc;
	}

	for (idx = 0; idx < TX_DESC_COUNT; idx++) {
		nidx = next_txidx(idx);
		memset(&sc->txdesc_ring[idx], 0, sizeof(struct dwceqos_hwdesc));
	}

	error = bus_dma_tag_create(
	    bus_get_dma_tag(sc->dev),    /* Parent tag. */
	    1, 0,                        /* alignment, boundary */
	    lowaddr,                     /* lowaddr */
	    BUS_SPACE_MAXADDR,           /* highaddr */
	    NULL, NULL,                  /* filter, filterarg */
	    TX_DWC_MAX_SIZE, TX_MAX_DMA_SEGS, /* maxsize, nsegments */
	    TX_DWC_SEG_SIZE,                    /* maxsegsize */
	    0,                           /* flags */
	    NULL, NULL,                  /* lockfunc, lockarg */
	    &sc->txbuf_tag);
	if (error != 0) {
		device_printf(sc->dev,
		    "could not create TX ring DMA tag.\n");
		goto out;
	}

	for (idx = 0; idx < TX_MAP_BUFFER_LEN; idx++) {
		error = bus_dmamap_create(sc->txbuf_tag, BUS_DMA_COHERENT,
		    &sc->txbuf_map[idx].map);
		if (error != 0) {
			device_printf(sc->dev,
			    "could not create TX buffer DMA map.\n");
			goto out;
		}
		sc->txbuf_map[idx].last_desc = -1;
	}
	memset(sc->txdesc_ring, 0, TX_DESC_SIZE);
	/*
	 * Set up RX descriptor ring, descriptors, dma maps, and mbufs.
	 */
	error = bus_dma_tag_create(
	    bus_get_dma_tag(sc->dev),    /* Parent tag. */
	    DWCEQOS_DESC_RING_ALIGN, 0,  /* alignment, boundary */
	    lowaddr,                     /* lowaddr */
	    BUS_SPACE_MAXADDR,           /* highaddr */
	    NULL, NULL,                  /* filter, filterarg */
	    RX_DESC_SIZE, 1,             /* maxsize, nsegments */
	    RX_DESC_SIZE,                /* maxsegsize */
	    0,                           /* flags */
	    NULL, NULL,                  /* lockfunc, lockarg */
	    &sc->rxdesc_tag);
	if (error != 0) {
		device_printf(sc->dev,
		    "could not create RX ring DMA tag.\n");
		goto out;
	}

rx_desc_alloc:
	error = bus_dmamem_alloc(sc->rxdesc_tag, (void **)&sc->rxdesc_ring,
	    BUS_DMA_COHERENT | BUS_DMA_WAITOK | BUS_DMA_ZERO | BUS_DMA_NOCACHE,
	    &sc->rxdesc_map);
	if (error != 0) {
		device_printf(sc->dev,
		    "could not allocate RX descriptor ring.\n");
		goto out;
	}

	error = bus_dmamap_load(sc->rxdesc_tag, sc->rxdesc_map,
	    sc->rxdesc_ring, RX_DESC_SIZE, dwceqos_get1paddr,
	    &sc->rxdesc_ring_paddr, 0);
	if (error != 0) {
		device_printf(sc->dev,
		    "could not load RX descriptor ring map.\n");
		goto out;
	}

	DEVPRINTF(sc->dev,
	    "%s is enabled. RX desc ring phyical addresses 0x%lX to 0x%lX\n",
	    dma_32bit_mode? "32-Bit DMA Mode" : "64-Bit DMA Mode",
	    sc->rxdesc_ring_paddr,
	    sc->rxdesc_ring_paddr + RX_DESC_SIZE);

	if (!desc_paddr_is_valid(dma_32bit_mode, sc->rxdesc_ring_paddr, RX_DESC_SIZE)) {
		if (rx_desc_alloc_retry == 0) {
			error = ENOMEM;
			goto out;
		}
		rxdesc_map_tmp = sc->rxdesc_map;
		rxdesc_ring_tmp = sc->rxdesc_ring;
		rx_desc_alloc_retry--;
		goto rx_desc_alloc;
	}

	error = bus_dma_tag_create(
	    bus_get_dma_tag(sc->dev),    /* Parent tag. */
	    1, 0,                        /* alignment, boundary */
	    lowaddr,                     /* lowaddr */
	    BUS_SPACE_MAXADDR,           /* highaddr */
	    NULL, NULL,                  /* filter, filterarg */
	    PAGE_SIZE, 1,                 /* maxsize, nsegments */
	    PAGE_SIZE,                    /* maxsegsize */
	    0,                           /* flags */
	    NULL, NULL,                  /* lockfunc, lockarg */
	    &sc->rxbuf_tag);
	if (error != 0) {
		device_printf(sc->dev,
		    "could not create RX buf DMA tag.\n");
		goto out;
	}

	for (idx = 0; idx < RX_DESC_COUNT; idx++) {
		error = bus_dmamap_create(sc->rxbuf_tag, BUS_DMA_COHERENT,
		    &sc->rxbuf_map[idx].map);
		if (error != 0) {
			device_printf(sc->dev,
			    "could not create RX buffer DMA map.\n");
			goto out;
		}
		if ((m = dwceqos_alloc_mbufcl(sc)) == NULL) {
			device_printf(sc->dev, "Could not alloc mbuf\n");
			error = ENOMEM;
			goto out;
		}
		if ((error = dwceqos_setup_rxbuf(sc, idx, m)) != 0) {
			device_printf(sc->dev,
			    "could not create new RX buffer.\n");
			goto out;
		}
	}

	get_hw_features(sc);

	/* Initialize the queue */
	/* Pause time */
	WRITE4(sc, MAC_Qi_TX_FLOW_CTRL(0), (PT_SHIFT(256) & PT_MASK) | TFE);
	WRITE4(sc, MAC_RX_FLOW_CTRL, RFE);

	/* Enable receive queue */
	WRITE4(sc, MAC_RXQ_CTRL0, 2 & RXQ0EN_MASK);

	/* Initialize MTL */
	WRITE4(sc, MTL_OPERATION_MODE, CNTCLR);
	WRITE4(sc, MTL_TXQi_OPERATION_MODE(0),
	    (TQS(sc->tqs) & TQS_MASK) | TXQEN(TX_EN) | TSF);
	WRITE4(sc, MTL_TXQi_QUANTUM_WEIGHT(0), 0x10);
	WRITE4(sc, MTL_RXQi_OPERATION_MODE(0),
	    (RQS(sc->rqs) & RQS_MASK) | RSF | FEP | EHFC);

	/*
	 * Cache-align dma descriptors.
	 * Set Descriptor Skip Length to 0 since mbufs is in different
	 * container and memory is contiguous
	 */
	dma_skip = 0;
	WRITE4(sc, DMA_CHi_CTRL(0), (DSL_SHIFT(dma_skip) & DSL_MASK) | PBLX8);
	/* Setup DMA descriptor ring */
	WRITE4(sc, DMA_CHi_TXDESC_RING_LEN(0), g_tx_desc_count - 1);
	WRITE4(sc, DMA_CHi_RXDESC_RING_LEN(0), g_rx_desc_count - 1);
	WRITE4(sc, DMA_CHi_RXDESC_LIST_HADDR(0), (uint32_t)(sc->rxdesc_ring_paddr >> 32));
	WRITE4(sc, DMA_CHi_RXDESC_LIST_ADDR(0), (uint32_t)sc->rxdesc_ring_paddr);
	WRITE4(sc, DMA_CHi_TXDESC_LIST_HADDR(0), (uint32_t)(sc->txdesc_ring_paddr >> 32));
	WRITE4(sc, DMA_CHi_TXDESC_LIST_ADDR(0), (uint32_t)sc->txdesc_ring_paddr);

	/* take the DMA out of SUSPEND mode: see "GMAC Subsystem RM" Rev.2, 03/2021 */
	wmb();
	WRITE4(sc, DMA_CHi_RXDESC_TAIL_PTR(0),
	    (uint32_t)(sc->rxdesc_ring_paddr + RX_DESC_SIZE));

	pbl = sc->tqs + 1;
	if (pbl > 32) {
		pbl = 32;
	}
	/* Set transmit programmable burst length and OSF if enabled */
	reg = (TXPBL_MASK & TXPBL(pbl));
	if (g_enable_osf) {
		reg |= OSF;
	}
	WRITE4(sc, DMA_CHi_TX_CTRL(0), reg);

	/* Set receive programmable burst length */
	WRITE4(sc, DMA_CHi_RX_CTRL(0),
	    (RXPBL_MASK & RXPBL(8)) | (RBSZ_MASK & RBSZ(RX_BUF_SIZE)));

	/* Enable Enhanced Address Mode and set AXI Burst Length */
	reg = EAME | BLEN16 | BLEN8 | BLEN4;
	WRITE4(sc, DMA_SYSBUS_MODE, reg);

	/* Start DMA Rx */
	reg = READ4(sc, DMA_CHi_RX_CTRL(0));
	WRITE4(sc, DMA_CHi_RX_CTRL(0), reg | SR);

	/* Start DMA Tx */
	reg = READ4(sc, DMA_CHi_TX_CTRL(0));
	WRITE4(sc, DMA_CHi_TX_CTRL(0), reg | ST);

	/* Clear DMA intr status */
	WRITE4(sc, DMA_CHi_STATUS(0), 0xFFFF);

	/* Initiate the index related to DMA buffers after DMA RX/TX start */
	sc->tx_idx_head = 0;
	sc->tx_idx_tail = 0;
	sc->txbuf_idx_head = 0;
	sc->txbuf_idx_tail = 0;

out:
	if (txdesc_map_tmp != NULL) {
		bus_dmamap_unload(sc->txdesc_tag, txdesc_map_tmp);
		bus_dmamem_free(sc->txdesc_tag, txdesc_ring_tmp, txdesc_map_tmp);
	}
	if (rxdesc_map_tmp != NULL) {
		bus_dmamap_unload(sc->rxdesc_tag, rxdesc_map_tmp);
		bus_dmamem_free(sc->rxdesc_tag, rxdesc_ring_tmp, rxdesc_map_tmp);
	}
	if (error != 0)
		return (ENXIO);
	return (0);
}

static int
dwceqos_get_hwaddr(struct dwceqos_softc *sc, uint8_t *hwaddr)
{
	uint32_t hi, lo, rnd;
#ifdef FDT
	phandle_t node;

	node = ofw_bus_get_node(sc->dev);
	if (OF_getprop(node, "mac-address", hwaddr,
	    ETHER_ADDR_LEN) != -1 ||
	    OF_getprop(node, "local-mac-address", hwaddr,
	    ETHER_ADDR_LEN) != -1 ||
	    OF_getprop(node, "address", hwaddr, ETHER_ADDR_LEN) != -1) {
		return (0);
	}
	device_printf(sc->dev, "No Ethernet address found in fdt!\n");
#endif /* FDT */
	/*
	 * Try to recover a MAC address from the running hardware.
	 * If MAC registers are not set, all-Fs will appear there. Otherwise
	 * assume the bootloader did the right thing and just use it.
	 *
	 * Otherwise, set the address to a convenient locally assigned address,
	 * 'bsd' + random 24 low-order bits.  'b' is 0x62, which has the locally
	 * assigned bit set, and the broadcast/multicast bit clear.
	 */
	lo = READ4(sc, MAC_ADDRi_LOW(0));
	hi = READ4(sc, MAC_ADDRi_HIGH(0)) & ADDR0_HIGH_ADDRHI_MASK;

	if (((lo != 0) && (hi !=0))  &&
	    ((lo != 0xffffffff) || (hi != ADDR0_HIGH_ADDRHI_MASK))) {
		hwaddr[0] = (lo >>  0) & 0xff;
		hwaddr[1] = (lo >>  8) & 0xff;
		hwaddr[2] = (lo >> 16) & 0xff;
		hwaddr[3] = (lo >> 24) & 0xff;
		hwaddr[4] = (hi >>  0) & 0xff;
		hwaddr[5] = (hi >>  8) & 0xff;
	} else {
		rnd = arc4random() & 0x00ffffff;
		hwaddr[0] = 'b';
		hwaddr[1] = 's';
		hwaddr[2] = 'd';
		hwaddr[3] = rnd >> 16;
		hwaddr[4] = rnd >>  8;
		hwaddr[5] = rnd >>  0;

		device_printf(sc->dev,
		    "MAC Addr forced: HW has: hi:0x%04x lo:0x%08x\n",
		    hi, lo);
	}
	return (0);
}

static int
dwceqos_reset(device_t dev)
{
	int  cnt;
	struct dwceqos_softc *sc;
	uint32_t val;

	sc = device_get_softc(dev);
	/* Reset the chip */
	val = READ4(sc, DMA_MODE);
	WRITE4(sc, DMA_MODE, val | SWR);

	/* include RMII reset patch, HW-26684 */
	if ((sc->device_type == DEVICE_TYPE_IMX) &&
	    (sc->phy_mode == MII_CONTYPE_RMII)) {
		DEVPRINTF(dev, "Reset for RMII\n");
		DELAY(200);
		WRITE4(sc, MAC_CFG, RMII_RESET_SPEED);
	}

	/* Wait for it 0.5s to complete */
	cnt = 500;
	while (--cnt) {
		if ((READ4(sc, DMA_MODE) & SWR) == 0) {
			 break;
		}
		DELAY_MSEC(1);
	}

	if (cnt <= 0) {
		 device_printf(sc->dev, "Chip will not come out of reset\n");
		 return ETIMEDOUT;
	}

	return (0);
}

static int
dwceqos_fixed_media_change(struct ifnet * ifp)
{
	/* Can't change media in fixed-link mode. */
	return 0;
}

static void
dwceqos_fixed_media_status(struct ifnet * ifp, struct ifmediareq *ifmr)
{
	struct dwceqos_softc *sc;

	sc = if_getsoftc(ifp);

	ifmr->ifm_status = IFM_AVALID | IFM_ACTIVE;
	ifmr->ifm_active = sc->fixed_ifmedia.ifm_cur->ifm_media;
}

/* init media info for fixed link type phy. */
static int
dwceqos_init_media_fixed_link(struct dwceqos_softc *sc)
{
	struct ifmedia  *ifm = NULL;
	int              media;

	if (sc->fixed_link == 0) {
		return 0;
	}

	ifm = &sc->fixed_ifmedia;

	ifmedia_init(ifm, IFM_IMASK, dwceqos_fixed_media_change,
	    dwceqos_fixed_media_status);

	media = IFM_ETHER;

	if (sc->media_rate == 0) {
		/* 1000baseT as default. */
		sc->media_rate = 1000;
	}

	if (sc->duplex == 1) {
		media |= IFM_FDX;
	}

	switch (sc->media_rate) {
	case 10:
		media |= IFM_10_T;
		break;
	case 100:
		media |= IFM_100_TX;
		break;
	case 1000:
		media |= IFM_1000_T;
		break;
	default:
		/* should never happen */
		device_printf(sc->dev, "unknown media rate: 0x%X, duplex = %d.\n",
		    sc->media_rate, sc->duplex);
		return (ENXIO);
	}

	ifmedia_add(ifm, media, 0, NULL);
	ifmedia_set(ifm, media);

	return 0;
}

static int
dwceqos_detach(device_t dev)
{
	struct dwceqos_softc *sc;
	bus_dmamap_t map;
	int idx;

	sc = device_get_softc(dev);

	dwceqos_safety_feat_config(sc, 0U, ETH_BUS_CLK);
	if (sc->is_attached) {
		DWCEQOS_LOCK(sc);
		sc->is_detaching = true;
		dwceqos_stop_locked(sc);
		DWCEQOS_UNLOCK(sc);
		callout_drain(&sc->dwceqos_callout);
		ether_ifdetach(sc->ifp);
	}

	dwceqos_ptp_stop(sc);

	if (sc->tq) {
		taskqueue_drain_all(sc->tq);
		mtx_lock(&sc->tx_mtx);
		dwceqos_txfinish_locked(sc);
		mtx_unlock(&sc->tx_mtx);

		taskqueue_free(sc->tq);
		sc->tq = NULL;
	}

	if (sc->br) {
		buf_ring_free(sc->br, M_DEVBUF);
		sc->br = NULL;
	}

	/* Detach the miibus */
	if (sc->miibus) {
		device_delete_child(dev, sc->miibus);
	}
	/* Detach MDIO child driver if it is the parent */
	if ((sc->mdio_dev) && (sc->is_mii_bus_server)) {
		device_delete_child(dev, sc->mdio_dev);
	}

	if (sc->fixed_link != 0) {
		ifmedia_removeall(&sc->fixed_ifmedia);
	}

	bus_generic_detach(dev);

	if (sc->ifp != NULL) {
		if_free(sc->ifp);
	}

	/* Clean up RX DMA resources and free mbufs. */
	for (idx = 0; idx < RX_DESC_COUNT; ++idx) {
		if ((map = sc->rxbuf_map[idx].map) != NULL) {
			bus_dmamap_unload(sc->rxbuf_tag, map);
			bus_dmamap_destroy(sc->rxbuf_tag, map);
			m_freem(sc->rxbuf_map[idx].mbuf);
		}
	}
	if (sc->rxbuf_tag != NULL) {
		bus_dma_tag_destroy(sc->rxbuf_tag);
	}
	if (sc->rxdesc_map != NULL) {
		bus_dmamap_unload(sc->rxdesc_tag, sc->rxdesc_map);
		bus_dmamem_free(sc->rxdesc_tag, sc->rxdesc_ring,
			sc->rxdesc_map);
	}
	if (sc->rxdesc_tag != NULL) {
		bus_dma_tag_destroy(sc->rxdesc_tag);
	}

	/* Clean up TX DMA resources. */
	for (idx = 0; idx < TX_MAP_BUFFER_LEN; ++idx) {
		if ((map = sc->txbuf_map[idx].map) != NULL) {
			/* TX maps are already unloaded. */
			bus_dmamap_destroy(sc->txbuf_tag, map);
		}
	}
	if (sc->txbuf_tag != NULL) {
		bus_dma_tag_destroy(sc->txbuf_tag);
	}
	if (sc->txdesc_map != NULL) {
		bus_dmamap_unload(sc->txdesc_tag, sc->txdesc_map);
		bus_dmamem_free(sc->txdesc_tag, sc->txdesc_ring,
			sc->txdesc_map);
	}
	if (sc->txdesc_tag != NULL)
		bus_dma_tag_destroy(sc->txdesc_tag);

	DWCEQOS_BUS_RELEASE_RESOURCES(dev);

	mtx_destroy(&sc->tx_mtx);
	mtx_destroy(&sc->mtx);
	return (0);
}

static void
dwceqos_set_pinctrl(device_t dev)
{
	phandle_t node;

	int index = -1;

	node = ofw_bus_get_node(dev);
	if (node == -1) {
		device_printf(dev, "Can't find ofw bus node\n");
		return;
	}
	OF_getencprop(node, "index", &index, sizeof(int));
	device_printf(dev, "Eth index %d\n", index);
	dwceqos_gpio_rest_by_index(index);
	dwceqos_set_pinctrl_by_index(index);
}


static int
dwceqos_attach(device_t dev)
{
	uint8_t macaddr[ETHER_ADDR_LEN];
	struct dwceqos_softc *sc;
	struct ifnet *ifp;
	int mii_flags;
	int error;
	uint32_t reg;
	char td_name[32];
	char td_name_rx[32];
	char mtx_name[32];

	KASSERT((TX_MAP_BUFFER_LEN <= TX_DESC_COUNT),
	    ("%s: TX_MAP_BUFFER_LEN > TX_DESC_COUNT!", __func__));
	sc = device_get_softc(dev);
	sc->dev = dev;
	sc->rx_idx = 0;
	sc->txcount = 0;

	snprintf(td_name, sizeof(td_name), "%s Tx", device_get_nameunit(dev));
	snprintf(td_name_rx, sizeof(td_name_rx), "%s Rx", device_get_nameunit(dev));
	mtx_init(&sc->tx_mtx, td_name, NULL, MTX_DEF);
	mtx_init(&sc->mtx, device_get_nameunit(dev), MTX_NETWORK_LOCK, MTX_DEF);

	DWCEQOS_SET_DEVICE_TYPE(dev);

	sc->mii_clk = GMAC_MII_CLK_250_300M_DIV124;

	sc->is_attached = false;

	if (DWCEQOS_GET_PHYINFO(dev) != 0) {
		error = ENXIO;
		goto fail;
	}

	error = DWCEQOS_BUS_ALLOC_RESOURCES(dev);
	if (error != 0) {
		device_printf(dev, "Bus allocation Failed\n");
		error = ENXIO;
		goto fail;
	}

	snprintf(mtx_name, sizeof(mtx_name), "%s HW R/W", device_get_nameunit(dev));
	dwceqos_set_pinctrl(dev);
	reg = READ4(sc, 0);

	/* Read MAC before reset */
	if (dwceqos_get_hwaddr(sc, macaddr)) {
		device_printf(sc->dev, "can't get mac\n");
		error = ENXIO;
		goto fail;
	}
	sc->vco = DWCEQOS_GET_CLK_FREQ(dev, DWCEQOS_MAC_CLK);

	// if (dwceqos_reset(dev) != 0) {
	// 	device_printf(dev, "Can't reset the dwceqos MAC\n");
	// 	dump_mac_regs(dev);
	// 	error = ENXIO;
	// 	goto fail;
	// }

	// /* CRC */
	// WRITE4(sc, MAC_CFG, ACS | CST);

	// /* Clear interrupts, make sure there is no interrupt */
	// WRITE4(sc, DMA_CHi_INTR_EN(0), 0);
	// WRITE4(sc, MAC_INTR_ENABLE, 0);

	// sc->br = buf_ring_alloc(4096, M_DEVBUF, M_NOWAIT, &sc->tx_mtx);
	// if (sc->br == NULL) {
	// 	device_printf(dev, "buf_ring_alloc failed");
	// 	error = ENOMEM;
	// 	goto fail;
	// }

	// TASK_INIT(&sc->tx, 0, dwceqos_tq_tx, sc);
	// sc->tq = taskqueue_create(td_name, M_NOWAIT, taskqueue_thread_enqueue,
	// 	&sc->tq);
	// if (sc->tq == NULL) {
	// 	device_printf(dev, "taskqueue_create failed");
	// 	error = ENOMEM;
	// 	goto fail;
	// }
	// taskqueue_start_threads(&sc->tq, 1, PI_NET, td_name);

	// TASK_INIT(&sc->rx, 0, dwceqos_rq_rx, sc);
	// sc->rq = taskqueue_create(td_name_rx, M_NOWAIT, taskqueue_thread_enqueue,
	// 	&sc->rq);
	// if (sc->rq == NULL) {
	// 	device_printf(dev, "taskqueue_create failed");
	// 	error = ENOMEM;
	// 	goto fail;
	// }
	// taskqueue_start_threads(&sc->rq, 1, PI_NET, td_name_rx);

	// if (setup_dma(sc)) {
	// 	error = ENXIO;
	// 	goto fail;
	// }

	// /* counters setup */
	// WRITE4(sc, MMC_CONTROL, CNTRST | RSTONRD);
	// WRITE4(sc, MMC_RX_INTR_MASK, RXGOCTIM | RXBCGPIM | RXMCGPIM);

	// callout_init_mtx(&sc->dwceqos_callout, &sc->mtx, 0);

	// /* Setup interrupt handler. */
	// error = DWCEQOS_SETUP_INTR(sc->dev);
	// if (error != 0) {
	// 	device_printf(dev, "could not setup interrupt handler.\n");
	// 	goto fail;
	// }

	/* Set up the ethernet interface. */
	ifp = if_alloc(IFT_ETHER);
	sc->ifp = ifp;
	if_setsoftc(ifp,sc);
	if_initname(ifp, device_get_name(dev), device_get_unit(dev));
	if_setflags(ifp, IFF_BROADCAST | IFF_SIMPLEX | IFF_MULTICAST);

	if (sc->fixed_link == 0) {
		mii_flags = MIIF_NOISOLATE | MIIF_FORCEANEG;

		switch (sc->phy_mode) {
		case MII_CONTYPE_RGMII_ID:
			mii_flags |= MIIF_RX_DELAY | MIIF_TX_DELAY;
			break;
		case MII_CONTYPE_RGMII_RXID:
			mii_flags |= MIIF_RX_DELAY;
			break;
		case MII_CONTYPE_RGMII_TXID:
			mii_flags |= MIIF_TX_DELAY;
			break;
		default:
			break;
		}

		error = mii_attach(dev, &sc->miibus, ifp, dwceqos_media_change,
		    dwceqos_media_status, BMSR_DEFCAPMASK, sc->phynum,
		    MII_OFFSET_ANY, mii_flags);
		if (error != 0) {
			device_printf(dev, "PHY attach failed\n");
			error = ENXIO;
			goto fail;
		}
		sc->mii_softc = device_get_softc(sc->miibus);
	} else {
		/* Init media type for fixed link phy. */
		if (dwceqos_init_media_fixed_link(sc) != 0) {
			device_printf(dev, "dwceqos: init media fixed link failure \n");
			error = ENXIO;
			goto fail;
		}
		sc->mii_softc = NULL;
	}

	if (dwceqos_reset(dev) != 0) {
		device_printf(dev, "Can't reset the dwceqos MAC\n");
		dump_mac_regs(dev);
		error = ENXIO;
		goto fail;
	}

	/* CRC */
	WRITE4(sc, MAC_CFG, ACS | CST);

	/* Clear interrupts, make sure there is no interrupt */
	WRITE4(sc, DMA_CHi_INTR_EN(0), 0);
	WRITE4(sc, MAC_INTR_ENABLE, 0);

	sc->br = buf_ring_alloc(4096, M_DEVBUF, M_NOWAIT, &sc->tx_mtx);
	if (sc->br == NULL) {
		device_printf(dev, "buf_ring_alloc failed");
		error = ENOMEM;
		goto fail;
	}

	TASK_INIT(&sc->tx, 0, dwceqos_tq_tx, sc);
	sc->tq = taskqueue_create(td_name, M_NOWAIT, taskqueue_thread_enqueue,
		&sc->tq);
	if (sc->tq == NULL) {
		device_printf(dev, "taskqueue_create failed");
		error = ENOMEM;
		goto fail;
	}
	taskqueue_start_threads(&sc->tq, 1, PI_NET, td_name);

	TASK_INIT(&sc->rx, 0, dwceqos_rq_rx, sc);
	sc->rq = taskqueue_create(td_name_rx, M_NOWAIT, taskqueue_thread_enqueue,
		&sc->rq);
	if (sc->rq == NULL) {
		device_printf(dev, "taskqueue_create failed");
		error = ENOMEM;
		goto fail;
	}
	taskqueue_start_threads(&sc->rq, 1, PI_NET, td_name_rx);

	if (setup_dma(sc)) {
		error = ENXIO;
		goto fail;
	}

	/* counters setup */
	WRITE4(sc, MMC_CONTROL, CNTRST | RSTONRD);
	WRITE4(sc, MMC_RX_INTR_MASK, RXGOCTIM | RXBCGPIM | RXMCGPIM);

	callout_init_mtx(&sc->dwceqos_callout, &sc->mtx, 0);

	/* Setup interrupt handler. */
	error = DWCEQOS_SETUP_INTR(sc->dev);
	if (error != 0) {
		device_printf(dev, "could not setup interrupt handler.\n");
		goto fail;
	}

	dwceqos_safety_feat_config(sc, 1U, ETH_BUS_CLK);

	if_setcapabilitiesbit(ifp, IFCAP_VLAN_MTU, 0);
	if (sc->tso_supported == 1) {
		if_setcapabilitiesbit(ifp, IFCAP_TSO, 0);
	}
	if (sc->tx_csum_supported == 1) {
		if_setcapabilitiesbit(ifp, IFCAP_TXCSUM | IFCAP_TXCSUM_IPV6, 0);
	}
	if (sc->rx_csum_supported == 1) {
		if_setcapabilitiesbit(ifp, IFCAP_RXCSUM | IFCAP_RXCSUM_IPV6, 0);
	}
	if_setcapenable(ifp, IFCAP_VLAN_MTU);
	if_settransmitfn(ifp, dwceqos_transmit);
	if_setqflushfn(ifp, dwceqos_qflush);
	if_setioctlfn(ifp, dwceqos_ioctl);
	if_setinitfn(ifp, dwceqos_init);
	if_setsendqlen(ifp, TX_DESC_COUNT - 1);
	if_setsendqready(ifp);
	if_setifheaderlen (ifp, sizeof(struct ether_vlan_header));

	if_sethwtsomax(ifp, TX_DWC_SEG_SIZE - (ETHER_HDR_LEN + ETHER_VLAN_ENCAP_LEN));
	if_sethwtsomaxsegsize(ifp, PAGE_SIZE);
	if_sethwtsomaxsegcount(ifp, TX_MAX_DMA_SEGS);

	/* All ready to run, attach the ethernet interface. */
	ether_ifattach(ifp, macaddr);

	error = dwceqos_ptp_start(sc);
	if (error != EOK) {
		device_printf(dev, "%s: PTP initialization failed\n", __func__);
	}

	if (debug_reg_dump != 0) {
		if (debug_reg_dump >= DBG_LVL5) {
			DWCEQOS_DUMP_PHY_REGS(dev);
		}
		dump_mac_regs(dev);
	}

	sc->is_attached = true;

fail:
	if (error != 0) {
		device_printf(dev, "failed to attach, error:%d\n",error);
		dwceqos_detach(dev);
	}
	return error;
}

static int
dwceqos_shutdown(device_t dev)
{
	struct dwceqos_softc *sc;

	sc = device_get_softc(dev);
	dwceqos_safety_feat_config(sc, 0U, ETH_BUS_CLK);
	/* Reset the chip */
	WRITE4(sc, DMA_MODE, SWR);
	return 0;
}

static void
dwceqos_miibus_statchg(device_t dev)
{
	struct dwceqos_softc *sc;
	struct mii_data *mii;
	uint32_t reg;

	/*
	 * Called by the MII bus driver when the PHY establishes
	 * link to set the MAC interface registers.
	 */

	sc = device_get_softc(dev);

	DWCEQOS_ASSERT_LOCKED(sc);

	mii = sc->mii_softc;

	if (mii->mii_media_status & IFM_ACTIVE) {
		sc->link_is_up = true;
	}
	else {
		sc->link_is_up = false;
	}

	reg = READ4(sc, MAC_CFG);

	switch (IFM_SUBTYPE(mii->mii_media_active)) {
	case IFM_1000_T:
	case IFM_1000_SX:
		reg &= ~(FES | PS);
		break;
	case IFM_100_TX:
		reg |= (FES | PS);
		break;
	case IFM_10_T:
		reg &= ~(FES);
		reg |= (PS);
		break;
	case IFM_NONE:
		sc->link_is_up = false;
		DEVPRINTF(sc->dev,
		    "IFM_NONE: link down: MAC Config_0x%x\n", reg);
		return;
	default:
		sc->link_is_up = false;
		device_printf(dev, "Unsupported media %u\n",
			IFM_SUBTYPE(mii->mii_media_active));
		return;
	}

	if ((IFM_OPTIONS(mii->mii_media_active) & IFM_FDX) != 0) {
		reg |= (DM);
	} else {
		reg &= ~(DM);
	}
	WRITE4(sc, MAC_CFG, reg);
	if ((IFM_OPTIONS(mii->mii_media_active) & IFM_ETH_TXPAUSE) != 0)
	{
		dwceqos_set_tx_control(sc, 1);
	}
	else {
		dwceqos_set_tx_control(sc, 0);
	}
	if ((IFM_OPTIONS(mii->mii_media_active) & IFM_ETH_RXPAUSE) != 0)
	{
		dwceqos_set_rx_control(sc, 1);
	}
	else {
		dwceqos_set_rx_control(sc, 0);
	}

	WRITE4(sc, MAC_CFG, reg);
	if (!sc->mac_rgmii_txclk_supports_auto_adj) {
		switch (IFM_SUBTYPE(mii->mii_media_active)) {
			case IFM_100_TX:
				DWCEQOS_SET_CLK_FREQ(dev, DWCEQOS_MAC_CLK,
				    TX_SPEED100_CLK);
				break;
			case IFM_10_T:
				DWCEQOS_SET_CLK_FREQ(dev, DWCEQOS_MAC_CLK,
				    TX_SPEED10_CLK);
				break;
			default:
				DWCEQOS_SET_CLK_FREQ(dev, DWCEQOS_MAC_CLK,
				    TX_SPEED1000_CLK);
		}
	}

	DEVPRINTF(sc->dev,
	    "media_active flags: 0x%x\n", mii->mii_media_active);
}

static device_method_t dwceqos_methods[] = {
	DEVMETHOD(device_attach,	dwceqos_attach),
	DEVMETHOD(device_detach,	dwceqos_detach),
	DEVMETHOD(device_shutdown,	dwceqos_shutdown),

	/* MII Interface */
	DEVMETHOD(miibus_statchg,	dwceqos_miibus_statchg),

#ifdef DWCEQOS_PTP_SUPPORT
	DEVMETHOD(ptp_read_time,	dwceqos_ptp_get_time),
	DEVMETHOD(ptp_write_time,	dwceqos_ptp_set_time),
	DEVMETHOD(ptp_write_comp,	dwceqos_ptp_set_comp),
#endif /* DWCEQOS_PTP_SUPPORT */

	DEVMETHOD_END
};

driver_t dwceqos_driver = {
	"dwceqos",
	dwceqos_methods,
	sizeof(struct dwceqos_softc),
};

MODULE_VERSION(dwceqos, 1);
DRIVER_MODULE(miibus, dwceqos, miibus_driver, miibus_devclass, NULL, NULL);

MODULE_DEPEND(dwceqos, ether, 1, 1, 1);
MODULE_DEPEND(dwceqos, miibus, 1, 1, 1);

struct _iosock_module_version iosock_module_version = IOSOCK_MODULE_VER_SYM_INIT;

static void
dwceqos_sysinit(void *arg)
{
	mtx_init(&g_harvest_stats_mtx, "dwceqos_harvest_stats_mtx",
	    MTX_NETWORK_LOCK, MTX_DEF | MTX_RECURSE);
}
SYSINIT(dwceqos_sysinit, SI_SUB_DRIVERS, SI_ORDER_FIRST, dwceqos_sysinit, NULL);

static void
dwceqos_sysuninit(void *arg)
{
	mtx_destroy(&g_harvest_stats_mtx);
}
SYSUNINIT(dwceqos_sysuninit, SI_SUB_DRIVERS, SI_ORDER_ANY, dwceqos_sysuninit, NULL);

