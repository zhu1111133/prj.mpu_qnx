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
#ifndef DWCEQOS_PCI_SUPPORT
#include <qnx/qnx_smmu.h>
#endif /* !DWCEQOS_PCI_SUPPORT */

#include "dwceqos.h"
#include "dwceqos_ptp.h"
#ifdef FDT
#include "imx_ccm.h"
#endif /* FDT */

#include "miibus_if.h"

#include <netinet/udp.h>
#include <netinet/in.h>
#include <netinet/ip.h>

#include <assert.h>
#define static_assert _Static_assert

#include <sys/sysctl.h>

#define	MAC_RESET_TIMEOUT			100
#define	WATCHDOG_TIMEOUT_SECS			15
#define DWCEQOS_DEFAULT_TX_REAP_INTERVAL	8

int drvr_ver = IOSOCK_VERSION_CUR;
SYSCTL_INT(_qnx_driver, OID_AUTO, dwceqos, CTLFLAG_RD, &drvr_ver, 0, "Version");

int32_t debug_ptp = 0;
int32_t debug_reg_dump = 0;
int g_tx_reap_interval = DWCEQOS_DEFAULT_TX_REAP_INTERVAL;
static struct mtx g_harvest_stats_mtx;
struct dwceqos_mmc_counters mmc_counters;
int g_disable_iolevel_check;

#ifdef INVARIANTS
int32_t debug = DBG_INIT;
#else
int32_t debug = DBG_OFF;
#endif
static SYSCTL_NODE(_hw, OID_AUTO, dwceqos, CTLFLAG_RD | CTLFLAG_MPSAFE, 0, "dwceqos driver parameters");
SYSCTL_INT(_hw_dwceqos, OID_AUTO, debug, CTLFLAG_RWTUN, &debug, 0, "Driver debug verbosity");
SYSCTL_INT(_hw_dwceqos, OID_AUTO, debug_ptp, CTLFLAG_RWTUN, &debug_ptp, 0, "Enable PTP debug");
SYSCTL_INT(_hw_dwceqos, OID_AUTO, debug_reg_dump, CTLFLAG_RWTUN, &debug_reg_dump, 0, "Enable PHY/MAC register dumps");
SYSCTL_INT(_hw_dwceqos, OID_AUTO, tx_reap_interval, CTLFLAG_RWTUN, &g_tx_reap_interval, 0, "Tx packet reap interval");
SYSCTL_INT(_hw_dwceqos, OID_AUTO, disable_iolevel_check, CTLFLAG_RDTUN, &g_disable_iolevel_check, 0, "Applies to S32G3");

