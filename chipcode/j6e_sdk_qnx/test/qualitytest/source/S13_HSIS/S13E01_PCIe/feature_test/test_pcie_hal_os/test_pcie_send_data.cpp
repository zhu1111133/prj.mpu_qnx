#include "test_parse.h"
#include "test_pcie.h"
#include "gtest/gtest.h"

namespace pcie
{
	namespace
	{
		int8_t		    ret;
		uint8_t		    weight, topic;
		uint32_t	    size;
		pcieHandler	    ph;
		void		   *virtualAddr;
		uint64_t	    physAddr;

		class test_pcie_hal_send_data : public ::testing::Test {
			// test_pcie_hal_send_data() {
			// }
			// ~test_pcie_hal_send_data() {
			// }
		};

		TEST_F(test_pcie_hal_send_data, publish_no_subscribe_inner_send)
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

			test_debug(MOUDLE, "exe pcieSendData.\n");
			ret = pcieSendData(ph, size);
			EXPECT_EQ(ERR_SUBSCRIBE_NOT_EXIST, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_send_data, no_publish_only_subscribe_inner_send)
		{
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, 0);
			ret = pcieInit(&ph, g_chip, 0);
			EXPECT_EQ(SUCCESS, ret);

			if (g_site) {
				receive_wait_send();
				g_sync_flag = 0;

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

				test_debug(MOUDLE, "exe pcieSendData.\n");
				ret = pcieSendData(ph, size);
				EXPECT_EQ(ERR_OPERATION_INVALID, ret);

				send_wait_ack();
				g_sync_flag = 0;
			} else {
				test_debug(MOUDLE, "exe pcieSubscribe.\n");
				ret = pcieSubscribe(ph);
				EXPECT_EQ(SUCCESS, ret);
				send_wait_ack();
				g_sync_flag = 0;

				receive_wait_send();
				g_sync_flag = 0;
			}

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_send_data, deinit_send)
		{
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, 0);
			ret = pcieInit(&ph, g_chip, 0);
			EXPECT_EQ(SUCCESS, ret);

			if (g_site) {
				test_debug(MOUDLE, "exe pciePublish.\n");
				weight = 1;
				ret = pciePublish(ph, weight);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pcieAllocInnerBuf.\n");
				size = 1 * 1024 * 1024;
				ret = pcieAllocInnerBuf(ph, size, &virtualAddr, &physAddr);
				EXPECT_EQ(SUCCESS, ret);
				test_debug(
					MOUDLE,
					"AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
					virtualAddr, physAddr);

				send_wait_ack();
				g_sync_flag = 0;

				test_debug(MOUDLE, "exe pcieDeInit.\n");
				ret = pcieDeInit(ph);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pcieSendData.\n");
				ret = pcieSendData(ph, size);
				EXPECT_EQ(ERR_HANDLER_INVALID, ret);
			} else {
				test_debug(MOUDLE, "exe pcieSubscribe.\n");
				ret = pcieSubscribe(ph);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pcieAllocInnerBuf.\n");
				size = 1 * 1024 * 1024;
				ret = pcieAllocInnerBuf(ph, size, &virtualAddr, &physAddr);
				EXPECT_EQ(SUCCESS, ret);
				test_debug(
					MOUDLE,
					"AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
					virtualAddr, physAddr);

				receive_wait_send();
				g_sync_flag = 0;

				test_debug(MOUDLE, "exe pcieDeInit.\n");
				ret = pcieDeInit(ph);
				EXPECT_EQ(SUCCESS, ret);
			}
		}

		TEST_F(test_pcie_hal_send_data, opposite_deinit_send)
		{
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, 0);
			ret = pcieInit(&ph, g_chip, 0);
			EXPECT_EQ(SUCCESS, ret);

			if (g_site) {
				test_debug(MOUDLE, "exe pciePublish.\n");
				weight = 1;
				ret = pciePublish(ph, weight);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pcieAllocInnerBuf.\n");
				size = 1 * 1024 * 1024;
				ret = pcieAllocInnerBuf(ph, size, &virtualAddr, &physAddr);
				EXPECT_EQ(SUCCESS, ret);
				test_debug(
					MOUDLE,
					"AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
					virtualAddr, physAddr);

				receive_wait_send();
				g_sync_flag = 0;

				test_debug(MOUDLE, "exe pcieSendData.\n");
				ret = pcieSendData(ph, size);
				EXPECT_EQ(ERR_SUBSCRIBE_NOT_EXIST, ret);

				test_debug(MOUDLE, "exe pcieDeInit.\n");
				ret = pcieDeInit(ph);
				EXPECT_EQ(SUCCESS, ret);
			} else {
				test_debug(MOUDLE, "exe pcieSubscribe.\n");
				ret = pcieSubscribe(ph);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pcieAllocInnerBuf.\n");
				size = 1 * 1024 * 1024;
				ret = pcieAllocInnerBuf(ph, size, &virtualAddr, &physAddr);
				EXPECT_EQ(SUCCESS, ret);
				test_debug(
					MOUDLE,
					"AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
					virtualAddr, physAddr);

				test_debug(MOUDLE, "exe pcieDeInit.\n");
				ret = pcieDeInit(ph);
				EXPECT_EQ(SUCCESS, ret);

				send_wait_ack();
				g_sync_flag = 0;
			}
		}
	}
}