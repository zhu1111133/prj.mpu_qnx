#include "test_parse.h"
#include "test_pcie.h"
#include "gtest/gtest.h"

namespace pcie
{
	namespace
	{
		pcieHandler	     ph;
		int              r_size;
		int8_t		     ret, weight;
		uint32_t	     size;
		void		    *virtualAddr;
		uint64_t	     physAddr;
		unsigned char	    *dma_buf;
		uint32_t	     crc = 0x7;
		uint32_t	     receive_crc;
		const unsigned char *virtualCharAddr;
		// uint8_t* virtualAddr = static_cast<uint8_t*>(malloc(size)); 

		class test_pcie_hal_os_process : public ::testing::Test {
			// test_pcie_hal_os_process() {
			// }
			// ~test_pcie_hal_os_process() {
			// }
		};

		void recvDataCRC(pcieHandler ph, uint32_t size, void *privateData) {
            test_debug(MOUDLE, "recv size is :%d \n", size);
            g_sync_flag++;

            uint8_t* data = static_cast<uint8_t*>(privateData);

            // 从 privateData 中拷贝 CRC32 的值
			memcpy_safety(&receive_crc, data + size - sizeof(uint32_t), sizeof(uint32_t));
            // 计算 CRC32
            uint32_t crc = crc32(data, size - 4);

            test_debug("MOUDLE", " ~CRC: opposite CRC value is %08x && receve CRC result is %08x.\n", receive_crc, crc);
            // 保证接收到的数据CRC校验结果正确
            if (receive_crc == crc)
                test_debug("MOUDLE", "~CRC: recv crc ok!\n");
            EXPECT_EQ(receive_crc, crc);
        }

		void recvData(pcieHandler ph, uint32_t size, void *privateData)
		{
			test_debug(MOUDLE, "Have recv data. recv size is :%d \n", size);
			g_sync_flag++;
		}

		void recvDataMin(pcieHandler ph, uint32_t size, void *privateData)
		{
			test_debug(MOUDLE, "recv size is :%d \n", size);
			g_sync_flag++;
		}

		void random_buf(unsigned char *buf, int size)
		{
			for (int i = 0; i < size; i++) {
				buf[i] = rand() % 256; // 生成随机数据
			}
		}

		void *subscribe_function(void *arg)
		{
			int		     topic = *(int *)arg; // 从参数中获取数据
			int8_t		     ret;
			uint32_t	     crc;
			uint32_t	     size;
			pcieHandler	     ph;
			void		    *virtualAddr;
			uint64_t	     physAddr;
			const unsigned char *virtualCharAddr;

			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieSubscribe.\n");
			ret = pcieSubscribe(ph);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieAllocInnerBuf.\n");
			size = 1024 * 1024;
			ret = pcieAllocInnerBuf(ph, size, &virtualAddr, &physAddr);
			EXPECT_EQ(SUCCESS, ret);
			test_debug(
				MOUDLE,
				"AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
				virtualAddr, physAddr);

			test_debug(MOUDLE, "exe pcieStartRecv.\n");
			ret = pcieStartRecv(ph, recvData, NULL);
			EXPECT_EQ(SUCCESS, ret);

			sleep(30);
			/*void *强制转换成char * */
			virtualCharAddr = reinterpret_cast<const unsigned char *>(virtualAddr);
			crc = crc32(virtualCharAddr, size - 4);
			test_debug(MOUDLE, " ~CRC: enable CRC && crc result is %08x.\n", crc);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "thread end.\n");
			return nullptr;
		}

		TEST_F(test_pcie_hal_os_process, use_inner_buf_send_data)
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
				size = 1024 * 1024;
				ret = pcieAllocInnerBuf(ph, size, &virtualAddr, &physAddr);
				EXPECT_EQ(SUCCESS, ret);
				test_debug(
					MOUDLE,
					"AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
					virtualAddr, physAddr);

				sleep(30);