static void dump_mac_regs(device_t dev)
{
	struct dwceqos_softc *sc;
	uint32_t               reg;

	sc = device_get_softc(dev);

	device_printf(sc->dev, "   - MAC  Registers -\n");

	reg = READ4(sc, MAC_CFG);
	device_printf(sc->dev, "          cfg: 0x%4x read: 0x%8x\n", MAC_CFG, reg);
	reg = READ4(sc, MAC_PACKET_FILTER);
	device_printf(sc->dev, "packet_filter: 0x%4x read: 0x%8x\n", MAC_PACKET_FILTER, reg);
	reg = READ4(sc, MAC_RXQ_CTRL0);
	device_printf(sc->dev, "    rxq_ctrl0: 0x%4x read: 0x%8x\n", MAC_RXQ_CTRL0, reg);
	reg = READ4(sc, MAC_INTR_ENABLE);
	device_printf(sc->dev, "  intr_enable: 0x%4x read: 0x%8x\n", MAC_INTR_ENABLE, reg);
	reg = READ4(sc, MAC_INTR_STATUS);
	device_printf(sc->dev, "  intr_status: 0x%4x read: 0x%8x\n", MAC_INTR_STATUS, reg);
	reg = READ4(sc, DMA_CHi_INTR_EN(0));
	device_printf(sc->dev, " --->  offset: 0x%4x read: 0x%8x\n", DMA_CHi_INTR_EN(0), reg);
	reg = READ4(sc, DMA_CHi_STATUS(0));
	device_printf(sc->dev, " --->  offset: 0x%4x read: 0x%8x\n", DMA_CHi_STATUS(0), reg);
	reg = READ4(sc, MAC_RX_TX_STATUS);
	device_printf(sc->dev, " --->  offset: 0x%4x read: 0x%8x\n", MAC_RX_TX_STATUS, reg);
	reg = READ4(sc,  MAC_PMT_CTRL_STATUS);
	device_printf(sc->dev, " --->  offset: 0x%4x read: 0x%8x\n", MAC_PMT_CTRL_STATUS, reg);
	reg = READ4(sc, MAC_LPI_CTRL_STATUS);
	device_printf(sc->dev, " --->  offset: 0x%4x read: 0x%8x\n", MAC_LPI_CTRL_STATUS, reg);
	reg = READ4(sc, MAC_PHYIF_CTRL_STATUS);
	device_printf(sc->dev, " --->  offset: 0x%4x read: 0x%8x\n", MAC_PHYIF_CTRL_STATUS, reg);
	reg = READ4(sc, MAC_VERSION);
	device_printf(sc->dev, " --->  offset: 0x%4x read: 0x%8x\n", MAC_VERSION, reg);
	reg = READ4(sc, MAC_HW_FEATURE0);
	device_printf(sc->dev, " --->  offset: 0x%4x read: 0x%8x\n", MAC_HW_FEATURE0, reg);
	reg = READ4(sc, MAC_HW_FEATURE1);
	device_printf(sc->dev, " --->  offset: 0x%4x read: 0x%8x\n", MAC_HW_FEATURE1, reg);
	reg = READ4(sc, MAC_HW_FEATURE2);
	device_printf(sc->dev, " --->  offset: 0x%4x read: 0x%8x\n", MAC_HW_FEATURE2, reg);
	reg = READ4(sc, MAC_HW_FEATURE3);
	device_printf(sc->dev, " --->  offset: 0x%4x read: 0x%8x\n", MAC_HW_FEATURE3, reg);
	reg = READ4(sc, MAC_ADDR0_LOW);
	device_printf(sc->dev, " --->  offset: 0x%4x read: 0x%8x\n", MAC_ADDR0_LOW, reg);
	reg = READ4(sc, MAC_ADDR0_HIGH);
	device_printf(sc->dev, " --->  offset: 0x%4x read: 0x%8x\n", MAC_ADDR0_HIGH, reg);
	reg = READ4(sc, MMC_CONTROL);
	device_printf(sc->dev, "  mmc_control: 0x%4x read: 0x%8x\n", MMC_CONTROL, reg);
	reg = READ4(sc, MMC_RX_INTR_MASK);
	device_printf(sc->dev, " rx_intr_mask: 0x%4x read: 0x%8x\n", MMC_RX_INTR_MASK, reg);
	reg = READ4(sc, MAC_PPS_CONTROL);
	device_printf(sc->dev, " --->  offset: 0x%4x read: 0x%8x\n", MAC_PPS_CONTROL, reg);
	reg = READ4(sc, MAC_TIMESTAMP_CTRL);
	device_printf(sc->dev, " --->  offset: 0x%4x read: 0x%8x\n", MAC_TIMESTAMP_CTRL, reg);
}

/*
 * The hardware imposes alignment restrictions on various objects involved in
 * DMA transfers.  These values are expressed in bytes (not bits).
 */
#define	DWCEQOS_DESC_RING_ALIGN	2048

