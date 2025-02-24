#include "test_parse.h"
#include "gtest/gtest.h"
#include "common_log.h"

namespace pcie
{
	namespace
	{
		pcieHandler ph;
		uint32_t    size;
		int8_t	    ret, topic;

		class test_pcie_hal_api_get_max_bufsize : public ::testing::Test {
			// test_pcie_hal_api_get_max_bufsize() {
			// }
			// ~test_pcie_hal_api_get_max_bufsize() {
			// }
		};

		TEST_F(test_pcie_hal_api_get_max_bufsize, normal_get_max_bufsize)
		{
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);
			test_debug(MOUDLE, "what is *ph :%p \n", ph);

			test_debug(MOUDLE, "exe pcieGetMaxTopicSize.\n");
			ret = pcieGetMaxInnerBufSize(ph, &size);
			EXPECT_EQ(SUCCESS, ret);
			// 4194304 对应4M大小
			EXPECT_EQ(MaxBufSize, size);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_api_get_max_bufsize, size_is_null)
		{
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);
			test_debug(MOUDLE, "what is *ph :%p \n", ph);

			test_debug(MOUDLE, "exe pcieGetMaxTopicSize.\n");
			ret = pcieGetMaxInnerBufSize(ph, nullptr);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_api_get_max_bufsize, ph_is_null)
		{
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);
			test_debug(MOUDLE, "what is *ph :%p \n", ph);

			test_debug(MOUDLE, "exe pcieGetMaxTopicSize.\n");
			ret = pcieGetMaxInnerBufSize(NULL, &size);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_api_get_max_bufsize, no_init_get)
		{
			test_debug(MOUDLE, "exe pcieGetMaxTopicSize.\n");
			ret = pcieGetMaxInnerBufSize(ph, &size);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);
		}
	}
}