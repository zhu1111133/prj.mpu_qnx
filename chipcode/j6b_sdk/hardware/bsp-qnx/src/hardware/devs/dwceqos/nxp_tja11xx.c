#include <sys/cdefs.h>
#include <sys/param.h>
#include <sys/systm.h>
#include <sys/kernel.h>
#include <sys/socket.h>
#include <sys/errno.h>
#include <sys/module.h>
#include <sys/bus.h>

#include <stdlib.h>
#include <unistd.h>

#include <net/if.h>
#include <net/if_media.h>

#include <dev/mii/mii.h>
#include <dev/mii/miivar.h>

#include "if_dwceqosvar.h"
#include "miibus_if.h"
#include "miidevs.h"

#ifndef BIT
#define BIT(n) (1U << (n))
#endif
#define div_u64(x, y)           ((x) / (y))

#define	MII_OUI_xxNXP				0x006037
#define	MII_MODEL_xxNXP_1103	0x1
#define	MII_STR_xxNXP_1103	"NXP 1103 100M PHY"
#define	MII_MODEL_xxNXP_1120	0x3
#define	MII_STR_xxNXP_1120	"NXP 1120 1000M PHY"


#define VEND1_DEVICE_CONTROL		0x0040
#define DEVICE_CONTROL_RESET		BIT(15)
#define DEVICE_CONTROL_CONFIG_GLOBAL_EN	BIT(14)
#define DEVICE_CONTROL_CONFIG_ALL_EN	BIT(13)

#define VEND1_ABILITIES			0xAFC4
#define RGMII_ID_ABILITY		BIT(15)
#define RGMII_ABILITY			BIT(14)
#define RMII_ABILITY			BIT(10)
#define REVMII_ABILITY			BIT(9)
#define MII_ABILITY			BIT(8)
#define SGMII_ABILITY			BIT(0)

#define VEND1_MII_BASIC_CONFIG		0xAFC6
#define MII_BASIC_CONFIG_REV		BIT(4)
#define MII_BASIC_CONFIG_SGMII		0x9
#define MII_BASIC_CONFIG_RGMII		0x7
#define MII_BASIC_CONFIG_RMII		0x5
#define MII_BASIC_CONFIG_MII		0x4

#define VEND1_RXID			0xAFCC
#define VEND1_TXID			0xAFCD
#define ID_ENABLE			BIT(15)

#define VEND1_PORT_CONTROL		0x8040
#define PORT_CONTROL_EN			BIT(14)

#define VEND1_PHY_CONTROL		0x8100
#define PHY_CONFIG_EN			BIT(14)
#define PHY_START_OP			BIT(0)

#define VEND1_PORT_INFRA_CONTROL	0xAC00
#define PORT_INFRA_CONTROL_EN		BIT(14)

#define VEND1_PHY_CONFIG		0x8108
#define PHY_CONFIG_AUTO			BIT(0)

#define VEND1_SYMBOL_ERROR_COUNTER	0x8350
#define VEND1_LINK_DROP_COUNTER		0x8352
#define VEND1_LINK_LOSSES_AND_FAILURES	0x8353
#define VEND1_RX_PREAMBLE_COUNT		0xAFCE
#define VEND1_TX_PREAMBLE_COUNT		0xAFCF
#define VEND1_RX_IPG_LENGTH		0xAFD0
#define VEND1_TX_IPG_LENGTH		0xAFD1
#define COUNTER_EN			BIT(15)

#define VEND1_SYMBOL_ERROR_CNT_XTD	0x8351
#define EXTENDED_CNT_EN			BIT(15)
#define VEND1_MONITOR_STATUS		0xAC80
#define MONITOR_RESET			BIT(15)
#define VEND1_MONITOR_CONFIG		0xAC86
#define LOST_FRAMES_CNT_EN		BIT(9)
#define ALL_FRAMES_CNT_EN		BIT(8)

#define RGMII_PERIOD_PS			8000U
#define PS_PER_DEGREE			div_u64(RGMII_PERIOD_PS, 360)
#define MIN_ID_PS			1644U
#define MAX_ID_PS			2260U
#define DEFAULT_ID_PS			2000U

