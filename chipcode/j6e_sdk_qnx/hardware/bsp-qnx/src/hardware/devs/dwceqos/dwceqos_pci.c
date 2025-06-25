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

#include <if_dwceqosvar.h>
#include <dev/pci/pcivar.h>
#include <dev/pci/pcireg.h>

#include "dwceqos.h"
#include <assert.h>

#define	PCI_VENDOR_INTEL	0x8086

/*
 * Elkhart Lake's TSN GBE Controller
 * - Not 1 of the 2 possible GBE PHY in the PSE
 *   - 0x4ba0 is the populated PSE PHY on Intel CRB
 *
 * The single GBE TSN PHY in the PCH is DeviceID: 0x4b32
 */
#define	PCI_DEVICE_ID_INTEL_DWCEQOS_GBETSN	0x4b32   /* PCH SGMII */

/*
 * PCI_DEVICE_ID_INTEL_DWCEQOS_GBEPSE0	0x4ba0:  Other BAR
 */

struct dwceqos_cfg {
	const char *name;
	const char *fw_name;
};

const struct dwceqos_cfg dwceqos_ehl_cfg_pch = {
	.name = "Intel(R) Elkhart Lake PCH PHY",
	.fw_name = "Elkhart Lake",
};

const struct dwceqos_devices {
	uint16_t			device;
	const struct dwceqos_cfg	*cfg;
} dwceqos_devices[] = {
	{ PCI_DEVICE_ID_INTEL_DWCEQOS_GBETSN, &dwceqos_ehl_cfg_pch },
	{0,0}
};

/* original klone first pass - from iwm_pci_attach()  */
int
dwceqos_bus_alloc_resources(device_t dev)
{
	struct dwceqos_softc *sc;
	int rid;

	sc = device_get_softc(dev);
	DEVPRINTF(dev, "Entering -- Configure BARs\n");

	/* initialize the resource pointer */
	sc->res = NULL;
	sc->sc_irq = NULL;
	sc->sc_mem = NULL;
	sc->irq_res[0] = NULL;
	sc->irq_res[1] = NULL;

	/* Allocate bus resources for BAR 0 */
	rid = PCIR_BAR(0);
	sc->sc_mem = bus_alloc_resource_any(dev, SYS_RES_MEMORY, &rid,
	    RF_ACTIVE);
	if (sc->sc_mem == NULL) {
		device_printf(sc->dev, "cannot map mem space BAR 0\n");
		return ENXIO;
	}
	sc->sc_st = rman_get_bustag(sc->sc_mem);
	sc->sc_sh = rman_get_bushandle(sc->sc_mem);
	sc->res = sc->sc_mem;

	DEVPRINTF(dev, "mapped BAR_0 tag:0x%lx handle:0x%lx tag:0x%lx\n",
	    sc->sc_st,
	    sc->sc_sh,
	    sc->sc_mem->r_bustag);

	DEVPRINTF(dev, "Do BAR 2 in IRQ init\n");

	return 0;
}

void
dwceqos_bus_release_resources(device_t dev)
{
	struct dwceqos_softc *sc;

	sc = device_get_softc(dev);
	/* Release bus resources. */

	DEVPRINTF(dev, "Entering\n");

	/* release the IRQ resource */
	if (sc->sc_irq != NULL) {
		bus_teardown_intr(dev, sc->sc_irq, sc->sc_ih);
		bus_release_resource(dev, SYS_RES_IRQ,
		    rman_get_rid(sc->sc_irq), sc->sc_irq);
		pci_release_msi(dev);
        }

	/* Release the BAR 0 resource */
	if (sc->sc_mem != NULL) {
		bus_release_resource(dev, SYS_RES_MEMORY,
		    rman_get_rid(sc->sc_mem), sc->sc_mem);
	}
}

