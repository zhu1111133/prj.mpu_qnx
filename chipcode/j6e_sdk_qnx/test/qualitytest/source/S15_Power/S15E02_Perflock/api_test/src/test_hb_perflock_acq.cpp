/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2021 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "power_api_test.h"

static cpu_bpu_info_t dev_bef;
static cpu_bpu_info_t dev_aft;

#define GET_PERFLOCK_QOS(cur_freq, min_freq, max_freq) \
	(int)(((cur_freq - min_freq) * 10000ULL) / (max_freq - min_freq))

namespace power
{
namespace
{
// The fixture for testing class hb_cam_init.
class test_hb_perflock_acq : public ::testing::Test {
	protected:
	test_hb_perflock_acq()
	{
		// You can do set-up work for each test here.
	}
	~test_hb_perflock_acq()
	{
		// You can do clean-up work that doesn't throw exceptions here.
	}

	int check_bpu_cpu_set_freq(perf_lock_event *events, int len)
	{
		int ret = 0;
		int err = 0;
		int i = 0;
		get_dev_info(&dev_aft);
		for (i = 0; i < len; i++) {
			if ((events[i].item >= PERFLOCK_ID_CPU) && (events[i].item <= (perlock_event)(PERFLOCK_ID_CPU_MAX))) {
				printf("events[%d], item:%d, min:%d, max:%d\n", i, events[i].item, events[i].min, events[i].max);
				printf("cpu_freq[%d], cur_freq:%ld, min_freq:%ld, max_freq:%ld\n", events[i].item - PERFLOCK_ID_CPU,
					   dev_aft.cpu_freq[events[i].item - PERFLOCK_ID_CPU].cur_freq,
					   dev_aft.cpu_freq[events[i].item - PERFLOCK_ID_CPU].min_freq,
					   dev_aft.cpu_freq[events[i].item - PERFLOCK_ID_CPU].max_freq);
				printf("qos:%d\n", GET_PERFLOCK_QOS(dev_aft.cpu_freq[events[i].item - PERFLOCK_ID_CPU].cur_freq,
					dev_aft.cpu_freq[events[i].item - PERFLOCK_ID_CPU].min_freq,
					dev_aft.cpu_freq[events[i].item - PERFLOCK_ID_CPU].max_freq));
				ret = (events[i].min > GET_PERFLOCK_QOS(dev_aft.cpu_freq[events[i].item - PERFLOCK_ID_CPU].cur_freq,
					 dev_aft.cpu_freq[events[i].item - PERFLOCK_ID_CPU].min_freq,
					 dev_aft.cpu_freq[events[i].item - PERFLOCK_ID_CPU].max_freq)) ? 1 : 0;
				if (ret != 0){
					printf("step %d  \n", __LINE__);
					err = 1;
				}
				ret = (events[i].max < GET_PERFLOCK_QOS(dev_aft.cpu_freq[events[i].item - PERFLOCK_ID_CPU].cur_freq,
					 dev_aft.cpu_freq[events[i].item - PERFLOCK_ID_CPU].min_freq,
					 dev_aft.cpu_freq[events[i].item - PERFLOCK_ID_CPU].max_freq)) ? 1 : 0;
				if (ret != 0){
					printf("step %d  \n", __LINE__);
					err = 1;
				}
			}

#if 0
				//bpu
				if(dev_bef.cpu_freq[events[i].item - PERFLOCK_ID_BPU].online == 1){
					if((events[i].item >= PERFLOCK_ID_BPU) && ((int)(events[i].item) <= (PERFLOCK_ID_BPU + 1))){
						ret += (events[i].min > GET_PERFLOCK_QOS(dev_aft.bpu_freq[events[i].item - PERFLOCK_ID_BPU].cur_freq, \
							dev_aft.bpu_freq[events[i].item - PERFLOCK_ID_BPU].min_freq, \
							dev_aft.bpu_freq[events[i].item - PERFLOCK_ID_BPU].max_freq)) ? 1:0;
						ret += (events[i].min > GET_PERFLOCK_QOS(dev_aft.bpu_freq[events[i].item - PERFLOCK_ID_BPU].cur_freq, \
							dev_aft.bpu_freq[events[i].item - PERFLOCK_ID_BPU].min_freq, \
							dev_aft.bpu_freq[events[i].item - PERFLOCK_ID_BPU].max_freq)) ? 1:0;
						check_bpu_mask |= (1 << (events[i].item - PERFLOCK_ID_BPU));
					}
				}
#endif
			//dmc
			//  printf("step %d  \n",__LINE__);
			if (events[i].item == PERFLOCK_ID_DMC) {
				ret = (events[i].min > GET_PERFLOCK_QOS(dev_aft.ddr_freq.cur_freq,
					 dev_aft.ddr_freq.min_freq, dev_aft.ddr_freq.max_freq)) ? 1 : 0;
				if (ret != 0) {
					printf("step %d  \n", __LINE__);
					err = 1;
				}

				ret = (events[i].max < GET_PERFLOCK_QOS(dev_aft.ddr_freq.cur_freq,
					 dev_aft.ddr_freq.min_freq, dev_aft.ddr_freq.max_freq)) ? 1 : 0;
				if (ret != 0) {
					printf("step %d  \n", __LINE__);
					err = 1;
				}
				ret = (strcmp(dev_bef.ddr_freq.governor, dev_aft.ddr_freq.governor) == 0) ? 0 : 1;
				if (ret != 0) {
					printf("step %d  \n", __LINE__);
					err = 1;
				}
			}
		}

		return err;
	}

