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
#include <dev/fdt/fdt_common.h>
#include <if_dwceqosvar.h>
#include <dev/mii/mii.h>
#include <dev/mii/miivar.h>
#include <dev/mii/mii_fdt.h>
#include <qnx/qnx_modload.h>
#include <qnx/qnx_smmu.h>

#include <dev/ofw/ofw_bus.h>
#include <dev/ofw/ofw_bus_subr.h>
#include <dev/ofw/openfirm.h>

#include "dwceqos.h"
#include "dwceqos_if.h"
//#include "imx_ccm.h"
#include "mdio_if.h"
#include "miibus_if.h"
extern int iolevel;
extern int g_disable_iolevel_check;
#define	FDT_MODEL_LEN	80

static struct ofw_compat_data compat_data[] = {
	{"nxp,s32cc-dwmac", DEVICE_TYPE_S32G2},
	{"fsl,s32cc-dwmac", DEVICE_TYPE_S32G2},
	{"nxp,imx8mp-dwmac-eqos", DEVICE_TYPE_IMX},
	{"nxp,imx93-dwmac-eqos", DEVICE_TYPE_IMX},
	{"hobot,hobot_gmac", DEVICE_TYPE_HJ6},
	{NULL,             0}
};

/* used by aarch64 bus Alloc Resources */
struct resource_spec dwceqos_spec[] = {
	{ SYS_RES_MEMORY,	0,	RF_ACTIVE | RF_SHAREABLE },
	RESOURCE_SPEC_END
};
struct resource_spec dwceqos_irq_spec[] = {
	{ SYS_RES_IRQ,		0,	RF_ACTIVE },
	{ SYS_RES_IRQ,		1,	RF_ACTIVE | RF_OPTIONAL },
	RESOURCE_SPEC_END
};

static int
dwceqos_mmio_probe(device_t dev)
{
	if (!ofw_bus_status_okay(dev)) {
		return (ENXIO);
	}

	if (ofw_bus_search_compatible(dev, compat_data)->ocd_data == 0) {
		return (ENXIO);
	}
	device_set_desc(dev, "Gigabit Ethernet Controller");

	return (BUS_PROBE_DEFAULT);
}

static void
dwceqos_mmio_set_device_type(device_t dev)
{
	struct dwceqos_softc *sc;
	phandle_t root;
	ssize_t len;
	char fdt_model[FDT_MODEL_LEN];

	sc = device_get_softc(dev);

	sc->device_type = ofw_bus_search_compatible(dev, compat_data)->ocd_data;

	/* For S32G targets, get device model to check for S32G3 */
	if (sc->device_type == DEVICE_TYPE_S32G2) {
		root = OF_finddevice("/");
		len = OF_getproplen(root, "model");
		bzero(fdt_model, FDT_MODEL_LEN);
		if (len > 0 && len <= FDT_MODEL_LEN) {
			OF_getprop(root, "model", fdt_model, FDT_MODEL_LEN);
			device_printf(dev, "FDT_MODEL: %s\n", fdt_model);
			if (strstr(fdt_model, "S32G3") != NULL) {
				sc->device_type = DEVICE_TYPE_S32G3;
			}
		}
	}
	if (bootverbose || (debug > 0)) {
		switch (sc->device_type) {
		case DEVICE_TYPE_S32G2:
			device_printf(dev, "Device type = S32G2\n");
			break;
		case DEVICE_TYPE_IMX:
			device_printf(dev, "Device type = IMX\n");
			break;
		case DEVICE_TYPE_S32G3:
			device_printf(dev, "Device type = S32G3\n");
			break;
		default:
			device_printf(dev, "Device type = unknown / uncased\n");
			break;
		}
	}
}

