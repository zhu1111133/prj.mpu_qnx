/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include "hb_hwlock_test.h"
#include "../bsp_project/driver/hwspinlock/common/hb_hwspinlock.h"
#include "comm_test.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
#define HWLOCK_IS_ERR		(-1)/**< errcode*/

/******************************************************************************/
/*----------------------------------test base---------------------------------*/
/******************************************************************************/
/**equal: value == val2*/
int32_t EXPECT_EQ_L(int32_t val1, int32_t val2, const char* funcname, uint32_t linenum)
{
	if (val1 != val2) {
		test_err("Expect %d, Actual %d\n", val1, val2);
		return TEST_CASE_ERR;
	} else {
		return TEST_CASE_OK;
	}
}

/**no equal: val1 != val2*/
int32_t EXPECT_NE_L(int32_t val1, int32_t val2, const char* funcname, uint32_t linenum)
{
	if (val1 == val2) {
		test_err("Expect !%d, Actual %d\n", val1, val2);
		return TEST_CASE_ERR;
	} else {
		return TEST_CASE_OK;
	}
}

/**great than: val1 > val2*/
int32_t EXPECT_GT_L(int32_t val1, int32_t val2, const char* funcname, uint32_t linenum)
{
	if (val1 <= val2) {
		test_err("Expect val1 > val2, Actual %d <= %d\n", val1, val2);
		return TEST_CASE_ERR;
	} else {
		return TEST_CASE_OK;
	}
}

/**less than: val1 < val2*/
int32_t EXPECT_LT_L(int32_t val1, int32_t val2, const char* funcname, uint32_t linenum)
{
	if (val1 >= val2) {
		test_err("Expect val1 < val2, Actual %d >= %d\n", val1, val2);
		return TEST_CASE_ERR;
	} else {
		return TEST_CASE_OK;
	}
}

/**no null: val2 != NULL*/
int32_t EXPECT_UNNULL_L(void *val2, const char* funcname, uint32_t linenum)
{
	if (NULL == val2) {
		test_err("Expect !NULL, Actual NULL\n");
		return TEST_CASE_ERR;
	} else {
		return TEST_CASE_OK;
	}
}

/**null: val2 == NULL*/
int32_t EXPECT_NULL_L(void *val2, const char* funcname, uint32_t linenum)
{
	if (NULL != val2) {
		test_err("Expect NULL, Actual !NULL\n");
		return TEST_CASE_ERR;
	} else {
		return TEST_CASE_OK;
	}
}
/******************************************************************************/
/*----------------------------------api testing-------------------------------*/
/******************************************************************************/
/*os hwspinlock single api case*/

// // for test
// int32_t spinlock_vdsp0_Acore(void)
// {
// 	int i;
// 	for (i = 0; i < 1000; i++) {
// 		EXPECT_EQ(0, hb_hwspinlock_lock(TEST_ID, i, SWLOCK_MODE));
// 		EXPECT_EQ(0, hb_hwspinlock_unlock(TEST_ID));
// 	}
// 	return 0;

// }

// int32_t spinlock_vdsp0_vdsp1(void)
// {
//     //
// 	return 0;
// }



int32_t test_api_single_init(void)
{
	EXPECT_EQ(0, hb_hwspinlock_init());
	EXPECT_EQ(0, hb_hwspinlock_deinit());

	TEST_CASE_PASS;
}

int32_t test_api_single_deinit(void)
{
	EXPECT_EQ(0, hb_hwspinlock_init());
	EXPECT_EQ(0, hb_hwspinlock_deinit());

	TEST_CASE_PASS;
}