/* probe function for the PCI Elkhart Lake */
int
dwceqos_probe(device_t dev)
{
	int i;

	for (i = 0; i < nitems(dwceqos_devices); i++) {
		if (pci_get_vendor(dev) == PCI_VENDOR_INTEL &&
		    pci_get_device(dev) == dwceqos_devices[i].device) {
			device_set_desc(dev, dwceqos_devices[i].cfg->name);
			return (BUS_PROBE_DEFAULT);
		}
	}

	return (ENXIO);
}

void
dwceqos_set_device_type(device_t dev)
{
	struct dwceqos_softc *sc;
	sc = device_get_softc(dev);

	sc->device_type = DEVICE_TYPE_PCI_EHL;
}

void
dump_phy_regs(device_t dev)
{
	struct dwceqos_softc *sc;

	int phy;
	int reg;
	int data;
	int phy_id_1;
	int phy_id_2;

	sc = device_get_softc(dev);
	phy = sc->phynum;

	device_printf(sc->dev, "\n - PHY %d Registers -\n", phy);

	phy_id_1 = dwceqos_miibus_read_reg(dev, phy, 2);
	phy_id_2 = dwceqos_miibus_read_reg(dev, phy, 3);
	phy_id_2 &= 0xfff0;

	if ((phy_id_1 != 0x0141) || (phy_id_2 != 0x0dd0)) {
		device_printf(sc->dev, "PHY Device ID: 0x%4x ; 0x%4x\n",
		    phy_id_1,
		    phy_id_2);
		return;
	}

	/* get to the copper page / default */
	dwceqos_miibus_write_reg(dev, phy, PHY_PAGE, COPPER_PAGE);

	reg = SPEC_STAT_REG1;
	data = dwceqos_miibus_read_reg(dev, phy, reg);
	device_printf(sc->dev, " Resolved ----->  reg: %d read:0x%4x\n", reg, data);

	if ((data & SPEC_STAT_REG1_SPD_DPLX_RESOLVED) == 0) {
		DELAY_MSEC(2);
		data = dwceqos_miibus_read_reg(dev, phy, reg);
		device_printf(sc->dev, " TRY 2    ----->  reg: %d read:0x%4x\n", reg, data);
	}

	/* first/second read of link status - see current linkUP */
	reg = 1;
	data = dwceqos_miibus_read_reg(dev, phy, reg);
	device_printf(sc->dev, " Link UP ----->  reg: %d read:0x%4x\n", reg, data);
	data = dwceqos_miibus_read_reg(dev, phy, reg);
	device_printf(sc->dev, " Link UP ----->  reg: %d read:0x%4x\n", reg, data);


	/* the real PHY = 1*/
	for (reg = 0; reg < 11; reg++) {
		data = dwceqos_miibus_read_reg(dev, phy, reg);
		/* print working regs */
		if (data != 0xffff) {
			device_printf(sc->dev, " --->  reg: %d read:0x%4x\n", reg, data);
		}
	}
	for (reg = 15; reg < 24; reg++) {
		data = dwceqos_miibus_read_reg(dev, phy, reg);
		/* print working regs */
		if (data != 0xffff) {
			device_printf(sc->dev, " --->  reg: %d read:0x%4x\n", reg, data);
		}
	}

	/* Fiber */
	dwceqos_miibus_write_reg(dev, phy, PHY_PAGE, FIBER_PAGE);

	data = dwceqos_miibus_read_reg(dev, phy, CTRL_REG);
	device_printf(sc->dev, " FIBER --->   reg: %d read:0x%4x\n",
	    CTRL_REG,
	    data);
	for (reg = 15; reg < 27; reg++) {
		data = dwceqos_miibus_read_reg(dev, phy, reg);
		/* print working regs */
		if (data != 0xffff) {
			device_printf(sc->dev, " FIBER  --->  reg: %d read:0x%4x\n", reg, data);
		}
	}

	/* MAC */
	dwceqos_miibus_write_reg(dev, phy, PHY_PAGE, MSCR_PAGE);
	for (reg = 16; reg < 22; reg++) {
		data = dwceqos_miibus_read_reg(dev, phy, reg);
		/* print working regs */
		if (data != 0xffff) {
			device_printf(sc->dev, " MAC  --->  reg: %d read:0x%4x\n", reg, data);
		}
	}

	/* LED */
	dwceqos_miibus_write_reg(dev, phy, PHY_PAGE, LED_PAGE);
	for (reg = 16; reg < 20; reg++) {
		data = dwceqos_miibus_read_reg(dev, phy, reg);
		/* print working regs */
		if (data != 0xffff) {
			device_printf(sc->dev, " LED  --->  reg: %d read:0x%4x\n", reg, data);
		}
	}

	/* General */
	dwceqos_miibus_write_reg(dev, phy, PHY_PAGE, GEN_CTRL_PAGE);
	for (reg = 16; reg < 21; reg++) {
		data = dwceqos_miibus_read_reg(dev, phy, reg);
		/* print working regs */
		if (data != 0xffff) {
			device_printf(sc->dev, " GEN_CTRL  --->  reg: %d read:0x%4x\n", reg, data);
		}
	}

	/* get BACK to the copper page / default */
	dwceqos_miibus_write_reg(dev, phy, PHY_PAGE, COPPER_PAGE);

	reg = SPEC_STAT_REG1;
	data = dwceqos_miibus_read_reg(dev, phy, reg);
	device_printf(sc->dev, " Resolved ----->  reg: %d read:0x%4x\n", reg, data);
}

