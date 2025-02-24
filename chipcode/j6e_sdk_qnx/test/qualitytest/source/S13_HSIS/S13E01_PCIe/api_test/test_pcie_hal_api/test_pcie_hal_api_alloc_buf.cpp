#include "test_parse.h"
#include "gtest/gtest.h"
#include "common_log.h"

namespace pcie
{
	namespace
	{
		pcieHandler ph;
		uint32_t    size;
		int8_t	    ret, topic, weight;
		void	   *virtualAddr;
		uint64_t    physAddr;

		class test_pcie_hal_api_alloc_buf : public ::testing::Test {
			// test_pcie_hal_api_alloc_buf() {
			// }
			// ~test_pcie_hal_api_alloc_buf() {
			// }
		};

		TEST_F(test_pcie_hal_api_alloc_buf, normal_alloc)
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

		TEST_F(test_pcie_hal_api_alloc_buf, size_less_max_size)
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
			ret = pcieAllocInnerBuf(ph, size - 1, &virtualAddr, &physAddr);
			EXPECT_EQ(SUCCESS, ret);
			test_debug(
				MOUDLE,
				"AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
				virtualAddr, physAddr);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_api_alloc_buf, ph_is_null)
		{
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieSubscribe.\n");
			weight = 1;
			ret = pciePublish(ph, weight);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieGetMaxInnerBufSize.\n");
			ret = pcieGetMaxInnerBufSize(ph, &size);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieAllocInnerBuf.\n");
			ret = pcieAllocInnerBuf(NULL, size, &virtualAddr, &physAddr);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_api_alloc_buf, no_init_alloc)
		{
			test_debug(MOUDLE, "exe pcieAllocInnerBuf.\n");
			size = 1000;
			ret = pcieAllocInnerBuf(ph, size, &virtualAddr, &physAddr);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);
		}

		TEST_F(test_pcie_hal_api_alloc_buf, size_is_zero)
		{
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieSubscribe.\n");
			ret = pcieSubscribe(ph);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieAllocInnerBuf.\n");
			size = 0;
			ret = pcieAllocInnerBuf(ph, size, &virtualAddr, &physAddr);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);
			// test_debug(MOUDLE, "AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n", virtualAddr, physAddr);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_api_alloc_buf, size_more_then_max_size)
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
			ret = pcieAllocInnerBuf(ph, size + 1, &virtualAddr, &physAddr);
			test_debug(MOUDLE, "exe alloc result is %d\n", ret);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);
			test_debug(
				MOUDLE,
				"AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
				virtualAddr, physAddr);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_api_alloc_buf, virtual_is_null)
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
			ret = pcieAllocInnerBuf(ph, size, NULL, &physAddr);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_api_alloc_buf, physAddr_is_null)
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
			ret = pcieAllocInnerBuf(ph, size, &virtualAddr, NULL);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}
	}
}