/*os lock api valid value test --> id valid*/
int32_t test_api_single_lock_valid_id(void)
{
	uint32_t i;

	EXPECT_EQ(0, hb_hwspinlock_init());

	/*id valid value*/
	for (i = OS_INS0_BASE_ID; i < OS_INS0_BASE_ID + OS_INS0_LOCK_NUM; i++) {
		EXPECT_EQ(0, hb_hwspinlock_lock(i, DEF_DELAY_TIMEOUT, SWLOCK_MODE));
		EXPECT_EQ(0, hb_hwspinlock_unlock(i));
	}

	for (i = OS_INS1_BASE_ID; i < OS_INS1_BASE_ID + OS_INS1_LOCK_NUM; i++) {
		EXPECT_EQ(0, hb_hwspinlock_lock(i, DEF_DELAY_TIMEOUT, SWLOCK_MODE));
		EXPECT_EQ(0, hb_hwspinlock_unlock(i));
	}

	EXPECT_EQ(0, hb_hwspinlock_deinit());

	TEST_CASE_PASS;
}

/*os lock api valid value test --> timeout valid*/
int32_t test_api_single_lock_valid_timeout(void)
{
	uint32_t i;

	EXPECT_EQ(0, hb_hwspinlock_init());

	/*timeout valid value*/
	for (i = 0; i < TEST_MAX_TIMEOUT; i += 500) {
		EXPECT_EQ(0, hb_hwspinlock_lock(TEST_ID, i, SWLOCK_MODE));
		EXPECT_EQ(0, hb_hwspinlock_unlock(TEST_ID));
	}

	EXPECT_EQ(0, hb_hwspinlock_deinit());

	TEST_CASE_PASS;
}

/*os lock api valid value test --> flags valid*/
int32_t test_api_single_lock_valid_flags(void)
{
	EXPECT_EQ(0, hb_hwspinlock_init());
	/*SWLOCK_MODE*/
	EXPECT_EQ(0, hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, SWLOCK_MODE));
	EXPECT_EQ(0, hb_hwspinlock_unlock(TEST_ID));

	/*RAW_MODE*/
	EXPECT_EQ(0, hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, RAW_MODE));
	EXPECT_EQ(0, hb_hwspinlock_unlock(TEST_ID));

	EXPECT_EQ(0, hb_hwspinlock_deinit());

	TEST_CASE_PASS;
}

/*os lock api invalid value test --> id invalid*/
int32_t test_api_single_lock_invalid_id(void)
{
	EXPECT_EQ(0, hb_hwspinlock_init());

	/*id = 0*/
	EXPECT_GT(0, hb_hwspinlock_lock(0, DEF_DELAY_TIMEOUT, SWLOCK_MODE));

	/*id = OS_INS0_BASE_ID - 1*/
	EXPECT_GT(0, hb_hwspinlock_lock(OS_INS0_BASE_ID - 1, DEF_DELAY_TIMEOUT, SWLOCK_MODE));

	/*id = OS_INS0_BASE_ID + OS_INS0_LOCK_NUM + 1*/
	EXPECT_GT(0, hb_hwspinlock_lock(OS_INS0_BASE_ID + OS_INS0_LOCK_NUM + 1, DEF_DELAY_TIMEOUT, SWLOCK_MODE));

	/*id = OS_INS1_BASE_ID - 1*/
	EXPECT_GT(0, hb_hwspinlock_lock(OS_INS1_BASE_ID - 1, DEF_DELAY_TIMEOUT, SWLOCK_MODE));

	/*id = OS_INS1_BASE_ID + OS_INS1_LOCK_NUM + 1*/
	EXPECT_GT(0, hb_hwspinlock_lock(OS_INS1_BASE_ID + OS_INS1_LOCK_NUM + 1, DEF_DELAY_TIMEOUT, SWLOCK_MODE));

	/*id = MAX_INVALID_ID*/
	EXPECT_GT(0, hb_hwspinlock_lock(MAX_INVALID_ID, DEF_DELAY_TIMEOUT, SWLOCK_MODE));

	EXPECT_EQ(0, hb_hwspinlock_deinit());

	TEST_CASE_PASS;
}

