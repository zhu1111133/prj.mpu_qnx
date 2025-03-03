#include <iostream>
#include <gtest/gtest.h>
#include <hb_bpu.h>
#include <cstring>
#include <hb_bpu_mem.h>
#include "hb_mem_mgr.h"
#include "hb_mem_err.h"
#include <pthread.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <hbmem.h>

hb_bpu_core_t m_core;
hb_bpu_choose_t m_method;
hb_mem_common_buf_t m_buf;
hb_bpu_task_t m_task;
uint64_t m_time;
uint32_t m_group = 1;
uint32_t m_prop = 30;
uint64_t m_version;
uint32_t m_prio = 0;
hb_bpu_map_t m_map;
uint32_t m_coreindex = 0;
hb_task_type_t m_type = TASK_TYPE_TRIG_TASK;
hb_mem_common_buf_t g_com_buf;
int32_t fd = 0;
uint32_t mode = 0;

class BPU_API_TEST :public testing::Test {
    public:
        static void SetUpTestCase()
        {   
            EXPECT_EQ(hb_bpu_core_open(&m_core, 0x1, CHOOSE_BY_CAP), BPU_OK);
        }
        static void TearDownTestCase()
        {
            EXPECT_EQ(hb_bpu_core_close(m_core), BPU_OK);
        }
};

static unsigned char hbrt_task_flat_data[] = {
    0x58, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x08, 0x00, 0x0c, 0x00, 0x04, 0x00, 0x08, 0x00, 0x08, 0x00, 0x00, 0x00, 0x30, 0x00, 0x00, 0x00,
    0x0c, 0x00, 0x00, 0x00, 0x08, 0x00, 0x18, 0x00, 0x04, 0x00, 0x0c, 0x00, 0x08, 0x00, 0x00, 0x00,
    0x18, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x58, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x14, 0x00, 0x04, 0x00, 0x0c, 0x00, 0x08, 0x00, 0x00, 0x00,
    0x58, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x0c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x08, 0x00, 0x04, 0x00, 0x06, 0x00, 0x00, 0x00,
    0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x6c, 0x01, 0x00, 0x00, 0x08, 0x01, 0x00, 0x00,
    0xac, 0x00, 0x00, 0x00, 0x58, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0xb4, 0xfe, 0xff, 0xff,
    0x00, 0x00, 0x00, 0x06, 0x18, 0x00, 0x00, 0x00, 0x04, 0xfa, 0xde, 0xbc, 0xfa, 0xde, 0xbc, 0x0a,
    0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
    0x1c, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x08, 0xff, 0xff, 0xff, 0x04, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 0xff, 0xff, 0xff,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0xff, 0xff, 0xff,
    0x00, 0x00, 0x00, 0x06, 0x18, 0x00, 0x00, 0x00, 0x03, 0xfa, 0xde, 0xbc, 0xfa, 0xde, 0xbc, 0x0a,
    0x80, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
    0x1c, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x58, 0xff, 0xff, 0xff, 0x04, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xb0, 0xff, 0xff, 0xff,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x54, 0xff, 0xff, 0xff,
    0x00, 0x00, 0x00, 0x06, 0x18, 0x00, 0x00, 0x00, 0x02, 0xfa, 0xde, 0xbc, 0xfa, 0xde, 0xbc, 0x0a,
    0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
    0x24, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0xa8, 0xff, 0xff, 0xff, 0x04, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x10, 0x00,
    0x00, 0x00, 0x04, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0xac, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x06, 0x18, 0x00, 0x00, 0x00,
    0x01, 0xfa, 0xde, 0xbc, 0xfa, 0xde, 0xbc, 0x0a, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x24, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00,
    0x08, 0x00, 0x14, 0x00, 0x04, 0x00, 0x08, 0x00, 0x08, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0xff, 0xff, 0xff,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x20, 0x00, 0x0c, 0x00, 0x14, 0x00,
    0x07, 0x00, 0x08, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x18, 0x00, 0x00, 0x00,
    0x00, 0xfa, 0xde, 0xbc, 0xfa, 0xde, 0xbc, 0x0a, 0xf0, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x08, 0x00, 0x0c, 0x00,
    0x00, 0x00, 0x04, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x0c, 0x00, 0x00, 0x00, 0x08, 0x00, 0x0c, 0x00, 0x07, 0x00, 0x08, 0x00, 0x08, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x01, 0x04, 0x00, 0x00, 0x00, 0xd6, 0xfe, 0xff, 0xff, 0x04, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x10, 0x00, 0x08, 0x00,
    0x07, 0x00, 0x0c, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x08, 0x00, 0x00, 0x00,
    0x14, 0x01, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0xec, 0x00, 0x00, 0x00, 0xc0, 0x00, 0x00, 0x00,
    0x98, 0x00, 0x00, 0x00, 0x74, 0x00, 0x00, 0x00, 0x58, 0x00, 0x00, 0x00, 0x34, 0x00, 0x00, 0x00,
    0x1c, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0xc2, 0xff, 0xff, 0xff, 0x00, 0x01, 0x09, 0x00,
    0x04, 0x00, 0x00, 0x00, 0x32, 0xff, 0xff, 0xff, 0x04, 0x00, 0x00, 0x00, 0xd6, 0xff, 0xff, 0xff,
    0x00, 0x01, 0x08, 0x00, 0x04, 0x00, 0x00, 0x00, 0x46, 0xff, 0xff, 0xff, 0x03, 0x00, 0x00, 0x00,
    0xea, 0xff, 0xff, 0xff, 0x00, 0x02, 0x07, 0x00, 0x08, 0x00, 0x00, 0x00, 0x04, 0x00, 0x06, 0x00,
    0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x0c, 0x00, 0x06, 0x00, 0x05, 0x00, 0x08, 0x00,
    0x0a, 0x00, 0x00, 0x00, 0x00, 0x02, 0x06, 0x00, 0x04, 0x00, 0x00, 0x00, 0xe6, 0xff, 0xff, 0xff,
    0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x9e, 0xff, 0xff, 0xff, 0x00, 0x02, 0x05, 0x00,
    0x0c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x0c, 0x00, 0x04, 0x00, 0x06, 0x00, 0x00, 0x00,
    0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xbe, 0xff, 0xff, 0xff, 0x00, 0x02, 0x04, 0x00,
    0x0c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x10, 0x00, 0x04, 0x00, 0x06, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xe2, 0xff, 0xff, 0xff,
    0x00, 0x01, 0x03, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x0a, 0x00, 0x04, 0x00,
    0x06, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x0e, 0x00, 0x06, 0x00,
    0x05, 0x00, 0x08, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x01, 0x02, 0x00, 0x0c, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x06, 0x00, 0x08, 0x00, 0x04, 0x00, 0x06, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x04, 0x00, 0x04, 0x00, 0x04, 0x00, 0x00, 0x00
};

