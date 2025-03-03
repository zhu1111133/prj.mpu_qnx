#include "test_parse.h"
#include "gtest/gtest.h"
#include "common_log.h"

namespace pcie
{
	namespace
	{
		pcieHandler ph;
		int8_t	    ret, topic;

		class test_pcie_hal_api_init : public ::testing::Test {
			// test_pcie_hal_api_init() {
			// }
			// ~test_pcie_hal_api_init() {
			// }
		};

		TEST_F(test_pcie_hal_api_init, init_for_cover_all_topic)
		{
			for (uint32_t i = 0; i < g_number; i++) {
				topic = i % 4;
				test_debug(MOUDLE,
					"exe pcieInit params g_chip is : %d, topic is :%d\n",
					g_chip, topic);
				ret = pcieInit(&ph, g_chip, topic);
				EXPECT_EQ(SUCCESS, ret);
				test_debug(MOUDLE, "what is *ph :%p \n", ph);
			}
		}

		TEST_F(test_pcie_hal_api_init, over_topic)
		{
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, g_topic);
			ret = pcieInit(&ph, g_chip, g_topic);
			EXPECT_EQ(ERR_TOPIC_ID_INVALID, ret);
			test_debug(MOUDLE, "what is *ph :%p \n", ph);
		}

		TEST_F(test_pcie_hal_api_init, err_chip)
		{
			topic = 0;
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(ERR_CHIP_ID_INVALID, ret);
			test_debug(MOUDLE, "what is *ph :%p \n", ph);
		}

		TEST_F(test_pcie_hal_api_init, output_ph_null)
		{
			topic = 0;
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(nullptr, g_chip, topic);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);
			test_debug(MOUDLE, "what is *ph :%p \n", ph);
		}

		TEST_F(test_pcie_hal_api_init, same_topic)
		{
			topic = 0;
			test_debug(MOUDLE,
				"First:: exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);
			test_debug(MOUDLE, "what is *ph :%p \n", ph);
			
			test_debug(
				MOUDLE,
				"Second:: exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);
			test_debug(MOUDLE, "what is *ph :%p \n", ph);
		}

		TEST_F(test_pcie_hal_api_init, continuous_over_topic)
		{
			for (uint32_t i = 0; i < g_number; i++) {
				test_debug(MOUDLE,
					"exe pcieInit params g_chip is : %d, topic is :%d\n",
					g_chip, i);
				ret = pcieInit(&ph, g_chip, i);
				if (i == g_number - 1)
					EXPECT_EQ(ERR_TOPIC_ID_INVALID, ret);
				else
					EXPECT_EQ(SUCCESS, ret);
				test_debug(MOUDLE, "what is *ph :%p \n", ph);
			}
		}

		TEST_F(test_pcie_hal_api_init, loop_init_deinit)
		{
			for (uint32_t i = 0; i < g_number; i++) {
				topic = random_topic();
				test_debug(MOUDLE, "Loop times is : %d.\n", i);
				test_debug(MOUDLE,
					"exe pcieInit params g_chip is : %d, topic is :%d\n",
					g_chip, topic);
				ret = pcieInit(&ph, g_chip, g_topic);
				EXPECT_EQ(SUCCESS, ret);
				test_debug(MOUDLE, "what is *ph :%p \n", ph);

				test_debug(MOUDLE, "exe pcieDeinit.\n");
				ret = pcieDeInit(ph);
				EXPECT_EQ(SUCCESS, ret);
			}
		}
	}
}