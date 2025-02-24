#include "test_parse.h"
#include "gtest/gtest.h"
#include "hb_mem_mgr.h"
#include "common_log.h"

namespace pcie
{
	namespace
	{
		pcieHandler	    ph;
		uint32_t	    size;
		int8_t		    ret, topic, weight;
		void		   *virtualAddr;
		uint64_t	    physAddr;
		hb_mem_common_buf_t buf;

		class test_pcie_hal_api_register : public ::testing::Test {
			public:
			// test_pcie_hal_api_register() {
			// }
			// ~test_pcie_hal_api_register() {
			// }
			void free_buffer(hb_mem_common_buf_t buf)
			{
				hb_mem_free_buf(buf.fd);
				hb_mem_module_close();
			}
		};

		TEST_F(test_pcie_hal_api_register, publish_alloc_register)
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

			size = 2 * 1024 * 1024;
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

		TEST_F(test_pcie_hal_api_register, subscribe_alloc_register)
		{
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieSubscribe.\n");
			ret = pcieSubscribe(ph);
			EXPECT_EQ(SUCCESS, ret);

			size = 2 * 1024 * 1024;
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

		TEST_F(test_pcie_hal_api_register, p2p_register_user_buf)
		{
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieSubscribe.\n");
			ret = pcieSubscribe(ph);
			EXPECT_EQ(SUCCESS, ret);

			size = MaxBufSize;
			int64_t flags;
			flags = HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN |
				HB_MEM_USAGE_PRIV_HEAP_DMA;

			hb_mem_module_open();
			hb_mem_alloc_com_buf(size, flags, &buf);
			test_debug(MOUDLE, "exe pcieRegisterUserBuf. physAddr is %lx\n",
				buf.phys_addr);

			ret = pcieRegisterUserBuf(ph, buf.phys_addr, size);
			EXPECT_EQ(ERR_FEATURE_NOT_SUPPORT, ret);

			test_debug(MOUDLE, "exe free_buffer.\n");
			free_buffer(buf);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_api_register, no_init)
		{
			size = 2 * 1024 * 1024;
			int64_t flags;
			flags = HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN |
				HB_MEM_USAGE_PRIV_HEAP_DMA;

			hb_mem_module_open();
			hb_mem_alloc_com_buf(size, flags, &buf);
			test_debug(MOUDLE, "exe pcieRegisterUserBuf. physAddr is %lx\n",
				buf.phys_addr);

			ret = pcieRegisterUserBuf(ph, buf.phys_addr, size);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);
		}

		TEST_F(test_pcie_hal_api_register, ph_is_null)
		{
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieSubscribe.\n");
			ret = pcieSubscribe(ph);
			EXPECT_EQ(SUCCESS, ret);

			size = MaxBufSize;
			int64_t flags;
			flags = HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN |
				HB_MEM_USAGE_PRIV_HEAP_DMA;

			hb_mem_module_open();
			hb_mem_alloc_com_buf(size, flags, &buf);
			test_debug(MOUDLE, "exe pcieRegisterUserBuf. physAddr is %lx\n",
				buf.phys_addr);

			ret = pcieRegisterUserBuf(NULL, buf.phys_addr, size);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);

			test_debug(MOUDLE, "exe free_buffer.\n");
			free_buffer(buf);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_api_register, physAddr_is_illegal)
		{
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieSubscribe.\n");
			ret = pcieSubscribe(ph);
			EXPECT_EQ(SUCCESS, ret);

			size = MaxBufSize;
			int64_t flags;
			flags = HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN |
				HB_MEM_USAGE_PRIV_HEAP_DMA;

			hb_mem_module_open();
			hb_mem_alloc_com_buf(size, flags, &buf);
			test_debug(MOUDLE, "exe pcieRegisterUserBuf. physAddr is %lx\n",
				buf.phys_addr);

			ret = pcieRegisterUserBuf(NULL, 0x00000001, size);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);

			test_debug(MOUDLE, "exe free_buffer.\n");
			free_buffer(buf);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}

		TEST_F(test_pcie_hal_api_register, size_is_zero)
		{
			topic = random_topic();
			test_debug(MOUDLE, "exe pcieInit params g_chip is : %d, topic is :%d\n",
				g_chip, topic);
			ret = pcieInit(&ph, g_chip, topic);
			EXPECT_EQ(SUCCESS, ret);

			test_debug(MOUDLE, "exe pcieSubscribe.\n");
			ret = pcieSubscribe(ph);
			EXPECT_EQ(SUCCESS, ret);

			size = MaxBufSize;
			int64_t flags;
			flags = HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN |
				HB_MEM_USAGE_PRIV_HEAP_DMA;

			hb_mem_module_open();
			hb_mem_alloc_com_buf(size, flags, &buf);
			test_debug(MOUDLE, "exe pcieRegisterUserBuf. physAddr is %lx\n",
				buf.phys_addr);

			size = 0;
			ret = pcieRegisterUserBuf(NULL, buf.phys_addr, size);
			EXPECT_EQ(ERR_PARAMETER_INVALID, ret);

			test_debug(MOUDLE, "exe free_buffer.\n");
			free_buffer(buf);

			test_debug(MOUDLE, "exe pcieDeInit.\n");
			ret = pcieDeInit(ph);
			EXPECT_EQ(SUCCESS, ret);
		}
	}
}