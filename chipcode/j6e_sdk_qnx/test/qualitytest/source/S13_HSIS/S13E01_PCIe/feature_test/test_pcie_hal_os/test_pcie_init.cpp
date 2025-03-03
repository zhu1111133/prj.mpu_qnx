#include "test_parse.h"
#include "test_pcie.h"
#include "gtest/gtest.h"

namespace pcie
{
	namespace
	{
		pcieHandler ph;
		int8_t	    ret, topic;

		class test_pcie_hal_os_init : public ::testing::Test {
			// test_pcie_hal_os_init() {
			// }
			// ~test_pcie_hal_os_init() {
			// }
		};

		TEST_F(test_pcie_hal_os_init, normal_init)
		{
			for (uint32_t i = 0; i < g_number; i++) {
				topic = i % 4;
				test_debug(MOUDLE,
					"exe pcieInit params g_chip is : %d, topic is :%d\n",
					g_chip, topic);
				ret = pcieInit(&ph, g_chip, topic);
				if (g_number > 32)
					EXPECT_EQ(ERR_CHIP_NOT_READY, ret);
				else
					EXPECT_EQ(SUCCESS, ret);
				test_debug(MOUDLE, "what is *ph :%p \n", ph);
			}
		}

		TEST_F(test_pcie_hal_os_init, init_error_env)
		{
			topic = 0;
			for (uint32_t i = 0; i < g_number; i++) {
				test_debug(MOUDLE,
					"exe pcieInit params g_chip is : %d, topic is :%d\n",
					g_chip, i);
				ret = pcieInit(&ph, g_chip, i);
				if (g_number != 1) {
					if (i == (g_number - 1))
						EXPECT_EQ(g_err, ret);
					else
						EXPECT_EQ(SUCCESS, ret);
				} else {
					EXPECT_EQ(g_err, ret);
				}
				test_debug(MOUDLE, "what is *ph :%p \n", ph);
			}
		}

		TEST_F(test_pcie_hal_os_init, mult_init_deinit)
		{
			pcieHandler handle[g_number];
			void	  **point;

			topic = 0;
			for (uint32_t i = 0; i < g_number; i++) {
				point = &handle[i];
				test_debug(MOUDLE,
					"exe pcieInit params g_chip is : %d, topic is :%d\n",
					g_chip, topic + i);
				ret = pcieInit(point, g_chip, topic + i);
				test_debug(MOUDLE, "what is *ph :%p \n", handle[i]);
				EXPECT_EQ(SUCCESS, ret);
			}

			for (uint32_t i = 0; i < g_number; i++) {
				test_debug(MOUDLE, "exe pcieDeInit.\n");
				ret = pcieDeInit(handle[i]);
				EXPECT_EQ(SUCCESS, ret);
			}
		}

		TEST_F(test_pcie_hal_os_init, init_mult_deinit)
		{
			uint8_t num = 2;

			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);
			test_debug(MOUDLE, "what is *ph :%p \n", ph);

			for (int i = 0; i < num; i++) {
				test_debug(MOUDLE, "exe pcieDeInit.\n");
				ret = pcieDeInit(ph);
				if (i == (num - 1))
					EXPECT_EQ(ERR_HANDLER_INVALID, ret);
				else
					EXPECT_EQ(SUCCESS, ret);
			}
		}
	}
}