static int
dwceqos_mmio_get_phyinfo(device_t dev)
{
	phandle_t node;
	phandle_t child_node;
	struct dwceqos_softc *sc;

	/* 1000baseT as default. */
	int  speed = 1000;
	int  duplex = 0;

	sc = device_get_softc(dev);

	node = ofw_bus_get_node(sc->dev);
	if (node == -1) {
		device_printf(sc->dev, "Can't find ofw bus node\n");
		return ENXIO;
	}

	sc->phy_mode = mii_fdt_get_contype(node);
	if (sc->phy_mode == MII_CONTYPE_UNKNOWN) {
		device_printf(sc->dev, "No valid 'phy-mode' "
		    "property found in FDT data for device.\n");
		return ENOATTR;
	}

	child_node = ofw_bus_find_child(node, "fixed-link");
	if (child_node == 0) {
		sc->fixed_link = 0;
		if (fdt_get_phyaddr(node, sc->dev, &sc->phynum, NULL) != 0) {
			sc->phynum = MII_PHY_ANY;
		}
		DEVPRINTF(sc->dev, "phy_mode:%d phynum:%d\n",
		    sc->phy_mode, sc->phynum);

	} else {
		sc->fixed_link = 1;
		sc->phynum = MII_PHY_ANY;
		OF_getencprop(child_node, "speed", &speed, sizeof(int));

		if (OF_hasprop(child_node, "full-duplex")) {
			duplex = 1;
		}
		DEVPRINTF(sc->dev, "fixed link Speed %d %s, phy_mode:%d \n",
		    speed, duplex == 1? "Full duplex" : "Half duplex",
		    sc->phy_mode);
	}

	sc->media_rate = speed;
	sc->duplex = duplex;

	if (ofw_bus_is_compatible(sc->dev, "nxp,imx93-dwmac-eqos")) {
		sc->mac_rgmii_txclk_supports_auto_adj = TRUE;
	} else {
		sc->mac_rgmii_txclk_supports_auto_adj = FALSE;
	}

	return 0;
}

/*
 * PLL _SET_ handling functions for S32G clock
 */
static int
dwceqos_set_s32g_pllodiv(device_t dev, uintptr_t pll_base, int pllodivnum, uint32_t divider)
{
	struct dwceqos_softc *sc;
	uint32_t div;
	int cnt;
	sc = device_get_softc(dev);

	/* Confirm that PLLODIV_n[DE] = 0 */
	div = *(volatile uint32_t *)(pll_base + PLLODIV(pllodivnum));
	div &= ~DE;
	*(volatile uint32_t *)(pll_base + PLLODIV(pllodivnum)) = div;
	/* Confirm that PLLCR[PLLPD] = 1 (PLL power down) */
	*(volatile uint32_t *)(pll_base + S32G_PLLDIG_PLLCR) = S32G_PLLDIG_PLLCR_PLLPD;
	/* Program field PLLODIV_n[DIV] to the desired value. */
	div = ((divider<<DIV_SHIFT) & DIV_MASK);
	*(volatile uint32_t *)(pll_base + PLLODIV(pllodivnum)) = (div);
	DELAY_USEC(3);
	/* Write PLLCR[PLLPD] = 0 */
	*(volatile uint32_t *)(pll_base + S32G_PLLDIG_PLLCR) = 0;
	/* Wait for field PLLSR[LOCK] */
	cnt = 500;
	while (--cnt) {
		if (*(volatile uint32_t *)(pll_base + S32G_PLLDIG_PLLSR) & S32G_PLLDIG_PLLSR_LOCK) {
			 break;
		}
		DELAY_MSEC(1);
	}
	if (cnt <= 0) {
		 device_printf(sc->dev, "%s: Could not enable PLL\n", __func__);
		 return EIO;
	}
	*(volatile uint32_t *)(pll_base + PLLODIV(pllodivnum)) = (div | DE);

	return 0;
}

static void
dwceqos_set_s32g_mux(device_t dev, uint32_t divider)
{
	uintptr_t mux_base;
	uint64_t mux_pbase;
	uint32_t mux_reg;
	struct dwceqos_softc *sc;

	sc = device_get_softc(dev);

	switch (sc->device_type) {
	case DEVICE_TYPE_S32G2:
		mux_pbase = S32G_CLOCK_MUX_BASE;
		mux_reg = CGM0_MUX_10_DC_0;
		break;
	case DEVICE_TYPE_S32G3:
		mux_pbase = S32G3_CLOCK_MUX_BASE;
		mux_reg = CGM6_MUX_1_DC_0;
		break;
	default:
		device_printf(dev, "device_type not handled in %s [%d]\n",
		    __func__, sc->device_type);
		return;
	}

	mux_base = mmap_device_io(S32G_CLOCK_MUX_MEM_LEN, mux_pbase);
	if (mux_base == MAP_DEVICE_FAILED) {
		device_printf(dev, "%s: mmap_device_io() for S32G MUX registers failed\n", __func__);
		goto fail;
	}
	*(volatile uint32_t *)(mux_base + mux_reg) = (divider<<S32G_MUX_DIV_SHIFT | DE);

fail:
	if (mux_base != MAP_DEVICE_FAILED) {
		munmap_device_io (mux_base, S32G_CLOCK_MUX_MEM_LEN);
	}

}

