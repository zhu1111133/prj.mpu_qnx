/*
 * $QNXLicenseC:
 * Copyright 2014, 2016 QNX Software Systems.
 *
 * Licensed under the Apache License, Version 2.0 (the "License"). You
 * may not reproduce, modify or distribute this software except in
 * compliance with the License. You may obtain a copy of the License
 * at: http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" basis,
 * WITHOUT WARRANTIES OF ANY KIND, either express or implied.
 *
 * This file may contain contributions from others, either as
 * contributors under the License or as licensors under other terms.
 * Please review this entire file for other proprietary rights or license
 * notices, as well as the QNX Development Suite License Guide at
 * http://licensing.qnx.com/license-guide/ for other information.
 * $
 */
#ifndef SRC_HARDWARE_STARTUP_LIB_PUBLIC_ARM_SCIF_H_
#define SRC_HARDWARE_STARTUP_LIB_PUBLIC_ARM_SCIF_H_
/************************************************************************************
*   Copyright (C) 2010-2011 Renesas Electronics Corporation. All rights reserved.   *
************************************************************************************/
#define _BITFIELD32L(__start_bit,__value) ((__value) << (__start_bit))
#define _BITFIELD16L(__start_bit,__value) ((__value) << (__start_bit))
#define _BITFIELD8L(__start_bit,__value)  ((__value) << (__start_bit))

/******************************** For Horizon J5 Uart ******************************/

/* J5 Uart Base Addresses */
#define J5_UART_BASE0 0x43B80000
#define J5_UART_BASE1 0x43B90000
#define J5_UART_BASE2 0x48050000
#define J5_UART_BASE3 0x48060000
#define J5_UART_SIZE 0x100
#define J5_UART_RBR 0x00 //
#define J5_UART_THR 0x00
#define J5_UART_DLL 0x00
#define J5_UART_IER 0x04
#define J5_UART_DLH 0x04
#define J5_UART_IIR 0x08
#define J5_UART_FCR 0x08
#define J5_UART_EFR 0x08 //
#define J5_UART_LCR 0x0C
#define J5_UART_MCR 0x10
#define J5_UART_XON1 0x10  //
#define J5_UART_ADDR1 0x10 //
#define J5_UART_LSR 0x14
#define J5_UART_XON2 0x14  //
#define J5_UART_ADDR2 0x14 //
#define J5_UART_MSR 0x18
#define J5_UART_TCR 0x18         //
#define J5_UART_XOFF1 0x18       //
#define J5_UART_SPR 0x1C         //
#define J5_UART_TLR 0x1C         //
#define J5_UART_XOFF2 0x1C       //
#define J5_UART_MDR1 0x20        //
#define J5_UART_MDR2 0x24        //
#define J5_UART_SFLSR 0x28       //
#define J5_UART_TXFLL 0x28       //
#define J5_UART_RESUME 0x2C      //
#define J5_UART_TXFLH 0x2C       //
#define J5_UART_SFREGL 0x30      //
#define J5_UART_RXFLL 0x30       //
#define J5_UART_SFREGH 0x34      //
#define J5_UART_RXFLH 0x34       //
#define J5_UART_BLR 0x38         //
#define J5_UART_UASR 0x38        //
#define J5_UART_ACREG 0x3C       //
#define J5_UART_DIV1_6 0x3C      //
#define J5_UART_SCR 0x40         //
#define J5_UART_SSR 0x44         //
#define J5_UART_EBLR 0x48        //
#define J5_UART_OSC_12M_SEL 0x4C //
#define J5_UART_MVR 0x50         //

/* Bit definitions for interrupt identification */
#define J5_II_NOINTR 0x01
#define J5_II_MS 0x00
#define J5_II_TX 0x02
#define J5_II_RX 0x04
#define J5_II_RXTO 0x0C
#define J5_II_LS 0x06
#define J5_II_MASK 0x3F
#define J5_II_FIFO 0x80

