#include "test_parse.h"
#include "gtest/gtest.h"
#include "common_log.h"

#define WEIGHT_RANGE 32

namespace pcie
{
	namespace
	{
		pcieHandler ph;
		int8_t	    ret, topic, weight;

		class test_pcie_hal_api_publish : public ::testing::Test {
			// test_pcie_hal_api_publish() {
			// }
			// ~test_pcie_hal_api_publish() {
			// }
		};

		TEST_F(test_pcie_hal_api_publish, normal_weight_publish)
		{
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);
			test_debug(MOUDLE, "what is *ph :%p \n", ph);

			test_debug(MOUDLE, "exe pciePublish.\n");
			weight = 1;
			ret = pciePublish(ph, weight);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_api_publish, cover_weight_range)
		{
			test_debug(MOUDLE, "exe pciePublish.\n");
			for (int i = 0; i < WEIGHT_RANGE; i++) {
				topic = random_topic();
				test_debug(MOUDLE,
					"exe pcieInit params g_chip is : %d, topic is :%d\n",
					g_chip, topic);
				ret = pcieInit(&ph, g_chip, topic);
				EXPECT_EQ(SUCCESS, ret);

				weight = i;
				test_debug(MOUDLE, "exe pciePublish weight is %d.\n", weight);
				ret = pciePublish(ph, weight);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pcieDeInit.\n");
				ret = pcieDeInit(ph);
				EXPECT_EQ(SUCCESS, ret);
			}
		}

		TEST_F(test_pcie_hal_api_publish, no_init_ph)
		{
			test_debug(MOUDLE, "exe pciePublish.\n");
			weight = 1;
			ret = pciePublish(ph, weight);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);
		}

		TEST_F(test_pcie_hal_api_publish, err_ph_null)
		{
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pciePublish ph is null.\n");
			weight = 1;
			ret = pciePublish(nullptr, weight);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_api_publish, weight_out_of_range)
		{
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pciePublish weight is 0.\n");
			weight = 0;
			ret = pciePublish(ph, weight);
			test_debug(MOUDLE, "first:: ret is %d.\n", ret);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);

			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pciePublish weight is 32.\n");
			weight = 32;
			ret = pciePublish(ph, weight);
			test_debug(MOUDLE, "Second:: ret is %d.\n", ret);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}
	}
}