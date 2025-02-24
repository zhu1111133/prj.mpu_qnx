#include "test_parse.h"
#include "test_pcie.h"
#include "gtest/gtest.h"

namespace pcie
{
	namespace
	{
		class test_pcie_hal_os_multi_j5_process : public ::testing::Test {
			// test_pcie_hal_os_multi_j5_process() {
			// }
			// ~test_pcie_hal_os_multi_j5_process() {
			// }
		};

		void recvData(pcieHandler ph, uint32_t size, void *sync_flag)
		{
			printf("have recv data.\n");
			g_sync_flag++;
		}

		TEST_F(test_pcie_hal_os_multi_j5_process, rc_send_multi_ep)
		{
			int8_t	    ret;
			uint8_t	    weight;
			uint32_t    size;
			pcieHandler ph[g_number];
			void	   *virtualAddr[g_number];
			uint64_t    physAddr[g_number];

			if (g_site) {
				weight = 1;
				for (uint32_t i = 0; i < g_number; i++) {
					printf("exe pcieInit params g_chip is : %d, topic is :%d\n",
						i + 1, i);
					ret = pcieInit(&ph[i], i + 1, i);
					EXPECT_EQ(SUCCESS, ret);
					printf("what is *ph :%p \n", ph[i]);
				}

				for (uint32_t i = 0; i < g_number; i++) {
					printf("exe pciePublish. weight is %d\n", weight);
					ret = pciePublish(ph[i], weight);
					EXPECT_EQ(SUCCESS, ret);
				}

				sleep(30);

				for (uint32_t i = 0; i < g_number; i++) {
					printf("exe pcieAllocInnerBuf.\n");
					size = 1024 * 1024;
					ret = pcieAllocInnerBuf(ph[i], size, &virtualAddr[i],
								&physAddr[i]);
					EXPECT_EQ(SUCCESS, ret);
					printf("AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
						virtualAddr[i], physAddr[i]);
				}

				printf("exe pcieSendData.\n");
				for (uint32_t i = 0; i < g_number; i++) {
					ret = pcieSendData(ph[i], size);
					EXPECT_EQ(SUCCESS, ret);
				}

				printf("exe pcieDeInit.\n");
				for (uint32_t i = 0; i < g_number; i++) {
					ret = pcieDeInit(ph[i]);
					EXPECT_EQ(SUCCESS, ret);
				}
			} else {
				printf("exe pcieInit params g_chip is : %d, topic is :%d\n",
					g_chip, g_topic);
				ret = pcieInit(&ph[0], g_chip, g_topic);
				EXPECT_EQ(SUCCESS, ret);
				printf("what is *ph :%p \n", ph[0]);

				printf("exe pcieSubscribe.\n");
				ret = pcieSubscribe(ph[0]);
				EXPECT_EQ(SUCCESS, ret);

				printf("exe pcieAllocInnerBuf.\n");
				size = 1024 * 1024;
				ret = pcieAllocInnerBuf(ph[0], size, &virtualAddr[0],
							&physAddr[0]);
				EXPECT_EQ(SUCCESS, ret);
				printf("AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
					virtualAddr[0], physAddr[0]);

				printf("exe pcieStartRecv.\n");
				ret = pcieStartRecv(ph[0], recvData, NULL);
				EXPECT_EQ(SUCCESS, ret);

				sleep(60);

				printf("exe pcieDeInit.\n");
				ret = pcieDeInit(ph[0]);
				EXPECT_EQ(SUCCESS, ret);

				//确定已经接收到数据
				EXPECT_EQ(1, g_sync_flag);
			}
		}

