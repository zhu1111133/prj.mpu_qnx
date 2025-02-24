#include "test_parse.h"
#include "test_pcie.h"
#include "gtest/gtest.h"

namespace pcie
{
	namespace
	{
		pcieHandler	     ph;
		int8_t		     ret, weight;
		uint32_t	     size;
		void		    *virtualAddr;
		uint64_t	     physAddr;
		unsigned char	    *dma_buf;
		uint32_t	     crc = 0x7;

		class test_pcie_hal_os_stability : public ::testing::Test {
			// test_pcie_hal_os_process() {
			// }
			// ~test_pcie_hal_os_process() {
			// }
		};

		void random_buf(unsigned char *buf, int size)
		{
			for (int i = 0; i < size; i++) {
				buf[i] = rand() % 256; // 生成随机数据
			}
		}

		void recvData(pcieHandler ph, uint32_t size, void *privateData)
		{
			struct timespec start_time;
			struct timespec end_time;
			clock_gettime(CLOCK_REALTIME, &start_time);
			test_debug(MOUDLE, "recv size is :%d \n", size);
			g_sync_flag++;
			clock_gettime(CLOCK_REALTIME, &end_time);
			long elapsed_time = (end_time.tv_sec - start_time.tv_sec) * 1000 +
								(end_time.tv_nsec - start_time.tv_nsec) / 1000000;
			test_debug(MOUDLE, "Elapsed time: %ld milliseconds\n", elapsed_time);
		}

		TEST_F(test_pcie_hal_os_stability, stabilityTest)
		{
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, g_topic);
			ret = pcieInit(&ph, g_chip, g_topic);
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

				sleep(20);

				int sendFragment, sendFrequency;
				int time;
				float fpsSzie;
				//time是每个帧率的时间间隔
				time = 1000 / g_fps;
				fpsSzie = g_allSize / g_fps;
				if (g_allSize > 1000)
					sendFragment = 1024 * 1024;
				else
					sendFragment = 1024 * 256;

				sendFrequency = fpsSzie * 1024 * 1024 / sendFragment;
				printf("sendFrequency: %d fpsSzie is %f g_allSize %f \n", sendFrequency, fpsSzie, g_allSize);

				dma_buf = (unsigned char *)malloc(size);
				/* 清空需要的内存 */
				memset(dma_buf, 0, sendFragment - 8);
				/* 给发送大小size的内存中存放随机值 */
				random_buf(dma_buf, sendFragment - 8);
				/* last ele store crc32 */
				crc = crc32(dma_buf, sendFragment - 8);
				test_debug(MOUDLE, " ~CRC: enable CRC && crc result is %08x.\n",
					crc);

				// 将dma_buf的数据copy到发送的buffer中
				test_debug(MOUDLE, "mem copy data. random_size is %d\n", size);
				memcpy_safety(virtualAddr, dma_buf, sendFragment - 8);
				// 将crc 校验值放在发送buffer的最后四个字节中
				// memcpy(virtualAddr + sendFragment - sizeof(uint32_t), &crc, sizeof(uint32_t));
				uint8_t* addr = static_cast<uint8_t*>(virtualAddr);
				memcpy_safety(addr + size - sizeof(uint32_t), &crc, sizeof(uint32_t));

				struct timespec start_time;
				struct timespec end_time;

				//想要实现输入帧率和每帧数据大小进行发送
				float SENDTIME = 0.36;
				while(1)
				{
					// test_debug(MOUDLE, "exe clock_gettime start_time.\n");
					clock_gettime(CLOCK_REALTIME, &start_time);
					if (g_allSize > 600) {
						for (int t = 0; t < g_fps * sendFrequency; t++) {
							ret = pcieSendData(ph, sendFragment);
							EXPECT_EQ(SUCCESS, ret);
						}
					} else {
						for (int t = 0; t < g_fps; t++)
						{
							if ((time - int(sendFrequency * SENDTIME) > 0))
								msleep(time - int(sendFrequency * SENDTIME));

							for (int i = 0; i < sendFrequency; i++) {
								ret = pcieSendData(ph, sendFragment);
								EXPECT_EQ(SUCCESS, ret);
							}
						}
					}
					clock_gettime(CLOCK_REALTIME, &end_time);

					long elapsed_time = (end_time.tv_sec - start_time.tv_sec) * 1000 +
					(end_time.tv_nsec - start_time.tv_nsec) / 1000000;
					test_debug(MOUDLE, "send time cost %ld \n", elapsed_time);
				}
				sleep(20);
				test_debug(MOUDLE, "exe free dma_buf.\n");
				free(dma_buf);
			} else {
				g_sync_flag = 0;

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

				test_debug(MOUDLE, "exe pcieStartRecv.\n");
				ret = pcieStartRecv(ph, recvData, virtualAddr);
				EXPECT_EQ(SUCCESS, ret);

				while (1)
				{
					msleep(100);
				}
			}

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}
	}
}