static unsigned char text_acu_hbinst[] = 
{
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc
};
static unsigned int text_acu_hbinst_len = 160;


/* tmp hbrt task struct for debug */
typedef struct hbrt_task {
    char data[0x378];
} hbrt_task_t;


typedef struct hbrt_task_record {
    uint64_t inst_addr;
    uint64_t param_addr;
    uint64_t input_addr;
    uint64_t output_addr;
} hbrt_task_record_t;

static hbrt_task_record_t g_task_record;


static int32_t create_test_task(hbrt_task_t *task)
{
	bpu_addr_t  acu_inst_addr, param_addr;
	bpu_addr_t  input_addr, output_addr;
	uint32_t fake_addr_size = 0x2000;
	void *buffer;
	int32_t i;
	uint8_t type;

	memcpy(task, hbrt_task_flat_data, sizeof(hbrt_task_flat_data));
	buffer = (void *)task;

	acu_inst_addr = hb_bpu_mem_alloc(text_acu_hbinst_len, BPU_NON_CACHEABLE);
	if (!acu_inst_addr) {
		printf("Create virtual fc inst mem failed\n");
		return -1;
	}

	param_addr = hb_bpu_mem_alloc(fake_addr_size, BPU_NON_CACHEABLE);
	input_addr = hb_bpu_mem_alloc(fake_addr_size, BPU_NON_CACHEABLE);
	output_addr = hb_bpu_mem_alloc(fake_addr_size, BPU_NON_CACHEABLE);

	memcpy(reinterpret_cast<uint64_t*>(acu_inst_addr), text_acu_hbinst, text_acu_hbinst_len); 

	for (i = 0; i < static_cast<int>(sizeof(hbrt_task_flat_data)); i++) {
		uint8_t* tmp_buffer = static_cast<uint8_t*>(buffer) + i;
		if (((*(uint64_t *)tmp_buffer) & 0xFFFFFFFFFFFFFF00) == 0xABCDEFABCDEFA00) {
			type = (*(uint64_t *)tmp_buffer & 0xFF);
			if (type == 0) {
				*(uint64_t *)tmp_buffer = acu_inst_addr;
				*(uint64_t *)(tmp_buffer + 8) = text_acu_hbinst_len;
				g_task_record.inst_addr = acu_inst_addr;
			}
			if (type == 1) {
				*(uint64_t *)tmp_buffer = param_addr;
				*(uint64_t *)(tmp_buffer + 8) = fake_addr_size;
				g_task_record.param_addr = param_addr;
			}
			if (type == 2) {
				*(uint64_t *)tmp_buffer = input_addr;
				*(uint64_t *)(tmp_buffer + 8) = fake_addr_size;
				g_task_record.input_addr = input_addr;
			}
			if (type == 3) {
				*(uint64_t *)tmp_buffer = output_addr;
				*(uint64_t *)(tmp_buffer + 8) = fake_addr_size;
				g_task_record.output_addr = output_addr;
			}
            if (type == 4) {
				*(uint64_t *)tmp_buffer = output_addr;
				*(uint64_t *)(tmp_buffer + 8) = fake_addr_size;
				g_task_record.output_addr = output_addr;
			}
		}
	}

	return 1;
}