/* Bit definitions for line control */
#define J5_LCR_BITS_MASK 0x03
#define J5_LCR_STB2 0x04
#define J5_LCR_PEN 0x08
#define J5_LCR_EPS 0x10
#define J5_LCR_SPS 0x20
#define J5_LCR_BREAK 0x40
#define J5_LCR_DLAB 0x80

/* Bit definitions for modem control */
#define J5_MCR_DTR 0x01
#define J5_MCR_RTS 0x02
#define J5_MCR_CDSTSCH 0x08
#define J5_MCR_LOOPBACK 0x10
#define J5_MCR_XON 0x20
#define J5_MCR_TCRTLR 0x40
#define J5_MCR_CLKSEL 0x80

/* Bit definitions for line status */
#define J5_LSR_RXRDY 0x01
#define J5_LSR_OE 0x02
#define J5_LSR_PE 0x04
#define J5_LSR_FE 0x08
#define J5_LSR_BI 0x10
#define J5_LSR_TXRDY 0x20
#define J5_LSR_TSRE 0x40
#define J5_LSR_RCV_FIFO 0x80

/* Bit definitions for modem status  */
#define J5_MSR_DCTS 0x01
#define J5_MSR_DDSR 0x02
#define J5_MSR_DRING 0x04
#define J5_MSR_DDCD 0x08
#define J5_MSR_CTS 0x10
#define J5_MSR_DSR 0x20
#define J5_MSR_RING 0x40
#define J5_MSR_DCD 0x80

/* Bit definitions for interrupt enable register  */
#define J5_IER_RHR 0x01
#define J5_IER_THR 0x02
#define J5_IER_LS 0x04
#define J5_IER_MS 0x08
#define J5_IER_SLEEP 0x10
#define J5_IER_XOFF 0x20
#define J5_IER_RTS 0x40
#define J5_IER_CTS 0x80

/* Bit definitions for fifo control register  */
#define J5_FCR_ENABLE 0x01
#define J5_FCR_RXCLR 0x02
#define J5_FCR_TXCLR 0x04
#define J5_FCR_DMA 0x08

/* Bit definitions for supplementary status register  */
#define J5_SSR_TXFULL 0x01
#define J5_SSR_WU_STS 0x02

/* Bit definitions for enhanced feature register  */
#define J5_EFR_ENHANCED 0x10
#define J5_EFR_AUTO_RTS 0x40
#define J5_EFR_AUTO_CTS 0x80

/* Mode settings for mode definition register 1  */
#define J5_MDR1_MODE_16X 0x00
#define J5_MDR1_MODE_AUTOBAUD 0x02
#define J5_MDR1_MODE_13X 0x03
#define J5_MDR1_MODE_DISABLE 0x07
#define J5_MDR1_MODE_MSK 0x07

#define J5_UART_LCR_DLAB 0x80
#define J5_UART_LSR_THRE 0x20
#define J5_UART_LSR_BI 0x10
#define J5_UART_LSR_DR 0x01
#define J5_UART_FIFO_ENABLE 0x07

#define J5_SCR_WAKEUPEN (1 << 4)
#define J5_SSR_WAKEUP_STS (1 << 1)

/******************************** For Horizon X2 Uart ******************************/

/* X2 Uart Base Addresses */
#define X2_UART_BASE0      0xA5000000
#define X2_UART_BASE1      0xA5001000
#define X2_UART_BASE2      0xA5002000
#define X2_UART_BASE3      0xA5003000

