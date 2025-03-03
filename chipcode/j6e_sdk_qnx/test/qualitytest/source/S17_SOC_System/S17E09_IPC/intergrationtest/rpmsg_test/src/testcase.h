#ifndef TESTCASE__H
#define TESTCASE__H

#include <linux/types.h>

#define MODULE_NAME "hb-rpmsg-test"
#define MODULE_VER "1.0.0"
#define MAX_BUF_LEN (128)

/* convenience wrappers for printing errors and debug messages */
#define test_fmt(fmt) MODULE_NAME": %s() [%d]: "fmt
#define test_err(fmt, ...) pr_err(test_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)
#define test_dbg(fmt, ...) pr_debug(test_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)
#define test_warn(fmt, ...) pr_warn(test_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)
#define test_info(fmt, ...) pr_info(test_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)

/**line number*/
#define EXPECT_EQ(x,y) EXPECT_EQ_L(x,y,__func__,__LINE__)
#define EXPECT_NE(x,y) EXPECT_NE_L(x,y,__func__,__LINE__)
#define EXPECT_GT(x,y) EXPECT_GT_L(x,y,__func__,__LINE__)
#define EXPECT_LT(x,y) EXPECT_LT_L(x,y,__func__,__LINE__)
#define EXPECT_UNNULL(x) EXPECT_UNNULL_L(x,__func__,__LINE__)
#define EXPECT_NULL(x) EXPECT_NULL_L(x,__func__,__LINE__)

/**function name*/
#define CASE_INIT CASE_INIT_F(__func__)
#define CASE_EXIT CASE_EXIT_F(__func__)

void EXPECT_EQ_L(int32_t val1, int32_t val2, const char *funcname, uint32_t linenum);
void EXPECT_NE_L(int32_t val1, int32_t val2, const char *funcname, uint32_t linenum);
void EXPECT_GT_L(int32_t val1, int32_t val2, const char *funcname, uint32_t linenum);
void EXPECT_LT_L(int32_t val1, int32_t val2, const char *funcname, uint32_t linenum);
void EXPECT_UNNULL_L(void *val2, const char *funcname, uint32_t linenum);
void EXPECT_NULL_L(void *val2, const char *funcname, uint32_t linenum);

void CASE_INIT_F(const char *funname);
void CASE_EXIT_F(const char *funname);

extern char test_log[MAX_BUF_LEN];
extern uint64_t g_RunTime;//second
extern uint64_t g_Period;//ms
extern uint64_t g_Length;//bytes

void command_handle(const char *buf);
void test_case_init(void);
void test_case_deinit(void);

#endif /**TESTCASE__H*/