static int32_t discard_test_task(hbrt_task_t *task)
{

	if (g_task_record.inst_addr != 0) {
		hb_bpu_mem_free(g_task_record.inst_addr);
		g_task_record.inst_addr = 0;
	}

	if (g_task_record.param_addr != 0) {
		hb_bpu_mem_free(g_task_record.param_addr);
		g_task_record.param_addr = 0;
	}

	if (g_task_record.input_addr != 0) {
		hb_bpu_mem_free(g_task_record.input_addr);
		g_task_record.input_addr = 0;
	}

	if (g_task_record.output_addr != 0) {
		hb_bpu_mem_free(g_task_record.output_addr);
		g_task_record.output_addr = 0;
	}

	return 0;
}

hbrt_task_t bpu_fc;

void snake_allocbufCommonSteps(hb_mem_common_buf_t g_com_buf){
    EXPECT_EQ(hb_mem_module_open(), 0);
    EXPECT_EQ(hb_mem_alloc_com_buf(0x30, 0x00000001U|0x00000010U,&g_com_buf), 0);
}

void snake_freebufCommonSteps(hb_mem_common_buf_t g_com_buf) {
    EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
    EXPECT_EQ(hb_mem_module_close(), 0);
}

 //./bpu_core_test --gtest_filter=BPU_API_TEST.hb_bpu_mem_unregister_loop_test ps
TEST_F(BPU_API_TEST, hb_bpu_mem_unregister_loop_test){
    uint32_t size; 
    uint32_t m_flag = 0;
    bpu_addr_t tmp_addr = 0;
    bpu_addr_t addr;
    bpu_addr_t phy_addr;
    size = 0x10;    
    for(uint32_t m_i = 0; m_i < 1000; m_i++) {
        addr = hb_bpu_mem_alloc(size, m_flag);
        EXPECT_NE(addr, static_cast<bpu_addr_t>(0));
        phy_addr = hb_bpu_mem_phyaddr(addr);
        EXPECT_NE(phy_addr, static_cast<bpu_addr_t>(0));
        tmp_addr = hb_bpu_mem_register((void *)phy_addr, size);
        EXPECT_NE(tmp_addr, static_cast<bpu_addr_t>(0));
        hb_bpu_mem_unregister(tmp_addr);
        hb_bpu_mem_free(addr);    
    }    
}

// ./bpu_core_test --gtest_filter=BPU_API_TEST.hb_bpu_mem_alloc_multiple_test   ps
TEST_F(BPU_API_TEST, hb_bpu_mem_alloc_multiple_test){
    uint32_t m_size = 1024 * 1024;
    uint32_t m_flag = 0;
    bpu_addr_t m_tmp_addrone =hb_bpu_mem_alloc(m_size, m_flag);
    EXPECT_NE(m_tmp_addrone, static_cast<bpu_addr_t>(0));
    bpu_addr_t m_tmp_addrtwo =hb_bpu_mem_alloc(m_size, m_flag);
    EXPECT_NE(m_tmp_addrtwo, static_cast<bpu_addr_t>(0));
    const char* data = "Hello, World!";
    size_t data_size = strlen(data) + 1;
    memcpy(reinterpret_cast<void*>(m_tmp_addrone), data, data_size);
    memcpy(reinterpret_cast<void*>(m_tmp_addrtwo), reinterpret_cast<void*>(m_tmp_addrone), m_size);
    int result = std::memcmp(reinterpret_cast<const void*>(m_tmp_addrone), reinterpret_cast<const void*>(m_tmp_addrtwo), m_size);    
    EXPECT_EQ(result, 0);
    hb_bpu_mem_free(m_tmp_addrone);
    hb_bpu_mem_free(m_tmp_addrtwo);  
}

// // ./bpu_core_test --gtest_filter=BPU_API_TEST.hb_bpu_cpumem_alloc_multiple_test  ps
TEST_F(BPU_API_TEST, hb_bpu_cpumem_alloc_multiple_test){
    uint32_t m_size = 1024 * 1024;
    uint32_t m_flag = 0;
    bpu_addr_t m_tmp_addrone = hb_bpu_cpumem_alloc(m_size, m_flag);
    EXPECT_NE(m_tmp_addrone, static_cast<bpu_addr_t>(0));
    bpu_addr_t m_tmp_addrtwo = hb_bpu_cpumem_alloc(m_size, m_flag);
    EXPECT_NE(m_tmp_addrtwo, static_cast<bpu_addr_t>(0));
    const char* data = "Hello, World!";
    size_t data_size = strlen(data) + 1;
    memcpy(reinterpret_cast<void*>(m_tmp_addrone), data, data_size);
    memcpy(reinterpret_cast<void*>(m_tmp_addrtwo), reinterpret_cast<void*>(m_tmp_addrone), m_size);
    int result = std::memcmp(reinterpret_cast<const void*>(m_tmp_addrone), reinterpret_cast<const void*>(m_tmp_addrtwo), m_size);
    EXPECT_EQ(result, 0);    
    hb_bpu_cpumem_free(m_tmp_addrone);
    hb_bpu_cpumem_free(m_tmp_addrtwo);
}