	void MyTearDown(hb_pl_handle handle)
	{
		test_api_info("============MyTearDown begin============");
		memset(&dev_bef, 0, sizeof(dev_bef));
		memset(&dev_aft, 0, sizeof(dev_aft));
		if (handle)
			hb_perflock_rel(handle);
		set_default_freq();
		test_api_info("============MyTearDown   end============");
	}
};

TEST_F(test_hb_perflock_acq, set_freq_test)
{
	test_api_func_case("just test default ");
	set_default_freq();
}

TEST_F(test_hb_perflock_acq, set_freq_0)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 0;
	events[0].max = 10000;
	int len = 1;
	int timeout = 1000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"performance");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_1)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 0;
	events[0].max = 10000;
	int len = 1;
	int timeout = 1000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"performance");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#ifdef CONFIG_HOBOT_CHIP_J6E
TEST_F(test_hb_perflock_acq, set_freq_2)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 3000;
	events[0].max = 8000;
	int len = 1;
	int timeout = 2000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"performance");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_3)
{
	get_dev_info(&dev_bef);
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 500;

	hb_pl_handle handle;
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"performance");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_4)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 0;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"performance");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_5)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = PERFLOCK_TIMEOUT_NONE;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"performance");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#endif
TEST_F(test_hb_perflock_acq, set_freq_6)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU + 1;
	events[0].min = 0;
	events[0].max = 10000;
	int len = 1;
	int timeout = 1000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"performance");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_7)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU + 1;
	events[0].min = 0;
	events[0].max = 10000;
	int len = 1;
	int timeout = 1000;
	hb_pl_handle handle;

	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	get_dev_info(&dev_bef);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"performance");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#ifdef CONFIG_HOBOT_CHIP_J6E
TEST_F(test_hb_perflock_acq, set_freq_8)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU + 1;
	events[0].min = 3000;
	events[0].max = 8000;
	int len = 1;
	int timeout = 2000;
	hb_pl_handle handle;

	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	get_dev_info(&dev_bef);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"performance");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_9)
{
	struct perf_lock_event events[1];
	events[0].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 500;
	hb_pl_handle handle;

	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	get_dev_info(&dev_bef);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"performance");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_10)
{
	struct perf_lock_event events[1];
	events[0].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 0;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"performance");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_11)
{
	struct perf_lock_event events[1];
	events[0].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = PERFLOCK_TIMEOUT_NONE;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"performance");
		handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#endif
