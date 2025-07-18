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
#define NUM_IPCM			(3)/**< ipcm number*/
#define NUM_DATA_PER_IPCM		(7)/**< data register number per ipcm*/
#define BYTES_DATA_PER_IPCM		(28)/**< data register number per ipcm*/
#define NUM_INT_PER_IPCM		(6)/**< interrupt number per ipcm*/
#define NUM_LOCAL_INT_PER_IPCM		(1)/**< mailbox channel number per ipcm*/
#define NUM_MBOX_PER_IPCM		(6)/**< mailbox number per ipcm*/
#define NUM_CHAN_PER_IPCM		(1)/**< mailbox channel number per ipcm*/
#define NUM_CHAN_TOTAL			(16)/**< mailbox channel number all ipcm*/
#define IPCM_SIZE			(0x1000)/**< ipcm base address*/
#define LOCAL_INT_ENABLE		(1)/**< local interrupt ennable*/
#define MBOX_NO_AUTO_ACK		(0)/**< disable auto ack*/
#define MBOX_NO_AUTO_LINK		(0)/**< disable auto link*/
#define MBOX_ACK_LINK_DEFAULT		(MBOX_NO_AUTO_ACK|MBOX_NO_AUTO_LINK)/**< default disable auto ack and link*/
#define MAX_TRANS_FLAGS_BIT		(4)/**< trans_flags max bit location*/
#define NUM_USER_DATA			(5)/**< user data register number*/
#define BYTES_USER_DATA			(28)/**< user data max bytes*/
#define SIZE_DATA_ID			(6)/**< size location in data register*/

#endif /*MBOX_PLATFORM_H*/