/*os lock api invalid value test --> flags invalid*/
int32_t test_api_single_lock_invalid_flags(void)
{
	EXPECT_EQ(0, hb_hwspinlock_init());

	/*flags = MAX_MODE*/
	EXPECT_GT(0, hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, MAX_MODE));

	EXPECT_EQ(0, hb_hwspinlock_deinit());

	TEST_CASE_PASS;
}

/*os lock api repeated call test*/
int32_t test_api_single_lock_repeat(void)
{
	EXPECT_EQ(0, hb_hwspinlock_init());

	/*flags = SWLOCK_MODE*/
	EXPECT_EQ(0, hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, SWLOCK_MODE));
	EXPECT_GT(0, hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, SWLOCK_MODE));
	EXPECT_EQ(0, hb_hwspinlock_unlock(TEST_ID));
	EXPECT_EQ(0, hb_hwspinlock_deinit());

	TEST_CASE_PASS;
}

/*os unlock api valid value test --> id valid*/
int32_t test_api_single_unlock_valid_id(void)
{
	uint32_t i;

	EXPECT_EQ(0, hb_hwspinlock_init());

	/*id valid value*/
	for (i = OS_INS0_BASE_ID; i < OS_INS0_BASE_ID + OS_INS0_LOCK_NUM; i++) {
		EXPECT_EQ(0, hb_hwspinlock_lock(i, DEF_DELAY_TIMEOUT, SWLOCK_MODE));
		EXPECT_EQ(0, hb_hwspinlock_unlock(i));
	}

	for (i = OS_INS1_BASE_ID; i < OS_INS1_BASE_ID + OS_INS1_LOCK_NUM; i++) {
		EXPECT_EQ(0, hb_hwspinlock_lock(i, DEF_DELAY_TIMEOUT, SWLOCK_MODE));
		EXPECT_EQ(0, hb_hwspinlock_unlock(i));
	}

	EXPECT_EQ(0, hb_hwspinlock_deinit());

	TEST_CASE_PASS;
}

/*os unlock api valid value test --> flags valid*/
int32_t test_api_single_unlock_valid_flags(void)
{
	EXPECT_EQ(0, hb_hwspinlock_init());
	/*SWLOCK_MODE*/
	EXPECT_EQ(0, hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, SWLOCK_MODE));
	EXPECT_EQ(0, hb_hwspinlock_unlock(TEST_ID));

	/*RAW_MODE*/
	EXPECT_EQ(0, hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, RAW_MODE));
	EXPECT_EQ(0, hb_hwspinlock_unlock(TEST_ID));

	EXPECT_EQ(0, hb_hwspinlock_deinit());

	TEST_CASE_PASS;
}

/*os unlock api invalid value test --> id invalid*/
int32_t test_api_single_unlock_invalid_id(void)
{
	EXPECT_EQ(0, hb_hwspinlock_init());

	/*id = 0*/
	EXPECT_GT(0, hb_hwspinlock_unlock(0));

	/*id = OS_INS0_BASE_ID - 1*/
	EXPECT_GT(0, hb_hwspinlock_unlock(OS_INS0_BASE_ID - 1));

	/*id = OS_INS0_BASE_ID + OS_INS0_LOCK_NUM + 1*/
	EXPECT_GT(0, hb_hwspinlock_unlock(OS_INS0_BASE_ID + OS_INS0_LOCK_NUM + 1));

	/*id = OS_INS1_BASE_ID - 1*/
	EXPECT_GT(0, hb_hwspinlock_unlock(OS_INS1_BASE_ID - 1));

	/*id = OS_INS1_BASE_ID + OS_INS1_LOCK_NUM + 1*/
	EXPECT_GT(0, hb_hwspinlock_unlock(OS_INS1_BASE_ID + OS_INS1_LOCK_NUM + 1));

	/*id = MAX_INVALID_ID*/
	EXPECT_GT(0, hb_hwspinlock_unlock(MAX_INVALID_ID));

	EXPECT_EQ(0, hb_hwspinlock_deinit());

	TEST_CASE_PASS;
}

