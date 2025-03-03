#include "test_parse.h"
#include "gtest/gtest.h"
#include "common_log.h"

namespace pcie
{
	namespace
	{
		pcieHandler ph;
		uint8_t	    topicSize;
		int8_t	    ret, topic;

		class test_pcie_hal_api_get_max_topic : public ::testing::Test {
			// test_pcie_hal_api_get_max_topic() {
			// }
			// ~test_pcie_hal_api_get_max_topic() {
			// }
		};

		TEST_F(test_pcie_hal_api_get_max_topic, normal_get_max_topic)
		{
			topic = 0;
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);
			test_debug(MOUDLE, "what is *ph :%p \n", ph);

			test_debug(MOUDLE, "exe pcieGetMaxTopicSize.\n");
			ret = pcieGetMaxTopicSize(ph, &topicSize);
			EXPECT_EQ(SUCCESS, ret);
			EXPECT_EQ(MaxTopicSize, topicSize);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_api_get_max_topic, err_no_init_ph)
		{
			test_debug(MOUDLE, "exe pcieGetMaxTopicSize.\n");
			ret = pcieGetMaxTopicSize(ph, &topicSize);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);
		}

		TEST_F(test_pcie_hal_api_get_max_topic, err_ph_null)
		{
			test_debug(MOUDLE, "exe pcieGetMaxTopicSize.\n");
			ret = pcieGetMaxTopicSize(nullptr, &topicSize);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);
		}

		TEST_F(test_pcie_hal_api_get_max_topic, err_topicsize_null)
		{
			topic = 0;
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);
			test_debug(MOUDLE, "what is *ph :%p \n", ph);

			test_debug(MOUDLE, "exe pcieGetMaxTopicSize.\n");
			ret = pcieGetMaxTopicSize(ph, NULL);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}
	}
}