/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
#ifndef NS16550_H
#define NS16550_H

#include <stdint.h>
#include "hb_hardware_cfg.h"

struct NS16550 {
	uint32_t rbr;       /* 0 */
	uint32_t ier;       /* 1 */
	uint32_t fcr;       /* 2 */
	uint32_t lcr;       /* 3 */
	uint32_t mcr;       /* 4 */
	uint32_t lsr;       /* 5 */
	uint32_t msr;       /* 6 */
	uint32_t scr;       /* 7 */
	uint32_t res8;
	uint32_t res9;
	uint32_t res10;
	uint32_t res11;
	uint32_t res12;
	uint32_t res13;
	uint32_t res14;
	uint32_t res15;
	uint32_t res16;
	uint32_t res17;
	uint32_t res18;
	uint32_t res19;
	uint32_t res20;
	uint32_t res21;
	uint32_t res22;
	uint32_t res23;
	uint32_t res24;
	uint32_t res25;
	uint32_t res26;
	uint32_t res27;
	uint32_t res28;
	uint32_t res29;
	uint32_t res30;
	uint32_t usr;       /* 31 */
	uint32_t rsv[16];   /* 32-47 */
	uint32_t dlf;       /* 48 */
} __attribute__ ((packed));

#define RBR_OFFSET (0U)
#define IER_OFFSET (4U)
#define FCR_OFFSET (8U)
#define LCR_OFFSET (12U)
#define MCR_OFFSET (16U)
#define LSR_OFFSET (20U)
#define MSR_OFFSET (24U)
#define SCR_OFFSET (28U)
#define DLF_OFFSET (192U)

#define MASK_FFFFFFFF (0xffffffffu)

#define UART0_COM UINT32_C(0)
#define UART1_COM UINT32_C(1)
#define UART2_COM UINT32_C(2)
#define UART3_COM UINT32_C(3)
#define UART4_COM UINT32_C(4)

#define thr rbr
#define iir fcr
#define dll rbr
#define dlm ier

typedef volatile struct NS16550 *NS16550_t;

#define FCR_FIFO_EN     (0x01U)        /* Fifo enable */
#define FCR_RXSR        (0x02U)        /* Receiver soft reset */
#define FCR_TXSR        (0x04U)        /* Transmitter soft reset */

#define MCR_DTR         (0x01U)
#define MCR_RTS         (0x02U)
#define MCR_DMA_EN      (0x04U)
#define MCR_TX_DFR      (0x08U)

#define LCR_WLS_MSK     (0x03U)        /* character length slect mask */
#define LCR_WLS_5       (0x00U)        /* 5 bit character length */
#define LCR_WLS_6       (0x01U)        /* 6 bit character length */
#define LCR_WLS_7       (0x02U)        /* 7 bit character length */
#define LCR_WLS_8       (0x03U)        /* 8 bit character length */
#define LCR_STB         (0x04U)        /* Number of stop Bits, off = 1, on = 1.5 or 2) */
#define LCR_PEN         (0x08U)        /* Parity eneble */
#define LCR_EPS         (0x10U)        /* Even Parity Select */
#define LCR_STKP        (0x20U)        /* Stick Parity */
#define LCR_SBRK        (0x40U)        /* Set Break */
#define LCR_BKSE        (0x80U)        /* Bank select enable */

#define LSR_DR          (0x01U)        /* Data ready */
#define LSR_OE          (0x02U)        /* Overrun */
#define LSR_PE          (0x04U)        /* Parity error */
#define LSR_FE          (0x08U)        /* Framing error */
#define LSR_BI          (0x10U)        /* Break */
#define LSR_THRE        (0x20U)        /* Xmit holding register empty */
#define LSR_TEMT        (0x40U)        /* Xmitter empty */
#define LSR_ERR         (0x80U)        /* Error */


#define UART_REG_RBR (0x0u)
#define UART_REG_IER (0x4u)
#define UART_REG_FCR (0x8u)
#define UART_REG_LCR (0xcu)
#define UART_REG_MCR (0x10u)
#define UART_REG_LSR (0x14u)
#define UART_REG_MSR (0x18u)
#define UART_REG_SCR (0x1cu)
#define UART_REG_USR (0x7cu)
#define UART_REG_DLF (0xc0u)

/* useful defaults for LCR */
#define LCR_8N1         (0x03U)

void uart_ns16550_init(void);
void uart_ns16550_putc(char c);
char uart_ns16550_getc(void);
void uart_ns16550_reinit(void);
int32_t hb_uart_ns16550_get_param(void);
int32_t hb_uart_ns16550_put_param(uint32_t id);
uint32_t hb_uart_get_current_port(void);
int32_t hb_uart_ns16550_porttocom(uint32_t uartport);

#endif
