
#include <sys/bus.h>

INTERFACE dwceqos;

CODE {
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
}

/**
 * @brief Allocate resource for the dwceqos device.
 *
 * @param dev	dwceqos device.
 */
METHOD int bus_alloc_resources {
	device_t		dev;
};

/**
 * @brief Release resource for the dwceqos device.
 *
 * @param dev	dwceqos device.
 */
METHOD void bus_release_resources {
	device_t		dev;
};

/**
 * @brief Set MAC device type
 *
 * @param dev	dwceqos device.
 */
METHOD void set_device_type {
	device_t		dev;
};

/**
 * @brief Get phy information
 *
 * @param dev	dwceqos device.
 */
METHOD int get_phyinfo {
	device_t		dev;
};

/**
 * @brief Dump phy register
 *
 * @param dev	dwceqos device.
 */
METHOD void dump_phy_regs {
	device_t		dev;
};

/**
 * @brief Allocate interrupt resources and configure interrupts
 *
 * @param dev	dwceqos device.
 */
METHOD int setup_intr {
	device_t		dev;
};

/**
 * @brief Write extended register to device on MDIO bus.
 *
 * @param dev	dwceqos device.
 * @param type	MAC or MAC PTP source clock frequency
 */
METHOD unsigned long get_clk_freq {
	device_t		dev;
	int			type;
} DEFAULT dwceqos_null_get_clk_freq;

/**
 * @brief Write extended register to device on MDIO bus.
 *
 * @param dev	dwceqos device.
 * @param type	MAC or MAC PTP source clock frequency
 * @param dclk	Clock frequency
 */
METHOD void set_clk_freq {
	device_t		dev;
	int			type;
	unsigned long   dclk;
} DEFAULT dwceqos_null_set_clk_freq;