TEST_F(test_hb_perflock_acq, set_freq_12)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 0;
	events[0].max = 10000;
	int len = 1;
	int timeout = 1000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"powersave");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_13)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 0;
	events[0].max = 10000;
	int len = 1;
	int timeout = 1000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"powersave");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#ifdef CONFIG_HOBOT_CHIP_J6E
TEST_F(test_hb_perflock_acq, set_freq_14)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 3000;
	events[0].max = 8000;
	int len = 1;
	int timeout = 2000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"powersave");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_15)
{
	get_dev_info(&dev_bef);
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 500;

	hb_pl_handle handle;
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"powersave");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_16)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 0;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"powersave");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_17)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = PERFLOCK_TIMEOUT_NONE;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"powersave");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#endif
TEST_F(test_hb_perflock_acq, set_freq_18)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU + 1;
	events[0].min = 0;
	events[0].max = 10000;
	int len = 1;
	int timeout = 1000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"powersave");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_19)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU + 1;
	events[0].min = 0;
	events[0].max = 10000;
	int len = 1;
	int timeout = 1000;
	hb_pl_handle handle;

	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	get_dev_info(&dev_bef);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"powersave");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#ifdef CONFIG_HOBOT_CHIP_J6E
TEST_F(test_hb_perflock_acq, set_freq_20)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU + 1;
	events[0].min = 3000;
	events[0].max = 8000;
	int len = 1;
	int timeout = 2000;
	hb_pl_handle handle;

	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	get_dev_info(&dev_bef);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"powersave");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_21)
{
	struct perf_lock_event events[1];
	events[0].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 500;
	hb_pl_handle handle;

	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	get_dev_info(&dev_bef);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"powersave");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_22)
{
	struct perf_lock_event events[1];
	events[0].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 0;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"powersave");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_23)
{
	struct perf_lock_event events[1];
	events[0].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = PERFLOCK_TIMEOUT_NONE;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"powersave");
		handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#endif
TEST_F(test_hb_perflock_acq, set_freq_24)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 0;
	events[0].max = 10000;
	int len = 1;
	int timeout = 1000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"userspace");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_25)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 0;
	events[0].max = 10000;
	int len = 1;
	int timeout = 1000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"userspace");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#ifdef CONFIG_HOBOT_CHIP_J6E
TEST_F(test_hb_perflock_acq, set_freq_26)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 3000;
	events[0].max = 8000;
	int len = 1;
	int timeout = 2000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"userspace");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_27)
{
	get_dev_info(&dev_bef);
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 500;

	hb_pl_handle handle;
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"userspace");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_28)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 0;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"userspace");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_29)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = PERFLOCK_TIMEOUT_NONE;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"userspace");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#endif
TEST_F(test_hb_perflock_acq, set_freq_30)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU + 1;
	events[0].min = 0;
	events[0].max = 10000;
	int len = 1;
	int timeout = 1000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"userspace");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_31)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU + 1;
	events[0].min = 0;
	events[0].max = 10000;
	int len = 1;
	int timeout = 1000;
	hb_pl_handle handle;

	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	get_dev_info(&dev_bef);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"userspace");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#ifdef CONFIG_HOBOT_CHIP_J6E
TEST_F(test_hb_perflock_acq, set_freq_32)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU + 1;
	events[0].min = 3000;
	events[0].max = 8000;
	int len = 1;
	int timeout = 2000;
	hb_pl_handle handle;

	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	get_dev_info(&dev_bef);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"userspace");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_33)
{
	struct perf_lock_event events[1];
	events[0].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 500;
	hb_pl_handle handle;

	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	get_dev_info(&dev_bef);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"userspace");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_34)
{
	struct perf_lock_event events[1];
	events[0].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 0;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"userspace");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_35)
{
	struct perf_lock_event events[1];
	events[0].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = PERFLOCK_TIMEOUT_NONE;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"userspace");
		handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#endif
TEST_F(test_hb_perflock_acq, set_freq_36)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 0;
	events[0].max = 10000;
	int len = 1;
	int timeout = 1000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"ondemand");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_37)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 0;
	events[0].max = 10000;
	int len = 1;
	int timeout = 1000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"ondemand");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#ifdef CONFIG_HOBOT_CHIP_J6E