static void dwceqos_txfinish_locked(struct dwceqos_softc *sc);
static void dwceqos_rxfinish_locked(struct dwceqos_softc *sc);
static void dwceqos_setup_rxfilter(struct dwceqos_softc *sc);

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
dwceqos_setup_txdesc(struct dwceqos_softc *sc, int idx, bus_addr_t paddr,
	uint32_t len, uint32_t flags)
{
	sc->txdesc_ring[idx].des0 = (uint32_t)(paddr);
	sc->txdesc_ring[idx].des1 = (uint32_t)(paddr >> 32);
	sc->txdesc_ring[idx].des2 = len;
	wmb();
	sc->txdesc_ring[idx].des3 = flags | TDES3_OWN;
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
				bus_dmamap_sync(sc->txbuf_tag, bmap->map, BUS_DMASYNC_POSTWRITE);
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

static struct bus_dma_segment seg[TX_DMA_MFUF_CHUNK];

static void
dwceqos_txstart_locked(struct dwceqos_softc *sc)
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
	uint32_t	flags;
	int		error;
	int		remap;
	int		is_ptp_packet = 0;

	mtx_assert(&(sc)->tx_mtx, MA_OWNED);
	if (((if_getdrvflags(sc->ifp) & IFF_DRV_RUNNING) == 0) ||
	    !sc->link_is_up) {
		return;
	}

	ifp = sc->ifp;
	enqueued = 0;

	for (;;) {
		if ((sc->txcount == (TX_DESC_COUNT - 1)) || (sc->txbuf_map[sc->txbuf_idx_head].last_desc != -1)) {
			break;
		}
		m0 = drbr_peek(sc->ifp, sc->br);
		remap = 0;
		tq_pkt_xbytes = 0;
		if (m0 == NULL) {
			break;
		}
retry:
		error = bus_dmamap_load_mbuf_sg(sc->txbuf_tag, sc->txbuf_map[sc->txbuf_idx_head].map,
			m0, seg, &nsegs, 0);
		if (error == EFBIG) {
			KASSERT((remap < 2), ("%s: what are we doing here", __func__));
			if (remap == 0) {
				m_temp = m_collapse(m0, M_NOWAIT, TX_DMA_MFUF_CHUNK);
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
			device_printf(sc->dev, "%s Second attempt loading mbuf failed\n",
			    __func__);
			drbr_putback(sc->ifp, sc->br, m0);
			break;
		}
		if ((sc->txcount + nsegs) > (TX_DESC_COUNT - 1)) {
			bus_dmamap_unload(sc->txbuf_tag, sc->txbuf_map[sc->txbuf_idx_head].map);
			drbr_putback(sc->ifp, sc->br, m0);
			break;
		}
		bus_dmamap_sync(sc->txbuf_tag, sc->txbuf_map[sc->txbuf_idx_head].map, BUS_DMASYNC_PREWRITE);
		sc->txbuf_map[sc->txbuf_idx_head].mbuf = m0;
		BPF_MTAP(ifp, m0);
		++enqueued;
		drbr_advance(sc->ifp, sc->br);
		m_temp = m0;
		for (i=0; i < nsegs; i++) {
			flags_des2 = 0;
			flags = 0;
			/* First Descriptor of the packet */
			if (tq_pkt_xbytes == 0) {
				flags |= TDES3_FD;
				/* M_CSUM_IPv4 */
				if (m_temp->m_pkthdr.csum_flags != 0) {
					flags |= DES_IPPPCSUM;
				}

				/* check if this packet needs PTP processing */
				if (PTP_TX_TIMESTAMP(m_temp)) {
					is_ptp_packet = 1;
					flags_des2 |= TDES2_TTSE_TMWD;
				} else {
					is_ptp_packet = 0;
				}
			}
			tq_pkt_xbytes += m_temp->m_len;

			/* Last Descriptor of the packet */
			if (m_temp->m_next == NULL || tq_pkt_xbytes >= m0->m_pkthdr.len) {
				flags |= TDES3_LD;
				if (is_ptp_packet) {
					flags_des2 |= TDES2_IOC;
				}
			}
			flags |= (m0->m_pkthdr.len & TDES3_FL_TPL_MASK);

			/* put the PTP flags into DES_2 - which is set for Length */
			seg[i].ds_len |= (uint64_t) flags_des2;

			/* configure the 4 Tx Descriptor fields */
			dwceqos_setup_txdesc(sc, sc->tx_idx_head, seg[i].ds_addr, seg[i].ds_len, flags);
			++sc->txcount;
			last_desc_idx = sc->tx_idx_head;
			sc->tx_idx_head = next_txidx(sc->tx_idx_head);
			m_temp = m_temp->m_next;
		}

		/* take the DMA out of SUSPEND mode: see "GMAC Subsystem RM" Rev.2, 03/2021 */
		WRITE4(sc, DMA_CHi_TXDESC_TAIL_PTR(0), (uint32_t)(sc->txdesc_ring_paddr + (TX_DESC_SIZE)));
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

int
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
		dwceqos_txstart_locked(sc);
		mtx_unlock(&sc->tx_mtx);
	} else {
		/* Wake up the task queue... */
		taskqueue_enqueue(sc->tq, &sc->tx);
	}
done:
	return error;
}

void
dwceqos_tq_tx(void *arg, int pending)
{
	struct dwceqos_softc *sc;

	sc = arg;

	mtx_lock(&sc->tx_mtx);
	if (!drbr_empty(sc->ifp, sc->br)) {
		dwceqos_txstart_locked(sc);
	}
	mtx_unlock(&sc->tx_mtx);
}

void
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

void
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
	static_assert(sizeof(struct dwceqos_mmc_counters) == (MMC_NUM_COUNTERS * sizeof(uint32_t)),
	    "Size of struct dwceqos_mmc_counters is not equal to the size of memory for the MMC counters");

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
			/* DeQueue any Tx packets that have been successfully transmitted */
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

#ifdef DWCEQOS_PCI_SUPPORT
	/* DeQueue any Tx packets that have been successfully transmitted */

	mtx_lock(&sc->tx_mtx);
	dwceqos_txfinish_locked(sc);
	mtx_unlock(&sc->tx_mtx);

	/* TO FIX:  HACK no interrupt - locked before ENTRY */
	dwceqos_rxfinish_locked(sc);

	callout_reset(&sc->dwceqos_callout, 400, dwceqos_tick, sc);
#else /* DWCEQOS_PCI_SUPPORT */
	/* Schedule another check one second from now. */
	callout_reset(&sc->dwceqos_callout, hz, dwceqos_tick, sc);
#endif /* ! DWCEQOS_PCI_SUPPORT */
}

