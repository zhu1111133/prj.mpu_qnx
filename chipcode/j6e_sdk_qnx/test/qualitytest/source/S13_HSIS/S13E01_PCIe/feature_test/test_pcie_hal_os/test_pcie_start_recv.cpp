#include "test_parse.h"
#include "test_pcie.h"
#include "gtest/gtest.h"

namespace pcie
{
	namespace
	{
		pcieHandler	    ph;
		int8_t		    ret, topic;
		int64_t		    data;
		uint8_t		    len;
		uint32_t	    size;
		void		   *virtualAddr;
		uint64_t	    physAddr;
		hb_mem_common_buf_t buf;

		class test_pcie_hal_os_start_recv : public ::testing::Test {
			// test_pcie_hal_os_start_recv() {
			// }
			// ~test_pcie_hal_os_start_recv() {
			// }
		};

		void recvData(pcieHandler ph, uint32_t size, void *privateData)
		{
			test_debug(MOUDLE, "have recv data.\n");
		}

		TEST_F(test_pcie_hal_os_start_recv, subscribe_register_user_buf_recv)
		{
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieSubscribe.\n");
			ret = pcieSubscribe(ph);
			EXPECT_EQ(SUCCESS, ret);

			len = 2;
			size = len * 1024 * 1024;
			test_debug(MOUDLE, "exe alloc_buffer.len is %dM\n", len);
			// alloc_buffer(len, buf);
			int64_t flags;
			flags = HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN |
				HB_MEM_USAGE_PRIV_HEAP_DMA;

			hb_mem_module_open();
			hb_mem_alloc_com_buf(size, flags, &buf);

			test_debug(MOUDLE, "exe pcieRegisterUserBuf. physAddr is %lx\n",
				buf.phys_addr);
			ret = pcieRegisterUserBuf(ph, buf.phys_addr, size);
			EXPECT_EQ(SUCCESS, ret);

			data = 1;
			test_debug(MOUDLE, "exe pcieStartRecv.\n");
			ret = pcieStartRecv(ph, recvData, &data);

			test_debug(MOUDLE, "exe free_buffer.\n");
			free_buffer(buf);
			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_os_start_recv, subscribe_inner_buf_recv)
		{
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieSubscribe.\n");
			ret = pcieSubscribe(ph);
			EXPECT_EQ(SUCCESS, ret);

			len = 2;
			size = len * 1024 * 1024;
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

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_os_start_recv, no_alloc_buffer_recv)
		{
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieSubscribe.\n");
			ret = pcieSubscribe(ph);
			EXPECT_EQ(SUCCESS, ret);

			data = 1;
			test_debug(MOUDLE, "exe pcieStartRecv.\n");
			ret = pcieStartRecv(ph, recvData, &data);
			EXPECT_EQ(ERR_BUFFER_NOT_AVAILABLE, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_os_start_recv, init_recv)
		{
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			data = 1;
			test_debug(MOUDLE, "exe pcieStartRecv.\n");
			ret = pcieStartRecv(ph, recvData, &data);
			EXPECT_EQ(ERR_OPERATION_INVALID, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_os_start_recv, deinit_recv)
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

			data = 1;
			test_debug(MOUDLE, "exe pcieStartRecv.\n");
			ret = pcieStartRecv(ph, recvData, &data);
			EXPECT_EQ(ERR_HANDLER_INVALID, ret);
		}
	}
}