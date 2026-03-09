#include <sys/cdefs.h>
/* Driver for the Marvell 88e151x gigabit ethernet PHY. */

#include <sys/param.h>
#include <sys/systm.h>
#include <sys/kernel.h>
#include <sys/socket.h>
#include <sys/errno.h>
#include <sys/module.h>
#include <sys/bus.h>
#include <unistd.h>

#include <string.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/neutrino.h>


#include <net/if.h>
#include <net/if_media.h>

#include <dev/mii/mii.h>
#include <dev/mii/miivar.h>
#include "miidevs.h"
#include "miibus_if.h"

#define REG_DEBUG_ADDR_OFFSET		0x1e
#define REG_DEBUG_DATA			0x1f

//static int chip_mode;
static int yt8011_probe(device_t dev);
static int yt8011_attach(device_t dev);

int ytphy_read_ext(struct mii_softc *sc, unsigned int regnum);
static int      yt8011_service(struct mii_softc *, struct mii_data *, int);
static void yt8011_status(struct mii_softc *);
void YT8011_InitRgmii(struct mii_softc *phydev);



static device_method_t yt8011_methods[] = {
	/* device interface */
	DEVMETHOD(device_probe,         yt8011_probe),
	DEVMETHOD(device_attach,        yt8011_attach),
	DEVMETHOD(device_detach,        mii_phy_detach),
	DEVMETHOD(device_shutdown,      bus_generic_shutdown),
	DEVMETHOD_END
};

static driver_t yt8011_driver = {
	"yt8011",
	yt8011_methods,
	sizeof(struct mii_softc)
};


static const struct mii_phy_funcs yt8011_funcs = {
	yt8011_service,
	yt8011_status,
	mii_phy_reset
};

static const struct mii_phydesc yt8011phys[] = {
	MII_PHY_DESC(YT, 8011),
	MII_PHY_END
};


DRIVER_MODULE(yt8011, miibus, yt8011_driver, 0, 0);

static int ytphy_write_ext(struct mii_softc *sc, unsigned int regnum, unsigned short val)
{
	int ret=0;

	ret=PHY_WRITE(sc, REG_DEBUG_ADDR_OFFSET, regnum);
    if (ret < 0) {
        printf("%s: phy write to register failed\n", __func__);
    }

	ret=PHY_WRITE(sc, REG_DEBUG_DATA, val);
    if (ret < 0) {
        printf("%s: phy write to register faileded\n", __func__);
    }
	return ret;
}

int ytphy_read_ext(struct mii_softc *sc, unsigned int regnum)
{
	int val;

	PHY_WRITE(sc, REG_DEBUG_ADDR_OFFSET, regnum);
	val = PHY_READ(sc, REG_DEBUG_DATA);

	return val;
}

static int ytphy_soft_reset(struct mii_softc *sc)
{
	int ret = 0, val = 0;

	val = PHY_READ(sc, MII_BMCR);
	if (val < 0)
		return val;

	ret = PHY_WRITE(sc, MII_BMCR, val | BMCR_RESET);
	if (ret < 0)
		return ret;

	return ret;
}

#if 0
static int yt8011_soft_reset(struct mii_softc *phydev)
{
	/* utp */
	ytphy_write_ext(phydev, 0x9000, 0x0);
	ytphy_soft_reset(phydev);

	if (chip_mode) {	/* sgmii */
		ytphy_write_ext(phydev, 0x9000, 0x8000);
		ytphy_soft_reset(phydev);

		/* restore utp space */ 
		ytphy_write_ext(phydev, 0x9000, 0x0);
	}

	return 0;
}
#endif