static void dwceqos_set_rx_control (struct dwceqos_softc *sc, int enable)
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

static void dwceqos_set_tx_control (struct dwceqos_softc *sc, int enable)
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
static void
dwceqos_init_locked(struct dwceqos_softc *sc)
{
	struct ifnet *ifp = sc->ifp;
	uint32_t reg;

	DWCEQOS_ASSERT_LOCKED(sc);

	if (ifp->if_drv_flags & IFF_DRV_RUNNING)
		return;

	ifp->if_drv_flags |= IFF_DRV_RUNNING;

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
		dump_phy_regs(sc->dev);
		dump_mac_regs(sc->dev);
	}

	callout_reset(&sc->dwceqos_callout, hz, dwceqos_tick, sc);
}

void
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
dwceqos_rxfinish_one(struct dwceqos_softc *sc, struct dwceqos_hwdesc *desc,
	struct dwceqos_bufmap *map)
{
	struct ifnet *ifp;
	struct mbuf *m, *m0;
	int len;
	uint32_t rdesc3;

	struct dwceqos_hwdesc *rdesc_next;
	int context_idx;

	m = map->mbuf;

	ifp = sc->ifp;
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
		device_printf(sc->dev, "%s Length is invalid, recycle old mbuf  len = %d\n",
		    __func__,
		    len);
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

	DWCEQOS_UNLOCK(sc);
	(*ifp->if_input)(ifp, m);
	DWCEQOS_LOCK(sc);

	return (m0);
}

void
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

int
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
dwceqos_set_mac_addr (struct dwceqos_softc *sc, unsigned char *addr, unsigned int i)
{
	unsigned long data;

	data = (addr[5] << 8) | addr[4];
	WRITE4(sc, MAC_ADDRi_HIGH(i), data | ADDRi_HIGH_AE);

	data = (addr[3] << 24) | (addr[2] << 16) | (addr[1] << 8) | addr[0];
	WRITE4(sc, MAC_ADDRi_LOW(i), data);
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
	dwceqos_set_mac_addr(sc, eaddr, 0);

	WRITE4(sc, MAC_PACKET_FILTER, cfg);
}

