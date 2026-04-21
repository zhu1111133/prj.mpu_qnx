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
 * dwceqos_mdio driver for handling the MDIO interface for dwceqos interface.
 */

#include <sys/param.h>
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
#include <sys/cdefs.h>
#include <sys/param.h>
#include <sys/systm.h>
#include <sys/bus.h>

#include <net/if_types.h>
#include <net/bpf.h>
#include <net/if.h>
#include <net/ethernet.h>
#include <net/if_dl.h>
#include <net/if_media.h>
#include <net/if_types.h>
#include <net/if_var.h>

#include <dev/fdt/fdt_common.h>
// #include <dev/mii/mii.h>
// #include <dev/mii/miivar.h>
// #include <dev/mdio/mdio.h>

#include <machine/bus.h>

#include <qnx/qnx_modload.h>

#include "mdio_if.h"
#include "mdio.h"
#include "mii.h"
#include "miivar.h"

#include "if_dwceqosvar.h"
#include "dwceqos.h"
#include "dwceqos_mdio.h"


static struct ofw_compat_data dwceqos_mdio_compat_data[] = {
	{"snps,dwmac-mdio", 1},
	{ NULL,        0}
};

static int
dwceqos_mdio_get_phy_base(phandle_t node, u_long *phy_base, u_long *size)
{
	pcell_t xref;
	phandle_t phynode, parent;

	if (OF_getencprop(node, "phy-handle", &xref, sizeof(xref)) <= 0) {
		return (ENXIO);
	}

	phynode = OF_node_from_xref(xref);

	if(phynode == 0) {
		return (ENXIO);
	}

	/* Get the ancestor of the phynode with phy-handle */
	parent = OF_parent(OF_parent(phynode));

	if(parent == 0) {
		return (ENXIO);
	}

	/* Get the base address of the ethernet controller */
	if(fdt_regsize(parent, phy_base, size) != 0) {
		return (EINVAL);
	}

	return (0);
}

/*
 * MII bus access (read / write )
 */
static int
dwceqos_mdio_miibus_read_reg(device_t dev, int phy, int reg)
{
	struct dwceqos_mdio_softc *sc;
	struct dwceqos_softc *parent_sc;
	uint32_t mii;
	int cnt;
	int rv = 0;

	sc = device_get_softc(dev);
	parent_sc = device_get_softc(sc->parent_dev);
	mii = (PA(phy) & PA_MASK) |
	    (RDA(reg) & RDA_MASK) |
	    ((parent_sc->mii_clk << GMII_ADDRESS_CR_SHIFT) & CR_MASK) |
	    GB |
	    GOC_READ;
	mtx_lock(&sc->mdio_mtx);
	WRITE4(sc, MAC_MDIO_ADDR, mii);
	for (cnt = 0; cnt < 1000; cnt++) {
		if (!(READ4(sc, MAC_MDIO_ADDR) & GB)) {
			rv = READ4(sc, MAC_MDIO_DATA);
			break;
		}
		DELAY_USEC(10);
	}
	mtx_unlock(&sc->mdio_mtx);
	return (rv);
}

static int
dwceqos_mdio_miibus_write_reg(device_t dev, int phy, int reg, int val)
{
	struct dwceqos_mdio_softc *sc;
	struct dwceqos_softc *parent_sc;
	uint32_t mii;
	size_t cnt;

	sc = device_get_softc(dev);
	parent_sc = device_get_softc(sc->parent_dev);
	mii = (PA(phy) & PA_MASK) |
	    (RDA(reg) & RDA_MASK) |
	    ((parent_sc->mii_clk << GMII_ADDRESS_CR_SHIFT) & CR_MASK) |
	    GB |
	    GOC_WRITE;
	mtx_lock(&sc->mdio_mtx);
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
	mtx_unlock(&sc->mdio_mtx);
	return (0);
}

static void
dwceqos_mdio_miibus_mmd_start_indirect(device_t dev, int phy, int devad, int reg)
{
	dwceqos_mdio_miibus_write_reg(dev, phy, MII_MMDACR, devad);
	dwceqos_mdio_miibus_write_reg(dev, phy, MII_MMDAADR, reg);
	dwceqos_mdio_miibus_write_reg(dev, phy, MII_MMDACR, devad | MMDACR_FN_DATANPI);
}

static int
dwceqos_mdio_miibus_read_extreg(device_t dev, int phy, int devad, int reg)
{
	int val;
	dwceqos_mdio_miibus_mmd_start_indirect(dev, phy, devad, reg);
	val = dwceqos_mdio_miibus_read_reg(dev, phy, MII_MMDAADR);
	return val;
}

