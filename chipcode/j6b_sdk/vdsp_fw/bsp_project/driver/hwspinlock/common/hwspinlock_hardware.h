/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/

/**
 * Caution: The configuration information in this file cannot be changed at will.
 * Harware on linux shall prevail.
*/

/**
 * @file hwspinlock_hardware.h
 *
 * @NO{S17E09C04U}
 * @ASIL{B}
 */
#ifndef HWSPINLOCK_HARDWARE_H
#define HWSPINLOCK_HARDWARE_H

/*spinlock instance base*/
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIP
#define CPU_INS0_BASE			(0x32830000U)/**< hwspinlock cpu instance0 base address*/
#define CPU_INS1_BASE			(0x32840000U)/**< hwspinlock cpu instance1 base address*/
#define BPU_INS0_BASE			(0x43980000U)/**< hwspinlock bpu instance0 base address*/
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define CPU_INS0_BASE			(0x25860000U)/**< hwspinlock cpu instance0 base address*/
#define CPU_INS1_BASE			(0x32840000U)/**< hwspinlock cpu instance1 base address*/
#define BPU_INS0_BASE			(0x43980000U)/**< hwspinlock bpu instance0 base address*/
#else
#define CPU_INS0_BASE			(0x290C0000U)/**< hwspinlock cpu instance0 base address*/
#define CPU_INS1_BASE			(0x290D0000U)/**< hwspinlock cpu instance1 base address*/
#define BPU_INS0_BASE			(0x43980000U)/**< hwspinlock bpu instance0 base address*/
#endif
#define CPU_INS0_BASE_ID		(128U)/**< hwspinlock instance0 base id*/
#define CPU_INS1_BASE_ID		(160U)/**< hwspinlock instance1 base id*/
#define BPU_INS0_BASE_ID		(0U)/**< hwspinlock instance1 base id*/
#define HWLOCK_INS_SIZE			(0x10000U)/**< hwspinlock instance size*/

/*register offset*/
#define GETKEY_OFFSET			(0x0U)/**< getkey offset*/
#define CALLKEY_OFFSET			(0x4U)/**< callkey offset*/
#define RETURNKEY_OFFSET		(0x8U)/**< returnkey offset*/
#define RESETKEY_OFFSET			(0xFCU)/**< reset reg addr offset*/
#define SINGLE_LOCK_SIZE		(0x10U)/**< a lock size*/
#define GETKEY_OVERFLOW			(0x7FU)/**< hwspinlock getkey overflow value*/
#define KEY_INIT_VAL			(1U)/**< key init value*/

/*spinlock magic number*/
#define INVALID_TAKEN_ID		(0xFFFFU)/**< invalid taken id*/
#define HWLOCK_TIME_MS_TO_US		(1000U)/**< time factor, ms to us*/
#define HWLOCK_DELAY_INTERVAL		(100U)/**<delay time interval, us*/

/*number of lock*/
#define NUM_HWLOCK_BPU_INS0		(16U)/**< hwspinlock instance1 lock number*/
#define NUM_HWLOCK_CPU_INS0		(32U)/**< hwspinlock instance0 lock number*/
#define NUM_HWLOCK_CPU_INS1		(32U)/**< hwspinlock instance0 lock number*/
#define NUM_HWLOCK_TOTAL		\
	(NUM_HWLOCK_BPU_INS0 + NUM_HWLOCK_CPU_INS0 + NUM_HWLOCK_CPU_INS1)/**< hwspinlock total lock number*/

static inline uint32_t hw_get_hwlock_base(uint32_t lock_id)
{
	if ((lock_id >= BPU_INS0_BASE_ID) &&
	     (lock_id < BPU_INS0_BASE_ID + NUM_HWLOCK_BPU_INS0)) {
		return BPU_INS0_BASE + (lock_id - BPU_INS0_BASE_ID) * SINGLE_LOCK_SIZE;
	} else if ((lock_id >= CPU_INS0_BASE_ID) &&
		   (lock_id < CPU_INS0_BASE_ID + NUM_HWLOCK_CPU_INS0)) {
		return CPU_INS0_BASE + (lock_id - CPU_INS0_BASE_ID) * SINGLE_LOCK_SIZE;
	} else if ((lock_id >= CPU_INS1_BASE_ID) &&
		   (lock_id < CPU_INS1_BASE_ID + NUM_HWLOCK_CPU_INS1)) {
		return CPU_INS1_BASE + (lock_id - CPU_INS1_BASE_ID) * SINGLE_LOCK_SIZE;
	} else {
		return 0;
	}
}

static inline uint32_t hw_get_spinlock_taken_id(uint32_t lock_id)
{
	if (lock_id < BPU_INS0_BASE_ID + NUM_HWLOCK_BPU_INS0) {
		return lock_id - BPU_INS0_BASE_ID;
	} else if ((lock_id >= CPU_INS0_BASE_ID) &&
		   (lock_id < CPU_INS0_BASE_ID + NUM_HWLOCK_CPU_INS0)) {
		return lock_id - CPU_INS0_BASE_ID + NUM_HWLOCK_BPU_INS0;
	} else if ((lock_id >= CPU_INS1_BASE_ID) &&
		   (lock_id < CPU_INS1_BASE_ID + NUM_HWLOCK_CPU_INS1)) {
		return lock_id - CPU_INS1_BASE_ID + NUM_HWLOCK_BPU_INS0 + NUM_HWLOCK_CPU_INS0;
	} else {
		return INVALID_TAKEN_ID;
	}
}

#endif /* HWSPINLOCK_HARDWARE_H */