#define u64 uint64_t
#define u32 uint32_t
typedef unsigned short u16;

u64 tx_delay = DEFAULT_ID_PS;
u64 rx_delay = DEFAULT_ID_PS;

//mdio operation
static int phy_read_mmd_poll_timeout(struct mii_softc *phy, int devad, int regnum, int cond,
                              uint32_t timeout_us, uint32_t delay_us);
static int phy_set_bits_mmd(struct mii_softc *phy, int devad, u32 regnum, u16 set);
static int phy_clear_bits_mmd(struct mii_softc *phy, int devad,
				     u32 regnum, u16 val);

//config init
static int tja11xxphy_c45_config_init(struct mii_softc *phy);
static int tja11xxphy_c45_config_enable(struct mii_softc *phy);
static int tja11xxphy_c45_set_phy_mode(struct mii_softc *phy);
static void tja11xxphy_c45_counters_enable(struct mii_softc *phy);
static int tja11xxphy_c45_start_op(struct mii_softc *phy);

//time delay
static int tja11xxphy_c45_check_delay(struct mii_softc *phy, u32 delay);
static u64 tja11xxphy_c45_get_phase_shift(u64 phase_offset_raw);
static void tja11xxphy_c45_disable_delays(struct mii_softc *phy);
static void tja11xxphy_c45_set_delays(struct mii_softc *phy);
static int tja11xxphy_c45_get_delays(struct mii_softc *phy);

//soft reset
void tja11xxphy_c45_soft_reset(struct mii_softc *phy);

//config_aneg
//static int tja11xxphy_c45_config_aneg(struct mii_softc *phy);

static int tja11xxphy_probe(device_t);
static int tja11xxphy_attach(device_t);

static device_method_t tja11xxphy_methods[] = {
	/* device interface */
	DEVMETHOD(device_probe,		tja11xxphy_probe),
	DEVMETHOD(device_attach,	tja11xxphy_attach),
	DEVMETHOD(device_detach,	mii_phy_detach),
	DEVMETHOD(device_shutdown,	bus_generic_shutdown),
	DEVMETHOD_END
};

static driver_t tja11xxphy_driver = {
	"tja11xxphy",
	tja11xxphy_methods,
	sizeof(struct mii_softc)
};

DRIVER_MODULE(tja11xxphy, miibus, tja11xxphy_driver, 0, 0);

int tja11xxphy_service(struct mii_softc *, struct mii_data *, int);

void tja11xxphy_status(struct mii_softc *);

static const struct mii_phy_funcs tja11xxphy_funcs = {
	tja11xxphy_service,
	tja11xxphy_status,
	tja11xxphy_c45_soft_reset
};

static const struct mii_phydesc tja11xxphy[] = {
	MII_PHY_DESC(xxNXP, 1103),
	MII_PHY_DESC(xxNXP, 1120),
	MII_PHY_END
};

static int tja11xxphy_probe(device_t dev)
{
	return mii_phy_dev_probe(dev, tja11xxphy, BUS_PROBE_DEFAULT);
}

static int tja11xxphy_attach(device_t dev)
{
	struct mii_softc *sc;

	sc = device_get_softc(dev);

	mii_phy_dev_attach(dev, MIIF_NOMANPAUSE, &tja11xxphy_funcs, 0);

	tja11xxphy_c45_soft_reset(sc);

    tja11xxphy_c45_config_init(sc);

	device_printf(dev, "tja11xxphy init successfully\n");

#define ADD(m)          ifmedia_add(&sc->mii_pdata->mii_media, (m), 0, NULL)
	if(sc->mii_mpd_model == MII_MODEL_xxNXP_1120){
		ADD(IFM_MAKEWORD(IFM_ETHER, IFM_1000_T, IFM_FDX, sc->mii_inst));
		device_printf(dev, "1000baseT1-FDX\n");
	}else{
		ADD(IFM_MAKEWORD(IFM_ETHER, IFM_100_TX, IFM_FDX, sc->mii_inst));
		device_printf(dev, "100baseT1-FDX\n");
	}
#undef ADD
	MIIBUS_MEDIAINIT(sc->mii_dev);

	return (0);
}

