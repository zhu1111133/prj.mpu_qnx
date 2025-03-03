#include <linux/kernel.h>
#include <linux/string.h>
#include <linux/spinlock.h>
#include "testcase.h"

#define IS_ERROR (1)

/*
 * Synchronization of access to the API is achieved using this spinlock
 */
static DEFINE_SPINLOCK(testcase_lock);

static uint64_t total_case_cnt = 0;
static uint64_t right_case_cnt = 0;
static uint64_t error_case_cnt = 0;
static uint32_t is_err = 0;

/**equal: value == val2*/
void EXPECT_EQ_L(int32_t val1, int32_t val2, const char *funcname, uint32_t linenum)
{
	if (val1 != val2) {
		spin_lock(&testcase_lock);
		is_err = IS_ERROR;
		test_err("%s line %d: Expect %d, Actual %d\n",
			 funcname, linenum, val1, val2);
		spin_unlock(&testcase_lock);
	}
}

/**no equal: val1 != val2*/
void EXPECT_NE_L(int32_t val1, int32_t val2, const char *funcname, uint32_t linenum)
{
	if (val1 == val2) {
		spin_lock(&testcase_lock);
		is_err = IS_ERROR;
		test_err("%s line %d: Expect !%d, Actual %d\n",
			 funcname, linenum, val1, val2);
		spin_unlock(&testcase_lock);
	}
}

/**great than: val1 > val2*/
void EXPECT_GT_L(int32_t val1, int32_t val2, const char *funcname, uint32_t linenum)
{
	if (val1 <= val2) {
		spin_lock(&testcase_lock);
		is_err = IS_ERROR;
		test_err("%s line %d: Expect < %d, Actual %d\n",
			 funcname, linenum, val1, val2);
		spin_unlock(&testcase_lock);
	}
}

/**less than: val1 < val2*/
void EXPECT_LT_L(int32_t val1, int32_t val2, const char *funcname, uint32_t linenum)
{
	if (val1 >= val2) {
		spin_lock(&testcase_lock);
		is_err = IS_ERROR;
		test_err("%s line %d: Expect > %d, Actual %d\n",
			 funcname, linenum, val1, val2);
		spin_unlock(&testcase_lock);
	}
}

/**no null: val2 != NULL*/
void EXPECT_UNNULL_L(void *val2, const char *funcname, uint32_t linenum)
{

	if (NULL == val2) {
		spin_lock(&testcase_lock);
		is_err = IS_ERROR;
		test_err("%s line %d: Expect !NULL, Actual NULL\n",
			 funcname, linenum);
		spin_unlock(&testcase_lock);
	}
}

/**null: val2 == NULL*/
void EXPECT_NULL_L(void *val2, const char *funcname, uint32_t linenum)
{
	if (NULL != val2) {
		spin_lock(&testcase_lock);
		is_err = IS_ERROR;
		test_err("%s line %d: Expect NULL, Actual !NULL\n",
			 funcname, linenum);
		spin_unlock(&testcase_lock);
	}
}

/**init*/
void CASE_INIT_F(const char *funcname)
{
	spin_lock(&testcase_lock);
	is_err = 0;
	funcname = NULL;
	spin_unlock(&testcase_lock);
}

/**exit*/
void CASE_EXIT_F(const char *funcname)
{
	spin_lock(&testcase_lock);
	if (!is_err) {
		right_case_cnt++;
		snprintf(test_log, MAX_BUF_LEN, "%s case: PASS\n", funcname);
	}
	else {
		error_case_cnt++;
		snprintf(test_log, MAX_BUF_LEN, "%s case: FAIL\n", funcname);
	}

	is_err = 0;
	total_case_cnt++;
	spin_unlock(&testcase_lock);
}