/*
 * Called from _attach for S32G
 */
static void
dwceqos_set_s32g_clk_div(device_t dev, unsigned long dclk)
{
	struct dwceqos_softc *sc;
	uintptr_t pll_base;
	uint32_t divider;
	uint32_t divider2 = 0;

	sc = device_get_softc(dev);

	if(sc->vco == 0) {
		return;
	}

	if (sc->device_type == DEVICE_TYPE_S32G3) {
		if ((g_disable_iolevel_check == 0) && (iolevel < 2)) {
			device_printf(sc->dev,
			    "iolevel is insufficient to set clock mux [%d]\n",
			    iolevel);
			return;
		}
	}

	pll_base = mmap_device_io(S32G_PERIPH_PLL_MEM_LEN, S32G_PERIPH_PLL_BASE);
	if (pll_base == MAP_DEVICE_FAILED) {
		device_printf(dev, "%s: mmap_device_io() for S32G PLL registers failed\n", __func__);
		goto fail;
	}
	divider = sc->vco / dclk - 1;
	if(divider > 0xff) {
		divider++;
		for(divider2=2; divider2<=0xff; divider2++) {
			if ((divider%divider2 == 0) && ((divider / divider2) <= 0xff)) {
				divider = divider/divider2 - 1;
				divider2--;
				break;
			}
		}
	}
	dwceqos_set_s32g_mux(dev, divider2);
	if (dwceqos_set_s32g_pllodiv(dev, pll_base, 5, divider) != EOK) {
		device_printf(dev, "%s: error from pllodiv\n", __func__);
		goto fail;
	}

fail:
	if (pll_base != MAP_DEVICE_FAILED) {
		munmap_device_io (pll_base, S32G_PERIPH_PLL_MEM_LEN);
	}
}

/*
 * PLL _READ_ handling functions for S32G clock
 * Called from _attach for S32G
 */
static unsigned long
dwceqos_read_s32g_clock_from_pll(device_t dev)
{
	struct dwceqos_softc *sc;
	uintptr_t pll_base;
	uint32_t pllclkmux = 0;
	unsigned long ref_rate = 0;
	unsigned long clk_rate = 0;

	uint32_t rdiv = 0, mfi = 0, mfn = 0;
	uint32_t plldv = 0;
	uint32_t pllfd = 0;

	sc = device_get_softc(dev);

	pll_base = mmap_device_io(S32G_PERIPH_PLL_MEM_LEN, S32G_PERIPH_PLL_BASE);
	if (pll_base == MAP_DEVICE_FAILED) {
		device_printf(dev, "%s: mmap_device_io() for S32G PLL registers failed\n", __func__);
		goto fail;
	}
	/* Figure out Reference clock */
	pllclkmux = *(volatile uint32_t *)(pll_base + S32G_PLLDIG_PLLCLKMUX);
	if(pllclkmux & S32G_PLLDIG_PLLCLKMUX_REFCLKSEL_SET_XOSC) {
		ref_rate = FXOSC_CLK;
	} else {
		ref_rate = FIRC_CLK;
	}

	/* Calculate PLL VCO_CLK */
	plldv = *(volatile uint32_t *)(pll_base + S32G_PLLDIG_PLLDV);
	rdiv = (plldv & S32G_PLLDIG_PLLDV_RDIV_MASK) >> S32G_PLLDIG_PLLDV_RDIV_OFFSET;
	mfi = (plldv & S32G_PLLDIG_PLLDV_MFI_MASK);

	pllfd = *(volatile uint32_t *)(pll_base + S32G_PLLDIG_PLLFD);
	mfn = (pllfd & S32G_PLLDIG_PLLFD_MFN_MASK);

	/* According to RM, RDIV=0 means divider is 1 */
	if (rdiv == 0) {
		rdiv = 1;
	}

	clk_rate = (ref_rate * (18432 * mfi + mfn)) / (18432 * rdiv);
fail:
	if (pll_base != MAP_DEVICE_FAILED) {
		munmap_device_io (pll_base, S32G_PERIPH_PLL_MEM_LEN);
	}

	return (clk_rate);
}

