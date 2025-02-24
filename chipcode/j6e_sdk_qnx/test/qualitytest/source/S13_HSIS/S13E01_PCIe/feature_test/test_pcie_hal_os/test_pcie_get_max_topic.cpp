#include "test_parse.h"
#include "test_pcie.h"
#include "gtest/gtest.h"

namespace pcie
{
	namespace
	{
		pcieHandler ph;
		int8_t	    ret;
		uint8_t	    topic, topicSize;

		class test_pcie_hal_os_get_topic : public ::testing::Test {
			// test_pcie_hal_os_get_topic() {
			// }
			// ~test_pcie_hal_os_get_topic() {
			// }
		};

		TEST_F(test_pcie_hal_os_get_topic, repetitive_get_max_topic)
		{
			uint8_t num = 5;

			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			for (int i = 0; i < num; i++) {
				test_debug(MOUDLE, "exe pcieGetMaxTopicSize.\n");
				ret = pcieGetMaxTopicSize(ph, &topicSize);
				test_debug(MOUDLE, "pcieGetMaxTopicSize MaxTopicSize is : %d\n",
					topicSize);
				EXPECT_EQ(SUCCESS, ret);
				EXPECT_EQ(MaxTopicSize, topicSize);
			}
		}

		TEST_F(test_pcie_hal_os_get_topic, no_init_get_max)
		{
			test_debug(MOUDLE, "exe pcieGetMaxTopicSize with no init.\n");
			ret = pcieGetMaxTopicSize(ph, &topicSize);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);
		}

		TEST_F(test_pcie_hal_os_get_topic, deinit_get_max_topic)
		{
			topic = random_topic();

			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieGetMaxTopicSize.\n");
			ret = pcieGetMaxTopicSize(ph, &topicSize);
			EXPECT_EQ(ERR_HANDLER_INVALID, ret);
			test_debug(MOUDLE, "pcieGetMaxTopicSize MaxTopicSize is : %d\n",
				topicSize);
		}

		TEST_F(test_pcie_hal_os_get_topic, modify_max_topic)
		{
			topic = random_topic();

			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieGetMaxTopicSize.\n");
			ret = pcieGetMaxTopicSize(ph, &topicSize);
			EXPECT_EQ(SUCCESS, ret);
			EXPECT_EQ(g_number, topicSize);
		}
	}
}