/* X2 Uart Register Addresses */
#define UART_RDR_OFFSET    0x00  /* Receive Data Register */
#define UART_TDR_OFFSET    0x04  /* Transmit Data Register */
#define UART_LCR_OFFSET    0x08  /* Line Control Register */
#define UART_ENR_OFFSET    0x0C  /* Enable Register */
#define UART_BCR_OFFSET    0x10  /* Baud Rate Configuration Register */
#define UART_MCR_OFFSET    0x14  /* Modem Control Register */
#define UART_TCR_OFFSET    0x18  /* Test Control Register */
#define UART_FCR_OFFSET    0x1C  /* FIFO Configuration Register */
#define UART_LSR_OFFSET    0x20  /* Line Status Register */
#define UART_MSR_OFFSET    0x24  /* Modem Status Register */
#define UART_RXADDR_OFFSET         0x28  /* Receive DMA Base Address Register */
#define UART_RXSIZE_OFFSET         0x2C  /* Receive DMA Size Register */
#define UART_RXDMA_OFFSET          0x30  /* Receive DMA Control Register */
#define UART_TXADDR_OFFSET         0x34  /* Transmit DMA Base Address Register */
#define UART_TXSIZE_OFFSET         0x38  /* Transmit DMA Size Register */
#define UART_TXDMA_OFFSET          0x3C  /* Transmit DMA Control Register */
#define UART_SRC_PND_OFFSET        0x40  /* Interrupt Source Pending Register */
#define UART_INT_MASK_OFFSET       0x44  /* Interrupt Mask Register */
#define UART_INT_SETMASK_OFFSET    0x48  /* Interrupt Set Mask Register */
#define UART_INT_UNMASK_OFFSET     0x4C  /* Interrupt Unmask Register */
/* For IR Mode */
#define UART_IR_EN_OFFSET         0x100  /* IR Mode Enable */
#define UART_IR_CTRL_OFFSET       0x104  /* IR Configuration Registers */
#define UART_IR_FIL_OFFSET        0x108  /* IR Glitch Filter Time */
#define UART_IR_LEADS_OFFSET      0x10C  /* IR AGC Timing Control */
#define UART_IR_LEADE_OFFSET      0x110  /* IR Time Lag of AGC to Generate Repeate */
#define UART_IR_SLEADE_OFFSET     0x114  /* IR Time Lag of AGC to Genearte Command */
#define UART_IR_BIT0_OFFSET       0x118
#define UART_IR_BIT1_OFFSET       0x11C
#define UART_IR_BUSY_OFFSET       0x120
#define UART_IR_SRCPND_OFFSET     0x124
#define UART_IR_INTMASK_OFFSET    0x128
#define UART_IR_SETMASK_OFFSET    0x12C
#define UART_IR_UNMASK_OFFSET     0x130
#define UART_IR_DATA_H_OFFSET     0x134
#define UART_IR_DATA_L_OFFSET     0x138
#define UART_IR_TIMEOUT_OFFSET    0x13C


/* Uart enable register bits define */
#define X2_ENR_EN 		(1 << 0)	/* uart enabled */
#define X2_ENR_RX_EN	        (1 << 1)	/* RX enabled */
#define X2_ENR_TX_EN	        (1 << 2)	/* TX enabled */

/* Uart line control register bits define */
#define	X2_LCR_BITS 	        (1 << 0)
#define X2_LCR_STOP		(1 << 1)
#define X2_LCR_PEN 		(1 << 2)
#define X2_LCR_EPS		(1 << 3)
#define X2_LCR_SP		(1 << 4)
#define X2_LCR_CTS_EN	        (1 << 5)
#define X2_LCR_RTS_EN	        (1 << 6)
#define X2_LCR_SFC_EN	        (1 << 7)
#define X2_LCR_TOI_MASK         (0xF << 8)
#define X2_LCR_TOI(x)           (((x) & 0xF) << 8)

#define X2_LCR_TOI_32F          5

/* Uart modem control register */
#define X2_MCR_DTRN			(1 << 0)
#define X2_MCR_RTSN			(1 << 1)
#define X2_MCR_LMD_MASK		        0x3
#define X2_MCR_LMD(x)		        (((x) & X2_MCR_LMD_MASK) << 2)
#define X2_MCR_XON_MASK		        0xFF
#define X2_MCR_XON(x)		        (((x) & X2_MCR_XON_MASK) << 8)
#define X2_MCR_XOFF_MASK	        0xFF
#define X2_MCR_XOFF(x)		        (((x) & X2_MCR_XOFF_MASK) << 16)

