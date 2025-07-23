/*
 * This file is @generated automatically.
 * Do not modify anything in here by hand.
 *
 * Created from source file
 *   ../dwceqos_if.m
 * with
 *   makeobjops.awk
 *
 * See the source file for legal information
 */

#include <sys/param.h>
#include <sys/queue.h>
#include <sys/kernel.h>
#include <sys/kobj.h>
#include <sys/bus.h>
#include "dwceqos_if.h"


static unsigned long
dwceqos_null_get_clk_freq(device_t dev, int type)
{
	return (0U);
}

static void
dwceqos_null_set_clk_freq(device_t dev, int type, unsigned long dclk)
{
	return;
}

struct kobjop_desc dwceqos_bus_alloc_resources_desc = {
	0, { &dwceqos_bus_alloc_resources_desc, (kobjop_t)kobj_error_method }
};

struct kobjop_desc dwceqos_bus_release_resources_desc = {
	0, { &dwceqos_bus_release_resources_desc, (kobjop_t)kobj_error_method }
};

struct kobjop_desc dwceqos_set_device_type_desc = {
	0, { &dwceqos_set_device_type_desc, (kobjop_t)kobj_error_method }
};

struct kobjop_desc dwceqos_get_phyinfo_desc = {
	0, { &dwceqos_get_phyinfo_desc, (kobjop_t)kobj_error_method }
};

struct kobjop_desc dwceqos_dump_phy_regs_desc = {
	0, { &dwceqos_dump_phy_regs_desc, (kobjop_t)kobj_error_method }
};

struct kobjop_desc dwceqos_setup_intr_desc = {
	0, { &dwceqos_setup_intr_desc, (kobjop_t)kobj_error_method }
};

struct kobjop_desc dwceqos_get_clk_freq_desc = {
	0, { &dwceqos_get_clk_freq_desc, (kobjop_t)dwceqos_null_get_clk_freq }
};

struct kobjop_desc dwceqos_set_clk_freq_desc = {
	0, { &dwceqos_set_clk_freq_desc, (kobjop_t)dwceqos_null_set_clk_freq }
};