// // ./bpu_core_test --gtest_filter=BPU_API_TEST.bpu_cpumem_alloc_with_label_multiple_test  ps
TEST_F(BPU_API_TEST, bpu_cpumem_alloc_with_label_multiple_test){
    uint32_t m_size = 1024 * 1024;
    uint32_t m_flag = 0;
    bpu_addr_t m_tmp_addrone =hb_bpu_cpumem_alloc_with_label(m_size, m_flag, "t");
    EXPECT_NE(m_tmp_addrone, static_cast<bpu_addr_t>(0));
    bpu_addr_t m_tmp_addrtwo =hb_bpu_cpumem_alloc_with_label(m_size, m_flag, "tt");
    EXPECT_NE(m_tmp_addrtwo, static_cast<bpu_addr_t>(0));
    const char* data = "Hello, World!";
    size_t data_size = strlen(data) + 1;
    memcpy(reinterpret_cast<void*>(m_tmp_addrone), data, data_size);
    memcpy(reinterpret_cast<void*>(m_tmp_addrtwo), reinterpret_cast<void*>(m_tmp_addrone), m_size);
    int result = std::memcmp(reinterpret_cast<const void*>(m_tmp_addrone), reinterpret_cast<const void*>(m_tmp_addrtwo), m_size);
    EXPECT_EQ(result, 0);        
    hb_bpu_cpumem_free(m_tmp_addrone);
    hb_bpu_cpumem_free(m_tmp_addrtwo);
}
// // ./bpu_core_test --gtest_filter=BPU_API_TEST.bpu_cpumem_alloc_with_label_test  ps
TEST_F(BPU_API_TEST, bpu_cpumem_alloc_with_label_test){
    uint32_t m_size = 1024 * 1024;
    uint32_t m_flag = 0;
    bpu_addr_t m_tmp_addrone =hb_bpu_cpumem_alloc_with_label(m_size, m_flag, "t");
    EXPECT_NE(m_tmp_addrone, static_cast<bpu_addr_t>(0));
    bpu_addr_t m_tmp_addrtwo =hb_bpu_cpumem_alloc_with_label(m_size, m_flag, "t");
    EXPECT_NE(m_tmp_addrtwo, static_cast<bpu_addr_t>(0));
    const char* data = "Hello, World!";
    size_t data_size = strlen(data) + 1;
    memcpy(reinterpret_cast<void*>(m_tmp_addrone), data, data_size);
    memcpy(reinterpret_cast<void*>(m_tmp_addrtwo), reinterpret_cast<void*>(m_tmp_addrone), m_size);
    int result = std::memcmp(reinterpret_cast<const void*>(m_tmp_addrone), reinterpret_cast<const void*>(m_tmp_addrtwo), m_size); 
    EXPECT_EQ(result, 0);        
    hb_bpu_cpumem_free(m_tmp_addrone);
    hb_bpu_cpumem_free(m_tmp_addrtwo);
}

// // ./bpu_core_test --gtest_filter=BPU_API_TEST.hb_bpu_mem_alloc_multiple_labe_test  ps
TEST_F(BPU_API_TEST, hb_bpu_mem_alloc_multiple_labe_test){
    uint32_t m_size = 1024 * 1024;
    uint32_t m_flag = 0;
    bpu_addr_t m_tmp_addrone =hb_bpu_mem_alloc_with_label(m_size, m_flag,"t");
    EXPECT_NE(m_tmp_addrone, static_cast<bpu_addr_t>(0));
    bpu_addr_t m_tmp_addrtwo =hb_bpu_mem_alloc_with_label(m_size, m_flag,"tt");
    EXPECT_NE(m_tmp_addrtwo, static_cast<bpu_addr_t>(0));
    const char* data = "Hello, World!";
    size_t data_size = strlen(data) + 1;
    memcpy(reinterpret_cast<void*>(m_tmp_addrone), data, data_size);
    memcpy(reinterpret_cast<void*>(m_tmp_addrtwo), reinterpret_cast<void*>(m_tmp_addrone), m_size);
    int result = std::memcmp(reinterpret_cast<const void*>(m_tmp_addrone), reinterpret_cast<const void*>(m_tmp_addrtwo), m_size); 
    EXPECT_EQ(result, 0);
    hb_bpu_mem_free(m_tmp_addrone);
    hb_bpu_mem_free(m_tmp_addrtwo);  
}