/* Uart test control register */
#define X2_TCR_LB			(1 << 0)
#define X2_TCR_FFE			(1 << 1)
#define X2_TCR_FPE			(1 << 2)
#define X2_TCR_BRK			(1 << 3)

/* Uart fifo configuration register */
#define X2_FCR_RDMA_EN		(1 << 0)
#define X2_FCR_TDMA_EN		(1 << 1)
#define X2_FCR_RFRST		(1 << 2)
#define X2_FCR_TFRST		(1 << 3)
#define X2_FCR_RFTRL_MASK	0x1F
#define X2_FCR_RFTRL(x)		(((x) & X2_FCR_RFTRL_MASK) << 16)
#define X2_FCR_TFTRL_MASK	0x1F
#define X2_FCR_TFTRL(x)		(((x) & X2_FCR_TFTRL_MASK) << 24)
#define X2_FCR_RFTRL_M      ((0x1F) << 16)
#define X2_FCR_TFTRL_M      ((0x1F) << 24)

/* Uart line status register bits define */
#define X2_LSR_TX_EMPTY		(1 << 12)
#define X2_LSR_TF_EMPTY 	(1 << 11)
#define X2_LSR_TF_TLR 		(1 << 10)
#define X2_LSR_TXRDY 		(1 << 9)
#define X2_LSR_TXBUSY 		(1 << 8)
#define X2_LSR_RF_TLR 		(1 << 7)
#define X2_LSR_RX_TO 		(1 << 6)
#define X2_LSR_RX_OE		(1 << 5)
#define X2_LSR_B_INT		(1 << 4)
#define X2_LSR_F_ERR		(1 << 3)
#define X2_LSR_P_ERR		(1 << 2)
#define X2_LSR_RXRDY 		(1 << 1)
#define X2_LSR_RXBUSY 		(1 <<0)

/*Uart receive DMA register bits define */
#define X2_RXTHD_MASK       (0xF)
#define X2_DMA_RXTHD(x)     (((x) & X2_RXTHD_MASK) << 12u)
#define X2_RXMOS_MASK       (0xF)
#define X2_RXMOS(x)         (((x) & X2_RXMOS_MASK) << 8U)
#define X2_RXLEN_MASK       (0xF)
#define X2_RXLEN(x)         (((x) & X2_RXLEN_MASK) << 4U)
#define X2_RXAE             (1U << 3)
#define X2_RXWRAP           (1U << 2)
#define X2_RXSTP            (1U << 1)
#define X2_RXSTA            (1U << 0)

/*Uart Transmit DMA register bits define */
#define X2_TXTHD_MASK       (0xF)
#define X2_DMA_TXTHD(x)     (((x) & X2_TXTHD_MASK) << 12u)
#define X2_TXMOS_MASK       (0xF)
#define X2_TXMOS(x)         (((x) & X2_TXMOS_MASK) << 8U)
#define X2_TXLEN_MASK       (0xF)
#define X2_TXLEN(x)         (((x) & X2_TXLEN_MASK) << 4U)
#define X2_TXAE             (1U << 3)
#define X2_TXWRAP           (1U << 2)
#define X2_TXSTP            (1U << 1)
#define X2_TXSTA            (1U << 0)

/*
 * UART Interrupt Source Pending Register \
 * UART Interrupt Mask Register \
 * UART Interrupt Set Mask Register \
 * UART Interrupt Unmask Register bits define
 * */