int
dwceqos_ioctl(struct ifnet *ifp, u_long cmd, caddr_t data)
{
	struct dwceqos_softc *sc;
	struct ifreq *ifr;
	struct ifdrv *ifd;
	int mask, error;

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
		mask = ifp->if_capenable ^ ifr->ifr_reqcap;
		if (mask & IFCAP_VLAN_MTU) {
			/* No work to do except acknowledge the change took */
			ifp->if_capenable ^= IFCAP_VLAN_MTU;
		}
		break;
	case SIOCSDRVSPEC:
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
dwceqos_rxfinish_locked(struct dwceqos_softc *sc)
{
	struct mbuf *m;
	int error, idx;
	struct dwceqos_hwdesc *desc;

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
			m = dwceqos_rxfinish_one(sc, desc, &(sc->rxbuf_map[idx]));
			if (m == NULL) {
				desc->des3 = (RDES3_OWN | RDES3_BUF1V | RDES3_IOC);
			} else {
				/* We cannot create hole in RX ring */
				error = dwceqos_setup_rxbuf(sc, idx, m);
				if (error != 0) {
					panic("dwceqos_setup_rxbuf failed:  error %d\n",
					    error);
				}
			}
		}

		sc->rx_idx = next_rxidx(sc->rx_idx);
	}
	/* take the DMA out of SUSPEND mode: see "GMAC Subsystem RM" Rev.2, 03/2021 */
	WRITE4(sc, DMA_CHi_RXDESC_TAIL_PTR(0), (uint32_t)(sc->rxdesc_ring_paddr + RX_DESC_SIZE));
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

	DEVPRINTFN(DBG_TRAFFIC, sc->dev,
	    "%s DMA_CH0_STS:0x%x MAC_STS:0x%x\n", __func__, status, mac_status);

	do {

		if (status & RI) {
			WRITE4(sc, DMA_CHi_STATUS(0), RI );
			DWCEQOS_LOCK(sc);
			dwceqos_rxfinish_locked(sc);
			DWCEQOS_UNLOCK(sc);
		}

		if (status & TI) {
			/* DeQueue any Tx packets that have been successfully transmitted */
			WRITE4(sc, DMA_CHi_STATUS(0), TI);
			mtx_lock(&sc->tx_mtx);
			dwceqos_txfinish_locked(sc);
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
					"Ethernet DMA error, restarting controller.\n");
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
	 * The descriptor address from the start to the end of the ring must not cross the 4GB boundary.
	 * See i.MX 8M Plus Applications Processor Reference Manual, Rev. 1, 06/2021
	 */
	paddr_valid = (!dma_32bit_mode) || (((uint32_t)(desc_ring_paddr >> 32)) == 0);
	paddr_range_valid =
	    ((((uint32_t)(desc_ring_paddr >> 32)) ^ ((uint32_t)((desc_ring_paddr + size) >> 32))) == 0);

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
	default:
		/* Not reachable */
		KASSERT(0 , ("invalid hash table size:%d\n", hashtablesz));
		break;
	}
	DEVPRINTF(sc->dev,"Hash Table Width: "
	    "%d registers [0x%x]\n", sc->hash_regs, hashtablesz);
}

int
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
	    MCLBYTES, TX_DMA_MFUF_CHUNK, /* maxsize, nsegments */
	    MCLBYTES,                    /* maxsegsize */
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
	    MCLBYTES, 1,                 /* maxsize, nsegments */
	    MCLBYTES,                    /* maxsegsize */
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

	/* Cache-align dma descriptors */
	/* set Descriptor Skip Length to 0 since mbufs is in different container and memory is contiguous */
	dma_skip = 0;
	WRITE4(sc, DMA_CHi_CTRL(0), (DSL_SHIFT(dma_skip) & DSL_MASK) | PBLX8);
	/* Setup DMA descriptor ring */
	WRITE4(sc, DMA_CHi_TXDESC_RING_LEN(0), TX_DESC_COUNT - 1);
	WRITE4(sc, DMA_CHi_RXDESC_RING_LEN(0), RX_DESC_COUNT - 1);
	WRITE4(sc, DMA_CHi_RXDESC_LIST_HADDR(0), (uint32_t)(sc->rxdesc_ring_paddr >> 32));
	WRITE4(sc, DMA_CHi_RXDESC_LIST_ADDR(0), (uint32_t)sc->rxdesc_ring_paddr);
	WRITE4(sc, DMA_CHi_TXDESC_LIST_HADDR(0), (uint32_t)(sc->txdesc_ring_paddr >> 32));
	WRITE4(sc, DMA_CHi_TXDESC_LIST_ADDR(0), (uint32_t)sc->txdesc_ring_paddr);

	/* take the DMA out of SUSPEND mode: see "GMAC Subsystem RM" Rev.2, 03/2021 */
	wmb();
	WRITE4(sc, DMA_CHi_RXDESC_TAIL_PTR(0), (uint32_t)(sc->rxdesc_ring_paddr + RX_DESC_SIZE));

	pbl = sc->tqs + 1;
	if (pbl > 32) {
		pbl = 32;
	}
	/* Set transmit programmable burst length */
	WRITE4(sc, DMA_CHi_TX_CTRL(0), (TXPBL_MASK & TXPBL(pbl)));

	/* Set receive programmable burst length */
	WRITE4(sc, DMA_CHi_RX_CTRL(0), (RXPBL_MASK & RXPBL(8)) | (RBSZ_MASK & RBSZ(RX_BUF_SIZE)));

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