void YT8011_InitRgmii(struct mii_softc *phydev)
{ 
    printf("%s: init config\n", __func__);
    /* UTP */
	ytphy_write_ext(phydev, 0x9000, 0x0);

	ytphy_write_ext(phydev, 0x1008, 0x2119);
	ytphy_write_ext(phydev, 0x1092, 0x712);
	ytphy_write_ext(phydev, 0x90bc, 0x6661);
	ytphy_write_ext(phydev, 0x90b9, 0x620b);
	ytphy_write_ext(phydev, 0x2001, 0x6418);
	ytphy_write_ext(phydev, 0x1019, 0x3712);
	ytphy_write_ext(phydev, 0x101a, 0x3713);
	ytphy_write_ext(phydev, 0x2005, 0x810);
	ytphy_write_ext(phydev, 0x2015, 0x1012);
	ytphy_write_ext(phydev, 0x2013, 0xff06);
	ytphy_write_ext(phydev, 0x3017, 0x4);
	ytphy_write_ext(phydev, 0x3027, 0xffe8);
	ytphy_write_ext(phydev, 0x3026, 0x1b58);
	ytphy_write_ext(phydev, 0x301e, 0xb40);
	ytphy_write_ext(phydev, 0x3019, 0xffd4);
	ytphy_write_ext(phydev, 0x3014, 0x1115);
	ytphy_write_ext(phydev, 0x301a, 0x7800);
	ytphy_write_ext(phydev, 0x1000, 0x28);
	ytphy_write_ext(phydev, 0x1053, 0xf);
	ytphy_write_ext(phydev, 0x105e, 0xa46c);
	ytphy_write_ext(phydev, 0x1088, 0x2b);
	ytphy_write_ext(phydev, 0x1088, 0x2b);
	ytphy_write_ext(phydev, 0x1088, 0xb);
	ytphy_write_ext(phydev, 0x3008, 0x141);
	ytphy_write_ext(phydev, 0x3009, 0x1918);
	ytphy_write_ext(phydev, 0x9095, 0x1a1a);
	ytphy_write_ext(phydev, 0x9096, 0x1a10);
	ytphy_write_ext(phydev, 0x9097, 0x101a);
	ytphy_write_ext(phydev, 0x9098, 0x01ff);

    //rgmii 1.8V cfg
    ytphy_write_ext(phydev, 0x9000, 0x8000);
    ytphy_write_ext(phydev, 0x0062, 0x0000);
    ytphy_write_ext(phydev, 0x9000, 0x0000);
    ytphy_write_ext(phydev, 0x9031, 0xb200);
    ytphy_write_ext(phydev, 0x9116, 0x6);
    ytphy_write_ext(phydev, 0x9119, 0x3939);
    ytphy_write_ext(phydev, 0x9117, 0xf);
    ytphy_write_ext(phydev, 0x9115, 0x0);
    ytphy_write_ext(phydev, 0x9118, 0x20);
    ytphy_write_ext(phydev, 0x903d, 0x3);
    ytphy_write_ext(phydev, 0x9001, 0x1f0);

    //reset
    ytphy_soft_reset(phydev);
    printf("%s: successfull\n", __func__);

}

static int
yt8011_probe(device_t dev)
{
	return (mii_phy_dev_probe(dev, yt8011phys, BUS_PROBE_DEFAULT));
}

/*
static int yt8011_probe(struct mii_softc *phydev)
{
    int ret=0;
    int chip_config;


    chip_config=ytphy_read_ext(phydev, 0x9030);

    chip_mode = chip_config & 0x1;
    printf("%s:chip_config:%d, chip_mode:%d\n",__func__,chip_config, chip_mode);

    yt8011_soft_reset(phydev);

    return ret;
}

*/

static int
yt8011_attach(device_t dev)
{
	struct mii_softc *sc;

	sc = device_get_softc(dev);
	mii_phy_dev_attach(dev, MIIF_NOMANPAUSE, &yt8011_funcs, 0);
	YT8011_InitRgmii(sc);
#define ADD(m)          ifmedia_add(&sc->mii_pdata->mii_media, (m), 0, NULL)
	ADD(IFM_MAKEWORD(IFM_ETHER, IFM_1000_T, IFM_FDX, sc->mii_inst));
	printf("1000baseT-FDX");
#undef ADD
	MIIBUS_MEDIAINIT(sc->mii_dev);
	return (0);
}


static int
yt8011_service(struct mii_softc *sc, struct mii_data *mii, int cmd)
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
yt8011_status(struct mii_softc *phy)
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
