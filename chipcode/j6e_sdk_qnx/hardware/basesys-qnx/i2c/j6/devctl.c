/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2018 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#include <proto.h>

int hobot_j6i2c_version_info(i2c_libversion_t *version)
{
    version->major    = I2CLIB_VERSION_MAJOR;
    version->minor    = I2CLIB_VERSION_MINOR;
    version->revision = I2CLIB_REVISION;

    return 0;
}

int hobot_j6i2c_driver_info(void *hdl, i2c_driver_info_t *info)
{
	hobot_j6i2c_t  *dev = ((hobot_j6i2c_t*)hdl);

    info->speed_mode = I2C_SPEED_STANDARD | I2C_SPEED_FAST | I2C_SPEED_HIGH;
    info->addr_mode  = I2C_ADDRFMT_7BIT | I2C_ADDRFMT_10BIT;
    info->verbosity  = dev->verbose;

    return 0;
}

int hobot_j6i2c_set_slave_addr(void *hdl, unsigned int addr, i2c_addrfmt_t fmt)
{
	hobot_j6i2c_t *dev = ((hobot_j6i2c_t*)hdl);

    dev->slave_addr_fmt = fmt;
    dev->slave_addr     = addr;

    return 0;
}

int hobot_j6i2c_set_bus_speed(void *hdl, unsigned int speed, unsigned int *ospeed)
{
	if (ospeed)
		*ospeed = speed;
	return 0;
}

void hobot_j6i2c_fini(void *hdl)
{
	hobot_j6i2c_t  *dev = ((hobot_j6i2c_t*)hdl);

    i2c_slogf(dev->verbose, VERBOSE_LEVEL8, "%s", __FUNCTION__);

	if (dev->i2c_pclk)
		devm_clk_release(&dev->dev, dev->i2c_pclk);
    if (dev->regbase)
		munmap_device_io(dev->regbase, dev->regsize);
    InterruptDetach(dev->intr);
    free(hdl);
}

int i2c_master_getfuncs(i2c_master_funcs_t *funcs, int tabsize)
{
    I2C_ADD_FUNC(i2c_master_funcs_t, funcs, init, hobot_j6i2c_init, tabsize);
    I2C_ADD_FUNC(i2c_master_funcs_t, funcs, fini, hobot_j6i2c_fini, tabsize);
    I2C_ADD_FUNC(i2c_master_funcs_t, funcs, send, hobot_j6i2c_send, tabsize);
    I2C_ADD_FUNC(i2c_master_funcs_t, funcs, recv, hobot_j6i2c_recv, tabsize);
    I2C_ADD_FUNC(i2c_master_funcs_t, funcs, set_slave_addr,
			hobot_j6i2c_set_slave_addr, tabsize);
    I2C_ADD_FUNC(i2c_master_funcs_t, funcs, set_bus_speed,
			hobot_j6i2c_set_bus_speed, tabsize);
    I2C_ADD_FUNC(i2c_master_funcs_t, funcs, version_info,
			hobot_j6i2c_version_info, tabsize);
    I2C_ADD_FUNC(i2c_master_funcs_t, funcs, driver_info,
			hobot_j6i2c_driver_info, tabsize);

    return 0;
}



