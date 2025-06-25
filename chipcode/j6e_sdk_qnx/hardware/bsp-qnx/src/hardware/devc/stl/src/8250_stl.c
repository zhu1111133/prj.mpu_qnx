#include "8250_stl.h"

#define DW_UART_UCV 0xf8
#define UART_VERSION 0x3430332A

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
void hobot_dw8250_stl_disable(DEV_8250 *data,bool disable)
{
	unsigned long flags;

	osal_spin_lock_irqsave(&data->dw8250_stl_spinlock, &flags);
	data->disable_stl = disable;
	osal_spin_unlock_irqrestore(&data->dw8250_stl_spinlock, &flags);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
int32_t hobot_dw8250_periodic_check_cb(void *dev,struct diag_cb_info* cb_info)
{
	uint32_t reg;
	DEV_8250 *data;
	unsigned long flags;

	if (dev == NULL){
		osal_pr_err("%s: dev parameters is NULL\n", __func__);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	data = (DEV_8250 *)dev;

	osal_spin_lock_irqsave(&data->dw8250_stl_spinlock, &flags);
	if (data->disable_stl) {
		osal_spin_unlock_irqrestore(&data->dw8250_stl_spinlock, &flags);
		return 0;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	const uintptr_t* const port = data->port;
	reg = read_8250(port[DW_UART_UCV/0x4]);
	osal_spin_unlock_irqrestore(&data->dw8250_stl_spinlock, &flags);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (reg != UART_VERSION) {
		osal_pr_err("hobot_uart_periodic_check_cb error %x\n", reg);
		return -1;
	}
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
void hobot_8250_stl_init(DEV_8250 *data)
{
	int32_t ret;
	struct diag_fusa_register register_info;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	register_info.module_id = data->module_id;
	register_info.fusa_handler_cb = NULL;
	register_info.inject_cb = NULL;
	register_info.selfcheck_cb = NULL;
	register_info.clear_cb = NULL;
	register_info.periodic_check_cb = hobot_dw8250_periodic_check_cb;
	register_info.data = data;

	osal_spin_init(&data->dw8250_stl_spinlock);
	hobot_dw8250_stl_disable(data,false);

	ret = diag_fusa_func_register(&register_info);
	if (ret) {
		osal_pr_err("uart diag_fusa_func_register fail, ret:%d.\n", ret);
	}
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
void hobot_dw8250_stl_deinit(DEV_8250 *data)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	(void)diag_fusa_func_unregister(data->module_id);
}