static uint32_t
dwceqos_s32g_ptp_read_clock_from_pll(struct dwceqos_softc *const sc)
{
	uintptr_t pll_base;
	uint32_t clk_div_mul, div, pll_clk_mux;
	uint32_t multiplier, divider;
	uint32_t ptp_clk_rate = 0;

	pll_base = mmap_device_io(0x100, S32G_PERIPH_PLL_BASE);
	if (pll_base == MAP_DEVICE_FAILED) {
		device_printf(sc->dev,
		    "%s: mmap_device_io() for S32G PLL registers failed",
		    __func__);
		return (ptp_clk_rate);
	}
	clk_div_mul = *(volatile uint32_t *)(pll_base + S32G_PLLDIV);
	div = *(volatile uint32_t *)(pll_base + PLLODIV_4);
	pll_clk_mux = *(volatile uint32_t *)(pll_base + S32G_PLLCLCKMUX);
	if ((div & DE) && (pll_clk_mux & REFCLKSEL)) {
		multiplier = clk_div_mul & MFI_MASK;
		divider = ((div & DIV_MASK)>>DIV_SHIFT) + 1;
		/* divider will always be set to at least 1 */
		ptp_clk_rate = (uint32_t)((double)FXOSC_CLOCK)*
		    (((double)multiplier)/((double)divider));
	}

	munmap_device_io(pll_base, 0x100);

	return (ptp_clk_rate);
}

static phandle_t
dwceqos_fdt_find_child_node(phandle_t node, const char *child_name)
{
	phandle_t child;
	char *name;

	for (child = OF_child(node); child != 0; child = OF_peer(child)) {
		if (OF_getprop_alloc(child, "name", (void **)&name) < 0) {
			continue;
		}
		if (strncmp(child_name, name, strlen(child_name)) != 0) {
			OF_prop_free(name);
			continue;
		} else {
			OF_prop_free(name);
			break;
		}
	}
	return child;
}

static const struct ofw_bus_devinfo *
dwceqos_get_devinfo(device_t bus __unused, device_t child)
{
	struct ofw_bus_devinfo	*ndi = NULL;

	ndi = device_get_ivars(child);

	return (ndi);
}

static int
dwceqos_add_mdio_device(device_t dev)
{
	struct dwceqos_softc *sc;
	phandle_t node, mdio_node;
	struct ofw_bus_devinfo *mdio_node_dinfo;
	device_t mdio_child;
	int error = 0;

	sc = device_get_softc(dev);
	sc->is_mii_bus_server = false;

	node = ofw_bus_get_node(dev);
	if (node == -1) {
		device_printf(dev, "Can't find ofw bus node\n");
		error = ENXIO;
		goto fail;
	}

	mdio_node = dwceqos_fdt_find_child_node(node, "mdio");
	if (mdio_node == 0) {
		device_printf(dev, "Can't find ethernet-ports node\n");
		error = ENXIO;
		goto fail;
	}

	mdio_node_dinfo = malloc(sizeof(*mdio_node_dinfo), M_DEVBUF, M_WAITOK | M_ZERO);
	if (ofw_bus_gen_setup_devinfo(mdio_node_dinfo, mdio_node) != 0) {
		device_printf(dev, "ofw_bus_gen_setup_devinfo fails\n");
		free(mdio_node_dinfo, M_DEVBUF);
		error = ENXIO;
		goto fail;
	}

	mdio_child = device_add_child(dev, "dwceqos_mdio", -1);

	if (mdio_child == NULL) {
		device_printf(dev, "mdio_dev addition failed\n");
		error = ENOMEM;
		ofw_bus_gen_destroy_devinfo(mdio_node_dinfo);
		free(mdio_node_dinfo, M_DEVBUF);
		goto fail;
	}

	sc->mdio_dev = mdio_child;
	sc->is_mii_bus_server = true;
	device_set_ivars(mdio_child, mdio_node_dinfo);
	bus_generic_probe(dev);
	bus_generic_attach(dev);

fail:
	if (error != 0) {
		device_printf(dev, "%s failed with error:  %d\n", __func__, error);
	}
	return error;
}

