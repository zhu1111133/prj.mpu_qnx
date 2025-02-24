#include "test_parse.h"
#include "test_pcie.h"
#include "gtest/gtest.h"

namespace pcie
{
	namespace
	{
		pcieHandler ph;
		uint32_t    size;
		int8_t	    ret, weight, topic;
		void	   *virtualAddr;
		uint64_t    physAddr;

		class test_pcie_hal_os_alloc_buf : public ::testing::Test {
			// test_pcie_hal_os_alloc_buf() {
			// }
			// ~test_pcie_hal_os_alloc_buf() {
			// }
		};

		TEST_F(test_pcie_hal_os_alloc_buf, subscribe_alloc_inner)
		{
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieSubscribe.\n");
			ret = pcieSubscribe(ph);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieGetMaxInnerBufSize.\n");
			ret = pcieGetMaxInnerBufSize(ph, &size);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieAllocInnerBuf.\n");
			ret = pcieAllocInnerBuf(ph, size, &virtualAddr, &physAddr);
			EXPECT_EQ(SUCCESS, ret);
			test_debug(
				MOUDLE,
				"AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
				virtualAddr, physAddr);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_os_alloc_buf, publish_alloc_inner)
		{
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pciePublish.\n");
			weight = 1;
			ret = pciePublish(ph, weight);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieGetMaxInnerBufSize.\n");
			ret = pcieGetMaxInnerBufSize(ph, &size);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieAllocInnerBuf.\n");
			ret = pcieAllocInnerBuf(ph, size, &virtualAddr, &physAddr);
			EXPECT_EQ(SUCCESS, ret);
			test_debug(
				MOUDLE,
				"AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
				virtualAddr, physAddr);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_os_alloc_buf, deinit_alloc_inner)
		{
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieSubscribe.\n");
			ret = pcieSubscribe(ph);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieGetMaxInnerBufSize.\n");
			ret = pcieGetMaxInnerBufSize(ph, &size);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieAllocInnerBuf.\n");
			ret = pcieAllocInnerBuf(ph, size, &virtualAddr, &physAddr);
			EXPECT_EQ(ERR_HANDLER_INVALID, ret);
		}

		TEST_F(test_pcie_hal_os_alloc_buf, init_alloc_inner)
		{
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieGetMaxInnerBufSize.\n");
			ret = pcieGetMaxInnerBufSize(ph, &size);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieAllocInnerBuf.\n");
			ret = pcieAllocInnerBuf(ph, size, &virtualAddr, &physAddr);
			EXPECT_EQ(ERR_OPERATION_INVALID, ret);
			test_debug(
				MOUDLE,
				"AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
				virtualAddr, physAddr);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}
	}
}