TEST_F(test_hb_perflock_acq, set_freq_38)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 3000;
	events[0].max = 8000;
	int len = 1;
	int timeout = 2000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"ondemand");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_39)
{
	get_dev_info(&dev_bef);
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 500;

	hb_pl_handle handle;
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"ondemand");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_40)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 0;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"ondemand");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_41)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = PERFLOCK_TIMEOUT_NONE;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"ondemand");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#endif
TEST_F(test_hb_perflock_acq, set_freq_42)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU + 1;
	events[0].min = 0;
	events[0].max = 10000;
	int len = 1;
	int timeout = 1000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"ondemand");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_43)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU + 1;
	events[0].min = 0;
	events[0].max = 10000;
	int len = 1;
	int timeout = 1000;
	hb_pl_handle handle;

	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	get_dev_info(&dev_bef);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"ondemand");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#ifdef CONFIG_HOBOT_CHIP_J6E
TEST_F(test_hb_perflock_acq, set_freq_44)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU + 1;
	events[0].min = 3000;
	events[0].max = 8000;
	int len = 1;
	int timeout = 2000;
	hb_pl_handle handle;

	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	get_dev_info(&dev_bef);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"ondemand");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_45)
{
	struct perf_lock_event events[1];
	events[0].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 500;
	hb_pl_handle handle;

	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	get_dev_info(&dev_bef);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"ondemand");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_46)
{
	struct perf_lock_event events[1];
	events[0].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 0;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"ondemand");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_47)
{
	struct perf_lock_event events[1];
	events[0].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = PERFLOCK_TIMEOUT_NONE;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"ondemand");
		handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#endif
TEST_F(test_hb_perflock_acq, set_freq_48)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 0;
	events[0].max = 10000;
	int len = 1;
	int timeout = 1000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"conservative");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_49)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 0;
	events[0].max = 10000;
	int len = 1;
	int timeout = 1000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"conservative");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#ifdef CONFIG_HOBOT_CHIP_J6E
TEST_F(test_hb_perflock_acq, set_freq_50)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 3000;
	events[0].max = 8000;
	int len = 1;
	int timeout = 2000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"conservative");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_51)
{
	get_dev_info(&dev_bef);
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 500;

	hb_pl_handle handle;
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"conservative");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_52)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 0;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"conservative");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_53)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = PERFLOCK_TIMEOUT_NONE;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"conservative");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#endif
TEST_F(test_hb_perflock_acq, set_freq_54)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU + 1;
	events[0].min = 0;
	events[0].max = 10000;
	int len = 1;
	int timeout = 1000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"conservative");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_55)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU + 1;
	events[0].min = 0;
	events[0].max = 10000;
	int len = 1;
	int timeout = 1000;
	hb_pl_handle handle;

	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	get_dev_info(&dev_bef);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"conservative");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#ifdef CONFIG_HOBOT_CHIP_J6E
TEST_F(test_hb_perflock_acq, set_freq_56)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU + 1;
	events[0].min = 3000;
	events[0].max = 8000;
	int len = 1;
	int timeout = 2000;
	hb_pl_handle handle;

	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	get_dev_info(&dev_bef);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"conservative");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_57)
{
	struct perf_lock_event events[1];
	events[0].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 500;
	hb_pl_handle handle;

	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	get_dev_info(&dev_bef);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"conservative");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_58)
{
	struct perf_lock_event events[1];
	events[0].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 0;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"conservative");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_59)
{
	struct perf_lock_event events[1];
	events[0].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = PERFLOCK_TIMEOUT_NONE;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"conservative");
		handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#endif
TEST_F(test_hb_perflock_acq, set_freq_60)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 0;
	events[0].max = 10000;
	int len = 1;
	int timeout = 1000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"schedutil");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_61)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 0;
	events[0].max = 10000;
	int len = 1;
	int timeout = 1000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"schedutil");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#ifdef CONFIG_HOBOT_CHIP_J6E