static int
dwceqos_find_hetero_mii_res(struct dwceqos_softc *sc)
{
	phandle_t node, phy_node, parent;
	pcell_t phy_handle;
	device_t mdio_dev;

	sc->mdio_dev = NULL;
	if ((node = ofw_bus_get_node(sc->dev)) == -1) {
		device_printf(sc->dev, "Impossible: Can't find ofw bus node\n");
		return (ENXIO);
	}

	if (OF_getencprop(node, "phy-handle", (void *)&phy_handle,sizeof(phy_handle)) <= 0) {
		device_printf(sc->dev, "error in getting prop phy-handle\n");
		return (ENXIO);
	}

	phy_node = OF_node_from_xref(phy_handle);

	/* Get the ancestor of the phynode with phy-handle */
	parent = OF_parent(phy_node);
	if (parent == 0) {
		device_printf(sc->dev, "error getting parent handle\n");
		return (ENXIO);
	}

	mdio_dev = OF_device_from_xref(parent);

	if (mdio_dev != NULL) {
		device_printf(sc->dev, "Found MDIO driver for current phy.\n");
		sc->mdio_dev = mdio_dev;
	} else {
		device_printf(sc->dev, "No standalone MDIO driver exists.\n");
		return (ENXIO);
	}

	return (0);
}

/*
 * Allocate and Release Bus Resources for aarch64
 *   :for Open Firmware (OFW) bus interfaces
 */
static int
dwceqos_mmio_bus_alloc_resources(device_t dev)
{
	struct dwceqos_softc *sc;
	int error = 0;

	sc = device_get_softc(dev);

	sc->res = bus_alloc_resource_any(dev, dwceqos_spec->type,
	    &dwceqos_spec->rid, dwceqos_spec->flags);
	if (sc->res == NULL) {
		device_printf(dev, "could not allocate resources\n");
		error = ENXIO;
		goto fail;
	} else {
		DEVPRINTF(dev,  "allocated bus resources\n");
	}

	if (bus_alloc_resources(dev, dwceqos_irq_spec, sc->irq_res)) {
		device_printf(dev, "could not allocate interrupt resources\n");
		error = ENXIO;
		goto fail;
	} else {
		DEVPRINTF(dev,  "allocated interrupt resources\n");
	}

	add_mmio_smmu(rman_get_start(sc->res), rman_get_size(sc->res));

	if (sc->fixed_link == 0) {
		error = dwceqos_add_mdio_device(dev);
		if (error != 0) {
			error = dwceqos_find_hetero_mii_res(sc);
		}
	}

fail:
	return error;
}

static void
dwceqos_mmio_bus_release_resources(device_t dev)
{
	struct dwceqos_softc *sc;
	int irq_idx;

	sc = device_get_softc(dev);

	del_mmio_smmu(rman_get_start(sc->res), rman_get_size(sc->res));

	/* Release bus resources. */
	for (irq_idx = 0; irq_idx < DWCEQOS_MAX_IRQ_NUM; irq_idx++) {
		if (sc->intr_cookie[irq_idx] != NULL) {
			bus_teardown_intr(dev, sc->irq_res[irq_idx],
			    sc->intr_cookie[irq_idx]);
			sc->intr_cookie[irq_idx] = NULL;
		}
	}
	bus_release_resources(dev, dwceqos_irq_spec, sc->irq_res);

	if (sc->res != NULL) {
		bus_release_resource(dev, dwceqos_spec->type, dwceqos_spec->rid, sc->res);
	}
}

static int
dwceqos_mmio_setup_intr(device_t dev)
{
	struct dwceqos_softc *sc;
	int error;
	int irq_idx;

	sc = device_get_softc(dev);

	for (irq_idx = 0; irq_idx < DWCEQOS_MAX_IRQ_NUM; irq_idx++) {
		if (sc->irq_res[irq_idx] != NULL) {
			error = bus_setup_intr(sc->dev, sc->irq_res[irq_idx],
			    INTR_TYPE_NET | INTR_MPSAFE, NULL,
			    dwceqos_intr, sc, &sc->intr_cookie[irq_idx]);
			if (error != 0) {
				device_printf(sc->dev, "could not setup interrupt handler.\n");
				return ENXIO;
			}
		}
	}
	return 0;
}

/*
 * PHY Register Dump
 */
