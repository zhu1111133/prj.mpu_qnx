#include "test_parse.h"
#include "test_pcie.h"
#include "gtest/gtest.h"


namespace pcie
{
	namespace
	{
		class test_pcie_hal_os_multi_init : public ::testing::Test {
			// test_pcie_hal_os_multi_init() {
			// }
			// ~test_pcie_hal_os_multi_init() {
			// }
		};

		TEST_F(test_pcie_hal_os_multi_init, multi_ep_init)
		{
			int	    ret;
			pcieHandler ph[g_number];
			for (uint32_t i = 0; i < g_number; i++) {
				printf("exe pcieInit params g_chip is : %d, topic is :%d\n",
					i + 1, i);
				ret = pcieInit(&ph[i], i + 1, i);
				EXPECT_EQ(SUCCESS, ret);
				printf("what is *ph :%p \n", ph);
			}
		}
	}
}