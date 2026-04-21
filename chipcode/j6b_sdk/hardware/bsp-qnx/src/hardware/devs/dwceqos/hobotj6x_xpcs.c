/*
 * Copyright (c) 2024, QNX Software Systems. All Rights Reserved.
 *
 * You must obtain a written license from and pay applicable license fees to QNX
 * Software Systems before you may reproduce, modify or distribute this software,
 * or any work that includes all or part of this software. Free development
 * licenses are available for evaluation and non-commercial purposes. For more
 * information visit http://licensing.qnx.com or email licensing@qnx.com.
 *
 * This file may contain contributions from others. Please review this entire
 * file for other proprietary rights or license notices, as well as the QNX
 * Development Suite License Guide at http://licensing.qnx.com/license-guide/
 * for other information.
 */
/*
 * 10G Physical coding Sublayer, between the mac layer and the PHY layer,
 * config xpcs and indirectly configure serdes phy, for support sgmii
 */

#include <sys/param.h>
#include <sys/kernel.h>
#include <sys/module.h>
#include <sys/bus.h>
#include <sys/rman.h>
#include <net/if_types.h>
#include <dev/ofw/ofw_bus.h>
#include <dev/ofw/ofw_bus_subr.h>
#include <machine/bus.h>

#include "hobotj6x_xpcs.h"

static struct ofw_compat_data xpcs_hj6_compat_data[] = {
	{"hobot-uio", 1},
	{NULL,        0}
};

/* used by aarch64 bus Alloc Resources */
struct resource_spec xpcs_hj6_spec[] = {
	{ SYS_RES_MEMORY, 0, RF_ACTIVE },
	{ -1, 0 }
};

static void
xpcs_set_speed(device_t dev, int speed)
{
	uint32_t val;
	struct xpcs_hj6_softc *sc;

	sc = device_get_softc(dev);

	val = XPCS_READ4(sc, XPCS_SR_MII_CTRL);
	switch (speed) {
	case SPEED_1000:
		val &= ~(SR_MII_CTRL_S13 | SR_MII_CTRL_S6 | SR_MII_CTRL_S5);
		val |= SR_MII_CTRL_S6;
		break;
	case SPEED_100:
		val &= ~(SR_MII_CTRL_S13 | SR_MII_CTRL_S6 | SR_MII_CTRL_S5);
		val |= SR_MII_CTRL_S13;
		break;
	case SPEED_10:
		val &= ~(SR_MII_CTRL_S13 | SR_MII_CTRL_S6 | SR_MII_CTRL_S5);
		break;
	default:
		device_printf(dev, "xpcs speed is out of range\n");
		return;
	}
	XPCS_WRITE4(sc, XPCS_SR_MII_CTRL, val);

	return;
}

/* check spcs bits */
static int
xpcs_wait_bits(device_t dev, unsigned int reg,  unsigned int mask, unsigned int bits)
{
	int cnt = 300;
	struct xpcs_hj6_softc *sc;

	sc = device_get_softc(dev);

	while (--cnt) {
		if ((XPCS_READ4(sc, reg) & mask) == bits) {
			break;
		}
		DELAY_MSEC(1);
	}

	if (cnt <= 0) {
		device_printf(dev, "%s: Chip will not come out of reset\n", __func__);
		return ETIMEDOUT;
	}

	return 0;
}