		TEST_F(test_pcie_hal_os_multi_j5_process, multi_ep_subscribe_one_topic)
		{
			int8_t	    ret;
			int8_t	    topic;
			uint8_t	    weight;
			uint32_t    size;
			pcieHandler ph[g_number];
			void	   *virtualAddr[g_number];
			uint64_t    physAddr[g_number];

			if (g_site) {
				topic = 0;
				weight = 1;
				for (uint32_t i = 0; i < g_number; i++) {
					printf("exe pcieInit params g_chip is : %d, topic is :%d\n",
						i + 1, topic);
					ret = pcieInit(&ph[i], i + 1, topic);
					EXPECT_EQ(SUCCESS, ret);
					printf("what is *ph :%p \n", ph[i]);
				}

				for (uint32_t i = 0; i < g_number; i++) {
					printf("exe pciePublish. weight is %d\n", weight);
					ret = pciePublish(ph[i], weight);
					EXPECT_EQ(SUCCESS, ret);
				}

				sleep(30);

				for (uint32_t i = 0; i < g_number; i++) {
					printf("exe pcieAllocInnerBuf.\n");
					size = 1024 * 1024;
					ret = pcieAllocInnerBuf(ph[i], size, &virtualAddr[i],
								&physAddr[i]);
					EXPECT_EQ(SUCCESS, ret);
					printf("AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
						virtualAddr[i], physAddr[i]);
				}

				printf("exe pcieSendData.\n");
				for (uint32_t i = 0; i < g_number; i++) {
					ret = pcieSendData(ph[i], size);
					EXPECT_EQ(SUCCESS, ret);
				}

				printf("exe pcieDeInit.\n");
				for (uint32_t i = 0; i < g_number; i++) {
					ret = pcieDeInit(ph[i]);
					EXPECT_EQ(SUCCESS, ret);
				}
			} else {
				printf("exe pcieInit params g_chip is : %d, topic is :%d\n",
					g_chip, g_topic);
				ret = pcieInit(&ph[0], g_chip, g_topic);
				EXPECT_EQ(SUCCESS, ret);
				printf("what is *ph :%p \n", ph[0]);

				printf("exe pcieSubscribe.\n");
				ret = pcieSubscribe(ph[0]);
				EXPECT_EQ(SUCCESS, ret);

				printf("exe pcieAllocInnerBuf.\n");
				size = 1024 * 1024;
				ret = pcieAllocInnerBuf(ph[0], size, &virtualAddr[0],
							&physAddr[0]);
				EXPECT_EQ(SUCCESS, ret);
				printf("AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
					virtualAddr[0], physAddr[0]);

				printf("exe pcieStartRecv.\n");
				ret = pcieStartRecv(ph[0], recvData, NULL);
				EXPECT_EQ(SUCCESS, ret);

				sleep(60);

				printf("exe pcieDeInit.\n");
				ret = pcieDeInit(ph[0]);
				EXPECT_EQ(SUCCESS, ret);

				//确定已经接收到数据
				EXPECT_EQ(1, g_sync_flag);
			}
		}

		TEST_F(test_pcie_hal_os_multi_j5_process, multi_ep_publish_one_topic)
		{
			int8_t	    ret;
			uint8_t	    weight;
			uint32_t    size;
			pcieHandler ph[g_number];
			void	   *virtualAddr[g_number];
			uint64_t    physAddr[g_number];

			if (g_site) {
				weight = 1;

				printf("exe pcieInit params g_chip is : %d, topic is :%d\n",
					g_chip, g_topic);
				ret = pcieInit(&ph[0], g_chip, g_topic);
				EXPECT_EQ(SUCCESS, ret);
				printf("what is *ph :%p \n", ph[0]);

				printf("exe pciePublish. weight is %d\n", weight);
				ret = pciePublish(ph[0], weight);
				EXPECT_EQ(SUCCESS, ret);

				sleep(30);

				printf("exe pcieAllocInnerBuf.\n");
				size = 1024 * 1024;
				ret = pcieAllocInnerBuf(ph[0], size, &virtualAddr[0],
							&physAddr[0]);
				EXPECT_EQ(SUCCESS, ret);
				printf("AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
					virtualAddr[0], physAddr[0]);

				printf("exe pcieSendData.\n");
				ret = pcieSendData(ph[0], size);
				EXPECT_EQ(SUCCESS, ret);

				printf("exe pcieDeInit.\n");
				ret = pcieDeInit(ph[0]);
				EXPECT_EQ(SUCCESS, ret);
			} else {
				for (uint32_t i = 0; i < g_number; i++) {
					printf("exe pcieInit params g_chip is : %d, topic is :%d\n",
						i + 1, g_topic);
					ret = pcieInit(&ph[i], i + 1, g_topic);
					EXPECT_EQ(SUCCESS, ret);
					printf("what is *ph :%p \n", ph[i]);
				}

				printf("exe pcieSubscribe.\n");
				for (uint32_t i = 0; i < g_number; i++) {
					ret = pcieSubscribe(ph[i]);
					EXPECT_EQ(SUCCESS, ret);
				}

				printf("exe pcieAllocInnerBuf.\n");
				size = 1024 * 1024;
				for (uint32_t i = 0; i < g_number; i++) {
					ret = pcieAllocInnerBuf(ph[i], size, &virtualAddr[i],
								&physAddr[i]);
					EXPECT_EQ(SUCCESS, ret);
					printf("AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
						virtualAddr[i], physAddr[i]);
				}

				printf("exe pcieStartRecv.\n");
				for (uint32_t i = 0; i < g_number; i++) {
					ret = pcieStartRecv(ph[i], recvData, NULL);
					EXPECT_EQ(SUCCESS, ret);
				}
				sleep(60);

				printf("exe pcieDeInit.\n");
				for (uint32_t i = 0; i < g_number; i++) {
					ret = pcieDeInit(ph[i]);
					EXPECT_EQ(SUCCESS, ret);
				}
				//确定已经接收到数据
				EXPECT_EQ(3, g_sync_flag);
			}
		}