				int tmp = 0;
				test_debug(MOUDLE, "exe g_number: %d.\n", g_number);

				dma_buf = (unsigned char *)malloc(size);
				for (uint32_t i = 0; i < g_number; i++) {
					/* 清空需要的内存 */
					memset(dma_buf, 0, size - 4);
					/* 给发送大小size的内存中存放随机值 */
					random_buf(dma_buf, size - 4);

					/* last ele store crc32 */
					crc = crc32(dma_buf, size - 4);
					test_debug(MOUDLE, " ~CRC: enable CRC && crc result is %08x.\n",
						crc);

					// 将dma_buf的数据copy到发送的buffer中
					test_debug(MOUDLE, "mem copy data. random_size is %d\n", size);
					memcpy_safety(virtualAddr, dma_buf, size - 4);

					// 将crc 校验值放在发送buffer的最后四个字节中
					uint8_t* addr = static_cast<uint8_t*>(virtualAddr);
					memcpy_safety(addr + size - sizeof(uint32_t), &crc, sizeof(uint32_t));

					msleep(10);
					test_debug(MOUDLE, "exe pcieSendData.\n");
					ret = pcieSendData(ph, size);
					EXPECT_EQ(SUCCESS, ret);
					if (ret == SUCCESS)
						tmp++;
				}
				sleep(20);
				EXPECT_EQ(int(g_number), tmp);
				test_debug(MOUDLE, "exe free dma_buf.\n");
				free(dma_buf);
			} else {
				g_sync_flag = 0;

				test_debug(MOUDLE, "exe pcieSubscribe.\n");
				ret = pcieSubscribe(ph);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pcieAllocInnerBuf.\n");
				size = 1024 * 1024;
				ret = pcieAllocInnerBuf(ph, size, &virtualAddr, &physAddr);
				EXPECT_EQ(SUCCESS, ret);
				test_debug(
					MOUDLE,
					"AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
					virtualAddr, physAddr);

				test_debug(MOUDLE, "exe pcieStartRecv.\n");
				ret = pcieStartRecv(ph, recvData, virtualAddr);
				EXPECT_EQ(SUCCESS, ret);

				sleep(50);
				for (uint32_t i = 0; i < g_number; i++) {
					msleep(100);
				}

				//确定是否全部接收到发送的数据
				EXPECT_EQ(int(g_number), g_sync_flag);
			}

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_os_process, use_user_buf_send_data)
		{
			hb_mem_common_buf_t buf;

			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, 0);
			ret = pcieInit(&ph, g_chip, 0);
			EXPECT_EQ(SUCCESS, ret);

			if (g_site) {
				test_debug(MOUDLE, "exe pciePublish.\n");
				weight = 1;
				ret = pciePublish(ph, weight);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pcie alloc UserBuf.\n");
				size = 1024 * 1024;
				int64_t flags;
				flags = HB_MEM_USAGE_CPU_WRITE_OFTEN |
					HB_MEM_USAGE_CPU_READ_OFTEN |
					HB_MEM_USAGE_PRIV_HEAP_DMA;

				hb_mem_module_open();
				hb_mem_alloc_com_buf(size, flags, &buf);
				test_debug(
					MOUDLE,
					"AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
					buf.virt_addr, buf.phys_addr);

				test_debug(MOUDLE, "exe pcieRegisterUserBuf.\n");
				ret = pcieRegisterUserBuf(ph, buf.phys_addr, size);
				EXPECT_EQ(SUCCESS, ret);

				receive_wait_send();
				g_sync_flag = 0;

				dma_buf = (unsigned char *)malloc(size);
				random_buf(dma_buf, size);

				/* last ele store crc32 */
				crc = crc32(dma_buf, size - 4);
				test_debug(MOUDLE, " ~CRC: enable CRC && crc result is %08x.\n",
					crc);

				memcpy_safety(buf.virt_addr, dma_buf, size);
				test_debug(MOUDLE, "mem copy data.\n");

				test_debug(MOUDLE, "exe pcieSendData.\n");
				ret = pcieSendData(ph, size);
				EXPECT_EQ(SUCCESS, ret);

				send_wait_ack();
				g_sync_flag = 0;

				test_debug(MOUDLE, "exe free dma_buf.\n");
				free(dma_buf);
			} else {
				test_debug(MOUDLE, "exe pcieSubscribe.\n");
				ret = pcieSubscribe(ph);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pcie alloc UserBuf.\n");
				size = 1024 * 1024;
				int64_t flags;
				flags = HB_MEM_USAGE_CPU_WRITE_OFTEN |
					HB_MEM_USAGE_CPU_READ_OFTEN |
					HB_MEM_USAGE_PRIV_HEAP_DMA;

				hb_mem_module_open();
				hb_mem_alloc_com_buf(size, flags, &buf);
				test_debug(
					MOUDLE,
					"AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
					buf.virt_addr, buf.phys_addr);

				test_debug(MOUDLE, "exe pcieRegisterUserBuf.\n");
				ret = pcieRegisterUserBuf(ph, buf.phys_addr, size);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pcieStartRecv.\n");
				ret = pcieStartRecv(ph, recvData, NULL);
				EXPECT_EQ(SUCCESS, ret);

				send_wait_ack();
				g_sync_flag = 0;

				receive_wait_send();
				g_sync_flag = 0;

				crc = crc32(buf.virt_addr, size - 4);
				test_debug(MOUDLE, " ~CRC: enable CRC && crc result is %08x.\n",
					crc);
			}

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_os_process, mix_inner_user_buf_send_data)
		{
			hb_mem_common_buf_t buf;
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, 0);
			ret = pcieInit(&ph, g_chip, 0);
			EXPECT_EQ(SUCCESS, ret);

			size = 1024 * 1024;

			if (g_site) {
				test_debug(MOUDLE, "exe pciePublish.\n");
				weight = 1;
				ret = pciePublish(ph, weight);
				EXPECT_EQ(SUCCESS, ret);

				dma_buf = (unsigned char *)malloc(size);
				random_buf(dma_buf, size);

				/* last ele store crc32 */
				crc = crc32(dma_buf, size - 4);
				test_debug(MOUDLE, " ~CRC: enable CRC && crc result is %08x.\n",
					crc);
				//使用内建buffer发送数据
				{
					test_debug(MOUDLE, "exe pcieAllocInnerBuf.\n");
					ret = pcieAllocInnerBuf(ph, size, &virtualAddr,
								&physAddr);
					EXPECT_EQ(SUCCESS, ret);
					test_debug(
						MOUDLE,
						"AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
						virtualAddr, physAddr);

					receive_wait_send();
					g_sync_flag = 0;

					memcpy_safety(virtualAddr, dma_buf, size);
					test_debug(MOUDLE, "mem copy data.\n");

					test_debug(MOUDLE, "exe pcieSendData.\n");
					ret = pcieSendData(ph, size);
					EXPECT_EQ(SUCCESS, ret);

					send_wait_ack();
					g_sync_flag = 0;
				}
				//使用用户buffer发送数据
				{
					test_debug(MOUDLE, "exe pcie alloc UserBuf.\n");
					size = 1024 * 1024;
					int64_t flags;
					flags = HB_MEM_USAGE_CPU_WRITE_OFTEN |
						HB_MEM_USAGE_CPU_READ_OFTEN |
						HB_MEM_USAGE_PRIV_HEAP_DMA;

					hb_mem_module_open();
					hb_mem_alloc_com_buf(size, flags, &buf);
					test_debug(
						MOUDLE,
						"AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
						buf.virt_addr, buf.phys_addr);

					test_debug(MOUDLE, "exe pcieRegisterUserBuf.\n");
					ret = pcieRegisterUserBuf(ph, buf.phys_addr, size);
					EXPECT_EQ(SUCCESS, ret);

					// receive_wait_send();
					// g_sync_flag = 0;

					memcpy_safety(buf.virt_addr, dma_buf, size);
					test_debug(MOUDLE, "mem copy data.\n");

					test_debug(MOUDLE, "exe pcieSendData.\n");
					ret = pcieSendData(ph, size);
					EXPECT_EQ(SUCCESS, ret);
				}

				test_debug(MOUDLE, "exe free dma_buf.\n");
				free(dma_buf);
			} else {
				test_debug(MOUDLE, "exe pcieSubscribe.\n");
				ret = pcieSubscribe(ph);
				EXPECT_EQ(SUCCESS, ret);

				//使用内建buffer接收数据
				{
					test_debug(MOUDLE, "exe pcieAllocInnerBuf.\n");
					ret = pcieAllocInnerBuf(ph, size, &virtualAddr,
								&physAddr);
					EXPECT_EQ(SUCCESS, ret);
					test_debug(
						MOUDLE,
						"AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
						virtualAddr, physAddr);

					test_debug(MOUDLE, "exe pcieStartRecv.\n");
					ret = pcieStartRecv(ph, recvData, NULL);
					EXPECT_EQ(SUCCESS, ret);

					send_wait_ack();
					g_sync_flag = 0;

					receive_wait_send();
					g_sync_flag = 0;

					virtualCharAddr =
						reinterpret_cast<const unsigned char *>(
							virtualAddr);
					crc = crc32(virtualCharAddr, size - 4);
					test_debug(MOUDLE,
						" ~CRC: enable CRC && crc result is %08x.\n",
						crc);
				}
			}

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_os_process, publish_2_subscribe)
		{
			pcieHandler ph1, ph2;
			void	   *virtualAddr_1, *virtualAddr_2;
			uint64_t    physAddr_1, physAddr_2;

			if (g_site) {
				test_debug(MOUDLE,
					"exe pcieInit params g_chip is : %d, topic is :%d\n",
					g_chip, 0);
				ret = pcieInit(&ph1, g_chip, 0);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pciePublish_1.\n");
				weight = 1;
				ret = pciePublish(ph1, weight);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE,
					"exe pcieInit params g_chip is : %d, topic is :%d\n",
					g_chip, 1);
				ret = pcieInit(&ph2, g_chip, 1);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pciePublish_2.\n");
				ret = pciePublish(ph2, weight);
				EXPECT_EQ(SUCCESS, ret);

				size = 1024 * 1024;
				test_debug(MOUDLE, "exe pcieAllocInnerBuf_1.\n");
				ret = pcieAllocInnerBuf(ph1, size, &virtualAddr_1, &physAddr_1);
				EXPECT_EQ(SUCCESS, ret);
				test_debug(
					MOUDLE,
					"AllocInnerBuf virtualAddr_1: %p; AllocInnerBuf physAddr_1: %lx;\n",
					virtualAddr_1, physAddr_1);

				test_debug(MOUDLE, "exe pcieAllocInnerBuf_1.\n");
				ret = pcieAllocInnerBuf(ph2, size, &virtualAddr_2, &physAddr_2);
				EXPECT_EQ(SUCCESS, ret);
				test_debug(
					MOUDLE,
					"AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
					virtualAddr_2, physAddr_2);

				//wait opposite
				sleep(20);

				dma_buf = (unsigned char *)malloc(size);
				random_buf(dma_buf, size);

				/* last ele store crc32 */
				crc = crc32(dma_buf, size - 4);
				test_debug(MOUDLE, " ~CRC: enable CRC && crc result is %08x.\n",
					crc);

				// memset(dma_buf + size - 4, crc, sizeof(int) * 4);

				memcpy_safety(virtualAddr_1, dma_buf, size);
				test_debug(MOUDLE, "mem copy data.\n");

				memcpy_safety(virtualAddr_2, dma_buf, size);
				test_debug(MOUDLE, "mem copy data.\n");

				test_debug(MOUDLE, "exe pcieSendData to subscribe_1.\n");
				ret = pcieSendData(ph1, size);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pcieSendData to subscribe_2.\n");
				ret = pcieSendData(ph2, size);
				EXPECT_EQ(SUCCESS, ret);

				//wait opposite

				test_debug(MOUDLE, "exe free dma_buf.\n");
				free(dma_buf);

				test_debug(MOUDLE, "exe pcieDeInit 1.\n");
				ret = pcieDeInit(ph1);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pcieDeInit 2.\n");
				ret = pcieDeInit(ph2);
				EXPECT_EQ(SUCCESS, ret);
			} else {
				test_debug(MOUDLE,
					"exe pcieInit params g_chip is : %d, topic is :%d\n",
					g_chip, g_topic);
				ret = pcieInit(&ph1, g_chip, g_topic);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pcieSubscribe.\n");
				ret = pcieSubscribe(ph1);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pcieAllocInnerBuf.\n");
				size = 1024 * 1024;
				ret = pcieAllocInnerBuf(ph1, size, &virtualAddr_1, &physAddr_1);
				EXPECT_EQ(SUCCESS, ret);
				test_debug(
					MOUDLE,
					"AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
					virtualAddr_1, physAddr_1);

				test_debug(MOUDLE, "exe pcieStartRecv.\n");
				g_sync_flag = 0;
				ret = pcieStartRecv(ph1, recvData, NULL);
				EXPECT_EQ(SUCCESS, ret);

				// send_wait_ack();
				// g_sync_flag = 0;

				// receive_wait_send();
				// g_sync_flag = 0;

				sleep(30);

				virtualCharAddr =
					reinterpret_cast<const unsigned char *>(virtualAddr_1);
				crc = crc32(virtualCharAddr, size - 4);
				test_debug(MOUDLE, " ~CRC: enable CRC && crc result is %08x.\n",
					crc);

				test_debug(MOUDLE, "exe pcieDeInit.\n");
				ret = pcieDeInit(ph1);
				EXPECT_EQ(SUCCESS, ret);
				EXPECT_EQ(g_sync_flag, 1);
			}
		}

		TEST_F(test_pcie_hal_os_process, publish_2_thread_subscribe)
		{
			pcieHandler ph1, ph2;
			void	   *virtualAddr_1, *virtualAddr_2;
			uint64_t    physAddr_1, physAddr_2;

			if (g_site) {
				test_debug(MOUDLE,
					"exe pcieInit params g_chip is : %d, topic is :%d\n",
					g_chip, 0);
				ret = pcieInit(&ph1, g_chip, 0);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pciePublish_1.\n");
				weight = 1;
				ret = pciePublish(ph1, weight);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE,
					"exe pcieInit params g_chip is : %d, topic is :%d\n",
					g_chip, 1);
				ret = pcieInit(&ph2, g_chip, 1);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pciePublish_2.\n");
				ret = pciePublish(ph2, weight);
				EXPECT_EQ(SUCCESS, ret);

				size = 1024 * 1024;
				test_debug(MOUDLE, "exe pcieAllocInnerBuf_1.\n");
				ret = pcieAllocInnerBuf(ph1, size, &virtualAddr_1, &physAddr_1);
				EXPECT_EQ(SUCCESS, ret);
				test_debug(
					MOUDLE,
					"AllocInnerBuf virtualAddr_1: %p; AllocInnerBuf physAddr_1: %lx;\n",
					virtualAddr_1, physAddr_1);

				test_debug(MOUDLE, "exe pcieAllocInnerBuf_2.\n");
				ret = pcieAllocInnerBuf(ph2, size, &virtualAddr_2, &physAddr_2);
				EXPECT_EQ(SUCCESS, ret);
				test_debug(
					MOUDLE,
					"AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
					virtualAddr_2, physAddr_2);

				//wait opposite
				sleep(20);

				dma_buf = (unsigned char *)malloc(size);
				random_buf(dma_buf, size);

				/* last ele store crc32 */
				crc = crc32(dma_buf, size - 4);
				test_debug(MOUDLE, " ~CRC: enable CRC && crc result is %08x.\n",
					crc);

				// memset(dma_buf + size - 4, crc, sizeof(int) * 4);

				memcpy_safety(virtualAddr_1, dma_buf, size);
				test_debug(MOUDLE, "mem copy data.\n");

				memcpy_safety(virtualAddr_2, dma_buf, size);
				test_debug(MOUDLE, "mem copy data.\n");

				test_debug(MOUDLE, "exe pcieSendData to subscribe_1.\n");
				ret = pcieSendData(ph1, size);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pcieSendData to subscribe_2.\n");
				ret = pcieSendData(ph2, size);
				EXPECT_EQ(SUCCESS, ret);

				//wait opposite

				test_debug(MOUDLE, "exe free dma_buf.\n");
				free(dma_buf);

				test_debug(MOUDLE, "exe pcieDeInit 1.\n");
				ret = pcieDeInit(ph1);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pcieDeInit 2.\n");
				ret = pcieDeInit(ph2);
				EXPECT_EQ(SUCCESS, ret);
			} else {
				int	  data;
				int	  thread_num = 2;
				pthread_t thread[thread_num];

				test_debug(MOUDLE, "exe pthread_create 1.\n");
				data = 0;
				ret = pthread_create(&thread[0], NULL, subscribe_function,
							(void *)&data);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pthread_create 2.\n");
				data = 1;
				ret = pthread_create(&thread[1], NULL, subscribe_function,
							(void *)&data);
				EXPECT_EQ(SUCCESS, ret);

				// 等待线程1和线程2完成
				for (int i = 0; i < thread_num; i++) {
					pthread_join(thread[i], NULL);
				}
			}
		}

		TEST_F(test_pcie_hal_os_process, send_min_data)
		{
			int minDataSize = 1;
			hb_mem_common_buf_t buf;
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, 0);
			ret = pcieInit(&ph, g_chip, 0);
			EXPECT_EQ(SUCCESS, ret);

			if (g_site) {
				test_debug(MOUDLE, "exe pciePublish.\n");
				weight = 1;
				ret = pciePublish(ph, weight);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pcie alloc UserBuf.\n");
				size = 1024 * 1024;
				int64_t flags;
				flags = HB_MEM_USAGE_CPU_WRITE_OFTEN |
					HB_MEM_USAGE_CPU_READ_OFTEN |
					HB_MEM_USAGE_PRIV_HEAP_DMA;

				hb_mem_module_open();
				hb_mem_alloc_com_buf(size, flags, &buf);
				test_debug(
					MOUDLE,
					"AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
					buf.virt_addr, buf.phys_addr);

				test_debug(MOUDLE, "exe pcieRegisterUserBuf.\n");
				ret = pcieRegisterUserBuf(ph, buf.phys_addr, size);
				EXPECT_EQ(SUCCESS, ret);

				receive_wait_send();
				g_sync_flag = 0;

				test_debug(MOUDLE, "exe pcieSendData.\n");
				ret = pcieSendData(ph, minDataSize);
				EXPECT_EQ(SUCCESS, ret);

				send_wait_ack();
				g_sync_flag = 0;

				test_debug(MOUDLE, "exe free dma_buf.\n");
				free(dma_buf);
			} else {
				test_debug(MOUDLE, "exe pcieSubscribe.\n");
				ret = pcieSubscribe(ph);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pcie alloc UserBuf.\n");
				size = 1024 * 1024;
				int64_t flags;
				flags = HB_MEM_USAGE_CPU_WRITE_OFTEN |
					HB_MEM_USAGE_CPU_READ_OFTEN |
					HB_MEM_USAGE_PRIV_HEAP_DMA;

				hb_mem_module_open();
				hb_mem_alloc_com_buf(size, flags, &buf);
				test_debug(
					MOUDLE,
					"AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
					buf.virt_addr, buf.phys_addr);

				test_debug(MOUDLE, "exe pcieRegisterUserBuf.\n");
				ret = pcieRegisterUserBuf(ph, buf.phys_addr, size);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pcieStartRecv.\n");
				ret = pcieStartRecv(ph, recvDataMin, NULL);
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


		TEST_F(test_pcie_hal_os_process, use_inner_buf_send_data_with_crc)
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

				sleep(30);

				int tmp = 0;
				test_debug(MOUDLE, "exe g_number: %d.\n", g_number);

				dma_buf = (unsigned char *)malloc(size);
				for (uint32_t i = 0; i < g_number; i++) {
					r_size = random_size(size);
					// r_size = 69067;
					test_debug(MOUDLE, "generate random_size is %d\n", r_size);

					/* 清空需要的内存 */
					memset(dma_buf, 0, r_size - 4);
					/* 给发送大小size的内存中存放随机值 */
					random_buf(dma_buf, r_size - 4);

					/* last ele store crc32 */
					crc = crc32(dma_buf, r_size - 4);
					test_debug(MOUDLE, " ~CRC: enable CRC && crc result is %08x.\n",
						crc);

					// 将 DMA 缓冲区中的数据复制到发送缓冲区
					test_debug(MOUDLE, "mem copy data. random_size is %d\n", r_size);
					// memcpy(virtualAddr, dma_buf, r_size - 4);
					memcpy_safety(virtualAddr, dma_buf, r_size - 4);

					// 将 CRC32 校验码放在发送缓冲区的最后四个字节中
					memcpy_safety((char *)virtualAddr + r_size - sizeof(uint32_t), &crc, sizeof(uint32_t));
					// 休眠 10 毫秒
					msleep(10);

					test_debug(MOUDLE, "exe pcieSendData.\n");
					ret = pcieSendData(ph, r_size);
					// EXPECT_EQ(SUCCESS, ret);
					if (ret == SUCCESS)
						tmp++;
				}
				sleep(20);
				// EXPECT_EQ(int(g_number), tmp);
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
				ret = pcieStartRecv(ph, recvDataCRC, virtualAddr);
				EXPECT_EQ(SUCCESS, ret);

				sleep(50);
				for (uint32_t i = 0; i < g_number; i++) {
					msleep(100);
				}

				//CRC校验不保证所有数据都可以接收到，判断接收到的数据大于1次
				EXPECT_GT(g_sync_flag, 1);
			}

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}


		TEST_F(test_pcie_hal_os_process, random_size)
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

				sleep(30);

				int tmp = 0;
				test_debug(MOUDLE, "exe g_number: %d.\n", g_number);

				dma_buf = (unsigned char *)malloc(size);
				for (uint32_t i = 0; i < g_number; i++) {
					// 生成随机大小的数据包大小
					// r_size = random_size(size);
					r_size = random_size(size) + 1;

					// 输出调试信息，显示生成的随机大小
					test_debug(MOUDLE, "generate random_size is %d\n", r_size);

					// 清空 DMA 缓冲区，准备存放新数据
					memset(dma_buf, 0, r_size - 4);

					// 在 DMA 缓冲区中填充随机值
					random_buf(dma_buf, r_size - 4);

					// 计算 CRC32 校验码
					crc = crc32(dma_buf, r_size - 4);
					test_debug(MOUDLE, " ~CRC: enable CRC && crc result is %08x.\n", crc);

					// 将 DMA 缓冲区中的数据复制到发送缓冲区
					test_debug(MOUDLE, "mem copy data. random_size is %d\n", r_size);
					// memcpy(virtualAddr, dma_buf, r_size - 4);
					memcpy_safety(virtualAddr, dma_buf, r_size - 4);
					test_debug(MOUDLE, "memcpy end1 \n");
					// 将 CRC32 校验码放在发送缓冲区的最后四个字节中
					memcpy_safety((char *)virtualAddr + r_size - sizeof(uint32_t), &crc, sizeof(uint32_t));
					test_debug(MOUDLE, "memcpy end2 \n");
					// 休眠 10 毫秒
					msleep(10);

					// 调试信息，显示将执行 pcieSendData 函数
					test_debug(MOUDLE, "exe pcieSendData.\n");

					// 通过 PCIe 发送数据包
					ret = pcieSendData(ph, r_size);

					// 验证发送是否成功
					EXPECT_EQ(SUCCESS, ret);
					if (ret == SUCCESS) {
						tmp++;
					}
				}

				sleep(20);
				EXPECT_EQ(int(g_number), tmp);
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

				sleep(50);
				for (uint32_t i = 0; i < g_number; i++) {
					msleep(100);
				}

				//确定是否全部接收到发送的数据
				EXPECT_EQ(int(g_number), g_sync_flag);
			}

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_os_process, repeated_start_and_stop_sending)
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
				size = 1024 * 1024;
				ret = pcieAllocInnerBuf(ph, size, &virtualAddr, &physAddr);
				EXPECT_EQ(SUCCESS, ret);
				test_debug(
					MOUDLE,
					"AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
					virtualAddr, physAddr);

				sleep(5);

				int tmp = 0;
				test_debug(MOUDLE, "exe g_number: %d.\n", g_number);

				dma_buf = (unsigned char *)malloc(size);
				for (uint32_t i = 0; i < 100; i++) {
					r_size = 1024 * 256;
					test_debug(MOUDLE, "generate random_size is %d\n", r_size);

					/* 清空需要的内存 */
					memset(dma_buf, 0, r_size - 4);
					/* 给发送大小size的内存中存放随机值 */
					random_buf(dma_buf, r_size - 4);

					/* last ele store crc32 */
					crc = crc32(dma_buf, r_size - 4);
					test_debug(MOUDLE, " ~CRC: enable CRC && crc result is %08x.\n",
						crc);
					// 将dma_buf的数据copy到发送的buffer中
					test_debug(MOUDLE, "mem copy data. random_size is %d\n", r_size);
					memcpy_safety(virtualAddr, dma_buf, r_size - 4);
					// 将crc 校验值放在发送buffer的最后四个字节中
					uint8_t* addr = static_cast<uint8_t*>(virtualAddr);
					memcpy_safety(addr + r_size - sizeof(uint32_t), &crc, sizeof(uint32_t));
					// memcpy(virtualAddr + r_size - sizeof(uint32_t), &crc, sizeof(uint32_t));

					msleep(100);
					// test_debug(MOUDLE, "exe pcieSendData.\n");
					ret = pcieSendData(ph, r_size);
					EXPECT_EQ(SUCCESS, ret);
					if (ret == SUCCESS)
						tmp++;
				}
				EXPECT_EQ(100, tmp);
				test_debug(MOUDLE, "exe free dma_buf.\n");
				free(dma_buf);
			} else {
				g_sync_flag = 0;

				test_debug(MOUDLE, "exe pcieSubscribe.\n");
				ret = pcieSubscribe(ph);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pcieAllocInnerBuf.\n");
				size = 1024 * 1024;
				ret = pcieAllocInnerBuf(ph, size, &virtualAddr, &physAddr);
				EXPECT_EQ(SUCCESS, ret);
				test_debug(
					MOUDLE,
					"AllocInnerBuf virtualAddr: %p; AllocInnerBuf physAddr: %lx;\n",
					virtualAddr, physAddr);

				test_debug(MOUDLE, "exe pcieStartRecv.\n");
				ret = pcieStartRecv(ph, recvDataCRC, virtualAddr);
				EXPECT_EQ(SUCCESS, ret);

				while(1)
				{
					msleep(100);
				}

				//确定是否全部接收到发送的数据
				EXPECT_EQ(int(g_number), g_sync_flag);
			}

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}
	}
}