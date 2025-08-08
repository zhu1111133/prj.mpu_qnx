/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2016-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/

#include <xtensa/xos.h>
#include "hb_vdsp_common.h"
#ifdef CONFIG_TEST_CASE
#include "hb_auto_test.h"
#endif

int main(int argc, char **argv)
{
	int32_t ret;

	ret = hb_platform_init();

#ifdef CONFIG_TEST_CASE
	hb_test_start();
#endif

	xos_start(0);

	// Should never get here.
	return ret;
}