/*os unlock api invalid value test --> flags invalid*/
int32_t test_api_single_unlock_invalid_flags(void)
{
	EXPECT_EQ(0, hb_hwspinlock_init());

	/*flags = MAX_MODE*/
	EXPECT_GT(0, hb_hwspinlock_unlock(TEST_ID));

	EXPECT_EQ(0, hb_hwspinlock_deinit());

	TEST_CASE_PASS;
}

/*os unlock api repeated call test*/
int32_t test_api_single_unlock_repeat(void)
{
	EXPECT_EQ(0, hb_hwspinlock_init());

	/*flags = SWLOCK_MODE*/
	EXPECT_EQ(0, hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, SWLOCK_MODE));
	EXPECT_EQ(0, hb_hwspinlock_unlock(TEST_ID));
	EXPECT_GT(0, hb_hwspinlock_unlock(TEST_ID));

	/*flags = SWLOCK_MODE*/
	EXPECT_EQ(0, hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, RAW_MODE));
	EXPECT_EQ(0, hb_hwspinlock_unlock(TEST_ID));
	EXPECT_GT(0, hb_hwspinlock_unlock(TEST_ID));

	EXPECT_EQ(0, hb_hwspinlock_deinit());

	TEST_CASE_PASS;
}

/*os api series test: lock --> unlock*/
int32_t test_api_series_lock_unlock(void)
{
	EXPECT_EQ(0, hb_hwspinlock_init());

	/*flags = SWLOCK_MODE*/
	EXPECT_EQ(0, hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, SWLOCK_MODE));
	EXPECT_EQ(0, hb_hwspinlock_unlock(TEST_ID));

	/*flags = RAW_MODE*/
	EXPECT_EQ(0, hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, RAW_MODE));
	EXPECT_EQ(0, hb_hwspinlock_unlock(TEST_ID));

	EXPECT_EQ(0, hb_hwspinlock_deinit());

	TEST_CASE_PASS;
}

/*os api series test: unlock*/
int32_t test_api_series_unlock(void)
{
	/*flags = SWLOCK_MODE*/
	EXPECT_GT(0, hb_hwspinlock_unlock(TEST_ID));

	/*flags = RAW_MODE*/
	EXPECT_GT(0, hb_hwspinlock_unlock(TEST_ID));

	EXPECT_EQ(0, hb_hwspinlock_init());

	/*flags = SWLOCK_MODE*/
	EXPECT_GT(0, hb_hwspinlock_unlock(TEST_ID));

	/*flags = RAW_MODE*/
	EXPECT_GT(0, hb_hwspinlock_unlock(TEST_ID));

	EXPECT_EQ(0, hb_hwspinlock_deinit());

	TEST_CASE_PASS;
}

/*os api paired loop test: lock --> unlock*/
int32_t test_api_loop_lock_unlock(void)
{
	int32_t i = OS_LOOP_TIMES;

	EXPECT_EQ(0, hb_hwspinlock_init());

	while (i--) {
		/*flags = SWLOCK_MODE*/
		EXPECT_EQ(0, hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, SWLOCK_MODE));
		EXPECT_EQ(0, hb_hwspinlock_unlock(TEST_ID));

		/*flags = RAW_MODE*/
		EXPECT_EQ(0, hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, RAW_MODE));
		EXPECT_EQ(0, hb_hwspinlock_unlock(TEST_ID));
	}

	EXPECT_EQ(0, hb_hwspinlock_deinit());

	TEST_CASE_PASS;
}
/******************************************************************************/
/*----------------------------------function testing--------------------------*/
/******************************************************************************/
/*os func test: getkey overflow*/
int32_t test_func_getkey_overflow(void)
{
	EXPECT_EQ(0, hb_hwspinlock_init());

	os_reset_ip();
	os_getkey_overflow();
	EXPECT_GT(0, hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, SWLOCK_MODE));
	EXPECT_EQ(0, hb_hwspinlock_deinit());
	os_reset_ip();
	TEST_CASE_PASS;
}
/******************************************************************************/
/*----------------------------------performance testing-----------------------*/
/******************************************************************************/