TEST_F(test_hb_perflock_acq, set_freq_62)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 3000;
	events[0].max = 8000;
	int len = 1;
	int timeout = 2000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"schedutil");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_63)
{
	get_dev_info(&dev_bef);
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 500;

	hb_pl_handle handle;
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"schedutil");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_64)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 0;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"schedutil");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_65)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = PERFLOCK_TIMEOUT_NONE;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"schedutil");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#endif
TEST_F(test_hb_perflock_acq, set_freq_66)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU + 1;
	events[0].min = 0;
	events[0].max = 10000;
	int len = 1;
	int timeout = 1000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"schedutil");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_67)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU + 1;
	events[0].min = 0;
	events[0].max = 10000;
	int len = 1;
	int timeout = 1000;
	hb_pl_handle handle;

	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	get_dev_info(&dev_bef);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"schedutil");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#ifdef CONFIG_HOBOT_CHIP_J6E
TEST_F(test_hb_perflock_acq, set_freq_68)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU + 1;
	events[0].min = 3000;
	events[0].max = 8000;
	int len = 1;
	int timeout = 2000;
	hb_pl_handle handle;

	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	get_dev_info(&dev_bef);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"schedutil");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_69)
{
	struct perf_lock_event events[1];
	events[0].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 500;
	hb_pl_handle handle;

	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	get_dev_info(&dev_bef);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"schedutil");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_70)
{
	struct perf_lock_event events[1];
	events[0].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 0;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"schedutil");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_71)
{
	struct perf_lock_event events[1];
	events[0].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = PERFLOCK_TIMEOUT_NONE;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"schedutil");
		handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#endif
TEST_F(test_hb_perflock_acq, set_freq_72)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 0;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 0;
	events[1].max = 10000;
	int len = 2;
	int timeout = 1000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"conservative");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"conservative");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#ifdef CONFIG_HOBOT_CHIP_J6E
TEST_F(test_hb_perflock_acq, set_freq_73)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 3000;
	events[0].max = 8000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 3000;
	events[1].max = 8000;
	int len = 2;
	int timeout = 2000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"conservative");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"conservative");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_74)
{
	get_dev_info(&dev_bef);
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 10000;
	events[1].max = 10000;
	int len = 2;
	int timeout = 500;

	hb_pl_handle handle;
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"conservative");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"conservative");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_75)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 10000;
	events[1].max = 10000;
	int len = 2;
	int timeout = 0;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"conservative");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"conservative");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_76)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 10000;
	events[1].max = 10000;
	int len = 2;
	int timeout = PERFLOCK_TIMEOUT_NONE;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"conservative");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"conservative");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#endif
TEST_F(test_hb_perflock_acq, set_freq_77)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 0;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 0;
	events[1].max = 10000;
	int len = 2;
	int timeout = 1000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"ondemand");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"ondemand");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#ifdef CONFIG_HOBOT_CHIP_J6E
TEST_F(test_hb_perflock_acq, set_freq_78)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 3000;
	events[0].max = 8000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 3000;
	events[1].max = 8000;
	int len = 2;
	int timeout = 2000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"ondemand");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"ondemand");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_79)
{
	get_dev_info(&dev_bef);
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 10000;
	events[1].max = 10000;
	int len = 2;
	int timeout = 500;

	hb_pl_handle handle;
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"ondemand");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"ondemand");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_80)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 10000;
	events[1].max = 10000;
	int len = 2;
	int timeout = 0;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"ondemand");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"ondemand");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_81)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 10000;
	events[1].max = 10000;
	int len = 2;
	int timeout = PERFLOCK_TIMEOUT_NONE;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"ondemand");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"ondemand");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#endif
TEST_F(test_hb_perflock_acq, set_freq_82)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 0;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 0;
	events[1].max = 10000;
	int len = 2;
	int timeout = 1000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"userspace");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"userspace");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#ifdef CONFIG_HOBOT_CHIP_J6E
