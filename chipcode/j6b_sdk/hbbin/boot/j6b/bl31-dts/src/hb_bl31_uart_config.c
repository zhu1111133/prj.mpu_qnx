/*************************************************************************
 *
 * Copyright(C) 2024-2024, Horizon Robotics Co., Ltd. All rights reserved
 *
 *************************************************************************/

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <libfdt.h>
#include <common/fdt_wrappers.h>
#include <errno.h>
#include <hb_bl31_config.h>

/**
 * strchrnul - Find and return a character in a string, or end of string
 * @s: The string to be searched
 * @c: The character to search for
 *
 * Returns pointer to first occurrence of 'c' in s. If c is not found, then
 * return a pointer to the null byte at the end of s.
 */
static const char *strchrnul(const char *s, char c)
{
	while (*s != '\0' && *s != c)
		s++;
	return (const char *)s;
}

static const char *hb_fdt_parse_uart(void *fdt)
{
	int offset;
	int len;
	const char *p;

	offset = fdt_path_offset(fdt, "/chosen");
	if (offset < 0)
		offset = fdt_path_offset(fdt, "/chosen@0");
	if (offset < 0) {
		printf("Missing chosen node\n");
		return NULL;
	}

	/* coverity[misra_c_2012_rule_11_5_violation], ## violation reason SYSSW_V_11.5_02 */
	p = (const char *) fdt_getprop(fdt, offset, "stdout-path", &len);
	if (p == NULL) {
		/* coverity[misra_c_2012_rule_11_5_violation], ## violation reason SYSSW_V_11.5_02 */
		p = (const char *)fdt_getprop(fdt, offset, "linux,stdout-path", &len);
	}
	if (p == NULL || len == 0)
		return NULL;

	return p;
}

/**
 * @NO{S02E01C04}
 * @ASIL{B}
 * @brief Parse uart config
 *
 * @param[in] fdt: device fdt
 * @param[in] conf: Bl31 config data
 *
 * @retval 0: Register success
 * @retval <0: Error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_fdt_to_uart_config(void *fdt)
{
	int offset;
	const char *p, *q, *options = NULL;
	int l;
	int err;
	const void *prop;
	hb_bl31_uart_config_t conf = {
		.header = CONF_TP_INFO(conf_none, TPD_PROPERTY_ONE(sizeof(hb_bl31_uart_config_t))),
		.base = CONF_TPD_INFO_INIT_PROC_SINGLE(CONF_UART_TYPE_BASE),
		.clock_frequency = CONF_TPD_INFO_INIT_PROC_SINGLE(CONF_UART_TYPE_FREQUENCY),
		.baudrate = CONF_TPD_INFO_INIT_PROC_SINGLE(CONF_UART_TYPE_BAUDRATE),
		.is_log_enabled = CONF_TPD_INFO_INIT_PROC_SINGLE(CONF_UART_TYPE_IS_LOG_ENABLED),
	};

	p = hb_fdt_parse_uart(fdt);
	if (p == NULL)
		return -ENOENT;

	conf.header.type = conf_uart;

	q = strchrnul(p, ':');
	if (*q != '\0')
		options = &q[1];
	l = (int)(q - p);

	offset = fdt_path_offset_namelen(fdt, p, l);
	if (offset < 0) {
		printf("Can't found %s node, please setup it\n", p);
		return -FDT_ERR_NOTFOUND;
	}

	if (fdt_get_reg_props_by_index(fdt, offset, 0,
								   (uint64_t *)&conf.base.data, NULL) < 0) {
		printf("Can't found uart base from node %s, please setup it\n", p);
		return -FDT_ERR_NOTFOUND;
	}

	err = fdt_read_uint32(fdt, offset, "clock-frequency",
			(uint32_t *) &conf.clock_frequency.data);
	if (err < 0) {
		printf("FCONF: Could not read clock-frequency property in clk node\n");
		return err;
	}

	if (options != NULL) {
		/* coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01 */
		/* coverity[misra_c_2012_rule_22_8_violation], ## violation reason SYSSW_V_22.8_01 */
		/* coverity[misra_c_2012_rule_22_9_violation], ## violation reason SYSSW_V_22.9_01 */
		conf.baudrate.data[0] = (uint32_t) strtoul(options, NULL, 0);
	} else {
		/* It's OK to not set current-speed */
		(void) fdt_read_uint32(fdt, offset, "current-speed",
				(uint32_t *) &conf.baudrate.data);
	}

	prop = fdt_getprop(fdt, offset, "hobot,j6x,atf-log-init", &l);
	if (prop != NULL) {
		conf.is_log_enabled.data[0] = 1UL;
	}

	return hb_bl31_config_populate(fdt, bl31_conf_vector[conf_uart]->name,
                                   (void *)&conf, sizeof(conf));
}

static void fconf_add_uart_func(void) __attribute__((constructor));

static void fconf_add_uart_func(void)
{
	static bl31_config_t conf = {
		.func = hb_fdt_to_uart_config,
		.name = CONF_UART,
	};

	bl31_conf_vector[conf_uart] = &conf;
}