/******************************************************************************/
/*----------------------------------scenario testing--------------------------*/
/******************************************************************************/
/*os hwspinlock cpu and os scenario test case*/
int32_t test_scen_cpu_and_os(void)
{
	uint32_t *local_ptr = NULL;

	local_ptr = (uint32_t *)OS_SHM_ADDR;
	EXPECT_EQ(0, hb_hwspinlock_init());
	*local_ptr = SHM_INIT_VALUE;
	test_dbg("OS test_scen_cpu_and_os entry\n");
	test_dbg("OS local_ptr %p\n", local_ptr);
	test_dbg("OS local_ptr %d\n", *local_ptr);
	while(OS_FINISH_CASE != (*local_ptr)) {
		switch ((*local_ptr))
		{
		case OS_TRYLOCK:
			*local_ptr = SHM_INIT_VALUE;
			EXPECT_EQ(0, hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, SWLOCK_MODE));
			test_dbg("OS lock success\n");
			break;
		case OS_UNLOCK:
			*local_ptr = SHM_INIT_VALUE;
			EXPECT_EQ(0, hb_hwspinlock_unlock(TEST_ID));
			test_dbg("OS unlock success\n");
			break;
		case OS_DELAY_LOCK:
			*local_ptr = SHM_INIT_VALUE;
			EXPECT_EQ(0, hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, SWLOCK_MODE));
			*local_ptr = CPUTRYLOCK;
			os_delay_ms(OS_DELAY_TIME);
			EXPECT_EQ(0, hb_hwspinlock_unlock(TEST_ID));
			test_dbg("OS lock-->delay(100ms) success\n");
			break;
		case OS_TIMEOUT_LOCK:
			*local_ptr = SHM_INIT_VALUE;
			EXPECT_EQ(0, hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, SWLOCK_MODE));
			*local_ptr = CPUTRYLOCK;
			os_delay_ms(OS_DELAY_TIMEOUT);
			EXPECT_EQ(0, hb_hwspinlock_unlock(TEST_ID));
			test_dbg("OS OS_TIMEOUT_LOCK end\n");
			break;
		case OS_FREE:
			*local_ptr = SHM_INIT_VALUE;
			test_dbg("OS OS_FREE end\n");
			break;
		default:
			break;
		}
	}

	*local_ptr = SHM_INIT_VALUE;
	EXPECT_EQ(0, hb_hwspinlock_deinit());

	TEST_CASE_PASS;
}

/******************************************************************************/
/*----------------------------------reliability testing--------------------------*/
/******************************************************************************/
/*os hwspinlock cpu and os reliability test case*/
int32_t test_rely_cpu_os_24h(void)
{
	uint32_t *local_ptr = NULL;

	local_ptr = (uint32_t *)OS_SHM_ADDR;
	EXPECT_EQ(0, hb_hwspinlock_init());

	while(OS_FINISH_CASE != (*local_ptr)) {
		switch ((*local_ptr))
		{
		case OS_AND_CPU_24H:
			EXPECT_EQ(0, hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, SWLOCK_MODE));
			EXPECT_EQ(0, hb_hwspinlock_unlock(TEST_ID));
			break;
		case OS_FREE:
			*local_ptr = SHM_INIT_VALUE;
			break;
		default:
			break;
		}
	}

	EXPECT_EQ(0, hb_hwspinlock_deinit());

	TEST_CASE_PASS;
}

/******************************************************************************/
/*----------------------------------testability testing-----------------------*/
/******************************************************************************/
