/*
 * Copyright (c) 2023, QNX Software Systems. All Rights Reserved.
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

#if 0
#include <sys/param.h>
#include <sys/systm.h>
#include <sys/kernel.h>
#include <sys/module.h>
#include <sys/bus.h>
#include <sys/rman.h>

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

#include <dev/ofw/ofw_bus.h>
#include <dev/ofw/ofw_bus_subr.h>

#include <machine/bus.h>

#include <dev/extres/syscon/syscon.h>
#include "syscon_if.h"

#include "opt_platform.h"

#include <if_dwceqosvar.h>
#include "dwceqos.h"
#include "imx_ccm.h"

static struct ofw_compat_data imx_ccm_compat_data[] = {
	{"fsl,imx8mp-ccm", 1},
	{"fsl,imx93-ccm", 1},
	{NULL,             0}
};

/* used by aarch64 bus Alloc Resources */
struct resource_spec imx_ccm_spec[] = {
	{ SYS_RES_MEMORY,	0,	RF_ACTIVE },
	{ -1, 0 }
};

struct imx_ccm_softc *imx_ccm_sc = NULL;

static int
imx_ccm_probe(device_t dev)
{
	if (!ofw_bus_status_okay(dev)) {
		return (ENXIO);
	}

	if (ofw_bus_search_compatible(dev, imx_ccm_compat_data)->ocd_data == 0) {
		return (ENXIO);
	}

	device_set_desc(dev, "NXP i.MX Clock Control Module");

	return (BUS_PROBE_DEFAULT);
}

static int
imx_ccm_detach(device_t dev)
{
	struct imx_ccm_softc *sc;

	sc = device_get_softc(dev);

	if (sc->res != NULL) {
		bus_release_resource(dev, imx_ccm_spec->type, imx_ccm_spec->rid, sc->res);
	}

	imx_ccm_sc = NULL;

	return (0);
}

static int
imx_ccm_attach(device_t dev)
{
	struct imx_ccm_softc *sc;
	int error = 0;
	device_t analog_dev;
	phandle_t node;
	phandle_t analog;

	sc = device_get_softc(dev);

	if (imx_ccm_sc != NULL) {
		device_printf(dev, "imx_ccm device has already been attached\n");
		return ENOTSUP;
	} else {
		imx_ccm_sc = sc;
	}
	sc->dev = dev;

	sc->res = bus_alloc_resource_any(dev, imx_ccm_spec->type,
	    &imx_ccm_spec->rid, imx_ccm_spec->flags);
	if (sc->res == NULL) {
		device_printf(dev, "could not allocate resources\n");
		error = ENXIO;
		goto fail;
	}

	node = ofw_bus_get_node(device_get_parent(dev));
	if (ofw_bus_is_compatible(dev, "fsl,imx8mp-ccm")) {
		sc->ccm_type = IMX8MP_CCM;
		analog = ofw_bus_find_compatible(node, "fsl,imx8mp-anatop");
	} else if (ofw_bus_is_compatible(dev, "fsl,imx93-ccm")) {
		sc->ccm_type = IMX93_CCM;
		analog = ofw_bus_find_compatible(node, "fsl,imx93-anatop");
	} else {
		device_printf(dev, "Unsupported CCM module\n");
		error = ENODEV;
		goto fail;
	}

	if (analog != 0) {
		analog_dev = ofw_bus_find_child_device_by_phandle(device_get_parent(dev), analog);
		if (analog_dev == NULL) {
			device_printf(dev, "Cannot find the device of anatop module\n");
			error = ENXIO;
			goto fail;
		}
		node = ofw_bus_get_node(analog_dev);
		if (syscon_get_by_ofw_node(dev, node, &sc->anatop)) {
			device_printf(dev, "Cannot find syscon for anatop\n");
			error = ENODEV;
			goto fail;
		}
	} else {
		device_printf(dev, "Cannot find anatop module\n");
		error = ENODEV;
		goto fail;
	}

fail:
	if (error != 0) {
		device_printf(dev, "%s failed with error: detaching %d\n", __func__, error);
		imx_ccm_detach(dev);
	}
	return error;
}

unsigned long
imx_ccm_read_clock_from_pll(uint8_t clk_root_idx)
{
	unsigned long inp_freq = 0;

	if (imx_ccm_sc == NULL) {
		printf("imx_ccm does not exist\n");
		return 0;
	}

	switch (imx_ccm_sc->ccm_type) {
	case IMX8MP_CCM:
		inp_freq = imx8mp_ccm_read_clock_from_pll(imx_ccm_sc, clk_root_idx);
		break;
	case IMX93_CCM:
		inp_freq = imx93_ccm_read_clock_from_pll(imx_ccm_sc, clk_root_idx);
		break;
	default:
		break;
	}
	return inp_freq;
	return 0;
}

void
imx_ccm_set_clk_div(const unsigned long vco, const unsigned long dclk, uint8_t clk_root_idx)
{
	if (imx_ccm_sc == NULL) {
		printf("imx_ccm does not exist\n");
		return;
	}

	switch (imx_ccm_sc->ccm_type) {
	case IMX8MP_CCM:
		imx8mp_ccm_set_clk_div(imx_ccm_sc, vco, dclk, clk_root_idx);
		break;
	case IMX93_CCM:
		DEVPRINTF(imx_ccm_sc->dev, "iMX93 supports MAC RGMII TX CLK auto adjustment\n");
		break;
	default:
		break;
	}
}

static device_method_t imx_ccm_methods[] = {
	/* Device interface */
	DEVMETHOD(device_probe,  imx_ccm_probe),
	DEVMETHOD(device_attach, imx_ccm_attach),
	DEVMETHOD(device_detach, imx_ccm_detach),

	DEVMETHOD_END
};

static driver_t imx_ccm_driver = {
	"imx_ccm",
	imx_ccm_methods,
	sizeof(struct imx_ccm_softc)
};

static devclass_t imx_ccm_devclass;

DRIVER_MODULE_ORDERED(imx_ccm, simplebus, imx_ccm_driver, imx_ccm_devclass, 0, 0, SI_ORDER_MIDDLE);
#else
#include <stdint.h>
#include "imx_ccm.h"
unsigned long
imx_ccm_read_clock_from_pll(uint8_t clk_root_idx)
{
	return 0;
}
void imx_ccm_set_clk_div(const unsigned long vco, const unsigned long dclk, uint8_t clk_root_idx)
{

}
#endif
