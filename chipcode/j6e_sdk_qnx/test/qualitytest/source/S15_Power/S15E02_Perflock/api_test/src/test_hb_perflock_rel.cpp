#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "power_api_test.h"

namespace power
{
namespace
{
// The fixture for testing class hb_cam_init.
class test_hb_perflock_rel : public ::testing::Test {
    protected:
	test_hb_perflock_rel()
	{
		// You can do set-up work for each test here.
	}
	~test_hb_perflock_rel()
	{
		// You can do clean-up work that doesn't throw exceptions here.
	}

	void MyTearDown(hb_pl_handle handle)
	{
		test_api_info("============MyTearDown begin============");

		if (handle)
			hb_perflock_rel(handle);

		set_default_freq();

		test_api_info("============MyTearDown   end============");
	}
};

TEST_F(test_hb_perflock_rel, rel_0)
{
	struct perf_lock_event events[1];
	int len;
	int timeout = 500;
	hb_pl_handle handle;

	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 0;
	events[0].max = 10000;
	len = 1;

	handle = hb_perflock_acq(events, len, timeout);
	EXPECT_EQ(hb_perflock_rel(handle), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_rel, rel_1)
{
	struct perf_lock_event events[1];
	int len;
	int timeout = 500;
	hb_pl_handle handle;
	cpu_bpu_info_t dev;

	get_dev_info(&dev);

	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 0;
	events[0].max = 10000;
	len = 1;

	handle = hb_perflock_acq(events, len, timeout);
	sleep(1);
	set_cpu_governor(0, (char *)"performance");
	EXPECT_EQ(hb_perflock_rel(handle), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_rel, rel_2)
{
	struct perf_lock_event events[1];
	int len;
	int timeout = 500;
	hb_pl_handle handle;
	cpu_bpu_info_t dev;

	get_dev_info(&dev);

	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 0;
	events[0].max = 10000;
	len = 1;

	handle = hb_perflock_acq(events, len, timeout);
	sleep(1);
	set_cpu_governor(0, (char *)"userspace");
	set_cpu_freq(dev.policy_list[events[0].item - PERFLOCK_ID_CPU], (char *)"2000000");
	EXPECT_EQ(hb_perflock_rel(handle), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_rel, rel_3)
{
	EXPECT_NE(hb_perflock_rel(NULL), 0);
	MyTearDown(NULL);
}

TEST_F(test_hb_perflock_rel, rel_4)
{
	hb_pl_handle handle = {};

	EXPECT_NE(hb_perflock_rel(handle), 0);
	MyTearDown(NULL);
}

TEST_F(test_hb_perflock_rel, rel_5)
{
	struct perf_lock_event events[1];
	int len;
	int timeout = 500;
	hb_pl_handle handle;
	cpu_bpu_info_t dev;

	get_dev_info(&dev);

	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 0;
	events[0].max = 10000;
	len = 1;

	handle = hb_perflock_acq(events, len, timeout);
	EXPECT_EQ(hb_perflock_rel(handle), 0);
	EXPECT_NE(hb_perflock_rel(handle), 0);
	MyTearDown(handle);
}

TEST_F(test_hb_perflock_rel, rel_6)
{
	struct perf_lock_event events[2];
	int len;
	int timeout = 500;
	hb_pl_handle handle;
	cpu_bpu_info_t dev;

	get_dev_info(&dev);

	events[0].item = PERFLOCK_ID_CPU;
	events[0].min = 0;
	events[0].max = 10000;
	events[1].item = PERFLOCK_ID_CPU + 1;
	events[1].min = 0;
	events[1].max = 10000;
	len = 2;

	handle = hb_perflock_acq(events, len, timeout);
	EXPECT_EQ(hb_perflock_rel(handle), 0);
	EXPECT_NE(hb_perflock_rel(handle), 0);
	MyTearDown(handle);
}

}
}
