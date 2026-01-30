/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2016-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
#include <assert.h>
#include <stdio.h>
#include <xtensa/xos.h>
#include <xtensa/xtutil.h>
#include <unistd.h>
#include "platform.h"
#include "ns16550.h"

#define UART_CLK_PREDIV		(16U)
#define UART_CLK_IN			(UART_CLK_SRC / UART_CLK_PREDIV)

#define LCRVAL   (LCR_8N1)                    /* 8 data, 1 stop, no parity */
#define MCRVAL   (MCR_DTR | MCR_RTS)          /* RTS/DTR */
#define FCRVAL   (FCR_FIFO_EN | FCR_RXSR | FCR_TXSR)  /* Clear & enable FIFOs */
//DLF_SIZE is 16 before 0.9 pre2
#define DLF_SIZE (64U)
#define UART_ERR (-1)

static uint32_t g_current_port = UART_BASE;

static uint32_t uart_readl( uint32_t offset)
{
	return __raw_readl(g_current_port + offset);
}

/*code review E1: register operation, no need to return value*/
static void uart_writel(uint32_t offset, uint32_t val)
{
	__raw_writel(val, g_current_port + offset);
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static int32_t ns16550_init_flag = 0;
void uart_ns16550_init(void)
{
	if (ns16550_init_flag == 1)
		return;
	uint32_t baud_divisor = UART_CLK_IN / UART_BAUDRATE;
	uint32_t baud_divisor_frac;
	uint32_t dlf_size ;
	uint32_t regval = 0U;

	uart_writel(UART_REG_DLF, MASK_FFFFFFFF);
	dlf_size = uart_readl(UART_REG_DLF) + 1U;
	baud_divisor_frac = ((UART_CLK_IN % UART_BAUDRATE) * dlf_size) / UART_BAUDRATE;
	uart_writel(UART_REG_IER,0);
	regval = (LCR_BKSE | LCRVAL);
	uart_writel(UART_REG_LCR , regval);
	uart_writel(UART_REG_IER ,(uint32_t)((baud_divisor >> (uint32_t)8U) & (uint32_t)0xffU));
	uart_writel(UART_REG_RBR ,(uint32_t)(baud_divisor & (uint32_t)0xffU));
	uart_writel(UART_REG_DLF ,(uint32_t)(baud_divisor_frac));
	regval = LCRVAL;
	uart_writel(UART_REG_LCR , regval);
	regval = MCRVAL;
	uart_writel(UART_REG_MCR , regval);
	regval = FCRVAL;
	uart_writel(UART_REG_FCR , regval);
	ns16550_init_flag = 1;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void uart_ns16550_reinit(void)
{
}

void uart_ns16550_putc(char c)
{
	while (((__raw_readl(g_current_port + LSR_OFFSET)) &  LSR_THRE) == 0U) {
	}

	__raw_writel((uint32_t)c, g_current_port + RBR_OFFSET);
}

char uart_ns16550_getc(void)
{
	while(((__raw_readl(g_current_port + LSR_OFFSET)) &  LSR_DR) == 0U) {
	}

	return (char)__raw_readl(g_current_port + RBR_OFFSET);
}

int32_t hb_uart_ns16550_get_param(void)
{
	uint32_t dlf_size = 0U;

	dlf_size = uart_readl(UART_REG_DLF);
	printf("%s[%d]:UART_REG_DLF-0x%x.\n", __func__, __LINE__, dlf_size);
	if (dlf_size != 0U) {
		return VDSP_OK;
	}

	dlf_size = uart_readl(UART_REG_IER);
	printf("%s[%d]:UART_REG_IER-0x%x.\n", __func__, __LINE__, dlf_size);
	if (dlf_size != 0U) {
		return VDSP_OK;
	}

	return VDSP_ERR_FAULT;
}

int32_t hb_uart_ns16550_put_param(uint32_t id)
{
	uint32_t port = UART_BASE;

	switch (id) {
	case UART0_COM:
		port = UART0_BASE;
		break;
	case UART1_COM:
		port = UART1_BASE;
		break;
	case UART2_COM:
		port = UART2_BASE;
		break;
	case UART3_COM:
		port = UART3_BASE;
		break;
	case UART4_COM:
		port = UART4_BASE;
		break;
	default:
		// printf("invalid port id\n");
		break;
	}

	g_current_port = port;

	return 0;
}


uint32_t hb_uart_get_current_port(void)
{
	return g_current_port;
}

int32_t hb_uart_ns16550_porttocom(uint32_t uartport)
{
	int32_t uartcom = (int32_t)UART0_COM;

	const struct {
		uint32_t uartcom;
		uint32_t uartport;
	} tbl[] = {
		{UART0_COM, UART0_BASE},
		{UART1_COM, UART1_BASE},
		{UART2_COM, UART2_BASE},
		{UART3_COM, UART3_BASE},
		{UART4_COM, UART4_BASE},
	};

	for (uint32_t i = 0; i < sizeof(tbl)/sizeof(tbl[0]); i++) {
		if (uartport == tbl[i].uartport) {
			uartcom = (int32_t)tbl[i].uartcom;
			break;
		}
	}

	return uartcom;
}
