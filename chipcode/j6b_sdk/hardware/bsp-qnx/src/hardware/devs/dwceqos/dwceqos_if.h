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


#ifndef _dwceqos_if_h_
#define _dwceqos_if_h_

/** @brief Unique descriptor for the DWCEQOS_BUS_ALLOC_RESOURCES() method */
extern struct kobjop_desc dwceqos_bus_alloc_resources_desc;
/** @brief A function implementing the DWCEQOS_BUS_ALLOC_RESOURCES() method */
typedef int dwceqos_bus_alloc_resources_t(device_t dev);
/**
 * @brief Allocate resource for the dwceqos device.
 *
 * @param dev	dwceqos device.
 */

static __inline int DWCEQOS_BUS_ALLOC_RESOURCES(device_t dev)
{
	kobjop_t _m;
	int rc;
	KOBJOPLOOKUP(((kobj_t)dev)->ops,dwceqos_bus_alloc_resources);
	rc = ((dwceqos_bus_alloc_resources_t *) _m)(dev);
	return (rc);
}

/** @brief Unique descriptor for the DWCEQOS_BUS_RELEASE_RESOURCES() method */
extern struct kobjop_desc dwceqos_bus_release_resources_desc;
/** @brief A function implementing the DWCEQOS_BUS_RELEASE_RESOURCES() method */
typedef void dwceqos_bus_release_resources_t(device_t dev);
/**
 * @brief Release resource for the dwceqos device.
 *
 * @param dev	dwceqos device.
 */

static __inline void DWCEQOS_BUS_RELEASE_RESOURCES(device_t dev)
{
	kobjop_t _m;
	KOBJOPLOOKUP(((kobj_t)dev)->ops,dwceqos_bus_release_resources);
	((dwceqos_bus_release_resources_t *) _m)(dev);
}

/** @brief Unique descriptor for the DWCEQOS_SET_DEVICE_TYPE() method */
extern struct kobjop_desc dwceqos_set_device_type_desc;
/** @brief A function implementing the DWCEQOS_SET_DEVICE_TYPE() method */
typedef void dwceqos_set_device_type_t(device_t dev);
/**
 * @brief Set MAC device type
 *
 * @param dev	dwceqos device.
 */

static __inline void DWCEQOS_SET_DEVICE_TYPE(device_t dev)
{
	kobjop_t _m;
	KOBJOPLOOKUP(((kobj_t)dev)->ops,dwceqos_set_device_type);
	((dwceqos_set_device_type_t *) _m)(dev);
}

/** @brief Unique descriptor for the DWCEQOS_GET_PHYINFO() method */
extern struct kobjop_desc dwceqos_get_phyinfo_desc;
/** @brief A function implementing the DWCEQOS_GET_PHYINFO() method */
typedef int dwceqos_get_phyinfo_t(device_t dev);
/**
 * @brief Get phy information
 *
 * @param dev	dwceqos device.
 */

static __inline int DWCEQOS_GET_PHYINFO(device_t dev)
{
	kobjop_t _m;
	int rc;
	KOBJOPLOOKUP(((kobj_t)dev)->ops,dwceqos_get_phyinfo);
	rc = ((dwceqos_get_phyinfo_t *) _m)(dev);
	return (rc);
}

/** @brief Unique descriptor for the DWCEQOS_DUMP_PHY_REGS() method */
extern struct kobjop_desc dwceqos_dump_phy_regs_desc;
/** @brief A function implementing the DWCEQOS_DUMP_PHY_REGS() method */
typedef void dwceqos_dump_phy_regs_t(device_t dev);
/**
 * @brief Dump phy register
 *
 * @param dev	dwceqos device.
 */

static __inline void DWCEQOS_DUMP_PHY_REGS(device_t dev)
{
	kobjop_t _m;
	KOBJOPLOOKUP(((kobj_t)dev)->ops,dwceqos_dump_phy_regs);
	((dwceqos_dump_phy_regs_t *) _m)(dev);
}

/** @brief Unique descriptor for the DWCEQOS_SETUP_INTR() method */
extern struct kobjop_desc dwceqos_setup_intr_desc;
/** @brief A function implementing the DWCEQOS_SETUP_INTR() method */
typedef int dwceqos_setup_intr_t(device_t dev);
/**
 * @brief Allocate interrupt resources and configure interrupts
 *
 * @param dev	dwceqos device.
 */

static __inline int DWCEQOS_SETUP_INTR(device_t dev)
{
	kobjop_t _m;
	int rc;
	KOBJOPLOOKUP(((kobj_t)dev)->ops,dwceqos_setup_intr);
	rc = ((dwceqos_setup_intr_t *) _m)(dev);
	return (rc);
}

/** @brief Unique descriptor for the DWCEQOS_GET_CLK_FREQ() method */
extern struct kobjop_desc dwceqos_get_clk_freq_desc;
/** @brief A function implementing the DWCEQOS_GET_CLK_FREQ() method */
typedef unsigned long dwceqos_get_clk_freq_t(device_t dev, int type);
/**
 * @brief Write extended register to device on MDIO bus.
 *
 * @param dev	dwceqos device.
 * @param type	MAC or MAC PTP source clock frequency
 */

static __inline unsigned long DWCEQOS_GET_CLK_FREQ(device_t dev, int type)
{
	kobjop_t _m;
	unsigned long rc;
	KOBJOPLOOKUP(((kobj_t)dev)->ops,dwceqos_get_clk_freq);
	rc = ((dwceqos_get_clk_freq_t *) _m)(dev, type);
	return (rc);
}

/** @brief Unique descriptor for the DWCEQOS_SET_CLK_FREQ() method */
extern struct kobjop_desc dwceqos_set_clk_freq_desc;
/** @brief A function implementing the DWCEQOS_SET_CLK_FREQ() method */
typedef void dwceqos_set_clk_freq_t(device_t dev, int type, unsigned long dclk);
/**
 * @brief Write extended register to device on MDIO bus.
 *
 * @param dev	dwceqos device.
 * @param type	MAC or MAC PTP source clock frequency
 * @param dclk	Clock frequency
 */

static __inline void DWCEQOS_SET_CLK_FREQ(device_t dev, int type,
                                          unsigned long dclk)
{
	kobjop_t _m;
	KOBJOPLOOKUP(((kobj_t)dev)->ops,dwceqos_set_clk_freq);
	((dwceqos_set_clk_freq_t *) _m)(dev, type, dclk);
}

#endif /* _dwceqos_if_h_ */
