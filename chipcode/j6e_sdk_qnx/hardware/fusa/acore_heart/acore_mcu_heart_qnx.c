#include <osal.h>


extern int32_t acore_mcu_heart_probe(struct platform_device *pdev);
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int32_t acore_mcu_heart(void) {
    struct platform_device *pdev = NULL;

    pdev = qnx_drv_register_device(NULL, "hobot,acore_mcu_heart", acore_mcu_heart_probe);
    if (pdev != NULL) {
		osal_pr_info("[%s, %d], pdev->name:%s, node_name:%s\n", __func__, __LINE__, pdev->name, pdev->dev.of_node->name);
	} else {
		osal_pr_err("Can not find acore_mcu_heart\n");
	}

    return 0;
}