TEST_F(test_hb_perflock_acq, set_freq_83)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 3000;
	events[0].max = 8000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 3000;
	events[1].max = 8000;
	int len = 2;
	int timeout = 2000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"userspace");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"userspace");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_84)
{
	get_dev_info(&dev_bef);
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 10000;
	events[1].max = 10000;
	int len = 2;
	int timeout = 500;

	hb_pl_handle handle;
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"userspace");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"userspace");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_85)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 10000;
	events[1].max = 10000;
	int len = 2;
	int timeout = 0;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"userspace");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"userspace");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_86)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 10000;
	events[1].max = 10000;
	int len = 2;
	int timeout = PERFLOCK_TIMEOUT_NONE;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"userspace");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"userspace");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#endif
TEST_F(test_hb_perflock_acq, set_freq_87)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 0;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 0;
	events[1].max = 10000;
	int len = 2;
	int timeout = 1000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"powersave");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"powersave");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#ifdef CONFIG_HOBOT_CHIP_J6E
TEST_F(test_hb_perflock_acq, set_freq_88)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 3000;
	events[0].max = 8000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 3000;
	events[1].max = 8000;
	int len = 2;
	int timeout = 2000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"powersave");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"powersave");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_89)
{
	get_dev_info(&dev_bef);
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 10000;
	events[1].max = 10000;
	int len = 2;
	int timeout = 500;

	hb_pl_handle handle;
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"powersave");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"powersave");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_90)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 10000;
	events[1].max = 10000;
	int len = 2;
	int timeout = 0;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"powersave");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"powersave");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_91)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 10000;
	events[1].max = 10000;
	int len = 2;
	int timeout = PERFLOCK_TIMEOUT_NONE;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"powersave");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"powersave");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#endif
TEST_F(test_hb_perflock_acq, set_freq_92)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 0;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 0;
	events[1].max = 10000;
	int len = 2;
	int timeout = 1000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"performance");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"performance");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#ifdef CONFIG_HOBOT_CHIP_J6E
TEST_F(test_hb_perflock_acq, set_freq_93)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 3000;
	events[0].max = 8000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 3000;
	events[1].max = 8000;
	int len = 2;
	int timeout = 2000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"performance");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"performance");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_94)
{
	get_dev_info(&dev_bef);
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 10000;
	events[1].max = 10000;
	int len = 2;
	int timeout = 500;

	hb_pl_handle handle;
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"performance");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"performance");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_95)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 10000;
	events[1].max = 10000;
	int len = 2;
	int timeout = 0;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"performance");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"performance");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_96)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 10000;
	events[1].max = 10000;
	int len = 2;
	int timeout = PERFLOCK_TIMEOUT_NONE;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"performance");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"performance");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#endif