#define X2_INT_TXEPT (1U << 14)
#define X2_INT_TXTHD (1U << 13)
#define X2_INT_TXDON (1U << 12)
#define X2_INT_RXFUL (1U << 11)
#define X2_INT_RXTO (1U << 10)
#define X2_INT_RXOE (1U << 9)
#define X2_INT_BI (1U << 8)
#define X2_INT_FE (1U << 7)
#define X2_INT_PE (1U << 6)
#define X2_INT_RXTHD (1U << 5)
#define X2_INT_RXDON (1U << 4)
#define X2_INT_RIC (1U << 3)
#define X2_INT_DCDC (1U << 2)
#define X2_INT_DSRC (1U << 1)
#define X2_INT_CTSC (1U << 0)

/* uart baud rate register bits define */
#define X2_BCR_MODE_MASK 0x3
#define X2_BCR_MODE(x) (((x)&X2_BCR_MODE_MASK) << 28)
#define X2_BCR_DIV_FRAC_MASK 0x3FF
#define X2_BCR_DIV_FRAC(x) (((x)&X2_BCR_DIV_FRAC_MASK) << 16)
#define X2_BCR_DIV_INT_MASK 0xFFFF
#define X2_BCR_DIV_INT(x) ((x)&X2_BCR_DIV_INT_MASK)

#define BCR_LOW_MODE 16
#define BCR_MID_MODE 8
#define BCR_HIGH_MODE 4

#define RX_TRIGGER_LEVEL 4
#define TX_TRIGGER_LEVEL 0

#define CONFIG_UART_LOW_SPEED_MODE 1

/******************************** For Horizon J6E Uart ******************************/

/* J5 Uart Base Addresses */
#define J6E_UART0_BASE 0x43B80000
#define J6E_UART1_BASE 0x43B90000
#define J6E_UAR2_BASE 0x48050000
#define J6E_UAR3_BASE 0x48060000
#define J6E_UART_SIZE 0x100
#define J6E_UART_RBR 0x00 //
#define J6E_UART_THR 0x00
#define J6E_UART_DLL 0x00
#define J6E_UART_IER 0x04
#define J6E_UART_DLH 0x04
#define J6E_UART_IIR 0x08
#define J6E_UART_FCR 0x08
#define J6E_UART_EFR 0x08 //
#define J6E_UART_LCR 0x0C
#define J6E_UART_MCR 0x10
#define J6E_UART_XON1 0x10  //
#define J6E_UART_ADDR1 0x10 //
#define J6E_UART_LSR 0x14
#define J6E_UART_XON2 0x14  //
#define J6E_UART_ADDR2 0x14 //
#define J6E_UART_MSR 0x18
#define J6E_UART_TCR 0x18         //
#define J6E_UART_XOFF1 0x18       //
#define J6E_UART_SPR 0x1C         //
#define J6E_UART_TLR 0x1C         //
#define J6E_UART_XOFF2 0x1C       //
#define J6E_UART_MDR1 0x20        //
#define J6E_UART_MDR2 0x24        //
#define J6E_UART_SFLSR 0x28       //
#define J6E_UART_TXFLL 0x28       //
#define J6E_UART_RESUME 0x2C      //
#define J6E_UART_TXFLH 0x2C       //
#define J6E_UART_SFREGL 0x30      //
#define J6E_UART_RXFLL 0x30       //
#define J6E_UART_SFREGH 0x34      //
#define J6E_UART_RXFLH 0x34       //
#define J6E_UART_BLR 0x38         //
#define J6E_UART_UASR 0x38        //
#define J6E_UART_ACREG 0x3C       //
#define J6E_UART_DIV1_6 0x3C      //
#define J6E_UART_SCR 0x40         //
#define J6E_UART_SSR 0x44         //
#define J6E_UART_EBLR 0x48        //
#define J6E_UART_OSC_12M_SEL 0x4C //
#define J6E_UART_MVR 0x50         //

/* Bit definitions for interrupt identification */
#define J6E_II_MS 0x00
#define J6E_II_NOINTR 0x01
#define J6E_II_TX 0x02
#define J6E_II_RX 0x04
#define J6E_II_RXTO 0x0C
#define J6E_II_LS 0x06
#define J6E_II_MASK 0x3F
#define J6E_II_FIFO 0x80

