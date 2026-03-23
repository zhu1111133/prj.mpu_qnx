/**
 * @file        i_ops.c
 * @brief       general peripherals interface - register interface
 * @details     implement the general peripheral register interface definition.
 *              because some low-coupling peripherals do not need to be implemented in the ddr repository.
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */
/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <interface/sys_console.h>
#include <interface/sys_ops.h>

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/

/*********************************************************************
 ************************* Function Definition  **********************
 *********************************************************************/
/**
 * @NO{S03E04C02I0003}
 * @ASIL{D}
 * @brief Default printf interface, empty interface so that prevent printing exceptions
 * @param[in] format: Format control string
 * @return always retrun 0
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static int __printf(const char *format, ...)
{
	/* default printf interface */
	(void)format;
	return 0;
}

/**
 * @NO{S03E04C02I0002}
 * @ASIL{D}
 * @brief Default scanf interface, empty interface so that prevent scanf exceptions
 * @param[in] format: Format control string
 * @return always retrun 0
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static int __scanf(const char *format, ...)
{
	/* default scanf interface */
	(void)format;
	return 0;
}

/**
 * @NO{S03E04C02I0001}
 * @ASIL{D}
 * @brief DDR dependent peripheral interface registration function
 * @param[in] ops: A pointer of external peripheral interface sets
 * @return None
 * @data_read None
 * @data_updated g_ops: Updated peripheral interface sets
 * @callgraph
 * @callergraph
 * @design
 */
void hobot_ddr_register_ops(const struct ddr_ops *ops)
{
	if (ops->printf_func != NULL)
		g_ops.printf_func = ops->printf_func;

	if (ops->scanf_func != NULL)
		g_ops.scanf_func = ops->scanf_func;
}

/* Default Interface */
struct ddr_ops g_ops = {
	.printf_func = __printf,
	.scanf_func = __scanf,
};
