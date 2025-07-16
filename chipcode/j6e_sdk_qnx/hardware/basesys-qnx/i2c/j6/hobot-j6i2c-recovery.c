/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2024 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include "hobot-j6i2c.h"
#include "hobot-j6i2c-stl.h"
#include "hobot-j6i2c-recovery.h"
#include "libgpio.h"

/* i2c bus recovery routines */
static int get_scl_gpio_value(hobot_j6i2c_t *dev)
{
	return gpio_get_value(dev->rinfo.scl_gpio);
}

static void set_scl_gpio_value(hobot_j6i2c_t *dev, int val)
{
	gpio_set_value(dev->rinfo.scl_gpio, val);
}

static int get_sda_gpio_value(hobot_j6i2c_t *dev)
{
	return gpio_get_value(dev->rinfo.sda_gpio);
}

//static void set_sda_gpio_value(hobot_j6i2c_t *dev, int val)
//{
//	gpio_set_value(dev->rinfo.sda_gpio, val);
//}

static int i2c_generic_bus_free(hobot_j6i2c_t *dev)
{
	struct i2c_bus_recovery_info *bri = &dev->rinfo;
	int ret = -EOPNOTSUPP;

	if (bri->get_bus_free != NULL)
		ret = bri->get_bus_free(dev);
	else {
		if (bri->get_sda != NULL)
			ret = bri->get_sda(dev);
	}

	if (ret < 0)
		return ret;

	return ret != 0 ? 0 : -EBUSY;
}
/*
 * We are generating clock pulses. ndelay() determines durating of clk pulses.
 * We will generate clock with rate 100 KHz and so duration of both clock levels
 * is: delay in ns = (10^6 / 100) / 2
 */
#define RECOVERY_NDELAY	 5000
#define RECOVERY_CLK_CNT	9

static int i2c_generic_scl_recovery(hobot_j6i2c_t *dev)
{
	struct i2c_bus_recovery_info *bri = &dev->rinfo;
	int i = 0, scl = 1, ret = 0;

	if (bri->prepare_recovery != NULL)
		bri->prepare_recovery(dev);

	/*
	 * If we can set SDA, we will always create a STOP to ensure additional
	 * pulses will do no harm. This is achieved by letting SDA follow SCL
	 * half a cycle later. Check the 'incomplete_write_byte' fault injector
	 * for details. Note that we must honour tsu:sto, 4us, but lets use 5us
	 * here for simplicity.
	 */
	bri->set_scl(dev, scl);
	osal_udelay(RECOVERY_NDELAY);
	if (bri->set_sda != NULL)
		bri->set_sda(dev, scl);
	osal_udelay(RECOVERY_NDELAY / 2);

	/*
	 * By this time SCL is high, as we need to give 9 falling-rising edges
	 */
	while (i++ < RECOVERY_CLK_CNT * 2) {
		if (scl) {
			/* SCL shouldn't be low here */
			if (!(bri->get_scl(dev) != 0)) {
				dev_err(dev,
					"SCL is stuck low, exit recovery\n");
				ret = -EBUSY;
				break;
			}
		}

		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_02
		scl = (int)!(scl != 0);
		bri->set_scl(dev, scl);
		/* Creating STOP again, see above */
		if (scl)  {
			/* Honour minimum tsu:sto */
			osal_udelay(RECOVERY_NDELAY);
		} else {
			/* Honour minimum tf and thd:dat */
			osal_udelay(RECOVERY_NDELAY / 2);
		}
		if (bri->set_sda != NULL)
			bri->set_sda(dev, scl);
		osal_udelay(RECOVERY_NDELAY / 2);

		if (scl) {
			ret = i2c_generic_bus_free(dev);
			if (ret == 0)
				break;
		}
	}

	/* If we can't check bus status, assume recovery worked */
	if (ret == -EOPNOTSUPP)
		ret = 0;

	if (bri->unprepare_recovery != NULL)
		bri->unprepare_recovery(dev);

	return ret;
}

