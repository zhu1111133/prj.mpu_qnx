#include "test_parse.h"
#include "hb_mem_mgr.h"
#include "gtest/gtest.h"
#include "common_log.h"

namespace pcie
{
	namespace
	{
		pcieHandler	    ph;
		int64_t		    data;
		uint32_t	    size;
		int8_t		    ret, topic, weight;
		void		   *virtualAddr;
		uint64_t	    physAddr;
		hb_mem_common_buf_t buf;

		class test_pcie_hal_api_sendData : public ::testing::Test {
			public:
			// test_pcie_hal_api_sendData() {
			// }
			// ~test_pcie_hal_api_sendData() {
			// }
			void free_buffer(hb_mem_common_buf_t buf)
			{
				hb_mem_free_buf(buf.fd);
				hb_mem_module_close();
			}
		};

		void recvData(pcieHandler ph, uint32_t size, void *privateData)
		{
			test_debug(MOUDLE, "have recv data.\n");
		}

		TEST_F(test_pcie_hal_api_sendData, normal_send)
		{
			topic = 0;
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			if (g_site) {
				sleep(20);

				weight = 1;
				test_debug(MOUDLE, "exe pciePublish.\n");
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
				EXPECT_EQ(SUCCESS, ret);
			} else {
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

				test_debug(MOUDLE, "exe pcieStartRecv.\n");
				ret = pcieStartRecv(ph, recvData, &data);
				EXPECT_EQ(SUCCESS, ret);

				sleep(50);
			}

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_api_sendData, no_init)
		{
			test_debug(MOUDLE, "exe pcieSendData.\n");
			ret = pcieSendData(ph, size);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);
		}

		TEST_F(test_pcie_hal_api_sendData, ph_is_null)
		{
			topic = 0;
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			weight = 1;
			test_debug(MOUDLE, "exe pciePublish.\n");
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
			ret = pcieSendData(NULL, size);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_api_sendData, size_is_zero)
		{
			topic = 0;
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			weight = 1;
			test_debug(MOUDLE, "exe pciePublish.\n");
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

			size = 0;
			test_debug(MOUDLE, "exe pcieSendData.\n");
			ret = pcieSendData(NULL, size);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_api_sendData, size_more_then_inner_buf)
		{
			topic = 0;
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			weight = 1;
			test_debug(MOUDLE, "exe pciePublish.\n");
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
			ret = pcieSendData(NULL, size + 1);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_api_sendData, user_buf_send)
		{
			topic = 0;
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			if (g_site) {
				sleep(20);

				weight = 1;
				test_debug(MOUDLE, "exe pciePublish.\n");
				ret = pciePublish(ph, weight);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pcieGetMaxInnerBufSize.\n");
				ret = pcieGetMaxInnerBufSize(ph, &size);
				EXPECT_EQ(SUCCESS, ret);

				int64_t flags;
				flags = HB_MEM_USAGE_CPU_WRITE_OFTEN |
					HB_MEM_USAGE_CPU_READ_OFTEN |
					HB_MEM_USAGE_PRIV_HEAP_DMA;

				hb_mem_module_open();
				hb_mem_alloc_com_buf(size, flags, &buf);
				test_debug(MOUDLE, "exe pcieRegisterUserBuf. physAddr is %lx\n",
					buf.phys_addr);

				ret = pcieRegisterUserBuf(ph, buf.phys_addr, size);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pcieSendData.\n");
				ret = pcieSendData(ph, size);
				EXPECT_EQ(SUCCESS, ret);
			} else {
				test_debug(MOUDLE, "exe pcieSubscribe.\n");
				ret = pcieSubscribe(ph);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pcieGetMaxInnerBufSize.\n");
				ret = pcieGetMaxInnerBufSize(ph, &size);
				EXPECT_EQ(SUCCESS, ret);

				int64_t flags;
				flags = HB_MEM_USAGE_CPU_WRITE_OFTEN |
					HB_MEM_USAGE_CPU_READ_OFTEN |
					HB_MEM_USAGE_PRIV_HEAP_DMA;

				hb_mem_module_open();
				hb_mem_alloc_com_buf(size, flags, &buf);
				test_debug(MOUDLE, "exe pcieRegisterUserBuf. physAddr is %lx\n",
					buf.phys_addr);

				ret = pcieRegisterUserBuf(ph, buf.phys_addr, size);
				EXPECT_EQ(SUCCESS, ret);

				test_debug(MOUDLE, "exe pcieStartRecv.\n");
				ret = pcieStartRecv(ph, recvData, &data);
				EXPECT_EQ(SUCCESS, ret);

				sleep(50);
			}
			test_debug(MOUDLE, "exe free_buffer.\n");
			free_buffer(buf);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}
	}
}