/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2018 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#include <proto.h>

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int hobot_j6i2c_version_info(i2c_libversion_t *version)
{
    version->major    = I2CLIB_VERSION_MAJOR;
    version->minor    = I2CLIB_VERSION_MINOR;
    version->revision = I2CLIB_REVISION;

    return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int hobot_j6i2c_driver_info(void *hdl, i2c_driver_info_t *info)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	hobot_j6i2c_t  *dev = ((hobot_j6i2c_t*)hdl);

    info->speed_mode = (unsigned int)I2C_SPEED_STANDARD | (unsigned int)I2C_SPEED_FAST | (unsigned int)I2C_SPEED_HIGH;
    info->addr_mode  = (unsigned int)I2C_ADDRFMT_7BIT | (unsigned int)I2C_ADDRFMT_10BIT;
    info->verbosity  =(unsigned int) dev->verbose;

    return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int hobot_j6i2c_set_slave_addr(void *hdl, unsigned int addr, i2c_addrfmt_t fmt)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	hobot_j6i2c_t *dev = ((hobot_j6i2c_t*)hdl);

    dev->slave_addr_fmt = fmt;
    dev->slave_addr     = addr;

    return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int hobot_j6i2c_set_bus_speed(void *hdl, unsigned int speed, unsigned int *ospeed)
{
	if (ospeed != NULL)
		*ospeed = speed;
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
void hobot_j6i2c_fini(void *hdl)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	hobot_j6i2c_t  *dev = ((hobot_j6i2c_t*)hdl);

    i2c_slogf((unsigned int)dev->verbose, VERBOSE_LEVEL8, "%s", __FUNCTION__);

	if (dev->i2c_pclk != NULL)
        //coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
		devm_clk_release(&dev->dev, dev->i2c_pclk);
    if (dev->regbase)
		munmap_device_io(dev->regbase, (size_t)dev->regsize);
    InterruptDetach(dev->intr);
    //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
    free(hdl);
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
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



