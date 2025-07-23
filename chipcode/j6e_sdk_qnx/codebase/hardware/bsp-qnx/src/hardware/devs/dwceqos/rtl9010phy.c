/*      $NetBSD: rtl9010.c,v 1.2 1999/04/23 04:24:32 thorpej Exp $        */

/*-
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Copyright (c) 1998, 1999 The NetBSD Foundation, Inc.
 * All rights reserved.
 *
 * This code is derived from software contributed to The NetBSD Foundation
 * by Jason R. Thorpe of the Numerical Aerospace Simulation Facility,
 * NASA Ames Research Center, and by Frank van der Linden.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE NETBSD FOUNDATION, INC. AND CONTRIBUTORS
 * ``AS IS'' AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED
 * TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL THE FOUNDATION OR CONTRIBUTORS
 * BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

/*-
 * Copyright (c) 1997 Manuel Bouyer.  All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR ``AS IS'' AND ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
 * OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
 * IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
 * NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
 * THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include <sys/cdefs.h>
/*
 * driver for generic unknown PHYs
 */

#include <sys/param.h>
#include <sys/systm.h>
#include <sys/kernel.h>
#include <sys/socket.h>
#include <sys/errno.h>
#include <sys/module.h>
#include <sys/bus.h>

#include <net/if.h>
#include <net/if_media.h>

#include <dev/mii/mii.h>
#include <dev/mii/miivar.h>

#include "miibus_if.h"
#include "rtl9010ax_sample_code.h"
#include "miidevs.h"

static int rtl9010_probe(device_t);
static int rtl9010_attach(device_t);

static device_method_t rtl9010_methods[] = {
	/* device interface */
	DEVMETHOD(device_probe,         rtl9010_probe),
	DEVMETHOD(device_attach,        rtl9010_attach),
	DEVMETHOD(device_detach,        mii_phy_detach),
	DEVMETHOD(device_shutdown,      bus_generic_shutdown),
	DEVMETHOD_END
};

static driver_t rtl9010_driver = {
	"rtl9010",
	rtl9010_methods,
	sizeof(struct mii_softc)
};

DRIVER_MODULE(rtl9010, miibus, rtl9010_driver, 0, 0);

static int      rtl9010_service(struct mii_softc *, struct mii_data *, int);
static void rtl9010_status(struct mii_softc *);

static const struct mii_phy_funcs rtl9010_funcs = {
	rtl9010_service,
	rtl9010_status,
	mii_phy_reset
};

static const struct mii_phydesc rtl9010phys[] = {
	MII_PHY_DESC(xxRTL, 9010),
	MII_PHY_END
};

static int
rtl9010_probe(device_t dev)
{
	return (mii_phy_dev_probe(dev, rtl9010phys, BUS_PROBE_DEFAULT));
}

static int
rtl9010_attach(device_t dev)
{
	struct mii_softc *sc;

	sc = device_get_softc(dev);
	mii_phy_dev_attach(dev, MIIF_NOMANPAUSE, &rtl9010_funcs, 0);
	RTL9010Ax_InitRgmii(sc);
// #define ADD(m)          ifmedia_add(&sc->mii_pdata->mii_media, (m), 0, NULL)
// 	ADD(IFM_MAKEWORD(IFM_ETHER, IFM_1000_T, IFM_FDX, sc->mii_inst));
// 	printf("1000baseT-FDX");
// #undef ADD
#define ADD(m)          ifmedia_add(&sc->mii_pdata->mii_media, (m), 0, NULL)
    ADD(IFM_MAKEWORD(IFM_ETHER, IFM_100_TX, IFM_FDX, sc->mii_inst));
    printf("100baseTX-FDX");
#undef ADD
	MIIBUS_MEDIAINIT(sc->mii_dev);
	return (0);
}

static int
rtl9010_service(struct mii_softc *sc, struct mii_data *mii, int cmd)
{
	switch (cmd) {
	case MII_POLLSTAT:
			break;

	case MII_MEDIACHG:
			mii_phy_setmedia(sc);
			break;

	case MII_TICK:
			if (mii_phy_tick(sc) == EJUSTRETURN)
					return (0);
			break;
	}

	/* Update the media status. */
	PHY_STATUS(sc);

	/* Callback if something changed. */
	mii_phy_update(sc, cmd);
	return (0);
}

static void
rtl9010_status(struct mii_softc *phy)
{
	struct mii_data *mii = phy->mii_pdata;
	struct ifmedia_entry *ife = mii->mii_media.ifm_cur;
	int bmsr, bmcr, anlpar, gtcr, gtsr;

	mii->mii_media_status = IFM_AVALID;
	mii->mii_media_active = IFM_ETHER;

	bmsr = PHY_READ(phy, MII_BMSR) | PHY_READ(phy, MII_BMSR);
	if (bmsr & BMSR_LINK)
			mii->mii_media_status |= IFM_ACTIVE;
	bmcr = PHY_READ(phy, MII_BMCR);
	if (bmcr & BMCR_ISO) {
			mii->mii_media_active |= IFM_NONE;
			mii->mii_media_status = 0;
			return;
	}
	if (bmcr & BMCR_LOOP)
			mii->mii_media_active |= IFM_LOOP;
	if (bmcr & BMCR_AUTOEN) {
			/*
				* NWay autonegotiation takes the highest-order common
				* bit of the ANAR and ANLPAR (i.e. best media advertised
				* both by us and our link partner).
				*/
			if ((bmsr & BMSR_ACOMP) == 0) {
					/* Erg, still trying, I guess... */
					mii->mii_media_active |= IFM_NONE;
					return;
			}
			anlpar = PHY_READ(phy, MII_ANAR) & PHY_READ(phy, MII_ANLPAR);
			if ((phy->mii_flags & MIIF_HAVE_GTCR) != 0 &&
				(phy->mii_extcapabilities &
				(EXTSR_1000THDX | EXTSR_1000TFDX)) != 0) {
					gtcr = PHY_READ(phy, MII_100T2CR);
					gtsr = PHY_READ(phy, MII_100T2SR);
			} else
					gtcr = gtsr = 0;

			if ((gtcr & GTCR_ADV_1000TFDX) && (gtsr & GTSR_LP_1000TFDX))
					mii->mii_media_active |= IFM_1000_T|IFM_FDX;
			else if ((gtcr & GTCR_ADV_1000THDX) &&
				(gtsr & GTSR_LP_1000THDX))
					mii->mii_media_active |= IFM_1000_T|IFM_HDX;
			else if (anlpar & ANLPAR_TX_FD)
					mii->mii_media_active |= IFM_100_TX|IFM_FDX;
			else if (anlpar & ANLPAR_T4)
					mii->mii_media_active |= IFM_100_T4|IFM_HDX;
			else if (anlpar & ANLPAR_TX)
					mii->mii_media_active |= IFM_100_TX|IFM_HDX;
			else if (anlpar & ANLPAR_10_FD)
					mii->mii_media_active |= IFM_10_T|IFM_FDX;
			else if (anlpar & ANLPAR_10)
					mii->mii_media_active |= IFM_10_T|IFM_HDX;
			else
					mii->mii_media_active |= IFM_NONE;

			if ((mii->mii_media_active & IFM_1000_T) != 0 &&
				(gtsr & GTSR_MS_RES) != 0)
					mii->mii_media_active |= IFM_ETH_MASTER;

			if ((mii->mii_media_active & IFM_FDX) != 0)
					mii->mii_media_active |= mii_phy_flowstatus(phy);
	} else
			mii->mii_media_active = ife->ifm_media;
}