static void
dwceqos_mmio_dump_phy_regs(device_t dev)
{
	struct dwceqos_softc *sc;

	int phy;
	int reg;
	int data;

	sc = device_get_softc(dev);

	/* check to make sure there is a PHY attached */
	if (sc->fixed_link != 0) {
		return;
	}
	phy = sc->phynum;

	device_printf(sc->dev, " -  PHY %d Registers -\n", phy);

	for (reg = 0; reg < 16; reg++) {
		data = MDIO_READREG(sc->mdio_dev, phy, reg);
		/* print working regs */
		if (data != 0xffff) {
			device_printf(sc->dev, "reg: %2d 0x%4x\n", reg, data);
		}
	}
}

#if 0
/* Get ptp clock rate from dtb file for j6x. */
static uint32_t
dwceqos_hobotj6x_clk(device_t dev)
{
	phandle_t node, parent, clk_node;
	pcell_t *cells;
	int ncells;
	int error;
	int nclocks;
	int idx, array_idx;
	int clk_phandle = -1;
	uint32_t clk_frequency;
	const char **prop_array;

	node = ofw_bus_get_node(dev);
	if (node == -1) {
		device_printf(dev, "%s Can't find ofw bus node\n", __func__);
		return (0);
	}

	error = ofw_bus_parse_xref_list_get_length(node,
	    "clocks", "#clock-cells", &nclocks);
	if (error) {
		device_printf(dev, "%s Can't find clocks list\n", __func__);
		return (0);
	}

	if (nclocks == 0) {
		device_printf(dev, "%s clocks list is empty\n", __func__);
		return (0);
	}

	ofw_bus_string_list_to_array(node, "clock-names", &prop_array);

	array_idx = 0;
	while (prop_array[array_idx] != NULL) {
		error = ofw_bus_find_string_index(node, "clock-names", prop_array[array_idx], &idx);
		if (error != 0) {
			array_idx++;
			device_printf(dev, "%s can't find string (%s)'s index.\n",
			    __func__, prop_array[array_idx]);
			continue;
		}

		error = ofw_bus_parse_xref_list_alloc(node, "clocks", "#clock-cells",
		    idx, &parent, &ncells, &cells);
		if (error != 0) {
			array_idx++;
			device_printf(dev, "%s Can't get clocks device xref\n", __func__);
			continue;
		}

		if (strncmp(prop_array[array_idx], "eth_ptp_clk", sizeof("eth_ptp_clk") - 1) == 0) {
			clk_phandle = cells[array_idx];
			free(cells, M_OFWPROP);
			break;
		}

		free(cells, M_OFWPROP);
		array_idx++;
	}
	OF_prop_free(prop_array);

	if (clk_phandle == -1) {
		device_printf(dev, "Failed to find node phandle with clock-name eth_ptp_clk.\n");
		return (0);
	}

	clk_node = OF_node_from_xref(clk_phandle);

	/* get clock-frequency value */
	error = OF_getencprop(clk_node, "clock-frequency", &clk_frequency, sizeof(clk_frequency));
	if (error <= 0) {
		device_printf(dev, "Failed to read clock-frequency\n");
		return (0);
	}

	return clk_frequency;
}
#endif

static unsigned long
dwceqos_mmio_read_clock_from_pll(device_t dev, int type)
{
	struct dwceqos_softc *sc;
	unsigned long val = 0;

	sc = device_get_softc(dev);

	switch (sc->device_type) {
	case DEVICE_TYPE_S32G2:
	case DEVICE_TYPE_S32G3:
		if (type == DWCEQOS_MAC_CLK) {
			val = dwceqos_read_s32g_clock_from_pll(dev);
		} else if (type == DWCEQOS_MAC_PTP_CLK) {
			val = dwceqos_s32g_ptp_read_clock_from_pll(sc);
		}
		break;
	case DEVICE_TYPE_IMX:
		//val = imx_ccm_read_clock_from_pll(type);
		break;
	case DEVICE_TYPE_HJ6:
		if (type == DWCEQOS_MAC_PTP_CLK) {
			val = (unsigned long)J6_PTP_CLK;
		}
		break;
	default:
		break;
	}

	return (val);
}

static void
dwceqos_mmio_set_clk_div(device_t dev, int type, unsigned long dclk)
{
	struct dwceqos_softc *sc;

	sc = device_get_softc(dev);

	switch (sc->device_type) {
	case DEVICE_TYPE_S32G2:
	case DEVICE_TYPE_S32G3:
		if (type == DWCEQOS_MAC_CLK) {
			dwceqos_set_s32g_clk_div(dev, dclk);
		}
		break;
	case DEVICE_TYPE_IMX:
		//imx_ccm_set_clk_div(sc->vco, dclk, type);
		break;
	default:
		break;
	}
}
/*
 * MII bus access (read / write )
 */