// // ./bpu_core_test --gtest_filter=BPU_API_TEST.bpu_mem_alloc_with_label_max_test   ps
TEST_F(BPU_API_TEST, bpu_mem_alloc_with_label_max_test){
    uint32_t m_size = 1024 * 1024;
    uint32_t m_flag = 0;
    bpu_addr_t m_tmp_addrone =hb_bpu_mem_alloc_with_label(m_size, m_flag, "t");
    EXPECT_NE(m_tmp_addrone, static_cast<bpu_addr_t>(0));
    bpu_addr_t m_tmp_addrtwo =hb_bpu_mem_alloc_with_label(m_size, m_flag, "t");
    EXPECT_NE(m_tmp_addrtwo, static_cast<bpu_addr_t>(0));
    const char* data = "Hello, World!";
    size_t data_size = strlen(data) + 1;
    memcpy(reinterpret_cast<void*>(m_tmp_addrone), data, data_size);
    memcpy(reinterpret_cast<void*>(m_tmp_addrtwo), reinterpret_cast<void*>(m_tmp_addrone), m_size);
    int result = std::memcmp(reinterpret_cast<const void*>(m_tmp_addrone), reinterpret_cast<const void*>(m_tmp_addrtwo), m_size);  
    EXPECT_EQ(result, 0);    
    hb_bpu_mem_free(m_tmp_addrone);
}

// // ./bpu_core_test --gtest_filter=BPU_API_TEST.hb_bpu_memcpy_loop_test  ps
TEST_F(BPU_API_TEST, hb_bpu_memcpy_loop_test){
    uint32_t m_flag = 0;
    uint32_t m_direction = 1;
    uint32_t m_size = 1024 * 1024;
    for(uint32_t m_i = 0; m_i < 1000; m_i++){
    bpu_addr_t m_dst_addr = hb_bpu_mem_alloc(m_size, m_flag);
    bpu_addr_t m_src_addr = hb_bpu_cpumem_alloc(m_size, m_flag);
    memset((void*)m_dst_addr, 0xAA, m_size);
    EXPECT_EQ(hb_bpu_memcpy(m_dst_addr, m_src_addr, m_size, m_direction), 0);
    hb_bpu_mem_free(m_dst_addr);
    hb_bpu_cpumem_free(m_src_addr);        
    }
}

// // ./bpu_core_test --gtest_filter=BPU_API_TEST.hb_bpu_mem_cache_flush_multiple_invalid_test  ps
TEST_F(BPU_API_TEST, hb_bpu_mem_cache_flush_multiple_invalid_test){
    uint32_t m_size = 1024 * 1024;
    uint32_t m_flag = 1;
    bpu_addr_t m_dst_addr = hb_bpu_mem_alloc(m_size, m_flag);
    const char* data = "Hello, World!";
    size_t data_size = strlen(data) + 1;
    memcpy(reinterpret_cast<void*>(m_dst_addr), data, data_size);
    for(uint32_t m_i = 0; m_i < 10000; m_i++){
		hb_bpu_mem_cache_flush(m_dst_addr, m_size , BPU_MEM_CLEAN);
		hb_bpu_mem_cache_flush(m_dst_addr, m_size , BPU_MEM_INVALIDATE);     
    }
    hb_bpu_mem_free(m_dst_addr);   
}
// // ./bpu_core_test --gtest_filter=BPU_API_TEST.hb_bpu_version_test   ps
TEST_F(BPU_API_TEST, hb_bpu_version_test){ 
    uint32_t major, minor, patch;
    for(uint32_t m_i = 0; m_i < 10000; m_i++) {
    EXPECT_EQ(hb_bpu_version(&major, &minor, &patch), BPU_OK);  
    }
}

// // ./bpu_core_test --gtest_filter=BPU_API_TEST.snake_hb_bpu_core_type_wiederholen_test ps
TEST_F(BPU_API_TEST, snake_hb_bpu_core_type_wiederholen_test){
    for(uint32_t m_i = 0; m_i < 10000; m_i++) {   
        hb_bpu_core_type_t type = hb_bpu_core_type(m_coreindex, &m_version); 
        ASSERT_GE(type, 0);
    }
}
// // ./bpu_core_test --gtest_filter=BPU_API_TEST.snake_hb_bpu_core_open_cap_test ps
TEST_F(BPU_API_TEST, snake_hb_bpu_core_open_cap_test){
    uint32_t cap;
    for(uint32_t m_i = 0; m_i < 10000; m_i++) {
      EXPECT_EQ(hb_bpu_core_cap(m_coreindex, &cap), BPU_OK);
      EXPECT_GT(cap, static_cast<uint32_t>(0));
    }
} 
// // ./bpu_core_test --gtest_filter=BPU_API_TEST.snake_hb_bpu_core_open_test_load  ps
TEST_F(BPU_API_TEST,snake_hb_bpu_core_open_test_load){
    for(uint32_t m_i = 0; m_i < 1000; m_i++) {
        EXPECT_EQ(hb_bpu_core_est_load(m_coreindex,m_prio,&m_time), BPU_OK); 
    }
}


