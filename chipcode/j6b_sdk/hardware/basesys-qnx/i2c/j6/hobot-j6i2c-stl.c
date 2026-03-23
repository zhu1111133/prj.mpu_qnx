#include "hobot_diag.h"
#include <hobot-j6i2c.h>
#include <hobot-j6i2c-stl.h>

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
#define I2C_VERSION_ID 0x3230322A
#else
#define I2C_VERSION_ID 0x3230342A
#endif
void hobot_j6i2c_report_irq_mismatch(hobot_j6i2c_t *dev)
{
	uint8_t ret = 0;
	ret = (uint8_t)diag_send_event_software((uint16_t)(dev->module_id),
			(uint16_t)EventId_IrqMismatch, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail);
	if (ret != 0U)
		dev_err(dev, "%s diagnose_send_event failed\n", __func__);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
void hobot_j6i2c_readback_check(hobot_j6i2c_t *dev, unsigned int reg, unsigned int value)
{
	uint8_t ret = 0;
	uint8_t index = 0;
	unsigned int rb_value;

	rb_value = hobot_j6i2c_readl(dev, reg);

	if (rb_value == value) {
		return;
	}

	for (index = 0; index < (uint8_t)I2C_READBACK_CHECK_TWICE; index++) {
		hobot_j6i2c_writel(dev, value, reg);
		rb_value = hobot_j6i2c_readl(dev, reg);
		if (rb_value == value) {
			return;
		}
	}
	dev_warn(dev, "i2c readback ckeck :[0x%x] wish[0x%x] but[0x%x].\n",
			reg, value, rb_value);

	ret = (uint8_t)diag_send_event_software((uint16_t)(dev->module_id),
			(uint16_t)EventId_RBackErr, (uint8_t)CF_LEVEL, (uint8_t)EventStaFail);
	if (ret != 0U) {
		dev_err(dev, "i2c diag send event software failed\n");
	}
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int32_t hobot_j6i2c_periodic_check_cb(void *i2c_dev, struct diag_cb_info* cb_info)
{
	uint32_t rb_value;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	hobot_j6i2c_t *dev = (hobot_j6i2c_t *)i2c_dev;
	unsigned long flags;

	osal_spin_lock_irqsave(&(dev->i2c_stl_spinlock), (uint64_t *)&flags);
	if(dev->is_assert)
	{
		osal_spin_unlock_irqrestore(&(dev->i2c_stl_spinlock), (uint64_t *)&flags);
		return 0;
	}

	rb_value = hobot_j6i2c_readl(dev, DW_IC_COMP_VERSION);
	osal_spin_unlock_irqrestore(&(dev->i2c_stl_spinlock), (uint64_t *)&flags);
	if (rb_value != (uint32_t)I2C_VERSION_ID)
	{
		dev_err(dev, "hobot_j6i2c_periodic_check_cb error %x\n", rb_value);
		return -1;
	}

	return 0;
}

void hobot_j6i2c_stl_init(hobot_j6i2c_t *dev)
{
	int32_t ret;
	struct diag_fusa_register register_info;
	register_info.module_id = (uint16_t)dev->module_id;
	register_info.fusa_handler_cb = NULL;
	register_info.inject_cb = NULL;
	register_info.selfcheck_cb = NULL;
	register_info.clear_cb = NULL;
	register_info.periodic_check_cb = hobot_j6i2c_periodic_check_cb;
	register_info.data = (void *)dev;

	ret = diag_fusa_func_register(&register_info);
	if(ret) {
		dev_err(dev, "diag_fusa_func_register fail, ret:%d.\n", ret);
	}
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
void hobot_j6i2c_stl_deinit(hobot_j6i2c_t *dev)
{
    dev_info(dev, "hobot i2c stl exit\n");
    (void)diag_fusa_func_unregister((uint16_t)dev->module_id);
}
