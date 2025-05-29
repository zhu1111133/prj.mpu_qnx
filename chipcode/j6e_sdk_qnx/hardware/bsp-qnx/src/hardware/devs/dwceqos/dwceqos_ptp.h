/*
 * Copyright (c) 2023-2024, BlackBerry Limited. All rights reserved.
 *
 * BlackBerry Limited and its licensors retain all intellectual property and
 * proprietary rights in and to this software and related documentation. Any
 * use, reproduction, disclosure or distribution of this software and related
 * documentation without an express license agreement from BlackBerry Limited
 * is strictly prohibited.
 */


#ifndef	__DWCEQOS_PTP_H__
#define	__DWCEQOS_PTP_H__

#ifndef DWCEQOS_PTP_SUPPORT
#define PTP_TX_TIMESTAMP(_m)	(0)

/* initialization */
inline int dwceqos_ptp_start(struct dwceqos_softc *sc) { return EOK; }
inline int dwceqos_ptp_stop(struct dwceqos_softc *sc) { return EOK; }

/* ioctl support */
inline int dwceqos_ptp_ioctl(struct dwceqos_softc *sc, struct ifdrv *ifd) { return EOPNOTSUPP; }

/* support timestamp handling */
inline void dwceqos_ptp_rx(struct dwceqos_softc *sc, struct dwceqos_hwdesc *desc, struct mbuf *m) { return; }
inline bool dwceqos_ptp_rx_timestamp(struct dwceqos_hwdesc *desc) { return false; };

inline void dwceqos_ptp_txfinish(struct dwceqos_softc *sc, struct dwceqos_hwdesc *desc, struct mbuf *m) { return; }
inline bool dwceqos_ptp_tx_timestamp(struct dwceqos_hwdesc const *const tdesc) { return false; }

#else /* !DWCEQOS_PTP_SUPPORT */
#include <qnx/ptp/ptp_mod.h>

/* initialization */
int dwceqos_ptp_start(struct dwceqos_softc *sc);
int dwceqos_ptp_stop(struct dwceqos_softc *sc);

/* ioctl support, used in device methods */
inline int
dwceqos_ptp_ioctl(struct dwceqos_softc *sc, struct ifdrv *ifd) {
	return (ptp_ioctl(sc->ptp, ifd));
}

/* don't need a not supported counterpart */
int dwceqos_ptp_get_time(device_t dev, struct ptp_time *ptp_time);
int dwceqos_ptp_set_time(device_t dev, struct ptp_time *ptp_time);
int dwceqos_ptp_set_comp(device_t dev, struct ptp_comp *ptp_comp);

struct dwceqos_hwdesc;

/* support timestamp handling */
void dwceqos_ptp_rx(struct dwceqos_softc *sc,
    struct dwceqos_hwdesc *desc, struct mbuf *m);
inline bool
dwceqos_ptp_rx_timestamp(struct dwceqos_hwdesc *desc)
{
	return ((desc->des3 & RDES3_CTXT) && !(desc->des3 & RDES3_OWN));
}

void dwceqos_ptp_txfinish(struct dwceqos_softc *sc,
    struct dwceqos_hwdesc *desc, struct mbuf *m);
inline bool
dwceqos_ptp_tx_timestamp(struct dwceqos_hwdesc *tdesc)
{
	if (tdesc->des3 & TDES3_CTXT) {
		return (false);
	}
	if (tdesc->des3 & TDES3_TTSS) {
		return (true);
	}

	return (false);
}

#endif /* !DWCEQOS_PTP_SUPPORT */
#endif /* __DWCEQOS_PTP_H__ */