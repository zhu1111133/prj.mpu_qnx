#include "test_parse.h"
#include "gtest/gtest.h"
#include "common_log.h"

namespace pcie
{
	namespace
	{
		pcieHandler ph;
		int8_t	    ret, topic;

		class test_pcie_hal_api_deinit : public ::testing::Test {
			// test_pcie_hal_api_deinit() {
			// }
			// ~test_pcie_hal_api_deinit() {
			// }
		};

		TEST_F(test_pcie_hal_api_deinit, continuous_or_single_deinit)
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

			for (uint32_t i = 0; i < g_number; i++) {
				test_debug(MOUDLE, "exe pcieDeInit.\n");
				ret = pcieDeInit(ph);
				EXPECT_EQ(SUCCESS, ret);
			}
		}

		TEST_F(test_pcie_hal_api_deinit, no_init_to_deinit)
		{
			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);
		}

		TEST_F(test_pcie_hal_api_deinit, null_for_deinit)
		{
			topic = 0;
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);
			test_debug(MOUDLE, "what is *ph :%p \n", ph);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(NULL);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);
		}
	}
}