// // ./bpu_core_test --gtest_filter=BPU_API_TEST.snake_hb_bpu_core_task_est_load  ps
TEST_F(BPU_API_TEST,snake_hb_bpu_core_task_est_load){
for(uint32_t m_i = 0; m_i < 1000; m_i++) {
        EXPECT_EQ(create_test_task(&bpu_fc), 1);
        EXPECT_EQ(hb_bpu_task_alloc(&m_task, m_type), BPU_OK);
        EXPECT_EQ(hb_bpu_task_config(m_task,&bpu_fc,1), BPU_OK);
        EXPECT_EQ(hb_bpu_core_process(m_core, m_task), BPU_OK);
		EXPECT_EQ(hb_bpu_task_wait(m_task,-1), BPU_OK);
        EXPECT_EQ(hb_bpu_core_est_load(m_coreindex,m_prio,&m_time), BPU_OK);
		EXPECT_EQ(hb_bpu_task_free(m_task), BPU_OK);
        EXPECT_EQ(discard_test_task(&bpu_fc),0);
    }       
}

// ./bpu_core_test --gtest_filter=BPU_API_TEST.snake_hb_bpu_set_group_proportion_test ps
TEST_F(BPU_API_TEST,snake_hb_bpu_set_group_proportion_test){
    uint32_t m_prop  = 10;
    uint32_t m_group = 0;
    for(uint32_t  m_i = 0; m_i < 1000; m_i++) {
        EXPECT_EQ(create_test_task(&bpu_fc), 1);
        EXPECT_EQ(hb_bpu_task_alloc(&m_task, m_type), BPU_OK);
        EXPECT_EQ(hb_bpu_task_config(m_task,&bpu_fc,1), BPU_OK);
        EXPECT_EQ(hb_bpu_task_set_group(m_task,m_group), BPU_OK);
        EXPECT_EQ(hb_bpu_set_group_proportion(m_group, m_prop), BPU_OK);  
        EXPECT_EQ(hb_bpu_core_process(m_core, m_task), BPU_OK); 
        EXPECT_EQ(hb_bpu_task_wait(m_task,-1), BPU_OK);
        EXPECT_EQ(hb_bpu_task_free(m_task), BPU_OK);
		EXPECT_EQ(discard_test_task(&bpu_fc),0);
    }        
}

// ./bpu_core_test --gtest_filter=BPU_API_TEST.snake_hb_bpu_task_set_id_test ps
TEST_F(BPU_API_TEST,snake_hb_bpu_task_set_id_test){
    uint64_t id;
    int m_id = 1;
    for(uint32_t  m_i = 0; m_i < 1000; m_i++) {
        EXPECT_EQ(create_test_task(&bpu_fc), 1);
        EXPECT_EQ(hb_bpu_task_alloc(&m_task, m_type), BPU_OK); 
        EXPECT_EQ(hb_bpu_task_config(m_task,&bpu_fc,1), BPU_OK);
        EXPECT_EQ(hb_bpu_task_set_id(m_task,m_id), BPU_OK);
        EXPECT_EQ(hb_bpu_task_get_id(m_task,&id), BPU_OK);
        EXPECT_EQ(hb_bpu_task_free(m_task), BPU_OK);
		EXPECT_EQ(discard_test_task(&bpu_fc),0);
    }
}
// ./bpu_core_test --gtest_filter=BPU_API_TEST.snake_hb_bpu_task_set_get_group_test ps
TEST_F (BPU_API_TEST,snake_hb_bpu_task_set_get_group_test) {
    for(uint32_t  m_i = 0; m_i < 1000; m_i++) {
        EXPECT_EQ(create_test_task(&bpu_fc), 1);
        EXPECT_EQ(hb_bpu_task_alloc(&m_task, m_type), BPU_OK); 
        EXPECT_EQ(hb_bpu_task_config(m_task,&bpu_fc,1), BPU_OK);
        EXPECT_EQ(hb_bpu_task_set_group(m_task,m_group), BPU_OK);
        EXPECT_EQ(hb_bpu_set_group_proportion(m_group,m_prop), BPU_OK);  
        EXPECT_EQ(hb_bpu_core_process(m_core,m_task), BPU_OK);
		EXPECT_EQ(hb_bpu_task_wait(m_task,10000), BPU_OK);
        EXPECT_EQ(hb_bpu_task_free(m_task), BPU_OK);
        EXPECT_EQ(discard_test_task(&bpu_fc),0);
    } 
}