/* Bit definitions for line control */
#define J6E_LCR_BITS_MASK 0xFF
#define J6E_LCR_STB2 0x04
#define J6E_LCR_PEN 0x08
#define J6E_LCR_EPS 0x10
#define J6E_LCR_SPS 0x20
#define J6E_LCR_BREAK 0x40
#define J6E_LCR_DLAB 0x80

/* Bit definitions for modem control */
#define J6E_MCR_DTR 0x01
#define J6E_MCR_RTS 0x02
#define J6E_MCR_CDSTSCH 0x08
#define J6E_MCR_LOOPBACK 0x10
#define J6E_MCR_XON 0x20
#define J6E_MCR_TCRTLR 0x40
#define J6E_MCR_CLKSEL 0x80

/* Bit definitions for line status */
#define J6E_LSR_RXRDY 0x01
#define J6E_LSR_OE 0x02
#define J6E_LSR_PE 0x04
#define J6E_LSR_FE 0x08
#define J6E_LSR_BI 0x10
#define J6E_LSR_TXRDY 0x20
#define J6E_LSR_TSRE 0x40
#define J56E_LSR_RCV_FIFO 0x80

/* Bit definitions for modem status  */
#define J6E_MSR_DCTS 0x01
#define J6E_MSR_DDSR 0x02
#define J6E_MSR_DRING 0x04
#define J6E_MSR_DDCD 0x08
#define J6E_MSR_CTS 0x10
#define J6E_MSR_DSR 0x20
#define J6E_MSR_RING 0x40
#define J6E_MSR_DCD 0x80

/* Bit definitions for interrupt enable register  */
#define J6E_IER_RHR 0x01
#define J6E_IER_THR 0x02
#define J6E_IER_LS 0x04
#define J6E_IER_MS 0x08
#define J6E_IER_SLEEP 0x10
#define J6E_IER_XOFF 0x20
#define J6E_IER_RTS 0x40
#define J6E_IER_CTS 0x80

/* Bit definitions for fifo control register  */
#define J6E_FCR_ENABLE 0x01
#define J6E_FCR_RXCLR 0x02
#define J6E_FCR_TXCLR 0x04
#define J6E_FCR_DMA 0x08

/* Bit definitions for supplementary status register  */
#define J6E_SSR_TXFULL 0x01
#define J6E_SSR_WU_STS 0x02

/* Bit definitions for enhanced feature register  */
#define J6E_EFR_ENHANCED 0x10
#define J6E_EFR_AUTO_RTS 0x40
#define J6E_EFR_AUTO_CTS 0x80

/* Mode settings for mode definition register 1  */
#define J6E_MDR1_MODE_16X 0x00
#define J6E_MDR1_MODE_AUTOBAUD 0x02
#define J6E_MDR1_MODE_13X 0x03
#define J6E_MDR1_MODE_DISABLE 0x07
#define J6E_MDR1_MODE_MSK 0x07

#define J6E_UART_LCR_DLAB 0x80
#define J6E_UART_LSR_THRE 0x20
#define J6E_UART_LSR_BI 0x10
#define J6E_UART_LSR_DR 0x01
#define J6E_UART_FIFO_ENABLE 0x07

#define J6E_SCR_WAKEUPEN (1 << 4)
#define J6E_SSR_WAKEUP_STS (1 << 1)

#if defined(__QNXNTO__) && defined(__USESRCVERSION)
#include <sys/srcversion.h>
__SRCVERSION("$URL: "
             "http://svn.ott.qnx.com/product/mainline/hardware/startup/lib/"
             "public/arm/scif.h $ $Rev: 805891 $")
#endif

#endif //SRC_HARDWARE_STARTUP_LIB_PUBLIC_ARM_SCIF_H_