int tja11xxphy_service(struct mii_softc *sc, struct mii_data *mii, int cmd)
{

	switch (cmd) {
	case MII_POLLSTAT:
			device_printf(sc->mii_dev, "MII_POLLSTAT\n");
			break;

	case MII_MEDIACHG:
			device_printf(sc->mii_dev, "MII_MEDIACHG\n");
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

void tja11xxphy_status(struct mii_softc *phy)
{
	struct mii_data *mii = phy->mii_pdata;
	//struct ifmedia_entry *ife = mii->mii_media.ifm_cur;

	//genphy_c45_read_link
	int val = PHY_READEXT(phy, CL45_MMD_PMAPMD, CL45_STAT1);

	if ((val < 0) || (!(val & CL45_AN_STAT1_LSTATUS))){
		mii->mii_media_active = IFM_NONE;
		mii->mii_media_status = 0;
		return;
	}

	mii->mii_media_status = IFM_AVALID;
	mii->mii_media_active = IFM_ETHER;

	//genphy_c45_read_pma
	val = PHY_READEXT(phy, CL45_MMD_PMAPMD, CL45_CTRL1);

	if (val < 0){
		mii->mii_media_active = IFM_NONE;
		mii->mii_media_status = 0;
		return;
	}

	switch (val & CL45_PMA_CTRL1_SPEEDSELEXT) {
		case CL45_PMA_CTRL1_100:
			mii->mii_media_active |= IFM_100_TX;
			mii->mii_media_status |= IFM_ACTIVE;
			break;
		case CL45_PMA_CTRL1_1000:
			mii->mii_media_active |= IFM_1000_T;
			mii->mii_media_status |= IFM_ACTIVE;
			break;
		default://never to this case
			mii->mii_media_active = IFM_NONE;
			mii->mii_media_status = 0;
			break;
	}

	mii->mii_media_active |= IFM_FDX;

}

/*
	mdio operation
*/

static int phy_read_mmd_poll_timeout(struct mii_softc *phy, int devad, int regnum, int cond,
                              uint32_t timeout_us, uint32_t delay_us)
{
    struct timeval start, now;
    int val;
    gettimeofday(&start, NULL);

    while (1) {
        val = PHY_READEXT(phy, devad, regnum);
        if (val < 0) {
            return val;
        }

        if (cond & val) {
            return 0;  
        }

        gettimeofday(&now, NULL);
        long elapsed_us = (now.tv_sec - start.tv_sec) * 1000000L +
                          (now.tv_usec - start.tv_usec);
        if (elapsed_us > timeout_us) {
            return -1;
        }

        DELAY(delay_us);
    }
}

static int phy_set_bits_mmd(struct mii_softc *phy, int devad, u32 regnum, u16 set)
{
	int new, ret;

	ret = PHY_READEXT(phy, devad, regnum);
	if (ret < 0)
		return ret;

	new = (ret & ~0) | set;
	if (new == ret)
		return 0;

	ret = PHY_WRITEEXT(phy, devad, regnum, new);

	return ret < 0 ? ret : 1;
}

static int phy_clear_bits_mmd(struct mii_softc *phy, int devad,
				     u32 regnum, u16 val)
{
	int value, ret;

	value = PHY_READEXT(phy, devad, regnum);
	if (value < 0)
		return value;

	value &= ~val;

	ret = PHY_WRITEEXT(phy, devad, regnum, value);
	if (ret < 0)
		return ret;

	return 0;
}

/*
	config_init
*/

static int tja11xxphy_c45_config_init(struct mii_softc *phy)
{
	int ret;

	ret = tja11xxphy_c45_config_enable(phy);

	if (ret) {
		device_printf(phy->mii_dev, "Failed to enable config\n");
		return ret;
	}

	/* Bug workaround for SJA1110 rev B: enable write access
	 * to MDIO_MMD_PMAPMD
	 */
	PHY_WRITEEXT(phy, CL45_MMD_VEND1, 0x01F8, 1);
	PHY_WRITEEXT(phy, CL45_MMD_VEND1, 0x01F9, 2);

	phy_set_bits_mmd(phy, CL45_MMD_VEND1, VEND1_PHY_CONFIG,
			 PHY_CONFIG_AUTO);

	ret = tja11xxphy_c45_set_phy_mode(phy);

	tja11xxphy_c45_counters_enable(phy);

	if (ret)
		return ret;

	return tja11xxphy_c45_start_op(phy);
}

static int tja11xxphy_c45_config_enable(struct mii_softc *phy)
{
	PHY_WRITEEXT(phy, CL45_MMD_VEND1, VEND1_DEVICE_CONTROL,
		      DEVICE_CONTROL_CONFIG_GLOBAL_EN |
		      DEVICE_CONTROL_CONFIG_ALL_EN);
	DELAY(450);

	PHY_WRITEEXT(phy, CL45_MMD_VEND1, VEND1_PORT_CONTROL,
		      PORT_CONTROL_EN);
	PHY_WRITEEXT(phy, CL45_MMD_VEND1, VEND1_PHY_CONTROL,
		      PHY_CONFIG_EN);
	PHY_WRITEEXT(phy, CL45_MMD_VEND1, VEND1_PORT_INFRA_CONTROL,
		      PORT_INFRA_CONTROL_EN);

	return 0;
}

static int tja11xxphy_c45_set_phy_mode(struct mii_softc *phy)
{
	struct dwceqos_softc *sc = device_get_softc(device_get_parent(phy->mii_dev));
	int ret;

	ret = PHY_READEXT(phy, CL45_MMD_VEND1, VEND1_ABILITIES); 
	device_printf(phy->mii_dev, "Clause 45 managed PHY abilities 0x%x\n", ret);

	switch (sc->phy_mode) {
	case MII_CONTYPE_RGMII:
		if (!(ret & RGMII_ABILITY)) {
			device_printf(phy->mii_dev, "rgmii mode not supported\n");
			return -EINVAL;
		}
		PHY_WRITEEXT(phy, CL45_MMD_VEND1, VEND1_MII_BASIC_CONFIG, 
			      MII_BASIC_CONFIG_RGMII);
		tja11xxphy_c45_disable_delays(phy); 
		break;
	case MII_CONTYPE_RGMII_ID:
	case MII_CONTYPE_RGMII_TXID:
	case MII_CONTYPE_RGMII_RXID:
		if (!(ret & RGMII_ID_ABILITY)) {
			device_printf(phy->mii_dev, "rgmii-id, rgmii-txid, rgmii-rxid modes are not supported\n");
			return -EINVAL;
		}
		PHY_WRITEEXT(phy, CL45_MMD_VEND1, VEND1_MII_BASIC_CONFIG,
			      MII_BASIC_CONFIG_RGMII);
		ret = tja11xxphy_c45_get_delays(phy);
		if (ret)
			return ret;

		tja11xxphy_c45_set_delays(phy);
		break;
	case MII_CONTYPE_MII:
		if (!(ret & MII_ABILITY)) {
			device_printf(phy->mii_dev, "mii mode not supported\n");
			return -EINVAL;
		}
		PHY_WRITEEXT(phy, CL45_MMD_VEND1, VEND1_MII_BASIC_CONFIG,
			      MII_BASIC_CONFIG_MII);
		break;
	case MII_CONTYPE_REVMII:
		if (!(ret & REVMII_ABILITY)) {
			device_printf(phy->mii_dev, "rev-mii mode not supported\n");
			return -EINVAL;
		}
		PHY_WRITEEXT(phy, CL45_MMD_VEND1, VEND1_MII_BASIC_CONFIG,
			      MII_BASIC_CONFIG_MII | MII_BASIC_CONFIG_REV);
		break;
	case MII_CONTYPE_RMII:
		if (!(ret & RMII_ABILITY)) {
			device_printf(phy->mii_dev, "rmii mode not supported\n");
			return -EINVAL;
		}

		PHY_WRITEEXT(phy, CL45_MMD_VEND1, VEND1_MII_BASIC_CONFIG,
			      MII_BASIC_CONFIG_RMII);
		break;
	case MII_CONTYPE_SGMII:
		if (!(ret & SGMII_ABILITY)) {
			device_printf(phy->mii_dev, "sgmii mode not supported\n");
			return -EINVAL;
		}
		PHY_WRITEEXT(phy, CL45_MMD_VEND1, VEND1_MII_BASIC_CONFIG,
			      MII_BASIC_CONFIG_SGMII);
		break;
	default:
		return -EINVAL;
	}

	return 0;
}

static void tja11xxphy_c45_counters_enable(struct mii_softc *phy)
{

	phy_set_bits_mmd(phy, CL45_MMD_VEND1, VEND1_LINK_DROP_COUNTER,
			 COUNTER_EN);

	if(phy->mii_mpd_model == MII_MODEL_xxNXP_1120){
		phy_set_bits_mmd(phy, CL45_MMD_VEND1, VEND1_SYMBOL_ERROR_CNT_XTD,
			 EXTENDED_CNT_EN);
		phy_set_bits_mmd(phy, CL45_MMD_VEND1, VEND1_MONITOR_STATUS,
			 MONITOR_RESET);
		phy_set_bits_mmd(phy, CL45_MMD_VEND1, VEND1_MONITOR_CONFIG,
			 ALL_FRAMES_CNT_EN | LOST_FRAMES_CNT_EN);
	}else{
		phy_set_bits_mmd(phy, CL45_MMD_VEND1, VEND1_RX_PREAMBLE_COUNT,
			 COUNTER_EN);
		phy_set_bits_mmd(phy, CL45_MMD_VEND1, VEND1_TX_PREAMBLE_COUNT,
			 COUNTER_EN);
		phy_set_bits_mmd(phy, CL45_MMD_VEND1, VEND1_RX_IPG_LENGTH,
			 COUNTER_EN);
		phy_set_bits_mmd(phy, CL45_MMD_VEND1, VEND1_TX_IPG_LENGTH,
			 COUNTER_EN);
	}

}

static int tja11xxphy_c45_start_op(struct mii_softc *phy)
{
    return phy_set_bits_mmd(phy, CL45_MMD_VEND1, VEND1_PHY_CONTROL, PHY_START_OP); 
}

/*
	time delay
*/

static int tja11xxphy_c45_check_delay(struct mii_softc *phy, u32 delay)
{
	if (delay < MIN_ID_PS) {
		device_printf(phy->mii_dev, "delay value smaller than %u\n", MIN_ID_PS);
		return -EINVAL;
	}

	if (delay > MAX_ID_PS) {
		device_printf(phy->mii_dev, "delay value higher than %u\n", MAX_ID_PS);
		return -EINVAL;
	}

	return 0;
}

static u64 tja11xxphy_c45_get_phase_shift(u64 phase_offset_raw)
{
	phase_offset_raw *= 10;
	phase_offset_raw -= 738;
	return div_u64(phase_offset_raw, 9);
}

static void tja11xxphy_c45_disable_delays(struct mii_softc *phy)
{
	phy_clear_bits_mmd(phy, CL45_MMD_VEND1, VEND1_TXID, ID_ENABLE);
	phy_clear_bits_mmd(phy, CL45_MMD_VEND1, VEND1_RXID, ID_ENABLE);
}

static void tja11xxphy_c45_set_delays(struct mii_softc *phy)
{
	struct dwceqos_softc *sc = device_get_softc(device_get_parent(phy->mii_dev));

	u64 degree;

	if (sc->phy_mode == MII_CONTYPE_RGMII_ID ||
	    sc->phy_mode == MII_CONTYPE_RGMII_TXID) {
		degree = div_u64(tx_delay, PS_PER_DEGREE);
		PHY_WRITEEXT(phy, CL45_MMD_VEND1, VEND1_TXID,
			      ID_ENABLE | tja11xxphy_c45_get_phase_shift(degree));
	} else {
		phy_clear_bits_mmd(phy, CL45_MMD_VEND1, VEND1_TXID,
				   ID_ENABLE);
	}

	if (sc->phy_mode == MII_CONTYPE_RGMII_ID ||
	    sc->phy_mode == MII_CONTYPE_RGMII_RXID) {
		degree = div_u64(rx_delay, PS_PER_DEGREE);
		PHY_WRITEEXT(phy, CL45_MMD_VEND1, VEND1_RXID,
			      ID_ENABLE | tja11xxphy_c45_get_phase_shift(degree));
	} else {
		phy_clear_bits_mmd(phy, CL45_MMD_VEND1, VEND1_RXID,
				   ID_ENABLE);
	}
}

static int tja11xxphy_c45_get_delays(struct mii_softc *phy)
{
	struct dwceqos_softc *sc = device_get_softc(device_get_parent(phy->mii_dev));
	int ret;
	phandle_t node;

	node = ofw_bus_get_node(device_get_parent(phy->mii_dev));


	if (sc->phy_mode == MII_CONTYPE_RGMII_ID ||
	    sc->phy_mode == MII_CONTYPE_RGMII_TXID) {
		// ret = OF_getencprop(node, "tx-internal-delay-ps", &tx_delay, sizeof(u64));
		// if (ret<0)
		//use the default value
			tx_delay = DEFAULT_ID_PS;

		ret = tja11xxphy_c45_check_delay(phy, tx_delay);
		if (ret<0) {
			device_printf(phy->mii_dev,
				   "tx-internal-delay-ps invalid value\n");
			return ret;
		}
	}

	if (sc->phy_mode == MII_CONTYPE_RGMII_ID ||
	    sc->phy_mode == MII_CONTYPE_RGMII_RXID) {
		// ret = OF_getencprop(node, "rx-internal-delay-ps", &rx_delay, sizeof(u64));
		// if (ret<0)
		//use the default value
			rx_delay = DEFAULT_ID_PS;

		ret = tja11xxphy_c45_check_delay(phy, rx_delay);
		if (ret<0) {
			device_printf(phy->mii_dev,
				   "rx-internal-delay-ps invalid value\n");
			return ret;
		}
	}

	return 0;
}

/*
	reset
*/

void tja11xxphy_c45_soft_reset(struct mii_softc *phy)
{

 	PHY_WRITEEXT(phy, CL45_MMD_VEND1, VEND1_DEVICE_CONTROL,
			    DEVICE_CONTROL_RESET); 

	DELAY(2050);

	phy_read_mmd_poll_timeout(phy, CL45_MMD_VEND1, 
					 VEND1_DEVICE_CONTROL,  DEVICE_CONTROL_RESET, 20000,
					 240000); 
}

/*
	config aneg
*/

// static int tja11xxphy_c45_config_aneg(struct mii_softc *phy)
// {
// 	int ctrl1, ctrl2, ret;
// 	struct mii_data *mii = phy->mii_pdata;

// 	ctrl1 = PHY_READEXT(phy, CL45_MMD_PMAPMD, CL45_CTRL1);
// 	if (ctrl1 < 0)
// 		return ctrl1;

// 	ctrl2 = PHY_READEXT(phy, CL45_MMD_PMAPMD, CL45_CTRL2);
// 	if (ctrl2 < 0)
// 		return ctrl2;

// 	ctrl1 &= ~(CL45_PMA_CTRL1_SPEEDSELEXT | 0x003c);
// 	/*
// 	 * PMA/PMD type selection is 1.7.5:0 not 1.7.3:0.  See 45.2.1.6.1
// 	 * in 802.3-2012 and 802.3-2015.
// 	 */
// 	ctrl2 &= ~(CL45_PMA_CTRL2_TYPE | 0x30);

// 	if((mii->mii_media_active & IFM_100_T1) == IFM_100_T1){
// 		ctrl1 |= 0x2000;
// 		ctrl2 |= 0x000e;
// 	}else if((mii->mii_media_active & IFM_1000_T1) == IFM_1000_T1){
// 		ctrl1 |= 0x0040;
// 		/* Assume 1000base-T */
// 		ctrl2 |= 0x000c;
// 	}

// 	ret = PHY_WRITEEXT(phy, CL45_MMD_PMAPMD, CL45_CTRL1, ctrl1);
// 	if (ret < 0)
// 		return ret;

// 	ret = PHY_WRITEEXT(phy, CL45_MMD_PMAPMD, CL45_CTRL2, ctrl2);
// 	if (ret < 0)
// 		return ret;

// 	return ret;
// }