int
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

		device_printf(sc->dev, "MAC Addr forced: HW has: hi:0x%04x lo:0x%08x\n",
		    hi, lo);
	}
	return (0);
}

int
dwceqos_reset(device_t dev)
{
	int  cnt;
	struct dwceqos_softc *sc;

	sc = device_get_softc(dev);
	/* Reset the chip */
	WRITE4(sc, DMA_MODE, SWR);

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
		 device_printf(sc->dev, "%s: Chip will not come out of reset\n", __func__);
		 return ETIMEDOUT;
	}

	return (0);
}

void
dwceqos_read_clock_from_pll(device_t dev)
{
	struct dwceqos_softc *sc;

	sc = device_get_softc(dev);

	switch (sc->device_type) {
#ifndef DWCEQOS_PCI_SUPPORT
	case DEVICE_TYPE_S32G2:
	case DEVICE_TYPE_S32G3:
		dwceqos_read_s32g_clock_from_pll(dev);
		break;
	case DEVICE_TYPE_IMX:
		sc->vco = imx_ccm_read_clock_from_pll(IMX_ENET_QOS);
		break;
#endif
	default:
		break;
	}
}

static void
dwceqos_set_clk_div(device_t dev, unsigned long dclk)
{
	struct dwceqos_softc *sc;

	sc = device_get_softc(dev);

	switch (sc->device_type) {
#ifndef DWCEQOS_PCI_SUPPORT
	case DEVICE_TYPE_S32G2:
	case DEVICE_TYPE_S32G3:
		dwceqos_set_s32g_clk_div(dev, dclk);
		break;
	case DEVICE_TYPE_IMX:
		imx_ccm_set_clk_div(sc->vco, dclk, 0);
		break;
#endif
	default:
		break;
	}
}

int
dwceqos_detach(device_t dev)
{
	struct dwceqos_softc *sc;
	bus_dmamap_t map;
	int idx;

	sc = device_get_softc(dev);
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

#ifndef DWCEQOS_PCI_SUPPORT
	del_mmio_smmu(rman_get_start(sc->res), rman_get_size(sc->res));
#endif /* !DWCEQOS_PCI_SUPPORT */

	dwceqos_bus_release_resources(dev);

	mtx_destroy(&sc->tx_mtx);
	mtx_destroy(&sc->mtx);
	return (0);
}

