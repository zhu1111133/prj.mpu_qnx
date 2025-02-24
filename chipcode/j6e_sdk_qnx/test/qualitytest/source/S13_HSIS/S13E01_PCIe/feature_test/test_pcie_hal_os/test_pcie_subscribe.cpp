#include "test_parse.h"
#include "test_pcie.h"
#include "gtest/gtest.h"

namespace pcie
{
	namespace
	{
		pcieHandler	    ph;
		int8_t		    ret, topic, weight;

		class test_pcie_hal_os_subscribe : public ::testing::Test {
			// test_pcie_hal_os_subscribe() {
			// }
			// ~test_pcie_hal_os_subscribe() {
			// }
		};

		TEST_F(test_pcie_hal_os_subscribe, normal_subscribe)
		{
			weight = 1;
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieSubscribe.\n");
			ret = pcieSubscribe(ph);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_os_subscribe, deinit_subscribe)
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

			test_debug(MOUDLE, "exe pcieSubscribe.\n");
			ret = pcieSubscribe(ph);
			EXPECT_EQ(ERR_HANDLER_INVALID, ret);
		}

		TEST_F(test_pcie_hal_os_subscribe, opposite_publish_subscribe_then_deinit)
		{
			weight = 1;
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, 0);
			ret = pcieInit(&ph, g_chip, 0);
			EXPECT_EQ(SUCCESS, ret);

			if (g_site) {
				test_debug(MOUDLE, "exe pcieSubscribe.\n");
				ret = pciePublish(ph, weight);
				EXPECT_EQ(SUCCESS, ret);

				sleep(20);
			} else {
				sleep(5);
				test_debug(MOUDLE, "exe pcieSubscribe.\n");
				ret = pcieSubscribe(ph);
				EXPECT_EQ(SUCCESS, ret);

				sleep(20);
			}

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}
	}
}