//./bpu_core_test --gtest_filter=BPU_API_TEST.snake_hb_bpu_task_unbind_test 
TEST_F(BPU_API_TEST,snake_hb_bpu_task_unbind_test) {
	hb_bpu_map_t tmp_map;
	hb_bpu_task_t task;
	hbmem_addr_t hb_mem_hander;
	uint64_t size;
    size = 0x1000;
    for(uint32_t  m_i = 0; m_i < 10000; m_i++) {
        hb_mem_hander = hbmem_alloc(size, MEM_CACHEABLE, "ummaptester");
        EXPECT_NE(hb_mem_hander, static_cast<hbmem_addr_t>(0));
        EXPECT_EQ(hb_bpu_map(&tmp_map, m_core, hb_mem_hander, size),BPU_OK);
        EXPECT_EQ(hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_CORE),BPU_OK);
        EXPECT_EQ(hb_bpu_task_bind(task, (void *)hb_mem_hander, size),BPU_OK);
        EXPECT_EQ(hb_bpu_task_unbind(task),BPU_OK);
        EXPECT_EQ(hb_bpu_unmap(tmp_map),BPU_OK);
        (void)hbmem_free(hb_mem_hander);
        EXPECT_EQ(hb_bpu_task_free(task), BPU_OK);
    }    
}

//./bpu_core_test --gtest_filter=BPU_API_TEST.snake_hb_bpu_task_unbind_config_test 

TEST_F(BPU_API_TEST,snake_hb_bpu_task_unbind_config_test) {
	hb_bpu_map_t tmp_map;
	hb_bpu_task_t task;
	hbmem_addr_t hb_mem_hander;
	uint64_t size;
    size = 0x1000;
    for(uint32_t  m_i = 0; m_i < 1000; m_i++) {
        hb_mem_hander = hbmem_alloc(size, MEM_CACHEABLE, "ummaptester");
        EXPECT_NE(hb_mem_hander, static_cast<hbmem_addr_t>(0));
        EXPECT_EQ(hb_bpu_map(&tmp_map, m_core, hb_mem_hander, size),BPU_OK);
        EXPECT_EQ(create_test_task(&bpu_fc), 1);
        EXPECT_EQ(hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_CORE),BPU_OK);
        EXPECT_EQ(hb_bpu_task_config(task,&bpu_fc,1), BPU_OK);
        EXPECT_EQ(hb_bpu_task_bind(task, (void *)hb_mem_hander, size),BPU_OK);
        EXPECT_EQ(hb_bpu_core_process(m_core,task), BPU_OK);
        EXPECT_EQ(hb_bpu_task_wait(m_task,-1), BPU_OK);
        EXPECT_EQ(hb_bpu_task_unbind(task),BPU_OK);
        EXPECT_EQ(hb_bpu_task_cancel(task), BPU_OK);
        EXPECT_EQ(hb_bpu_unmap(tmp_map),BPU_OK);
        (void)hbmem_free(hb_mem_hander);
        EXPECT_EQ(hb_bpu_task_free(task), BPU_OK);
    }    
}

// ./bpu_core_test --gtest_filter=BPU_API_TEST.snake_hb_bpu_task_cancel_loop_test  ps
TEST_F(BPU_API_TEST,snake_hb_bpu_task_cancel_loop_test){
    for(uint32_t  m_i = 0; m_i < 1000; m_i++) {
        EXPECT_EQ(create_test_task(&bpu_fc), 1);
        EXPECT_EQ(hb_bpu_task_alloc(&m_task, m_type), BPU_OK); 
        EXPECT_EQ(hb_bpu_task_config(m_task,&bpu_fc,1), BPU_OK);  
        EXPECT_EQ(hb_bpu_core_process(m_core,m_task), BPU_OK);
		EXPECT_EQ(hb_bpu_task_wait(m_task,10000), BPU_OK);
        EXPECT_EQ(hb_bpu_task_cancel(m_task), BPU_OK);
        EXPECT_EQ(hb_bpu_task_free(m_task), BPU_OK);
		EXPECT_EQ(discard_test_task(&bpu_fc),0);
    }
}

// ./bpu_core_test --gtest_filter=BPU_API_TEST.snake_hb_bpu_task_type_test ps
TEST_F(BPU_API_TEST,snake_hb_bpu_task_type_test){
    hb_task_type_t m_gettype;
    for(uint32_t  m_i = 0; m_i < 1000; m_i++) {
        EXPECT_EQ(create_test_task(&bpu_fc), 1);
        EXPECT_EQ(hb_bpu_task_alloc(&m_task, m_type), BPU_OK); 
        EXPECT_EQ(hb_bpu_task_config(m_task,&bpu_fc,1), BPU_OK);   
        EXPECT_EQ(hb_bpu_task_type(m_task, &m_gettype), BPU_OK);
        EXPECT_EQ(m_type, m_gettype);
        EXPECT_EQ(hb_bpu_core_process(m_core,m_task), BPU_OK);
		EXPECT_EQ(hb_bpu_task_wait(m_task,10000), BPU_OK);  
        EXPECT_EQ(hb_bpu_task_free(m_task), BPU_OK);
		EXPECT_EQ(discard_test_task(&bpu_fc),0);
    } 
}