int
dwceqos_setup_intr(struct dwceqos_softc *sc)
{
	int nmsi;
	int nmsix;
	int required;
	int count;
	int rid;
	int error = 0;
	int ret_code;

	DEVPRINTF(sc->dev, "Starting Alloc MSI\n");

	/* Install interrupt handler. Get resources  */
	nmsi = pci_msi_count(sc->dev);

	/* debug log the available MSI / MSIx IRQ  */
	DEVPRINTF(sc->dev, "MSI : %d interrupts available\n", nmsi);
	nmsix = pci_msix_count(sc->dev);
	DEVPRINTF(sc->dev, "MSIX: %d interrupts available\n", nmsix);

	required = 1;
	if (nmsi < required) {
		pci_release_msi(sc->dev);
		DEVPRINTF(sc->dev, "MSI interrupts NOT available\n");
		return (1);
	}
	count = required;
	rid = 0;

	ret_code = 1;
	if (ret_code) {
		DEVPRINTF(sc->dev, "DEBUG: EXITING early\n");
		return EOK;
	}


	/* Allocate the PCIe MSI IRQ */
	ret_code = pci_alloc_msi(sc->dev, &count);
	if (ret_code == 0) {
		rid = 1;
		DEVPRINTF(sc->dev, "Alloc MSI OK with count: %d\n", count);
	} else {
		DEVPRINTF(sc->dev, "ERROR: 0x%x  Alloc MSI FAILed\n", ret_code);
		return EINVAL;
	}
	DELAY_MSEC(1);

	sc->sc_irq = bus_alloc_resource_any(sc->dev, SYS_RES_IRQ, &rid, RF_ACTIVE |
	    (rid != 0 ? 0 : RF_SHAREABLE));
	if (sc->sc_irq == NULL) {
		DEVPRINTF(sc->dev, "ERROR: Alloc interrupt FAILed\n");
		return (ENXIO);
	} else {
		DEVPRINTF(sc->dev, "allocated interrupt\n");
	}

	error = bus_setup_intr(sc->dev, sc->sc_irq, INTR_TYPE_NET | INTR_MPSAFE,
	    NULL, dwceqos_intr, sc, &sc->sc_ih);
	if (error != 0) {
		DEVPRINTF(sc->dev, "can't establish interrupt\n");
		return (error);
	} else {
		DEVPRINTF(sc->dev, "setup PCIe interrupt\n");
	}

	sc->sc_dmat = bus_get_dma_tag(sc->dev);

	return 0;
}

int
dwceqos_get_phyinfo(struct dwceqos_softc *sc)
{
	/* PHY config handled by marvell_phy component NO FDT */
	sc->fixed_link = 0;
	sc->phynum = MII_PHY_ANY;

	return 0;
}
