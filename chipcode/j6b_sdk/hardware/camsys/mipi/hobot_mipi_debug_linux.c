#include "hobot_mipi_csi.h"
#include "hobot_mipi_debug.h"

/**
 * @file hobot_mipi_debug_linux.c
 *
 * @NO{S10E03C01}
 * @ASIL{B}
 */

extern const struct mipi_phy_dbg_ops_s mipi_csi_phy_debug_ops;
extern const struct mipi_dbg_ops_s mipi_csi_rx_debug_ops;
extern const struct mipi_dbg_ops_s mipi_csi_tx_debug_ops;
extern struct mipi_csidbg_s g_cdbg;

char *class_s;
module_param(class_s, charp, 0644); /* PRQA S 0605,0636,4501 */ /* module_param macro */
/**
 * @NO{S10E03C01I}
 * @ASIL{B}
 * @brief mipi csi debug driver init
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t __init hobot_mipi_csi_debug_init(void)
{
	int32_t ret;

	/* prepare class */
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	g_cdbg.csi_class = (struct class *)hobot_mipi_csi_debug_class();

	ret = hobot_mipi_phy_debug_setup(&mipi_csi_phy_debug_ops);
	if (ret < 0)
		return ret;

	ret = hobot_mipi_csi_debug_setup(&mipi_csi_rx_debug_ops, &mipi_csi_tx_debug_ops);
	if (ret < 0) {
		hobot_mipi_phy_debug_setup(NULL);
		return ret;
	}

	return ret;
}

/**
 * @NO{S10E03C01I}
 * @ASIL{B}
 * @brief mipi csi debug driver exit
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void __exit hobot_mipi_csi_debug_exit(void)
{
	hobot_mipi_csi_debug_setup(NULL, NULL);
	hobot_mipi_phy_debug_setup(NULL);
}

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
late_initcall_sync(hobot_mipi_csi_debug_init); /* PRQA S 0605 */ /* late_initcall_sync macro */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
module_exit(hobot_mipi_csi_debug_exit); /* PRQA S 0605 */ /* module_exit macro */
MODULE_LICENSE("GPL"); /* PRQA S ALL */ /* linux macro */
MODULE_AUTHOR("Lan Mingang <mingang.lan@horizon.ai>"); /* PRQA S ALL */ /* linux macro */
MODULE_DESCRIPTION("HOBOT MIPI DEBUG Driver"); /* PRQA S ALL */ /* linux macro */