// ./bpu_core_test --gtest_filter=BPU_API_TEST.snake_hb_bpu_map_mode_set_test  ps
TEST_F(BPU_API_TEST,snake_hb_bpu_map_mode_set_test){
    for(uint32_t m_i = 0; m_i < 10000; m_i++) {
        EXPECT_EQ(hb_mem_module_open(), 0);
        EXPECT_EQ(hb_mem_alloc_com_buf(42, 0x00000001U|0x00000010U,&g_com_buf), 0);
        EXPECT_EQ(hb_bpu_map(&m_map, m_core, reinterpret_cast<uint64_t>(g_com_buf.virt_addr), 42), BPU_OK);        
        EXPECT_EQ(hb_bpu_map_mode_set(m_map,m_coreindex,0x0001),BPU_OK);
        EXPECT_EQ(hb_bpu_map_mode_get(m_map,m_coreindex,&mode),BPU_OK);
        EXPECT_EQ(hb_bpu_unmap(m_map),BPU_OK);
        snake_freebufCommonSteps(g_com_buf);                      
    }
}

// ./bpu_core_test --gtest_filter=BPU_API_TEST.snake_hb_bpu_get_power_loop_test  ps
TEST_F(BPU_API_TEST,snake_hb_bpu_get_power_loop_test){
    uint32_t status;
    for(uint32_t m_i = 0; m_i < 1000; m_i++) {
        EXPECT_EQ(hb_bpu_set_power(m_coreindex, 1), BPU_OK);
        EXPECT_EQ(hb_bpu_get_power(m_coreindex, &status), BPU_OK);
        EXPECT_EQ(hb_bpu_set_power(m_coreindex, 0), BPU_OK);
        EXPECT_EQ(hb_bpu_get_power(m_coreindex, &status), BPU_OK);
    }
}

// ./bpu_core_test --gtest_filter=BPU_API_TEST.snake_hb_bpu_set_clk_loop_test pass 
TEST_F(BPU_API_TEST,snake_hb_bpu_set_clk_loop_test){
    uint64_t val = 1000000000 ;
    uint64_t value;
    EXPECT_EQ(hb_bpu_set_power(m_coreindex, 1), BPU_OK);
    for(uint32_t m_i = 0; m_i < 1000; m_i++) {
        EXPECT_EQ(hb_bpu_set_clk(m_coreindex, val), BPU_OK);
        EXPECT_EQ(hb_bpu_get_clk(m_coreindex,&value), BPU_OK); 
    } 
}


// ./bpu_core_test --gtest_filter=BPU_API_TEST.snake_hb_bpu_set_clk_lop_test    pass
TEST_F(BPU_API_TEST,snake_hb_bpu_set_clk_lop_test){
    int32_t level_num;
    EXPECT_EQ(hb_bpu_set_power(m_coreindex, 1), BPU_OK);
    for(uint32_t m_i = 0; m_i < 1000; m_i++) {
        EXPECT_EQ(hb_bpu_frq_level_num(m_coreindex,&level_num), BPU_OK);
    }
}

// ./bpu_core_test --gtest_filter=BPU_API_TEST.snake_hb_bpu_set_frq_clk_test   pass
TEST_F(BPU_API_TEST,snake_hb_bpu_set_frq_clk_test){
    int32_t level = 0;
    int32_t getLevel;
    int32_t level_num;
    // hb_bpu_core_num_test();
    EXPECT_EQ(hb_bpu_set_power(m_coreindex, 1), BPU_OK);
    for(uint32_t m_i = 0; m_i < 1000; m_i++) {
        EXPECT_EQ(hb_bpu_frq_level_num(m_coreindex,&level_num), BPU_OK);
        EXPECT_EQ(hb_bpu_set_frq_level(m_coreindex, level), BPU_OK);
        EXPECT_EQ(hb_bpu_get_frq_level(m_coreindex, &getLevel), BPU_OK);
    }
}

/**
 * Executes the main function of the program.
 *
 * @param argc the number of command-line arguments
 * @param argv an array of pointers to the command-line arguments
 *
 * @return the exit status of the program
 *
 * @throws None
 */
int main(int argc, char** argv){
        std::cout << "Running main() from gtest_main.cc\n";
        testing::InitGoogleTest(&argc, argv);
        ::testing::GTEST_FLAG(catch_exceptions) = false; 
        int ret = RUN_ALL_TESTS();
        return ret;
}