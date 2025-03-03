/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/

#ifndef HB_IPC_TEST__H
#define HB_IPC_TEST__H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include <stdio.h>
#include <stdint.h>

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
/*test case*/
#define API_TEST		(1)
#define FUNCTION_TEST		(2)
#define PERFORMANCE_TEST	(3)
#define SCENARIO_TEST		(4)
#define RELIABILITY_TEST	(5)
#define TESTABILITY_TEST	(6)

/*share memory information*/
#define SHM_SIZ			(0x100)
#define SHM_OFFSET		(0x8)
#define OS_SHM_ADDR		(0x807ff00)

/*case lock information*/
#define MAX_INVALID_ID		(256)
#define OS_DELAY_TIME		(100)//ms
#define OS_DELAY_TIMEOUT	(1000)//ms
#define DEF_DELAY_TIMEOUT	(500)//ms
#define TEST_MAX_TIMEOUT	(5000)//ms
#define TEST_ID			(144)/**< default lock id*/
#define TIME_FACTOR		(10000)
#define OS_INS0_BASE_ID		(144)/**< cpu and vdsp*/
#define OS_INS1_BASE_ID		(176)/**< bpu and vdsp*/
#define OS_INS0_LOCK_NUM	(16)/**< cpu and vdsp*/
#define OS_INS1_LOCK_NUM	(16)/**< bpu and vdsp*/
#define OS_LOOP_TIMES		(1000)/**<  loop test*/
#define TEST_CPU_INS0_BASE	(0x290C0000U)/**< hwspinlock instance0 base address*/
#define TEST_CPU_INS1_BASE	(0x290D0000U)/**< hwspinlock instance1 base address*/
#define TEST_RESET_KEY_OFFSET	(0xfcU)/**< reset key offset*/
#define TEST_RESET_VAL		(1)/**< reset value*/
#define TEST_LOCK_SIZE		(0x10)/**< a lock size*/
#define TEST_GETKEY_OVERFLOW	(0x7fU)/**< hwspinlock getkey overflow value*/
/******************************************************************************/
/*--------------------------------Enumerations--------------------------------*/
/******************************************************************************/
enum os_ops_e
{
	SHM_INIT_VALUE = 0x0,
	OS_TRYLOCK = 0x1,
	OS_UNLOCK,
	OS_DELAY_LOCK,
	OS_TIMEOUT_LOCK,
	OS_AND_CPU_24H,
	CPUTRYLOCK = 0xaa,
	OS_FINISH_CASE = 0xee,
	OS_FREE = 0xff,
};
/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-------------------------Function Prototypes--------------------------------*/
/******************************************************************************/
static inline void os_delay_ms(uint32_t timeout)
{
	while ((uint64_t)(timeout--) * TIME_FACTOR);
}

static inline void os_getkey_overflow(void)
{
	uint32_t i = 0;

	for (i = 0; i <= TEST_GETKEY_OVERFLOW; i++) {
		(void)*((volatile uint32_t *)(TEST_CPU_INS0_BASE + TEST_LOCK_SIZE * TEST_ID));
	}
}

static inline void os_reset_ip(void)
{
	*((volatile uint32_t *)(TEST_CPU_INS0_BASE + TEST_RESET_KEY_OFFSET)) = TEST_RESET_VAL;
	*((volatile uint32_t *)(TEST_CPU_INS1_BASE + TEST_RESET_KEY_OFFSET)) = TEST_RESET_VAL;
}

#endif /*HB_IPC_TEST__H*/