static int
dwceqos_mdio_miibus_write_extreg(device_t dev, int phy, int devad, int reg, int val)
{
	dwceqos_mdio_miibus_mmd_start_indirect(dev, phy, devad, reg);
	dwceqos_mdio_miibus_write_reg(dev, phy, MII_MMDAADR, val);
	return 0;
}



static int
dwceqos_mdio_probe(device_t dev)
{
	if (!ofw_bus_status_okay(dev))
		return (ENXIO);

	if (ofw_bus_search_compatible(dev, dwceqos_mdio_compat_data)->ocd_str == 0 ) {
		device_printf(dev," %s not compatible with snps,dwmac-mdio\n",device_get_name(dev) );
		return (ENXIO);
	}
	device_set_desc(dev, "dwceqos mdio driver");

	return (BUS_PROBE_DEFAULT);
}

static int
dwceqos_mdio_detach(device_t dev)
{
	struct dwceqos_mdio_softc *sc;
	struct ofw_bus_devinfo *mdio_node_devinfo;
	int error;

	sc = device_get_softc(dev);

	if (sc->res != NULL) {
		error = bus_release_resource(sc->parent_dev, SYS_RES_MEMORY, 0, sc->res);
		if ( error != 0) {
			device_printf(sc->dev, "Failed to release resources \n");
		}
	}
	mdio_node_devinfo = device_get_ivars(dev);
	if (mdio_node_devinfo != NULL) {
		ofw_bus_gen_destroy_devinfo(mdio_node_devinfo);
		free(mdio_node_devinfo, M_DEVBUF);
	}
	mtx_destroy(&sc->mdio_mtx);

	return (0);
}

static int
dwceqos_mdio_attach(device_t dev)
{
	struct dwceqos_mdio_softc *sc;
	phandle_t node;
	u_long phy_base, size;
	int error = 0;
	int rid = 0;
	device_t parent;

	sc = device_get_softc(dev);
	sc->dev = dev;
	parent = device_get_parent( dev);
	sc->parent_dev = parent;
	node = ofw_bus_get_node(parent);
	if (dwceqos_mdio_get_phy_base(node,&phy_base, &size) != 0) {
		device_printf(dev,"dwceqos mdio getting base address and size  failed..\n");
		goto fail;
	}
	sc->res  = bus_alloc_resource(parent, SYS_RES_MEMORY, &rid, phy_base,
	    phy_base + size - 1 , size, RF_ACTIVE | RF_SHAREABLE);
	if (sc->res == NULL) {
		device_printf(dev,"could not allocate resources..\n");
		error = ENXIO;
		goto fail;
	}
	node = ofw_bus_get_node(dev);
	if (node == 0) {
		device_printf(dev, "unable to find the node \n");
		goto fail;
	}
	sc->xref = OF_xref_from_node(node);
	error = OF_device_register_xref(sc->xref, dev);
	if (error != 0) {
		device_printf(dev, "Failed to register xref %#x\n", sc->xref);
	}
	mtx_init(&sc->mdio_mtx, "dwceqos_mdio mutex",
	    MTX_NETWORK_LOCK, MTX_DEF );
fail:
	if (error != 0) {
		device_printf(dev, "%s failed with error: detaching %d\n", __func__, error);
		dwceqos_mdio_detach(dev);
	}
	return error;
}

static devclass_t dwceqos_mdio_devclass;

static device_method_t dwceqos_mdio_methods[] = {
	/* device interface */
	DEVMETHOD(device_probe,		dwceqos_mdio_probe),
	DEVMETHOD(device_attach,	dwceqos_mdio_attach),
	DEVMETHOD(device_detach,	dwceqos_mdio_detach),
	/* MDIO interface */
	DEVMETHOD(mdio_readreg,		dwceqos_mdio_miibus_read_reg),
	DEVMETHOD(mdio_writereg,	dwceqos_mdio_miibus_write_reg),

	DEVMETHOD(mdio_readextreg, dwceqos_mdio_miibus_read_extreg),
	DEVMETHOD(mdio_writeextreg, dwceqos_mdio_miibus_write_extreg),

	DEVMETHOD_END
};

static driver_t dwceqos_mdio_driver = {
	"dwceqos_mdio",
	dwceqos_mdio_methods,
	sizeof(struct dwceqos_mdio_softc)
};

DRIVER_MODULE(dwceqos_mdio, dwceqos, dwceqos_mdio_driver, dwceqos_mdio_devclass, NULL, NULL);
MODULE_DEPEND(dwceqos_mdio,dwceqos,  1, 1, 1);