static void i2c_prepare_recovery(hobot_j6i2c_t *dev)
{
	struct i2c_bus_recovery_info *bri = &dev->rinfo;
	int ret;
#ifdef CONFIG_I2C_STL
	unsigned long flags;
#endif

	hobot_j6i2c_disable(dev);
#ifdef CONFIG_I2C_STL
	osal_spin_lock_irqsave(&(dev->i2c_stl_spinlock), (uint64_t *)&flags);
	dev->is_assert = true;
	osal_spin_unlock_irqrestore(&(dev->i2c_stl_spinlock), (uint64_t *)&flags);
#endif
	reset_control_assert(dev->i2c_rst);
	hobot_j6i2c_prepare_clk(dev, false);

	/* set pinctrl */
	ret = devm_pinctrl_set(dev->dev.of_node->index, "gpio");
	if (ret < 0) {
		dev_err(dev, "%s: i2c set pinctrl failed", __func__);
	}
	/* set gpios */
	ret = gpio_request(bri->scl_gpio);
	if (ret != -EBUSY && ret != 0) {
		dev_err(dev, "scl gpio %d request faild", bri->scl_gpio);
	}

	ret = gpio_direction_output(bri->scl_gpio, (int32_t)GPIO_HIGH);
	if (ret) {
		dev_err(dev, "scl gpio %d set out dir faild", bri->scl_gpio);
	}

	ret = gpio_request(bri->sda_gpio);
	if (ret != -EBUSY && ret != 0) {
		dev_err(dev, "sda gpio %d request faild", bri->sda_gpio);
	}
	ret = gpio_direction_input(bri->sda_gpio);
	if (ret) {
		dev_err(dev, "sda gpio %d set in dir faild", bri->sda_gpio);
	}
}

static void i2c_unprepare_recovery(hobot_j6i2c_t *dev)
{
	struct i2c_bus_recovery_info *bri = &dev->rinfo;
	int ret;
#ifdef CONFIG_I2C_STL
	unsigned long flags;
#endif
	/* free gpios */
	gpio_free(bri->scl_gpio);
	gpio_free(bri->sda_gpio);
	/* set pinctrl */
	ret = devm_pinctrl_set(dev->dev.of_node->index, "default");
	if (ret < 0) {
		dev_err(dev, "%s: i2c set pinctrl failed", __func__);
	}
	hobot_j6i2c_prepare_clk(dev, true);
	reset_control_deassert(dev->i2c_rst);
	hobot_j6i2c_init_master(dev);
#ifdef CONFIG_I2C_STL
	osal_spin_lock_irqsave(&(dev->i2c_stl_spinlock), (uint64_t *)&flags);
	dev->is_assert = false;
	osal_spin_unlock_irqrestore(&(dev->i2c_stl_spinlock), (uint64_t *)&flags);
#endif
}

static int i2c_init_recovery_info(hobot_j6i2c_t *dev)
{
	struct i2c_bus_recovery_info *rinfo = &dev->rinfo;
	int ret;
	uint32_t tmp[2] = {0, 0};

	ret = of_property_read_variable_u32_array(dev->dev.of_node, "i2c-gpios",
				tmp, 1, 2);
	if (ret < 0) {
		dev_err(dev, "i2c recovery get i2c-gpios failed");
		return -EOPNOTSUPP;
	}

	rinfo->scl_gpio = tmp[0];
	rinfo->sda_gpio = tmp[1];
	dev_dbg(dev, "get i2c gpio scl %d sda %d",rinfo->scl_gpio, rinfo->sda_gpio);

	rinfo->recover_bus = i2c_generic_scl_recovery;
	rinfo->prepare_recovery = i2c_prepare_recovery;
	rinfo->unprepare_recovery = i2c_unprepare_recovery;

	dev_info(dev, "running with gpio recovery mode! scl%s",
		 rinfo->sda_gpio > 0u ? ",sda" : "");

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int i2c_init_recovery(hobot_j6i2c_t *dev)
{
	struct i2c_bus_recovery_info *bri = &dev->rinfo;
	bool is_error_level = true;
	char *err_str = NULL;
	int ret;

	if (bri == NULL) {
		return 0;
	}

	ret = i2c_init_recovery_info(dev);
	if (ret < 0) {
		dev_err(dev, "i2c init recovery info failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	if (bri->recover_bus == NULL) {
		err_str = "no suitable method provided";
		is_error_level = false;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	if (bri->scl_gpio != 0u && bri->recover_bus == i2c_generic_scl_recovery) {
		bri->get_scl = get_scl_gpio_value;
		bri->set_scl = set_scl_gpio_value;
		if (bri->sda_gpio) {
			bri->get_sda = get_sda_gpio_value;
			///* FIXME: add proper flag instead of '1' once available */
			//if (gpio_get_direction(bri->sda_gpio) == 1) {
			//	bri->set_sda = set_sda_gpio_value;
			//}
		}
	} else {
		if (bri->recover_bus == i2c_generic_scl_recovery) {
			/* Generic SCL recovery */
			if (bri->set_scl == NULL || bri->get_scl == NULL) {
				err_str = "no {get|set}_scl() found";
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err;
			}
			if (bri->set_sda == NULL && bri->get_sda == NULL) {
				err_str = "either get_sda() or set_sda() needed";
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err;
			}
		}
	}

	return 0;
 err:
	if (is_error_level == true)
		dev_err(dev, "Not using recovery: %s\n", err_str);
	else
		dev_dbg(dev, "Not using recovery: %s\n", err_str);

	return -EINVAL;
}
