#include "test_parse.h"
#include "test_pcie.h"
#include "gtest/gtest.h"

namespace pcie
{
	namespace
	{
		pcieHandler ph;
		uint32_t    size;
		int8_t	    ret, topic;

		class test_pcie_hal_os_get_buf : public ::testing::Test {
			// test_pcie_hal_os_get_buf() {
			// }
			// ~test_pcie_hal_os_get_buf() {
			// }
		};

		TEST_F(test_pcie_hal_os_get_buf, normal_get_buf)
		{
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieGetMaxInnerBufSize.\n");
			ret = pcieGetMaxInnerBufSize(ph, &size);
			EXPECT_EQ(SUCCESS, ret);
			if (g_number > 1)
				EXPECT_EQ(g_number * 1024 * 1024, size);
			else
				EXPECT_EQ(MaxBufSize, int(size));

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_os_get_buf, deinit_get_buf)
		{
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieGetMaxInnerBufSize.\n");
			ret = pcieGetMaxInnerBufSize(ph, &size);
			EXPECT_EQ(ERR_HANDLER_INVALID, ret);
		}
	}
}