TEST_F(test_hb_perflock_acq, set_freq_97)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 0;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 0;
	events[1].max = 10000;
	int len = 2;
	int timeout = 1000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"schedutil");
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"schedutil");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#ifdef CONFIG_HOBOT_CHIP_J6E
TEST_F(test_hb_perflock_acq, set_freq_98)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 3000;
	events[0].max = 8000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 3000;
	events[1].max = 8000;
	int len = 2;
	int timeout = 2000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"schedutil");
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"schedutil");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_99)
{
	get_dev_info(&dev_bef);
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 10000;
	events[1].max = 10000;
	int len = 2;
	int timeout = 500;

	hb_pl_handle handle;
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"schedutil");
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"schedutil");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle, nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_100)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 10000;
	events[1].max = 10000;
	int len = 2;
	int timeout = 0;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"schedutil");
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"schedutil");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_101)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 10000;
	events[1].max = 10000;
	int len = 2;
	int timeout = PERFLOCK_TIMEOUT_NONE;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"schedutil");
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"schedutil");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_102)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 3000;
	events[1].max = 8000;
	int len = 2;
	int timeout = 10000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	handle = hb_perflock_acq(events, len, timeout);
	EXPECT_NE(handle,nullptr);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"conservative");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"conservative");
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_103)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 3000;
	events[1].max = 8000;
	int len = 2;
	int timeout = 10000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"ondemand");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"ondemand");
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_104)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 3000;
	events[1].max = 8000;
	int len = 2;
	int timeout = 10000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"userspace");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"userspace");
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_105)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 3000;
	events[1].max = 8000;
	int len = 2;
	int timeout = 10000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"powersave");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"powersave");
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_106)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 3000;
	events[1].max = 8000;
	int len = 2;
	int timeout = 10000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"performance");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"performance");
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_107)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 3000;
	events[1].max = 8000;
	int len = 2;
	int timeout = 10000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);

	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"schedutil");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"schedutil");
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_108)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 10000;
	events[1].max = 10000;
	int len = 2;
	int timeout = 10000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"schedutil");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"conservative");
	handle = hb_perflock_acq(events, len, timeout);
	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_109)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 10000;
	events[1].max = 10000;
	int len = 2;
	int timeout = 10000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"conservative");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"ondemand");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_110)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 10000;
	events[1].max = 10000;
	int len = 2;
	int timeout = 10000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"ondemand");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"userspace");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_111)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 10000;
	events[1].max = 10000;
	int len = 2;
	int timeout = 10000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"userspace");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"powersave");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_112)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 10000;
	events[1].max = 10000;
	int len = 2;
	int timeout = 10000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"powersave");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"performance");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_113)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 10000;
	events[1].max = 10000;
	int len = 2;
	int timeout = 10000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	set_cpu_governor(dev_bef.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"performance");
	set_cpu_governor(dev_bef.policy_list[events[1].item - PERFLOCK_ID_CPU], (char *)"schedutil");
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);

	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_114)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_MAX;
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 10000;
	hb_pl_handle handle;

	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_EQ(handle,nullptr);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_115)
{
	struct perf_lock_event events[1];
	events[0].item = (perlock_event)(PERFLOCK_ID_CPU + 8);
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 10000;
	hb_pl_handle handle;

	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_EQ(handle,nullptr);
	MyTearDown(handle);
}
#endif
TEST_F(test_hb_perflock_acq, set_freq_116)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = -1;
	events[0].max = 10000;
	int len = 1;
	int timeout = 10000;
	hb_pl_handle handle;

	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_EQ(handle,nullptr);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_117)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10001;
	events[0].max = 10001;
	int len = 1;
	int timeout = 10000;
	hb_pl_handle handle;

	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_EQ(handle,nullptr);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_118)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 1000;
	int len = 1;
	int timeout = 10000;
	hb_pl_handle handle;

	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_EQ(handle,nullptr);
	MyTearDown(handle);
}
#ifdef CONFIG_HOBOT_CHIP_J6E
TEST_F(test_hb_perflock_acq, set_freq_119)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 10000;
	hb_pl_handle handle;

	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	handle = hb_perflock_acq(NULL, len, timeout);

	EXPECT_EQ(handle,nullptr);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_120)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 2;
	int timeout = 10000;
	hb_pl_handle handle;

	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_EQ(handle,nullptr);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_121)
{
	struct perf_lock_event events[2];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	events[1].item = (perlock_event)(PERFLOCK_ID_CPU + 1);
	events[1].min = 10000;
	events[1].max = 10000;
	int len = 1;
	int timeout = 10000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_122)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = -1;
	hb_pl_handle handle;

	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_EQ(handle,nullptr);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_acq, set_freq_123)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 20000;
	hb_pl_handle handle, handle1;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 0;
	events[0].max = 10000;
	handle1 = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle1,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
	MyTearDown(handle1);
}

TEST_F(test_hb_perflock_acq, set_freq_124)
{
	struct perf_lock_event events[1];
	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 10000;
	events[0].max = 10000;
	int len = 1;
	int timeout = 2000;
	hb_pl_handle handle;

	get_dev_info(&dev_bef);
	test_api_func_case("hb_perflock_acq: set cpu%d ,qos: %d ~ %d", events[0].item, events[0].min, events[0].max);
	handle = hb_perflock_acq(events, len, timeout);

	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	sleep(2);
	handle = hb_perflock_acq(events, len, timeout);
	EXPECT_NE(handle,nullptr);
	EXPECT_EQ(check_bpu_cpu_set_freq(events, len), 0);
	MyTearDown(handle);
}
#endif

}
}