int
dwceqos_attach(device_t dev)
{
	uint8_t macaddr[ETHER_ADDR_LEN];
	struct dwceqos_softc *sc;
	struct ifnet *ifp;
	int mii_flags;
	int error;
	uint32_t reg;
	char td_name[32];
	char mtx_name[32];

	KASSERT((TX_MAP_BUFFER_LEN <= TX_DESC_COUNT), ("%s: TX_MAP_BUFFER_LEN > TX_DESC_COUNT!", __func__));
	sc = device_get_softc(dev);
	sc->dev = dev;
	sc->rx_idx = 0;
	sc->txcount = 0;

	snprintf(td_name, sizeof(td_name), "%s Tx", device_get_nameunit(dev));
	mtx_init(&sc->tx_mtx, td_name, NULL, MTX_DEF);
	mtx_init(&sc->mtx, device_get_nameunit(dev), MTX_NETWORK_LOCK, MTX_DEF);

	dwceqos_set_device_type(dev);

	sc->mii_clk = GMAC_MII_CLK_250_300M_DIV124;

	sc->is_attached = false;

	error = dwceqos_bus_alloc_resources(dev);
	if (error != 0) {
		device_printf(dev, "Bus allocation Failed\n");
		error = ENXIO;
		goto fail;
	}

#ifndef DWCEQOS_PCI_SUPPORT
	add_mmio_smmu(rman_get_start(sc->res), rman_get_size(sc->res));
#endif /* !DWCEQOS_PCI_SUPPORT */

	snprintf(mtx_name, sizeof(mtx_name), "%s HW R/W", device_get_nameunit(dev));

	reg = READ4(sc, 0);

	/* Read MAC before reset */
	if (dwceqos_get_hwaddr(sc, macaddr)) {
		device_printf(sc->dev, "can't get mac\n");
		error = ENXIO;
		goto fail;
	}
	dwceqos_read_clock_from_pll(dev);

	if (dwceqos_get_phyinfo(sc) != 0) {
		goto fail;
	}

	if (dwceqos_reset(dev) != 0) {
		device_printf(dev, "Can't reset the dwceqos MAC\n");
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

	if (setup_dma(sc)) {
		error = ENXIO;
		goto fail;
	}

	/* counters setup */
	WRITE4(sc, MMC_CONTROL, CNTRST | RSTONRD);
	WRITE4(sc, MMC_RX_INTR_MASK, RXGOCTIM | RXBCGPIM | RXMCGPIM);

	callout_init_mtx(&sc->dwceqos_callout, &sc->mtx, 0);

	/* Setup interrupt handler. */
	error = dwceqos_setup_intr(sc);
	if (error != 0) {
		device_printf(dev, "could not setup interrupt handler.\n");
		goto fail;
	}

	/* Set up the ethernet interface. */
	ifp = if_alloc(IFT_ETHER);
	sc->ifp = ifp;
	if_setsoftc(ifp,sc);
	if_initname(ifp, device_get_name(dev), device_get_unit(dev));
	if_setflags(ifp, IFF_BROADCAST | IFF_SIMPLEX | IFF_MULTICAST);
	if_setcapabilities(ifp, IFCAP_VLAN_MTU);
	if_setcapenable(ifp, if_getcapabilities(ifp));
	if_settransmitfn(ifp, dwceqos_transmit);
	if_setqflushfn(ifp, dwceqos_qflush);
	if_setioctlfn(ifp, dwceqos_ioctl);
	if_setinitfn(ifp, dwceqos_init);
	if_setsendqlen(ifp, TX_DESC_COUNT - 1);
	if_setsendqready(ifp);
	if_setifheaderlen (ifp, sizeof(struct ether_vlan_header));

#ifdef FDT
	if (ofw_bus_is_compatible(dev, "nxp,imx93-dwmac-eqos")) {
		sc->mac_rgmii_txclk_supports_auto_adj = TRUE;
	} else {
		sc->mac_rgmii_txclk_supports_auto_adj = FALSE;
	}
#endif /* FDT */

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

#ifdef DWCEQOS_PCI_SUPPORT
	/* get the PHY number detected in the MII_attach */
	struct mii_data *mii;
	struct mii_softc *miisc;
	int phyno;

	mii = sc->mii_softc;
	miisc = LIST_FIRST(&mii->mii_phys);
	phyno = miisc->mii_phy;
	sc->phynum = phyno;

	DEVPRINTF(dev, "first detected phynum: %d \n", phyno);
#endif /* DWCEQOS_PCI_SUPPORT */

	/* All ready to run, attach the ethernet interface. */
	ether_ifattach(ifp, macaddr);

	/*iMX8M_Plus requires PTP clocking functions */
	error = dwceqos_ptp_start(sc);
	if (error != EOK) {
		device_printf(dev, "%s: PTP initialization failed\n", __func__);
	}

	if (debug_reg_dump != 0) {
		dump_phy_regs(dev);
		dump_mac_regs(dev);
	}

	sc->is_attached = true;

fail:
	if (error != 0) {
		device_printf(dev, "%s failed with error: detaching %d\n", __func__, error);
		dwceqos_detach(dev);
	}
	return error;
}

static int
dwceqos_shutdown(device_t dev)
{
	struct dwceqos_softc *sc;

	sc = device_get_softc(dev);

	/* Reset the chip */
	WRITE4(sc, DMA_MODE, SWR);
	return 0;
}

/*
 * MII bus access (read / write / status_change)
 */
int
dwceqos_miibus_read_reg(device_t dev, int phy, int reg)
{
	struct dwceqos_softc *sc;
	uint32_t mii;
	int cnt;
	int rv = 0;

	sc = device_get_softc(dev);
	mii = (PA(phy) & PA_MASK) |
	   (RDA(reg) & RDA_MASK) |
	   ((sc->mii_clk << GMII_ADDRESS_CR_SHIFT) & CR_MASK) |
	   GB |
	   GOC_READ;

	WRITE4(sc, MAC_MDIO_ADDR, mii);
	for (cnt = 0; cnt < 1000; cnt++) {
		if (!(READ4(sc, MAC_MDIO_ADDR) & GB)) {
			rv = READ4(sc, MAC_MDIO_DATA);
			break;
		}
		DELAY_USEC(10);
	}

	DEVPRINTFN(DBG_PHY, sc->dev,
	    " phy: %d reg: %2d  data: 0x%4x\n",
	    phy, reg, rv);

	return rv;
}

int
dwceqos_miibus_write_reg(device_t dev, int phy, int reg, int val)
{
	struct dwceqos_softc *sc;
	uint32_t mii;
	size_t cnt;

	sc = device_get_softc(dev);
	mii = (PA(phy) & PA_MASK) |
	   (RDA(reg) & RDA_MASK) |
	   ((sc->mii_clk << GMII_ADDRESS_CR_SHIFT) & CR_MASK) |
	   GB |
	   GOC_WRITE;

	WRITE4(sc, MAC_MDIO_DATA, val);
	WRITE4(sc, MAC_MDIO_ADDR, mii);

	for (cnt = 0; cnt < 1000; cnt++) {
		if (!(READ4(sc, MAC_MDIO_ADDR) & GB)) {
			break;
		}
		DELAY_USEC(10);
	}
	if ((reg == MII_BMCR) && (val & BMCR_RESET)) {
		DELAY_USEC(5);
	}

	DEVPRINTFN(DBG_PHY, sc->dev,
	    "phy: %d reg: %2d wrote: 0x%4x\n",
	    phy, reg, val);

	return (0);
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
				dwceqos_set_clk_div(dev, TX_SPEED100_CLK);
				break;
			case IFM_10_T:
				dwceqos_set_clk_div(dev, TX_SPEED10_CLK);
				break;
			default:
				dwceqos_set_clk_div(dev, TX_SPEED1000_CLK);
		}
	}

	DEVPRINTF(sc->dev,
	    "media_active flags: 0x%x\n", mii->mii_media_active);
}