static int
dwceqos_mmio_miibus_read_reg(device_t dev, int phy, int reg)
{
	int data;
	struct dwceqos_softc *sc;

	sc = device_get_softc(dev);

	data = MDIO_READREG(sc->mdio_dev, phy, reg);

	DEVPRINTFN(DBG_LVL5, sc->dev,
	    " phy: %d reg: %2d  data: 0x%4x\n",
	    phy, reg, data);

	return (data);
}

static int
dwceqos_mmio_miibus_write_reg(device_t dev, int phy, int reg, int val)
{
	struct dwceqos_softc *sc;
	int err;

	sc = device_get_softc(dev);

	err = MDIO_WRITEREG(sc->mdio_dev, phy, reg, val);

	if (err != 0) {
		DEVPRINTFN(DBG_LVL5, sc->dev,
	            "phy: %d reg: %2d wrote: 0x%4x\n",
		     phy, reg, val);
	}
	return (err);
}

static int
dwceqos_mmio_miibus_read_extreg(device_t dev, int phy, int devad, int reg)
{
	int data;
	struct dwceqos_softc *sc;

	sc = device_get_softc(dev);

	data = MDIO_READEXTREG(sc->mdio_dev, phy, devad, reg);

	return (data);
}

static int
dwceqos_mmio_miibus_write_extreg(device_t dev, int phy, int devad, int reg, int val)
{
	struct dwceqos_softc *sc;
	int err;

	sc = device_get_softc(dev);

	err = MDIO_WRITEEXTREG(sc->mdio_dev, phy, devad, reg, val);

	return (err);
}


static device_method_t dwceqos_mmio_methods[] = {
	DEVMETHOD(device_probe,			 dwceqos_mmio_probe),

	DEVMETHOD(dwceqos_bus_alloc_resources,	 dwceqos_mmio_bus_alloc_resources),
	DEVMETHOD(dwceqos_bus_release_resources, dwceqos_mmio_bus_release_resources),
	DEVMETHOD(dwceqos_set_device_type,	 dwceqos_mmio_set_device_type),
	DEVMETHOD(dwceqos_get_phyinfo,		 dwceqos_mmio_get_phyinfo),
	DEVMETHOD(dwceqos_setup_intr,		 dwceqos_mmio_setup_intr),
	DEVMETHOD(dwceqos_get_clk_freq,		 dwceqos_mmio_read_clock_from_pll),
	DEVMETHOD(dwceqos_set_clk_freq,		 dwceqos_mmio_set_clk_div),
	DEVMETHOD(dwceqos_dump_phy_regs,	 dwceqos_mmio_dump_phy_regs),

	/* ofw_bus interface */
	DEVMETHOD(ofw_bus_get_devinfo,		 dwceqos_get_devinfo),
	DEVMETHOD(ofw_bus_get_compat,		 ofw_bus_gen_get_compat),
	DEVMETHOD(ofw_bus_get_model,		 ofw_bus_gen_get_model),
	DEVMETHOD(ofw_bus_get_name,		 ofw_bus_gen_get_name),
	DEVMETHOD(ofw_bus_get_node,		 ofw_bus_gen_get_node),
	DEVMETHOD(ofw_bus_get_type,		 ofw_bus_gen_get_type),

	/* MII interface */
	DEVMETHOD(miibus_readreg,		 dwceqos_mmio_miibus_read_reg),
	DEVMETHOD(miibus_writereg,		 dwceqos_mmio_miibus_write_reg),
	DEVMETHOD(miibus_readextreg,	 dwceqos_mmio_miibus_read_extreg),
	DEVMETHOD(miibus_writeextreg,	 dwceqos_mmio_miibus_write_extreg),

	DEVMETHOD_END
};

static devclass_t dwceqos_mmio_devclass;

extern driver_t dwceqos_driver;

DEFINE_CLASS_1(dwceqos, dwceqos_mmio_driver, dwceqos_mmio_methods,
    sizeof(struct dwceqos_softc), dwceqos_driver);

DRIVER_MODULE(dwceqos, simplebus, dwceqos_mmio_driver, dwceqos_mmio_devclass, NULL, NULL);

MODULE_DEPEND(dwceqos, ptp, 1, 1, 1);