static int
xpcs_config_sgmii(device_t dev)
{
	uint32_t val;
	int      ret = 0;
	struct xpcs_hj6_softc *sc;

	sc = device_get_softc(dev);

	/* wait power good */
	ret = xpcs_wait_bits(dev, XPCS_VR_MII_DIG_STS, VR_MII_DIG_STS_PSEQ_STATE_MASK, VR_MII_DIG_STS_PSEQ_STATE);
	if (ret < 0) {
		device_printf(dev, "xpcs power good timeout\n");
		return ret;
	}

	/* enable the rx_sync_ctl */
	val = XPCS_READ4(sc, XPCS_VR_MII_DBG_CTRL);
	val |= XPCS_DBG_CTRL_RX_SYNC_CTL;
	XPCS_WRITE4(sc, XPCS_VR_MII_DBG_CTRL, val);

	/* sgmii mac mode */
	val = XPCS_READ4(sc, XPCS_VR_MII_AN_CTRL);
	val &= ~ VR_MII_AN_CTR_PCS_MODE_MASK;
	val |= VR_MII_AN_CTR_PCS_MODE;
	XPCS_WRITE4(sc, XPCS_VR_MII_AN_CTRL, val);

	/* speed */
	xpcs_set_speed(dev, SPEED_1000);

	/* AN */
	val = XPCS_READ4(sc, XPCS_SR_MII_CTRL);
	val &= ~ SR_MII_CTRL_AN_ENABLE;
	XPCS_WRITE4(sc, XPCS_SR_MII_CTRL, val);
	ret = xpcs_wait_bits(dev, XPCS_SR_MII_STS, XPCS_MII_STS_LINK_STS, XPCS_MII_STS_LINK_STS);
	if (ret < 0) {
		device_printf(dev, "serdes phy rx link up fail\n");
	}

	return ret;
}


static int
xpcs_hj6_probe(device_t dev)
{
	char tag[32] = {0};
	char *dev_tag = "hsi_xpcs";
	ssize_t s;

	if (!ofw_bus_status_okay(dev)) {
		return (ENXIO);
	}

	if (ofw_bus_search_compatible(dev, xpcs_hj6_compat_data)->ocd_data == 0) {
		return (ENXIO);
	}

	/* get tag from dtb */
	s = device_get_property(dev, "tag", tag, sizeof(tag), DEVICE_PROP_BUFFER);
	if (s == -1) {
		device_printf(dev, "%s: '%s' has no 'tag' property, s %zd\n",
		    __func__, ofw_bus_get_name(dev), s);
		return (ENXIO);
	}

	/* check dtb,find hsi_xpcs. */
	if (strncmp(tag, dev_tag, strlen(dev_tag)) != 0) {
		return (ENXIO);
	}

	device_set_desc(dev, "Hobot J6x XPCS Module");

	return (BUS_PROBE_DEFAULT);
}

static int
xpcs_hj6_detach(device_t dev)
{
	struct xpcs_hj6_softc *sc;

	sc = device_get_softc(dev);

	if (sc->res != NULL) {
		bus_release_resource(dev, xpcs_hj6_spec->type, xpcs_hj6_spec->rid, sc->res);
	}

	return (0);
}

static int
xpcs_hj6_attach(device_t dev)
{
	struct xpcs_hj6_softc *sc;
	int error = 0;

	sc = device_get_softc(dev);
	sc->dev = dev;
	sc->res = bus_alloc_resource_any(dev, xpcs_hj6_spec->type,
	    &xpcs_hj6_spec->rid, xpcs_hj6_spec->flags);
	if (sc->res == NULL) {
		device_printf(dev, "could not allocate resources\n");
		error = ENXIO;
		goto fail;
	}

	xpcs_config_sgmii(dev);
fail:
	if (error != 0) {
		device_printf(dev, "%s failed with error: detaching %d\n", __func__, error);
		xpcs_hj6_detach(dev);
	}
	return error;
}

static device_method_t xpcs_hj6_methods[] = {
	/* device interface */
	DEVMETHOD(device_probe,  xpcs_hj6_probe),
	DEVMETHOD(device_attach, xpcs_hj6_attach),
	DEVMETHOD(device_detach, xpcs_hj6_detach),
	DEVMETHOD_END
};

static driver_t xpcs_hj6_driver = {
	"xpcs_hj6",
	xpcs_hj6_methods,
	sizeof(struct xpcs_hj6_softc)
};

static devclass_t xpcs_hj6_devclass;

DRIVER_MODULE_ORDERED(xpcs_hj6, simplebus, xpcs_hj6_driver,xpcs_hj6_devclass, 0, 0, SI_ORDER_MIDDLE);
