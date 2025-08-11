/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/

/**
 * @file mbox_platform.h
 *
 * @NO{S17E09C06U}
 * @ASIL{B}
 */

#ifndef MBOX_PLATFORM_H
#define MBOX_PLATFORM_H

/*config information in optee*/
#define NUM_IPCM			(1U)/**< ipcm number*/
#define NUM_DATA_PER_IPCM		(7U)/**< data register number per ipcm*/
#define BYTES_DATA_PER_IPCM		(28)/**< data register number per ipcm*/
#define NUM_INT_PER_IPCM		(32U)/**< interrupt number per ipcm*/
#define NUM_LOCAL_INT_PER_IPCM		(10)/**< mailbox channel number per ipcm*/
#define NUM_MBOX_PER_IPCM		(32U)/**< mailbox number per ipcm*/
#define NUM_CHAN_PER_IPCM		(10U)/**< mailbox channel number per ipcm*/
#define NUM_CHAN_TOTAL			(10)/**< mailbox channel number all ipcm*/
#define IPCM_SIZE			(0x1000U)/**< ipcm base address*/
#define LOCAL_INT_ENABLE		(1)/**< local interrupt ennable*/
#define MBOX_NO_AUTO_ACK		(0U)/**< disable auto ack*/
#define MBOX_NO_AUTO_LINK		(0U)/**< disable auto link*/
#define MBOX_ACK_LINK_DEFAULT		(MBOX_NO_AUTO_ACK|MBOX_NO_AUTO_LINK)/**< default disable auto ack and link*/
#define MAX_TRANS_FLAGS_BIT		(4)/**< trans_flags max bit location*/
#define NUM_USER_DATA			(7)/**< user data register number*/
#define BYTES_USER_DATA			(28)/**< user data max bytes*/
#define SIZE_DATA_ID			(6)/**< size location in data register*/
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIP
#define CPU_IPCM0_BASE			(0x32F00000U)/**< cpu ipcm0 base address*/
#define CPU_IPCM1_BASE			(0x32F01000U)/**< cpu ipcm1 base address*/
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define CPU_IPCM0_BASE			(0x25870000U)/**< cpu ipcm0 base address*/
#define CPU_IPCM1_BASE			(0x25880000U)/**< cpu ipcm1 base address*/
#else
#define CPU_IPCM0_BASE			(0x29F00000U)/**< ipcm base address*/
#define CPU_IPCM1_BASE			(0x29F01000U)/**< ipcm base address*/
#endif

#endif /*MBOX_PLATFORM_H*/
