#include "test_parse.h"
#include "gtest/gtest.h"
#include "common_log.h"

namespace pcie
{
	namespace
	{
		pcieHandler ph;
		int64_t	    data;
		uint32_t    size;
		int8_t	    ret, topic;
		void	   *virtualAddr;
		uint64_t    physAddr;

		class test_pcie_hal_api_startrecv : public ::testing::Test {
			public:
			// test_pcie_hal_api_startrecv() {
			// }
			// ~test_pcie_hal_api_startrecv() {
			// }
		};

		void recvData(pcieHandler ph, uint32_t size, void *privateData)
		{
			test_debug(MOUDLE, "have recv data.\n");
		}

		TEST_F(test_pcie_hal_api_startrecv, subscribe_and_startrecv)
		{
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieSubscribe.\n");
			ret = pcieSubscribe(ph);
			EXPECT_EQ(SUCCESS, ret);

			size = 2 * 1024 * 1024;
			test_debug(MOUDLE, "exe pcieAllocInnerBuf.\n");
			ret = pcieAllocInnerBuf(ph, size, &virtualAddr, &physAddr);
			EXPECT_EQ(SUCCESS, ret);
			test_debug(
				MOUDLE,
				"AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
				virtualAddr, physAddr);

			data = 1;
			test_debug(MOUDLE, "exe pcieStartRecv.\n");
			ret = pcieStartRecv(ph, recvData, &data);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_api_startrecv, ph_is_null)
		{
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieSubscribe.\n");
			ret = pcieSubscribe(ph);
			EXPECT_EQ(SUCCESS, ret);

			size = 2 * 1024 * 1024;
			test_debug(MOUDLE, "exe pcieAllocInnerBuf.\n");
			ret = pcieAllocInnerBuf(ph, size, &virtualAddr, &physAddr);
			EXPECT_EQ(SUCCESS, ret);
			test_debug(
				MOUDLE,
				"AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
				virtualAddr, physAddr);

			data = 1;
			test_debug(MOUDLE, "exe pcieStartRecv.\n");
			ret = pcieStartRecv(NULL, recvData, &data);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_api_startrecv, no_init)
		{
			data = 1;
			test_debug(MOUDLE, "exe pcieStartRecv.\n");
			ret = pcieStartRecv(ph, recvData, &data);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);
		}

		TEST_F(test_pcie_hal_api_startrecv, funData_is_null)
		{
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieSubscribe.\n");
			ret = pcieSubscribe(ph);
			EXPECT_EQ(SUCCESS, ret);

			size = 2 * 1024 * 1024;
			test_debug(MOUDLE, "exe pcieAllocInnerBuf.\n");
			ret = pcieAllocInnerBuf(ph, size, &virtualAddr, &physAddr);
			EXPECT_EQ(SUCCESS, ret);
			test_debug(
				MOUDLE,
				"AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
				virtualAddr, physAddr);

			test_debug(MOUDLE, "exe pcieStartRecv.\n");
			ret = pcieStartRecv(ph, recvData, NULL);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}
	}
}