static device_method_t dwceqos_methods[] = {
	DEVMETHOD(device_probe,		dwceqos_probe),
	DEVMETHOD(device_attach,	dwceqos_attach),
	DEVMETHOD(device_detach,	dwceqos_detach),
	DEVMETHOD(device_shutdown,	dwceqos_shutdown),

	/* MII Interface */
	DEVMETHOD(miibus_readreg,	dwceqos_miibus_read_reg),
	DEVMETHOD(miibus_writereg,	dwceqos_miibus_write_reg),
	DEVMETHOD(miibus_statchg,	dwceqos_miibus_statchg),

#ifdef DWCEQOS_PTP_SUPPORT
	DEVMETHOD(ptp_read_time, dwceqos_ptp_get_time),
	DEVMETHOD(ptp_write_time, dwceqos_ptp_set_time),
	DEVMETHOD(ptp_write_comp, dwceqos_ptp_set_comp),
#endif /* DWCEQOS_PTP_SUPPORT */

	DEVMETHOD_END
};

driver_t dwceqos_driver = {
	"dwceqos",
	dwceqos_methods,
	sizeof(struct dwceqos_softc),
};

static devclass_t dwceqos_devclass;

MODULE_VERSION(dwceqos, 1);
DRIVER_MODULE(miibus, dwceqos, miibus_driver, miibus_devclass, NULL, NULL);

#ifdef DWCEQOS_PCI_SUPPORT
DRIVER_MODULE(dwceqos, pci, dwceqos_driver, dwceqos_devclass, NULL, NULL);

MODULE_DEPEND(dwceqos, firmware, 1, 1, 1);
MODULE_DEPEND(dwceqos, pci, 1, 1, 1);
#else
DRIVER_MODULE_ORDERED(dwceqos, simplebus, dwceqos_driver, dwceqos_devclass, 0, 0, SI_ORDER_ANY);

MODULE_DEPEND(dwceqos, ether, 1, 1, 1);
MODULE_DEPEND(dwceqos, miibus, 1, 1, 1);
#endif

#ifdef DWCEQOS_PTP_SUPPORT
MODULE_DEPEND(dwceqos, ptp, 1, 1, 1);
#endif /* DWCEQOS_PTP_SUPPORT */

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

