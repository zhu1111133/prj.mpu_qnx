#include "test_parse.h"
#include "test_pcie.h"
#include "gtest/gtest.h"


namespace pcie
{
	namespace
	{
		pcieHandler ph;
		int8_t	    ret, topic;
		uint8_t	    weight;

		class test_pcie_hal_os_publish : public ::testing::Test {
			// test_pcie_hal_os_init() {
			// }
			// ~test_pcie_hal_os_init() {
			// }
		};

		TEST_F(test_pcie_hal_os_publish, normal_publish)
		{
			weight = 1;
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pciePublish. weight is %d\n", weight);
			ret = pciePublish(ph, weight);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_os_publish, deinit_publish)
		{
			weight = 1;
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pciePublish. weight is %d\n", weight);
			ret = pciePublish(ph, weight);
			EXPECT_EQ(ERR_HANDLER_INVALID, ret);
		}

		TEST_F(test_pcie_hal_os_publish, publish_wait_opposite_subscribe)
		{
			weight = 1;
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pciePublish. weight is %d\n", weight);
			ret = pciePublish(ph, weight);
			EXPECT_EQ(SUCCESS, ret);

			/*wait opposite run subscribe*/
			sleep(50);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_os_publish, wait_opposite_publish_then_subscribe)
		{
			weight = 1;
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			/*wait opposite run publish*/
			sleep(60);

			test_debug(MOUDLE, "exe pcieSubscribe. weight is %d\n", weight);
			ret = pcieSubscribe(ph);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}
	}
}