		TEST_F(test_pcie_hal_os_multi_j5_process, multi_ep_publish_different_topic)
		{
			int8_t	    ret;
			uint8_t	    weight;
			uint32_t    size;
			pcieHandler ph[g_number];
			void	   *virtualAddr[g_number];
			uint64_t    physAddr[g_number];

			if (g_site) {
				weight = 1;

				printf("exe pcieInit params g_chip is : %d, topic is :%d\n",
					g_chip, g_topic);
				ret = pcieInit(&ph[0], g_chip, g_topic);
				EXPECT_EQ(SUCCESS, ret);
				printf("what is *ph :%p \n", ph[0]);

				printf("exe pciePublish. weight is %d\n", weight);
				ret = pciePublish(ph[0], weight);
				EXPECT_EQ(SUCCESS, ret);

				sleep(30);

				printf("exe pcieAllocInnerBuf.\n");
				size = 1024 * 1024;
				ret = pcieAllocInnerBuf(ph[0], size, &virtualAddr[0],
							&physAddr[0]);
				EXPECT_EQ(SUCCESS, ret);
				printf("AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
					virtualAddr[0], physAddr[0]);

				printf("exe pcieSendData.\n");
				ret = pcieSendData(ph[0], size);
				EXPECT_EQ(SUCCESS, ret);

				printf("exe pcieDeInit.\n");
				ret = pcieDeInit(ph[0]);
				EXPECT_EQ(SUCCESS, ret);
			} else {
				for (uint32_t i = 0; i < g_number; i++) {
					printf("exe pcieInit params g_chip is : %d, topic is :%d\n",
						i + 1, i);
					ret = pcieInit(&ph[i], i + 1, i);
					EXPECT_EQ(SUCCESS, ret);
					printf("what is *ph :%p \n", ph[i]);
				}

				printf("exe pcieSubscribe.\n");
				for (uint32_t i = 0; i < g_number; i++) {
					ret = pcieSubscribe(ph[i]);
					EXPECT_EQ(SUCCESS, ret);
				}

				printf("exe pcieAllocInnerBuf.\n");
				size = 1024 * 1024;
				for (uint32_t i = 0; i < g_number; i++) {
					ret = pcieAllocInnerBuf(ph[i], size, &virtualAddr[i],
								&physAddr[i]);
					EXPECT_EQ(SUCCESS, ret);
					printf("AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
						virtualAddr[i], physAddr[i]);
				}

				printf("exe pcieStartRecv.\n");
				for (uint32_t i = 0; i < g_number; i++) {
					ret = pcieStartRecv(ph[i], recvData, NULL);
					EXPECT_EQ(SUCCESS, ret);
				}
				sleep(60);

				printf("exe pcieDeInit.\n");
				for (uint32_t i = 0; i < g_number; i++) {
					ret = pcieDeInit(ph[i]);
					EXPECT_EQ(SUCCESS, ret);
				}
				//确定已经接收到数据
				EXPECT_EQ(3, g_sync_flag);
			}
		}
	}
}