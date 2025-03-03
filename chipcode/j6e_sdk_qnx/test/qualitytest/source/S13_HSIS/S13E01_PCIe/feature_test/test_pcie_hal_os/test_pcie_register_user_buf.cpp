#include "test_parse.h"
#include "test_pcie.h"
#include "gtest/gtest.h"


namespace pcie
{
	namespace
	{
		int8_t		    ret;
		uint8_t		    len;
		uint32_t	    size;
		pcieHandler	    ph;
		uint8_t		    weight, topic;
		hb_mem_common_buf_t buf;

		class test_pcie_hal_os_register : public ::testing::Test {
			// test_pcie_hal_os_init() {
			// }
			// ~test_pcie_hal_os_init() {
			// }
		};

		TEST_F(test_pcie_hal_os_register, publish_register_user_buf)
		{
			weight = 1;
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pciePublish. weight is %d\n", weight);
			ret = pciePublish(ph, weight);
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

			test_debug(MOUDLE, "exe free_buffer.\n");
			free_buffer(buf);
			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_os_register, subscribe_register_user_buf)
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

			size = len * 1024 * 1024;
			ret = pcieRegisterUserBuf(ph, buf.phys_addr, size);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe free_buffer.\n");
			free_buffer(buf);
			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_os_register, deinit_register_user_buf)
		{
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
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

			size = len * 1024 * 1024;
			ret = pcieRegisterUserBuf(ph, buf.phys_addr, size);
			EXPECT_EQ(ERR_HANDLER_INVALID, ret);

			test_debug(MOUDLE, "exe free_buffer.\n");
			free_buffer(buf);
		}

		TEST_F(test_pcie_hal_os_register, init_register_user_buf)
		{
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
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

			size = len * 1024 * 1024;
			ret = pcieRegisterUserBuf(ph, buf.phys_addr, size);
			EXPECT_EQ(ERR_OPERATION_INVALID, ret);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe free_buffer.\n");
			free_buffer(buf);
		}
	}
}