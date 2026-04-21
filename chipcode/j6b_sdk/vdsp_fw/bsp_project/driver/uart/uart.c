/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2016-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
#include "ns16550.h"

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static int32_t uart_init_flag = 0;

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
void uart_init(void)
{
	if (uart_init_flag == 1)
		return;
	uart_ns16550_init();
	uart_init_flag = 1;
}

static void uart_putc_polled(char c)
{
	uart_ns16550_putc(c);
}

static char uart_getchar_polled(void)
{
	char c;
	c = uart_ns16550_getc();

	return c;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int32_t inbyte(void)
{
	return (int32_t)uart_getchar_polled();
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
void outbyte(int32_t c)
{
	uart_putc_polled((char)c);
}
