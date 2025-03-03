#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <pthread.h>
#include <hb_bpu.h>
#include <hb_bpu_mem.h>
#include <hb_bpu_debug.h>
#include <hb_mem_mgr.h>
#include <hbmem.h>
#include <hbdk3/hbdk_functioncall.h>
#include "test.h"

#define CORE_NAME_LEN	(20)
#define BUFF_SIZE		(1024)
#define TASK_NAME_SIZE	(30)
#define MAP_CNT_SIZE	(500)
#define SOC_J6

#ifdef SOC_J6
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

// load store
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
	void *tmp_buffer, *buffer;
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

	memcpy((uint64_t *)acu_inst_addr, text_acu_hbinst, text_acu_hbinst_len);
	for (i = 0; i < sizeof(hbrt_task_flat_data); i++) {
		tmp_buffer = buffer + i;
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

#endif

int32_t check_bpu_module_insmod(void)
{

	struct stat st;
	char buffer[BUFF_SIZE] = {0};

	snprintf(buffer, BUFF_SIZE, "/sys/devices/system/bpu/");

	// 检查设备节点是否存在
	if (access(buffer, F_OK) != -1) {
		printf("%s \n", buffer);
	} else {
		printf("Can't find  %s \n", buffer);
		return (-1);
	}

	return (0);
}


void task_callback(hb_bpu_task_t task, hb_task_status_t from_st, hb_task_status_t to_st, void *data)
{
	printf("########## %p ############\n", data);
}


int32_t bpu_core_num_test(void)
{
	int32_t core_num = 0;

	core_num = hb_bpu_core_num();

	if (core_num <= 0 || core_num > 3) {
		printf("BPU get core num test failed !\n");
		return (-1);
	}

	printf("BPU get core num test Pass core num is %d !\n", core_num);
	return (core_num);
}

//调用接口，获取当前系统BPU Core 支持的任务类型
int32_t bpu_core_type_test(hb_bpu_choose_t type)
{
	uint64_t version;
	hb_bpu_core_type_t core_type;
	int32_t i;
	int32_t core_num;
	int32_t ret;
	hb_bpu_core_t core;

	ret = hb_bpu_core_open(&core, 0x1, type);
	if (ret != 0) {
		printf("BPU open  valid core failed ,open failed core mask is %d\n ",0x1);
		return (-1);
	}

	core_num = hb_bpu_core_num();
	if (core_num <= 0 || core_num > 3) {
		printf("BPU get core num  failed !\n");
		hb_bpu_core_close(core);
		return (-1);
	}

	for(i = 0; i < core_num; i++ ) {
		core_type = hb_bpu_core_type(i, &version);

		if ((core_type > CORE_TYPE_ANY) || (core_type < CORE_TYPE_4PE)) {
			printf("BPU get core type failed !\n");
			hb_bpu_core_close(core);
			return (-1);
		}

		printf("BPU core%d type is %d ,version is %ld\n", i, core_type, version);
	}
	hb_bpu_core_close(core);
	return 0;
}


// 调用接口，对有效的bpu core进行打开关闭操作
int32_t bpu_open_close_valid_core_test(void)
{
	uint32_t temp;
	uint32_t i;
	uint32_t fd;
	int32_t ret;
	hb_bpu_core_t core;

	temp = hb_bpu_core_num();

	for(i = 0; i < temp; i++) {
		ret = hb_bpu_core_open(&core, i + 1, CHOOSE_BY_CAP);
		if (ret < 0) {
			printf("BPU open  valid core failed ,open failed core mask is %d\n ",0x1);
			return (-1);
		}

		ret = hb_bpu_core_close(core);
		if (ret < 0) {
			printf("BPU close valid core failed ,open failed core mask is %d\n ",0x1);
			return (-1);
		}
	}

	printf("BPU open close valid core test success \n");
	return  (0);
}

// 调用接口，对无效的bpu core进行打开关闭操作
int32_t bpu_open_invalid_core_test(uint32_t core_mask)
{
	uint32_t i;
	uint32_t fd;
	int32_t ret;
	hb_bpu_core_t core;

	ret = hb_bpu_core_open(&core, core_mask, CHOOSE_BY_CAP);
	if (ret < 0) {
		return (-1);
	} 

	ret = hb_bpu_core_close(core);
	if (ret < 0) {
		return (-1);
	}	

	printf("BPU open invailed core test successed \n");

	return (0);
}


int32_t bpu_close_invalid_core_test(uint32_t core_mask)
{
	uint32_t i;
	uint32_t fd;
	int32_t ret;
	hb_bpu_core_t core;

	ret = hb_bpu_core_open(&core, core_mask, CHOOSE_BY_CAP);
	if (ret < 0) {
		return (-1);
	}

	ret = hb_bpu_core_close(core);
	if (ret < 0) {
		return (-1);
	}

	printf("BPU close invailed core successed \n");

	return (0);
}

// 调用接口，从已打开的bpu core获取可设置任务的总容量, 
// bpu core初始open时获取的可用容量即为总容量
int32_t bpu_core_all_cap_test(uint32_t index, uint32_t *cap)
{
	int32_t ret;
	hb_bpu_core_t core;

	ret = hb_bpu_core_open(&core, (0x1 << index), CHOOSE_BY_CAP);
	if (ret < 0) {
		printf("BPU open  valid core failed \n ");
		return (-1);
	}

	ret = hb_bpu_core_cap(0x0, cap);
	if (ret != BPU_OK) {
		printf("BPU get cap failed \n");
		hb_bpu_core_close(core);
		return (-1);
	}

	printf("BPU set cap num is %d \n",*cap);

	ret = hb_bpu_core_close(core);
	if (ret < 0) {
		printf("BPU close valid core failed \n ");
		return (-1);
	}

	return *cap;
}


// 调用接口，测试用户设置的自定义task编号接口
int32_t bpu_core_set_task_user_id_test(uint64_t user_id)
{
	hb_bpu_core_t core;
	hb_bpu_task_t task;
	uint32_t ret;
	uint64_t temp = 0;

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_SYNC);
	if (ret != BPU_OK) {
		(void)hb_bpu_core_close(core);
		printf("Open bpu core failed\n");
		return (-1);
	}

	printf("BPU start set task id \n");
	ret = hb_bpu_task_set_id(task, user_id);
	if (ret != BPU_OK) {
		printf("BPU set task user id failed \n");
		goto err;
	}

	printf("BPU start get task id \n");
	ret = hb_bpu_task_get_id(task, &temp);
	if (ret != BPU_OK) {
		printf("BPU get task user id failed \n");
		goto err;
	}

	if (temp == user_id) {
		printf("BPU set task user id test successed  \n");
	} else {
		printf("BPU set task user id test failed set user_id is %ld get user_id is %ld \n",user_id, temp);
		goto err;
	}

	(void)hb_bpu_task_free(task);

	(void)hb_bpu_core_close(core);

	return (0);

err:
	(void)hb_bpu_task_free(task);
	(void)hb_bpu_core_close(core);
	return (-1);
}


int32_t bpu_core_set_same_task_user_id_test(uint64_t user_id)
{
	hb_bpu_core_t core;
	hb_bpu_task_t task;
	hb_bpu_core_t core1;
	hb_bpu_task_t task1;
	uint32_t ret;
	uint64_t temp = 0;

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_core_open(&core1, 0x1, 0);
	if (ret != BPU_OK) {
		(void)hb_bpu_core_close(core);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_SYNC);
	if (ret != BPU_OK) {
		(void)hb_bpu_core_close(core);
		(void)hb_bpu_core_close(core1);
		printf("alloc bpu task failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task1, TASK_TYPE_SYNC);
	if (ret != BPU_OK) {
		(void)hb_bpu_task_free(task);
		(void)hb_bpu_core_close(core);
		(void)hb_bpu_core_close(core1);
		printf("alloc bpu task1 failed\n");
		return (-1);
	}

	printf("BPU start set task id \n");
	ret = hb_bpu_task_set_id(task, user_id);
	if (ret != BPU_OK) {

		printf("BPU set task user id failed \n");
		goto err;
	}

	printf("BPU start get task id \n");
	ret = hb_bpu_task_get_id(task, &temp);
	if (ret != BPU_OK) {
		printf("BPU get task user id failed \n");
		goto err;
	}

	if (temp == user_id) {
		printf("BPU set task user id test successed  \n");
	} else {
		printf("BPU set task user id test failed set user_id is %ld get user_id is %ld \n",user_id, temp);
		goto err;
	}

	ret = hb_bpu_task_set_id(task1, user_id);
	if (ret != BPU_OK) {
		printf("BPU set task user id failed \n");
		goto err;
	}

	printf("BPU start get task id \n");
	ret = hb_bpu_task_get_id(task1, &temp);
	if (ret != BPU_OK) {
		printf("BPU get task user id failed \n");
		goto err;
	}

	if (temp == user_id) {
		printf("BPU set task user id test successed  \n");
	} else {
		printf("BPU set task user id test failed set user_id is %ld get user_id is %ld \n",user_id, temp);
		goto err;
	}

	(void)hb_bpu_task_free(task);
	(void)hb_bpu_task_free(task1);
	(void)hb_bpu_core_close(core);
	(void)hb_bpu_core_close(core1);
	return (0);
err:
	(void)hb_bpu_task_free(task);
	(void)hb_bpu_task_free(task1);
	(void)hb_bpu_core_close(core);
	(void)hb_bpu_core_close(core1);
	return (-1);
}

// 调用接口，测试task 绑定优先级接口
int32_t bpu_core_task_bind_prio_test(uint32_t prio)
{
	hb_bpu_core_t core;
	hb_bpu_task_t task;	
	uint32_t ret;

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_SYNC);
	if (ret != BPU_OK) {
		(void)hb_bpu_core_close(core);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_set_prio(task, prio);
	if (ret != BPU_OK) {
		printf("Open bpu set task prio test failed\n");
		(void)hb_bpu_task_free(task);
		(void)hb_bpu_core_close(core);
		return (-1);
	}

	(void)hb_bpu_task_free(task);
	(void)hb_bpu_core_close(core);

	printf("Bpu core task bind prio test successed \n");

	return (0);
}

// 调用接口，测试task 绑定任务组接口
int32_t bpu_core_task_bind_group_test(uint32_t group)
{
	hb_bpu_core_t core;
	hb_bpu_task_t task;	
	uint32_t ret;

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_SYNC);
	if (ret != BPU_OK) {
		(void)hb_bpu_core_close(core);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_set_group(task, group);
	if (ret != BPU_OK) {
		printf("Open bpu set task group test failed\n");
		(void)hb_bpu_task_free(task);
		(void)hb_bpu_core_close(core);
		return (-1);
	}

	(void)hb_bpu_task_free(task);
	(void)hb_bpu_core_close(core);

	return (0);
}

hb_bpu_err_t bpu_task_bind_config_test(void)
{
	hb_bpu_core_t core;
	hb_bpu_map_t tmp_map;
	hb_bpu_task_t task;
	uint64_t tmp_addr, addr;
	hbmem_addr_t hb_mem_hander;
	hbrt_task_t bpu_fc;
	hb_bpu_err_t ret;
	uint64_t size;

	size = 0x1000;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	hb_mem_hander = hbmem_alloc(size, MEM_CACHEABLE, "ummaptester");
	if (hb_mem_hander == 0) {
		printf(" hb mem alloc common buf error \r\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)hbmem_free(hb_mem_hander);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_map(&tmp_map, core, hb_mem_hander, size);
	if (ret != BPU_OK) {
		printf("bpu map  failed \r\n");
		hbmem_free(hb_mem_hander);
		(void)hb_bpu_core_close(core);
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_CORE);
	if (ret != BPU_OK) {
		(void)hb_bpu_unmap(tmp_map);
		(void)hbmem_free(hb_mem_hander);
		(void)hb_bpu_core_close(core);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_bind(task, (void *)hb_mem_hander, size);
	if (ret != BPU_OK) {
		(void)hb_bpu_unmap(tmp_map);
		(void)hbmem_free(hb_mem_hander);
		(void)hb_bpu_task_free(task);
		(void)hb_bpu_core_close(core);
		printf("bpu bind task failed\n");
		return (-1);
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		(void)hb_bpu_unmap(tmp_map);
		(void)hbmem_free(hb_mem_hander);
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_task_free(task);
		(void)hb_bpu_core_close(core);
		printf("Config BPU Task failed\n");
		return (-1);
	}

	ret = hb_bpu_task_unbind(task);
	if (ret != BPU_OK) {
		(void)hb_bpu_unmap(tmp_map);
		(void)hbmem_free(hb_mem_hander);
		(void)hb_bpu_task_free(task);
		(void)hb_bpu_core_close(core);
		(void)discard_test_task(&bpu_fc);
		printf("bpu bind task failed\n");
		return (-1);
	}

	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_unmap(tmp_map);
	(void)hbmem_free(hb_mem_hander);
	(void)hb_bpu_task_free(task);
	(void)hb_bpu_core_close(core);
	printf("bpu bind task successed \n");

	return (0);
}

hb_bpu_err_t bpu_task_config_bind_test(void)
{
	hb_bpu_core_t core;
	hb_bpu_map_t tmp_map;
	hb_bpu_task_t task;
	uint64_t tmp_addr, addr;
	hbmem_addr_t hb_mem_hander;
	hbrt_task_t bpu_fc;
	hb_bpu_err_t ret;
	uint64_t size;

	size = 0x1000;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	hb_mem_hander = hbmem_alloc(size, MEM_CACHEABLE, "ummaptester");
	if (hb_mem_hander == 0) {
		printf(" hb mem alloc common buf error \r\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)hbmem_free(hb_mem_hander);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_map(&tmp_map, core, hb_mem_hander, size);
	if (ret != BPU_OK) {
		printf("bpu map  failed \r\n");
		hbmem_free(hb_mem_hander);
		(void)hb_bpu_core_close(core);
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_CORE);
	if (ret != BPU_OK) {
		(void)hb_bpu_unmap(tmp_map);
		(void)hbmem_free(hb_mem_hander);
		(void)hb_bpu_core_close(core);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		(void)hb_bpu_unmap(tmp_map);
		(void)hbmem_free(hb_mem_hander);
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_task_free(task);
		(void)hb_bpu_core_close(core);
		printf("Config BPU Task failed\n");
		return (-1);
	}

	ret = hb_bpu_task_bind(task, (void *)hb_mem_hander, size);
	if (ret != BPU_OK) {
		(void)hb_bpu_unmap(tmp_map);
		(void)hbmem_free(hb_mem_hander);
		(void)hb_bpu_task_free(task);
		(void)hb_bpu_core_close(core);
		printf("bpu bind task failed\n");
		return (-1);
	}

	ret = hb_bpu_task_unbind(task);
	if (ret != BPU_OK) {
		(void)hb_bpu_unmap(tmp_map);
		(void)hbmem_free(hb_mem_hander);
		(void)hb_bpu_task_free(task);
		(void)hb_bpu_core_close(core);
		(void)discard_test_task(&bpu_fc);
		printf("bpu bind task failed\n");
		return (-1);
	}

	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_unmap(tmp_map);
	(void)hbmem_free(hb_mem_hander);
	(void)hb_bpu_task_free(task);
	(void)hb_bpu_core_close(core);
	printf("bpu bind task successed \n");

	return (0);
}

int32_t bpu_config_invailed_task_test(void)
{
	int32_t ret;
	hb_bpu_task_t task;
	hb_bpu_task_t task1;
	hbrt_task_t bpu_fc;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_TASK);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_config(task1, &bpu_fc, 1);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_task_free(task);
		printf("Config BPU Task failed\n");
		return (-1);
	}

	(void)hb_bpu_task_free(task);
	(void)discard_test_task(&bpu_fc);

	return (0);
}



int32_t bpu_config_multiple_task_test(void)
{
	int32_t ret;
	hb_bpu_task_t task;
	hb_bpu_task_t task1;
	hbrt_task_t bpu_fc;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_TASK);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_task_free(task);
		printf("Config BPU Task failed\n");
		return (-1);
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_task_free(task);
		printf("Config BPU Task failed\n");
		return (-1);
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_task_free(task);
		printf("Config BPU Task failed\n");
		return (-1);
	}

	(void)hb_bpu_task_free(task);
	(void)discard_test_task(&bpu_fc);

	return (0);
}


int32_t bpu_config_free_task_test(void)
{
	int32_t ret;
	hb_bpu_task_t task;
	hb_bpu_task_t task1;
	hbrt_task_t bpu_fc;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_TASK);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}
	(void)hb_bpu_task_free(task);

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Config BPU Task failed\n");
		return (-1);
	}

	printf("BPU task trig  test  success !\n");

	(void)discard_test_task(&bpu_fc);

	return (0);
}

int32_t bpu_task_set_id_test(uint64_t id)
{
	int32_t ret;
	hb_bpu_core_t core;
	hb_bpu_task_t task;
	hbrt_task_t bpu_fc;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_TASK);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_core_close(core);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_set_id(task, id);
	if (ret != BPU_OK) {
		printf("bpu task set id failed\n");
		goto err;
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task failed\n");
		goto err;
	}

	(void)hb_bpu_task_free(task);
	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);

	printf("bpu task set id successed \n");
	return (0);
err:
	(void)hb_bpu_task_free(task);
	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);

	return (-1);
}


int32_t bpu_task_set_same_id_test(uint64_t id)
{
	int32_t ret;
	hb_bpu_core_t core;
	hb_bpu_task_t task;
	hb_bpu_task_t task1;
	hb_bpu_task_t tmp_task;
	hbrt_task_t bpu_fc;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_TASK);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_core_close(core);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task1, TASK_TYPE_TRIG_TASK);
	if (ret != BPU_OK) {
		(void)hb_bpu_task_free(task);
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_core_close(core);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_set_id(task, id);
	if (ret != BPU_OK) {
		printf("bpu task set id failed\n");
		goto err;
	}

	ret = hb_bpu_task_set_id(task1, id);
	if (ret != BPU_OK) {
		printf("bpu task set id failed\n");
		goto err;
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task config failed\n");
		goto err;
	}

	ret = hb_bpu_task_config(task1, &bpu_fc, 1);
	if (ret != BPU_OK) {

		printf("Config BPU Task config failed\n");
		goto err;

	}

	ret = hb_bpu_core_process(core, task);
	if (ret != BPU_OK) {
		printf("BPU task process failed!\n");
		goto err;
	}

	ret = hb_bpu_core_process(core, task1);
	if (ret != BPU_OK) {
		printf("BPU task process failed!\n");
		goto err;
	}

	ret = hb_bpu_task_wait(task, 10000);
	if (ret != BPU_OK) {
		printf("BPU task process timeout!\n");
		goto err;
	}

	ret = hb_bpu_task_wait(task1, 10000);
	if (ret != BPU_OK) {
		printf("BPU task process timeout!\n");
		goto err;
	}

	(void)hb_bpu_task_free(task1);
	(void)hb_bpu_task_free(task);
	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);
	
	return (0);
err:
	(void)hb_bpu_task_free(task1);
	(void)hb_bpu_task_free(task);
	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);
	
	return (-1);
}

int32_t bpu_invailed_task_set_id_test(uint64_t id)
{
	int32_t ret;
	hb_bpu_core_t core;
	hb_bpu_task_t task;
	hbrt_task_t bpu_fc;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_TASK);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_core_close(core);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	(void)hb_bpu_task_free(task);

	ret = hb_bpu_task_set_id(task, id);
	if (ret != BPU_OK) {
		printf("bpu task set id failed\n");
		goto err;
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task failed\n");
		goto err;
	}

	(void)hb_bpu_task_free(task);
	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);
	return (0);

err:
	(void)hb_bpu_task_free(task);
	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);

	return (-1);
}


int32_t bpu_task_get_id_test(uint64_t id)
{
	int32_t ret;
	hb_bpu_core_t core;
	hb_bpu_task_t task;
	hbrt_task_t bpu_fc;
	uint64_t temp_id;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_TASK);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_core_close(core);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_set_id(task, id);
	if (ret != BPU_OK) {
		printf("bpu task set id failed\n");
		goto err;
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task failed\n");
		goto err;
	}

	ret = hb_bpu_task_get_id(task, &temp_id);
	if (ret != BPU_OK) {
		printf("bpu task get id failed\n");
		goto err;
	}

	if (temp_id != id){
		printf("set id is %ld , get id id %ld\n", id, temp_id);
		printf("bpu task get id failed\n");
		goto err;
	}

	(void)hb_bpu_task_free(task);
	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);
	
	return (0);

err:
	(void)hb_bpu_task_free(task);
	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);
	
	return (-1);
}


int32_t bpu_invailed_task_get_id_test(uint64_t id)
{
	int32_t ret;
	hb_bpu_core_t core;
	hb_bpu_task_t task;
	hbrt_task_t bpu_fc;
	uint64_t temp_id;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_TASK);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_core_close(core);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		(void)hb_bpu_task_free(task);
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_core_close(core);

		printf("Config BPU Task failed\n");
		return (-1);
	}

	ret = hb_bpu_task_set_id(task, id);
	if (ret != BPU_OK) {
		(void)hb_bpu_task_free(task);
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_core_close(core);
		printf("bpu task set id failed\n");
		return (-1);
	}

	(void)hb_bpu_task_free(task);

	ret = hb_bpu_task_get_id(task, &temp_id);
	if (ret != BPU_OK) {

		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_core_close(core);
		printf("bpu task get id failed\n");
		return (-1);
	}

	if (temp_id != id){
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_core_close(core);
		printf("set id is %ld , get id id %ld\n", id, temp_id);
		printf("bpu task get id failed\n");
		return (-1);
	}

	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);
	
	return (0);
}



int32_t hb_bpu_task_status_test(void)
{
	int32_t ret;
	hb_bpu_core_t core;
	hb_bpu_task_t task;
	hbrt_task_t bpu_fc;
	hb_task_status_t task_status;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_TASK);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_core_close(core);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task failed\n");
		goto err;
	}
	task_status = hb_bpu_task_status(task);
	if (task_status == TASK_UNKOWN) {
		printf("bpu get task status  failed \r\n");
		goto err;
	}

	printf("bpu get task status is %d \r\n", task_status);
	
	ret = hb_bpu_core_process(core, task);
	if (ret != BPU_OK) {
		printf("BPU task process failed!\n");
		goto err;
	}

	ret = hb_bpu_task_wait(task, -1);
	if (ret != BPU_OK) {
		printf("BPU task process timeout!\n");
		goto err;
	}

	(void)hb_bpu_task_free(task);
	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);
	return (0);

err:
	(void)hb_bpu_task_free(task);
	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);
	return (-1);
}


int32_t hb_bpu_get_invailed_task_status_test(void)
{
	int32_t ret;
	hb_bpu_core_t core;
	hb_bpu_task_t task;
	hbrt_task_t bpu_fc;
	hb_task_status_t task_status;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_TASK);
	if (ret != BPU_OK) {
		(void)hb_bpu_core_close(core);
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_task_free(task);
		(void)hb_bpu_core_close(core);
		printf("Config BPU Task failed\n");
		return (-1);
	}

	(void)hb_bpu_task_free(task);
	
	task_status = hb_bpu_task_status(task);
	if (task_status == TASK_UNKOWN) {
		(void)hb_bpu_core_close(core);
		(void)discard_test_task(&bpu_fc);
		printf("bpu get task status  failed \r\n");
		return (-1);
	}

	printf("bpu get task status is %d \r\n", task_status);
	
	ret = hb_bpu_core_process(core, task);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_core_close(core);
		printf("BPU task process failed!\n");
	}

	ret = hb_bpu_task_wait(task, -1);
	if (ret != BPU_OK) {
		printf("BPU task process timeout!\n");
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_core_close(core);
		return (-1);
	}

	(void)hb_bpu_core_close(core);
	(void)discard_test_task(&bpu_fc);

	return (0);
}


int32_t hb_bpu_core_process_test(void)
{
	int32_t ret;
	hb_bpu_core_t core;
	hb_bpu_task_t task;
	hbrt_task_t bpu_fc;
	hb_task_status_t task_status;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_TASK);
	if (ret != BPU_OK) {
		(void)hb_bpu_core_close(core);
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task failed\n");
		goto err;
	}

	task_status = hb_bpu_task_status(task);
	if (task_status == TASK_UNKOWN) {
		printf("bpu get task status  failed \r\n");
		goto err;
	}

	ret = hb_bpu_core_process(core, task);
	if (ret != BPU_OK) {
		printf("BPU task process failed!\n");
		goto err;
	}

	ret = hb_bpu_task_wait(task, -1);
	if (ret != BPU_OK) {
		printf("BPU task process timeout!\n");
		goto err;
	}

	(void)hb_bpu_core_close(core);
	(void)hb_bpu_task_free(task);
	(void)discard_test_task(&bpu_fc);

	return (0);

err:
	(void)hb_bpu_core_close(core);
	(void)hb_bpu_task_free(task);
	(void)discard_test_task(&bpu_fc);

	return (-1);
}


int32_t hb_bpu_core_wait_task_test(void)
{
	int32_t ret;
	hb_bpu_core_t core;
	hb_bpu_task_t task;
	hbrt_task_t bpu_fc;
	hb_task_status_t task_status;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_TASK);
	if (ret != BPU_OK) {
		(void)hb_bpu_core_close(core);
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task failed\n");
		goto err;
	}

	task_status = hb_bpu_task_status(task);
	if (task_status == TASK_UNKOWN) {
		printf("bpu get task status  failed \r\n");
		goto err;
	}

	ret = hb_bpu_core_process(core, task);
	if (ret != BPU_OK) {
		printf("BPU task process failed!\n");
		goto err;
	}

	ret = hb_bpu_task_wait(task, -1);
	if (ret != BPU_OK) {
		printf("BPU task process timeout!\n");
		goto err;
	}

	(void)hb_bpu_task_free(task);
	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);

	return (0);

err:
	(void)hb_bpu_task_free(task);
	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);

	return (-1);
}

int32_t hb_bpu_core_wait_invailed_task_test(void)
{
	int32_t ret;
	hb_bpu_core_t core;
	hb_bpu_task_t task;
	hb_bpu_task_t invailed_task;
	hbrt_task_t bpu_fc;
	hb_task_status_t task_status;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_TASK);
	if (ret != BPU_OK) {
		(void)hb_bpu_core_close(core);
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task failed\n");
		goto err;
	}

	task_status = hb_bpu_task_status(task);
	if (task_status == TASK_UNKOWN) {
		printf("bpu get task status failed \r\n");
		goto err;
	}

	ret = hb_bpu_core_process(core, task);
	if (ret != BPU_OK) {
		printf("BPU task process failed!\n");
		goto err;
	}

	ret = hb_bpu_task_wait(invailed_task, -1);
	if (ret != BPU_OK) {
		printf("BPU task process timeout!\n");
		goto err;
	}

	(void)hb_bpu_core_close(core);
	(void)hb_bpu_task_free(task);
	(void)discard_test_task(&bpu_fc);

	return (0);
err:
	(void)hb_bpu_core_close(core);
	(void)hb_bpu_task_free(task);
	(void)discard_test_task(&bpu_fc);

	return (-1);
}


int32_t hb_bpu_core_process_invailed_core_test(void)
{
	int32_t ret;
	hb_bpu_core_t core;
	hb_bpu_core_t invailed_core;
	hb_bpu_task_t task;
	hbrt_task_t bpu_fc;
	hb_task_status_t task_status;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core failed\n");
		return (-1);
	}

	invailed_core.opaque = 0xffffffff;

	printf("vailed = %lx \r\n",core.opaque);
	printf("invailed_core = %lx \r\n",invailed_core.opaque);

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_TASK);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_core_close(core);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task failed\n");
		goto err;
	}

	task_status = hb_bpu_task_status(task);
	if (task_status == TASK_UNKOWN) {
		printf("bpu get task status  failed \r\n");
		goto err;
	}

	ret = hb_bpu_core_process(invailed_core, task);
	if (ret != BPU_OK) {
		printf("BPU task process failed!\n");
		goto err;
	}

	ret = hb_bpu_task_wait(task, -1);
	if (ret != BPU_OK) {
		printf("BPU task process timeout!\n");
		goto err;
	}

	(void)hb_bpu_task_free(task);
	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);

	return (0);

err:
	(void)hb_bpu_task_free(task);
	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);

	return (-1);
}

int32_t bpu_task_assigned_core_test(void)
{
	int32_t ret;
	hb_bpu_core_t core;
	int32_t core_index;
	hb_bpu_task_t task;
	hbrt_task_t bpu_fc;
	hb_task_status_t task_status;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_TASK);
	if (ret != BPU_OK) {
		(void)hb_bpu_core_close(core);
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task failed\n");
		goto err;
	}

	task_status = hb_bpu_task_status(task);
	if (task_status == TASK_UNKOWN) {
		printf("bpu get task status  failed \r\n");
		goto err;
	}

	ret = hb_bpu_core_process(core, task);
	if (ret != BPU_OK) {
		printf("BPU task process failed!\n");
		goto err;
	}

	core_index = hb_bpu_task_assigned_core(task);
	if((core_index < 0) || (core_index > 3)){
		printf("BPU task assigned failed!\n");
		goto err;
	}

	printf("bpu get core assigned is %d \r\n",core_index);

	ret = hb_bpu_task_wait(task, -1);
	if (ret != BPU_OK) {
		printf("BPU task process timeout!\n");
		goto err;
	}

	(void)hb_bpu_task_free(task);
	(void)hb_bpu_core_close(core);
	(void)discard_test_task(&bpu_fc);

	return (0);

err:
	(void)hb_bpu_task_free(task);
	(void)hb_bpu_core_close(core);
	(void)discard_test_task(&bpu_fc);

	return (-1);
}

int32_t bpu_invailed_task_assigned_core_test(void)
{
	int32_t ret;
	hb_bpu_core_t core;
	int32_t core_index;
	hb_bpu_task_t task;
	hbrt_task_t bpu_fc;
	hb_task_status_t task_status;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_TASK);
	if (ret != BPU_OK) {
		(void)hb_bpu_core_close(core);
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task failed\n");
		goto err;
	}

	task_status = hb_bpu_task_status(task);
	if (task_status == TASK_UNKOWN) {
		printf("bpu get task status  failed \r\n");
		goto err;
	}

	ret = hb_bpu_core_process(core, task);
	if (ret != BPU_OK) {
		printf("BPU task process failed!\n");
		goto err;
	}


	ret = hb_bpu_task_wait(task, -1);
	if (ret != BPU_OK) {
		printf("BPU task process timeout!\n");
		goto err;
	}

	(void)hb_bpu_task_free(task);

	core_index = hb_bpu_task_assigned_core(task);
	if((core_index < 0) || (core_index > 3)){
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_core_close(core);
		printf("BPU task assigned failed!\n");
		return (-1);
	}

	printf("bpu get core assigned is %d \r\n",core_index);

	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);

	return (0);

err:
	(void)hb_bpu_task_free(task);
	(void)hb_bpu_core_close(core);
	(void)discard_test_task(&bpu_fc);

	return (-1);
}

static int32_t bpu_task_cb_no_wait(hb_bpu_task_t task, hb_task_status_t st, void *data)
{
	printf("Task(%ld) callbck(noneed wait) status = %d\n", task.opaque, st);
	(void)hb_bpu_task_free(task);
	printf("BPU task core trig process done!\n");

	return 1;
}

int32_t bpu_task_set_alias_test(void)
{
	int32_t ret;
	hb_bpu_core_t core;
	int32_t core_index;
	hb_bpu_task_t task;
	hbrt_task_t bpu_fc;
	hb_task_status_t task_status;
	char buffer[TASK_NAME_SIZE] = {0};
	char buffer1[TASK_NAME_SIZE] = {0};

	snprintf(buffer, TASK_NAME_SIZE, "test_alias_buf");

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_TASK);
	if (ret != BPU_OK) {
		(void)hb_bpu_core_close(core);
		(void)discard_test_task(&bpu_fc);
		printf("bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_set_alias(task, buffer);
	if (ret != BPU_OK) {
		printf("bpu task set alia failed\n");
		goto err;
	}

	ret = hb_bpu_task_get_alias(task, buffer1, TASK_NAME_SIZE);
	if (ret != BPU_OK) {
		printf("bpu task get alia failed\n");
		goto err;
	}

	ret = memcmp(buffer, buffer1, TASK_NAME_SIZE);
	if (ret != 0) {
		printf("bpu task get alia failed, ret = %d ,get name is [%s]\n", ret, buffer1);
		goto err;
	}

	(void)hb_bpu_task_free(task);
	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);

	return (0);

err:
	(void)hb_bpu_task_free(task);
	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);

	return (-1);
}


int32_t bpu_invailed_task_set_alias_test(void)
{
	int32_t ret;
	hb_bpu_core_t core;
	int32_t core_index;
	hb_bpu_task_t task;
	hbrt_task_t bpu_fc;
	hb_task_status_t task_status;
	char buffer[TASK_NAME_SIZE] = {0};
	char buffer1[TASK_NAME_SIZE] = {0};

	snprintf(buffer, TASK_NAME_SIZE, "test_alias_buf");

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_TASK);
	if (ret != BPU_OK) {
		printf("bpu core alloc failed\n");
		goto err;
	}

	(void)hb_bpu_task_free(task);

	ret = hb_bpu_task_set_alias(task, buffer);
	if (ret != BPU_OK) {
		printf("bpu task set alia failed\n");
		goto err;
	}

	ret = hb_bpu_task_get_alias(task, buffer1, TASK_NAME_SIZE);
	if (ret != BPU_OK) {
		printf("bpu task get alia failed\n");
		goto err;
	}

	ret = memcmp(buffer, buffer1, TASK_NAME_SIZE);
	if (ret != 1) {
		printf("bpu task get alia failed, ret = %d ,get name is [%s]\n", ret, buffer1);
		goto err;
	}


	(void)hb_bpu_core_close(core);
	(void)discard_test_task(&bpu_fc);

	return (0);

err:
	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);

	return (-1);
}

int32_t bpu_invailed_task_get_alias_test(void)
{
	int32_t ret;
	hb_bpu_core_t core;
	int32_t core_index;
	hb_bpu_task_t task;
	hbrt_task_t bpu_fc;
	hb_task_status_t task_status;
	char buffer[TASK_NAME_SIZE] = {0};
	char buffer1[TASK_NAME_SIZE] = {0};

	snprintf(buffer, TASK_NAME_SIZE, "test_alias_buf");

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_TASK);
	if (ret != BPU_OK) {
		printf("bpu core alloc failed\n");
		goto err;
	}

	ret = hb_bpu_task_set_alias(task, buffer);
	if (ret != BPU_OK) {
		(void)hb_bpu_task_free(task);
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_core_close(core);
		printf("bpu task set alia failed\n");
		return (-1);
	}

	(void)hb_bpu_task_free(task);

	ret = hb_bpu_task_get_alias(task, buffer1, TASK_NAME_SIZE);
	if (ret != BPU_OK) {
		printf("bpu task get alia failed\n");
		goto err;
	}

	ret = memcmp(buffer, buffer1, TASK_NAME_SIZE);
	if (ret != 1) {
		printf("bpu task get alia failed, ret = %d ,get name is [%s]\n", ret, buffer1);
		goto err;
	}

	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);

	return (0);

err:
	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);

	return (-1);
}

int32_t bpu_task_set_cb_test(void)
{
	int32_t ret;
	hb_bpu_core_t core;
	int32_t core_index;
	hb_bpu_task_t task;
	hbrt_task_t bpu_fc;
	hb_task_status_t task_status;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_TASK);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_core_close(core);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task failed\n");
		goto err;
	}

	task_status = hb_bpu_task_status(task);
	if (task_status == TASK_UNKOWN) {
		printf("bpu get task status  failed \r\n");
		goto err;
	}

	ret = hb_bpu_task_set_cb(task, bpu_task_cb_no_wait, NULL);
	if (ret != BPU_OK) {
		printf("Set BPU Task callback failed\n");
		goto err;
	}

	ret = hb_bpu_core_process(core, task);
	if (ret != BPU_OK) {
		printf("BPU task process failed!\n");
		goto err;
	}

	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);

	return (0);

err:
	(void)hb_bpu_task_free(task);
	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);
	return (-1);
}

int32_t bpu_invailed_task_set_cb_test(void)
{
	int32_t ret;
	hb_bpu_core_t core;
	int32_t core_index;
	hb_bpu_task_t task;
	hbrt_task_t bpu_fc;
	hb_task_status_t task_status;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_TASK);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_core_close(core);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_task_free(task);
		(void)hb_bpu_core_close(core);
		printf("Config BPU Task failed\n");
		return (-1);
	}

	task_status = hb_bpu_task_status(task);
	if (task_status == TASK_UNKOWN) {
		(void)hb_bpu_task_free(task);
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_core_close(core);
		printf("bpu get task status  failed \r\n");
		return (-1);
	}

	(void)hb_bpu_task_free(task);

	ret = hb_bpu_task_set_cb(task, bpu_task_cb_no_wait, NULL);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_core_close(core);
		printf("Set BPU Task callback failed\n");
		return -1;
	}

	ret = hb_bpu_core_process(core, task);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_core_close(core);
		printf("BPU task process failed!\n");
		return (-1);
	}

	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);

	return (0);
}

int32_t hb_bpu_core_process_invailed_task_test(void)
{
	int32_t ret;
	hb_bpu_core_t core;
	hb_bpu_task_t invailed_task;
	hb_bpu_task_t task;
	hbrt_task_t bpu_fc;
	hb_task_status_t task_status;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_TASK);
	if (ret != BPU_OK) {
		printf("Open bpu core alloc failed\n");
		goto err;
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		(void)hb_bpu_task_free(task);
		printf("Config BPU Task failed\n");
		goto err;
	}

	task_status = hb_bpu_task_status(task);
	if (task_status == TASK_UNKOWN) {
		printf("bpu get task status  failed \r\n");
		goto err;
	}

	ret = hb_bpu_core_process(core, invailed_task);
	if (ret != BPU_OK) {
		printf("BPU task process failed!\n");
		goto err;
	}

	ret = hb_bpu_task_wait(task, -1);
	if (ret != BPU_OK) {
		printf("BPU task process timeout!\n");
		goto err;
	}


	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);
	return (0);

err :
	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);
	return (-1);
}


// 执行bpu task处理流程，调用接口，等待指定bpu task任务处理返回
int32_t bpu_coremask_wait_test(void)
{
	int32_t ret;
	uint32_t group = 0;
	hbrt_task_t bpu_fc;
	hb_bpu_core_t core;
	hb_bpu_task_t task;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_TASK);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_core_close(core);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task failed\n");
		goto err;
	}

	ret = hb_bpu_core_process(core, task);
	if (ret != BPU_OK) {
		printf("BPU task process failed!\n");
		goto err;
	}

	ret = hb_bpu_task_wait(task, -1);
	if (ret != BPU_OK) {
		printf("BPU task process timeout!\n");
		goto err;
	}

	printf("bpu coremask wait test  success !\n");
	(void)hb_bpu_task_free(task);
	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);

	return (0);
err:
	(void)hb_bpu_task_free(task);
	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);

	return (-1);
}


// 执行bpu task处理流程，指定bpu task使用多bpu core的core mask参数进行处理
int32_t bpu_multi_coremask_process_task_test(void)
{
	hb_bpu_core_t core;
	hb_bpu_task_t task;
	int32_t ret;
	uint32_t group = 0;
	hbrt_task_t bpu_fc;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0xf, 0);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core failed\n");
		return (-1);
	}

	printf("BPU trig task process start!\n");
	ret = hb_bpu_task_alloc(&task, TASK_TYPE_SYNC);
	if (ret != BPU_OK) {
		(void)hb_bpu_core_close(core);
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task failed\n");
		goto err;
	}

	ret = hb_bpu_core_process(core, task);
	if (ret != BPU_OK) {
		printf("BPU task process failed!\n");
		goto err;
	}

	(void)hb_bpu_task_free(task);
	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);

	return (0);

err:
	(void)hb_bpu_task_free(task);
	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_core_close(core);

	return (-1);
}

// 执行bpu task处理流程，调用接口对未处理返回的bpu task进行cancel操作
int32_t bpu_task_cancel_test(void)
{
	hb_bpu_core_t core;
	hb_bpu_task_t task;
	hb_bpu_task_t task1;
	hb_bpu_task_t task2;
	hb_bpu_task_t tmp_task;
	hb_task_status_t task_status;
	int32_t ret;
	uint32_t group = 0;
	hbrt_task_t bpu_fc;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_CORE);
	if (ret != BPU_OK) {
		(void)hb_bpu_core_close(core);
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core alloc task failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task1, TASK_TYPE_TRIG_CORE);
	if (ret != BPU_OK) {
		(void)hb_bpu_task_free(task);
		(void)hb_bpu_core_close(core);
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core alloc task1 failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task2, TASK_TYPE_TRIG_CORE);
	if (ret != BPU_OK) {
		(void)hb_bpu_task_free(task);
		(void)hb_bpu_task_free(task1);
		(void)hb_bpu_core_close(core);
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core alloc task2 failed\n");
		return (-1);
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task failed\n");
		goto err;
	}

	ret = hb_bpu_task_config(task1, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task1 failed\n");
		goto err;
	}

	ret = hb_bpu_task_config(task2, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task2 failed\n");
		goto err;
	}

	ret = hb_bpu_core_process(core, task);
	if (ret != BPU_OK) {
		printf("BPU task process failed!\n");
		goto err;
	}

	ret = hb_bpu_core_process(core, task1);
	if (ret != BPU_OK) {
		printf("BPU task1 process failed!\n");
		goto err;
	}

	ret = hb_bpu_core_process(core, task2);
	if (ret != BPU_OK) {
		printf("BPU task2 process failed!\n");
		goto err;
	}

	ret = hb_bpu_task_cancel(task2);
	if (ret != BPU_OK) {
		printf("cancel task2 failed \r\n");
		task_status = hb_bpu_task_status(task2);
		printf("cancel task2 status is %d \r\n",task_status);
		goto err;
	} else {
		printf("cancel task2 successed \r\n");
	}

	ret = hb_bpu_core_wait(core, &tmp_task, 1000);
	printf("hb_bpu_core_wait ret = %d \r\n",ret);
	if (ret == BPU_CANCEL) {
		task_status = hb_bpu_task_status(tmp_task);
		printf("BPU task status is %d!\n", task_status);

	} else if (ret != BPU_OK) {
		printf("BPU task process failed!\n");
		goto err;
	}

	if (tmp_task.opaque != task.opaque) {
		printf("BPU task process error!\n");
	}


	ret = hb_bpu_core_wait(core, &tmp_task, 1000);
	if (ret == BPU_CANCEL) {
		task_status = hb_bpu_task_status(tmp_task);
		printf("BPU task status is %d!\n", ret);

	} else if (ret != BPU_OK) {
		printf("BPU task1 process failed!\n");
		goto err;
	}

	if (tmp_task.opaque != task1.opaque) {
		printf("BPU task process error!\n");
	}

	(void)hb_bpu_core_close(core);
	(void)hb_bpu_task_free(task);
	(void)hb_bpu_task_free(task1);
	(void)hb_bpu_task_free(task2);
	(void)discard_test_task(&bpu_fc);

	printf("BPU task cancel  test  success !\n");
	
	return (0);

err:
	(void)hb_bpu_core_close(core);
	(void)hb_bpu_task_free(task);
	(void)hb_bpu_task_free(task1);
	(void)hb_bpu_task_free(task2);
	(void)discard_test_task(&bpu_fc);
	printf("BPU task cancel test failed!\n");
	
	return (-1);
}



int32_t bpu_unprocess_task_cancel_test(void)
{
	hb_bpu_core_t core;
	hb_bpu_task_t task;
	hb_bpu_task_t task1;
	hb_bpu_task_t task2;
	hb_bpu_task_t tmp_task;
	hb_task_status_t task_status;
	int32_t ret;
	uint32_t group = 0;
	hbrt_task_t bpu_fc;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_CORE);
	if (ret != BPU_OK) {
		(void)hb_bpu_core_close(core);
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core alloc task failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task1, TASK_TYPE_TRIG_CORE);
	if (ret != BPU_OK) {
		(void)hb_bpu_task_free(task);
		(void)hb_bpu_core_close(core);
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core alloc task1 failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task2, TASK_TYPE_TRIG_CORE);
	if (ret != BPU_OK) {
		(void)hb_bpu_task_free(task);
		(void)hb_bpu_task_free(task1);
		(void)hb_bpu_core_close(core);
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core alloc task2 failed\n");
		return (-1);
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task failed\n");
		goto err;
	}

	ret = hb_bpu_task_config(task1, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task1 failed\n");
		goto err;
	}

	ret = hb_bpu_task_config(task2, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task2 failed\n");
		goto err;
	}

	ret = hb_bpu_task_cancel(task);
	if (ret != BPU_OK) {
		printf("cancel task failed \r\n");
		task_status = hb_bpu_task_status(task);
		if (task_status == TASK_DONE ) {
			printf("BPU task finished ,status is %d!\n", ret);
		} else {
			printf("BPU task status is %d!\n", ret);
			goto err;
		}
	}

	ret = hb_bpu_task_cancel(task1);
	if (ret != BPU_OK) {
		printf("cancel task failed \r\n");
		task_status = hb_bpu_task_status(task1);
		if (task_status == TASK_DONE ) {
			printf("BPU task1 finished ,status is %d!\n", ret);
		} else {
			printf("BPU task1 status is %d!\n", ret);
			goto err;
		}
	}

	ret = hb_bpu_task_cancel(task2);
	if (ret != BPU_OK) {
		printf("cancel task failed \r\n");
		task_status = hb_bpu_task_status(task2);
		if (task_status == TASK_DONE ) {
			printf("BPU task2 finished ,status is %d!\n", ret);
		} else {
			printf("BPU task2 status is %d!\n", ret);
			goto err;
		}
	}


	(void)hb_bpu_core_close(core);
	(void)hb_bpu_task_free(task);
	(void)hb_bpu_task_free(task1);
	(void)hb_bpu_task_free(task2);
	(void)discard_test_task(&bpu_fc);

	printf("BPU task cancel  test  success !\n");
	
	return (0);

err:
	(void)hb_bpu_core_close(core);
	(void)hb_bpu_task_free(task);
	(void)hb_bpu_task_free(task1);
	(void)hb_bpu_task_free(task2);
	(void)discard_test_task(&bpu_fc);
	printf("BPU task cancel test failed!\n");
	
	return (-1);
}

int32_t bpu_process_done_task_cancel_test(void)
{
	hb_bpu_core_t core;
	hb_bpu_task_t task;
	hb_bpu_task_t task1;
	hb_bpu_task_t task2;
	hb_bpu_task_t tmp_task;
	hb_task_status_t task_status;
	int32_t ret;
	uint32_t group = 0;
	hbrt_task_t bpu_fc;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_CORE);
	if (ret != BPU_OK) {
		(void)hb_bpu_core_close(core);
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core alloc task failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task1, TASK_TYPE_TRIG_CORE);
	if (ret != BPU_OK) {
		(void)hb_bpu_task_free(task);
		(void)hb_bpu_core_close(core);
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core alloc task1 failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task2, TASK_TYPE_TRIG_CORE);
	if (ret != BPU_OK) {
		(void)hb_bpu_task_free(task);
		(void)hb_bpu_task_free(task1);
		(void)hb_bpu_core_close(core);
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core alloc task2 failed\n");
		return (-1);
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task failed\n");
		goto err;
	}

	ret = hb_bpu_task_config(task1, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task1 failed\n");
		goto err;
	}

	ret = hb_bpu_task_config(task2, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task2 failed\n");
		goto err;
	}


	ret = hb_bpu_core_process(core, task);
	if (ret != BPU_OK) {
		printf("BPU task process failed!\n");
		goto err;
	}

	ret = hb_bpu_core_process(core, task1);
	if (ret != BPU_OK) {
		printf("BPU task1 process failed!\n");
		goto err;
	}

	ret = hb_bpu_core_process(core, task2);
	if (ret != BPU_OK) {
		printf("BPU task2 process failed!\n");
		goto err;
	}


	ret = hb_bpu_core_wait(core, &tmp_task, -1);
	if (ret != BPU_OK) {
		printf("BPU task process failed!\n");
		goto err;
	}

	if (tmp_task.opaque != task.opaque) {
		printf("BPU task process error!\n");
	}

	ret = hb_bpu_core_wait(core, &tmp_task, -1);
	if (ret != BPU_OK) {
		printf("BPU task1 process failed!\n");
		goto err;
	}

	if (tmp_task.opaque != task1.opaque) {
		printf("BPU task1 process error!\n");
	}

	ret = hb_bpu_core_wait(core, &tmp_task, -1);
	if (ret != BPU_OK) {
		printf("BPU task2 process failed!\n");
		goto err;
	}

	if (tmp_task.opaque != task2.opaque) {
		printf("BPU task2 process error!\n");
	}

	ret = hb_bpu_task_cancel(task);
	if (ret != BPU_OK) {
		printf("cancel task failed \r\n");
		task_status = hb_bpu_task_status(task);
		if (task_status == TASK_DONE ) {
			printf("BPU task finished ,status is %d!\n", ret);
		} else {
			printf("BPU task status is %d!\n", ret);
			goto err;
		}
	}

	ret = hb_bpu_task_cancel(task1);
	if (ret != BPU_OK) {
		printf("cancel task1 failed \r\n");
		task_status = hb_bpu_task_status(task1);
		if (task_status == TASK_DONE ) {
			printf("BPU task1 finished ,status is %d!\n", ret);
		} else {
			printf("BPU task1 status is %d!\n", ret);
			goto err;
		}
	}

	ret = hb_bpu_task_cancel(task2);
	if (ret != BPU_OK) {
		printf("cancel task2 failed \r\n");
		task_status = hb_bpu_task_status(task2);
		if (task_status == TASK_DONE ) {
			printf("BPU task2 finished ,status is %d!\n", ret);
		} else {
			printf("BPU task2 status is %d!\n", ret);
			goto err;
		}
	}

	(void)hb_bpu_core_close(core);
	(void)hb_bpu_task_free(task);
	(void)hb_bpu_task_free(task1);
	(void)hb_bpu_task_free(task2);
	(void)discard_test_task(&bpu_fc);

	printf("BPU cancel processing done task success !\n");
	
	return (0);

err:
	(void)hb_bpu_core_close(core);
	(void)hb_bpu_task_free(task);
	(void)hb_bpu_task_free(task1);
	(void)hb_bpu_task_free(task2);
	(void)discard_test_task(&bpu_fc);
	printf("BPU cancel processing done task failed!\n");
	
	return (-1);
}


// 执行bpu task处理流程，调用接口对未处理返回的bpu task进行进行优先级修改操作
int32_t bpu_task_modify_prio_test(void)
{
	hb_bpu_core_t core;
	hb_bpu_task_t task;
	hb_bpu_task_t task1;
	hb_bpu_task_t task2;
	hb_task_type_t type;
	hb_task_type_t type1;
	hb_bpu_task_t tmp_task;
	hb_task_status_t task_status;	
	int32_t ret;
	uint32_t group = 0;
	hbrt_task_t bpu_fc;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_CORE);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_core_close(core);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task1, TASK_TYPE_TRIG_CORE);
	if (ret != BPU_OK) {
		(void)hb_bpu_task_free(task);
		(void)hb_bpu_core_close(core);
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task2, TASK_TYPE_TRIG_CORE);
	if (ret != BPU_OK) {
		(void)hb_bpu_task_free(task);
		(void)hb_bpu_task_free(task1);
		(void)hb_bpu_core_close(core);
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task failed\n");
		goto err;
	}

	ret = hb_bpu_task_config(task1, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task1 failed\n");
		goto err;
	}

	ret = hb_bpu_task_config(task2, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task2 failed\n");
		goto err;
	}


	ret = hb_bpu_task_set_prio(task, 0);
	if (ret != BPU_OK) {
		printf("Get BPU Task type failed\n");
		goto err;
	}

	ret = hb_bpu_task_set_prio(task1, 2);
	if (ret != BPU_OK) {
		printf("Set BPU Task1 type failed\n");
		goto err;
	}

	ret = hb_bpu_task_set_prio(task2, 256);
	if (ret != BPU_OK) {
		printf("Set BPU Task2 type failed\n");
		goto err;
	}

	ret = hb_bpu_core_process(core, task);
	if (ret != BPU_OK) {
		printf("BPU task process failed!\n");
		goto err;
	}

	ret = hb_bpu_core_process(core, task1);
	if (ret != BPU_OK) {
		printf("BPU task1 process failed!\n");
		goto err;
	}

	ret = hb_bpu_core_process(core, task2);
	if (ret != BPU_OK) {
		printf("BPU task1 process failed!\n");
		goto err;
	}

	task_status = hb_bpu_task_status(task2);
	if (task_status < TASK_PROCESS) {
		printf("Change unprocess task2 prio ,task status is %d\r\n",task_status);
		ret = hb_bpu_task_set_prio(task2, 0);
		if (ret != BPU_OK) {
			printf("BPU task2 set prio failed %d!\n", ret);
			goto err;
		}
	} else {

		printf("Task status is %d \r\n",task_status);
		printf("Change task2 prio failed, Task has been process or done\r\n");
	}
	

	ret = hb_bpu_core_wait(core,&tmp_task, -1);
	if (ret != BPU_OK) {
		printf("BPU task process failed!\n");
		goto err;
	}

	ret = hb_bpu_core_wait(core, &tmp_task, -1);
	if (ret != BPU_OK) {
		printf("BPU task process failed!\n");
		goto err;
	}

	ret = hb_bpu_core_wait(core, &tmp_task, -1);
	if (ret != BPU_OK) {
		printf("BPU task process failed!\n");
		goto err;
	}

	(void)hb_bpu_core_close(core);
	(void)hb_bpu_task_free(task);
	(void)hb_bpu_task_free(task1);
	(void)hb_bpu_task_free(task2);
	(void)discard_test_task(&bpu_fc);

	printf("BPU task change task prio  test success !\n");
	
	return (ret);

err:
	(void)hb_bpu_core_close(core);
	(void)hb_bpu_task_free(task);
	(void)hb_bpu_task_free(task1);
	(void)hb_bpu_task_free(task2);
	(void)discard_test_task(&bpu_fc);
	printf("BPU task change task prio  test failed !\n");
	
	return (-1);
}


// 执行bpu task处理流程，调用接口获取未处理返回bpu task分配处理bpu core 序号
int32_t bpu_task_get_assigned_core_test(void)
{
	hb_bpu_core_t core;
	hb_bpu_task_t task;
	hb_bpu_task_t task1;
	hb_task_type_t type;
	hb_task_type_t type1;
	hb_bpu_task_t tmp_task;
	hb_task_status_t task_status;
	int32_t ret;
	uint32_t group = 0;
	hbrt_task_t bpu_fc;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_CORE);
	if (ret != BPU_OK) {
		(void)hb_bpu_core_close(core);
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task1, TASK_TYPE_TRIG_CORE);
	if (ret != BPU_OK) {
		(void)hb_bpu_task_free(task);
		(void)hb_bpu_core_close(core);
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task failed\n");
		goto err;
	}

	ret = hb_bpu_task_config(task1, &bpu_fc, 1);
	if (ret != BPU_OK) {
		printf("Config BPU Task failed\n");
		goto err;
	}

	ret = hb_bpu_task_set_prio(task, 0);
	if (ret != BPU_OK) {
		printf("Get BPU Task type failed\n");
		goto err;
	}

	ret = hb_bpu_task_set_prio(task1, 0);
	if (ret != BPU_OK) {
		printf("Set BPU Task type failed\n");
		goto err;
	}

	ret = hb_bpu_core_process(core, task);
	if (ret != BPU_OK) {
		printf("BPU task process failed!\n");
		goto err;
	}

	ret = hb_bpu_core_process(core, task1);
	if (ret != BPU_OK) {
		printf("BPU task1 process failed!\n");
		goto err;
	}

	
	ret = hb_bpu_task_assigned_core(task);
	if (ret < 0) {
		printf("BPU task assigned failed %d!\n", ret);
		goto err;
	}

	ret = hb_bpu_core_wait(core,&tmp_task, -1);
	if (ret != BPU_OK) {
		printf("BPU task process failed!\n");
		goto err;
	}

	ret = hb_bpu_core_wait(core, &tmp_task, -1);
	if (ret != BPU_OK) {
		printf("BPU task process failed!\n");
		goto err;
	}

	(void)hb_bpu_core_close(core);
	(void)hb_bpu_task_free(task);
	(void)hb_bpu_task_free(task1);
	(void)discard_test_task(&bpu_fc);

	printf("BPU task assigned core test success !\n");

	return (ret);

err:
	(void)hb_bpu_core_close(core);
	(void)hb_bpu_task_free(task);
	(void)hb_bpu_task_free(task1);
	(void)discard_test_task(&bpu_fc);
	printf("BPU task assigned test failed!\n");
	
	return (-1);
}

// 调用接口, 设置指定任务组bpu占用率
int32_t bpu_set_group_prop_test(uint32_t group, uint32_t prop)
{
	int32_t ret;

	ret = hb_bpu_set_group_proportion(group, prop);
	if (ret != BPU_OK) {
		printf("Set group prop failed \r\n");
		return (-1);
	}

	return (0);
}

// 调用接口, 对指定bpu core进行上下电操作
int32_t bpu_set_power_test(uint32_t core_index, uint32_t status)
{
	hb_bpu_err_t ret;
	uint32_t temp;

	ret = hb_bpu_set_power(core_index, status);
	if (ret != BPU_OK) {
		printf("BPU set power failed !\n");
		return (ret);
	}

	ret = hb_bpu_get_power(core_index, &temp);
	if (ret != BPU_OK) {
		printf("BPU get power status failed !\n");
		return (ret);
	}
	
	if (temp != status) {
		printf("BPU set power status failed !\n");
		return (-1);
	} 
	
	return (BPU_OK);
}


// 调用接口, 获取指定bpu core支持频率等级数量
int32_t bpu_get_frq_level_num_test(uint32_t core_index, int32_t *level_num)
{
	int32_t ret;
	hb_bpu_core_t core;

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_frq_level_num(core_index, level_num);
	if (ret != BPU_OK) {
		printf("BPU get frq level num error \n");
		(void)hb_bpu_core_close(core);
		return (-1);
	}

	printf("BPU frq level num is %d \r\n",*level_num);

	(void)hb_bpu_core_close(core);
	return (0);
}

// 调用接口, 获取指定bpu core当前工作频率等级
int32_t bpu_get_frq_level_test(uint32_t core_index, int32_t *level)
{
	int32_t ret;
	hb_bpu_core_t core;

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		printf("Open bpu core failed\n");
		return (-1);
	}
 
	ret = hb_bpu_get_frq_level(core_index, level);
	if (ret != BPU_OK) {
		printf("BPU get frq level error \n");
		(void)hb_bpu_core_close(core);
		return (-1);
	}

	printf("BPU frq level is %d \r\n",*level);
	(void)hb_bpu_core_close(core);

	return (0);
}

// 调用接口, 设置指定bpu core当前工作频率等级
int32_t bpu_set_frq_level_test(uint32_t core_index, int32_t level)
{
	int32_t ret;
	uint32_t temp;
	hb_bpu_core_t core;

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_set_frq_level(core_index, level);
	if (ret != BPU_OK) {
		printf("BPU set frq level error \n");
		(void)hb_bpu_core_close(core);
		return (-1);
	}

	ret = hb_bpu_get_frq_level(core_index, &temp);
	if (ret != BPU_OK) {
		printf("BPU get frq level error \n");
		(void)hb_bpu_core_close(core);
		return (-1);
	}

	if (temp != level) {
		printf("BPU set level num error \n");
	}

	printf("BPU set level success \n");
	(void)hb_bpu_core_close(core);
	return (0);
}


// 开启debug功能，运行任务处理，查看log信息
int32_t bpu_log_test(uint32_t core_index)
{
	FILE *fp;
	int32_t ret = 0 ;
	int32_t temp = 0 ;
	char buffer[BUFF_SIZE] = {0};
	hb_bpu_core_t core;

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		printf("Open bpu core failed\n");
		return (-1);
	}

	snprintf(buffer, BUFF_SIZE, "/proc/bpu%d_msg",core_index);

	// 检查设备节点是否存在
	if (access(buffer, F_OK) != -1) {
		printf("%s \n", buffer);
	} else {
		printf("Can't find  %s \n", buffer);
		(void)hb_bpu_core_close(core);
		return (-1);
	}

	snprintf(buffer, BUFF_SIZE, "echo \"0x21001000c4 8 0\" > /sys/devices/system/bpu/bpu%d/hw_debug",core_index);
	fp = popen(buffer, "r");
	if (!fp) {
		printf("BPU echo failed \n");
		(void)hb_bpu_core_close(core);
		return (-1);
	}
	pclose(fp);

	snprintf(buffer, BUFF_SIZE, "cat /proc/bpu%d_msg",core_index);
	fp = popen(buffer, "r");
	if (!fp) {
		printf("BPU get bpu sys failed \n");
		(void)hb_bpu_core_close(core);
		return (-1);
	}

	while (fgets(buffer, sizeof(buffer), fp) != NULL) {
		printf("%s", buffer);
		temp++;
	}

	if (temp == 0) {
		printf("Riscv log test failed \r\n");
		pclose(fp);
		(void)hb_bpu_core_close(core);
		return (-1);
	}

	pclose(fp);
	(void)hb_bpu_core_close(core);
	return (0);
}

// 调用接口，获取bpu bsp软件版本信息
hb_bpu_err_t bpu_version_test(uint32_t *major, uint32_t *minor ,uint32_t *patch)
{
	hb_bpu_err_t ret = 0;

	ret = hb_bpu_version(major, minor, patch);
	if (ret != BPU_OK) {
		printf("BPU get version failed \n ");
		return (-1);
	}

	printf("BPU get version successed \n");
	printf("major:%d \n",*major);
	printf("minor:%d \n",*minor);
	printf("patch:%d \n",*patch);

	return (0);
}

// 运行处理流程中，调用接口，获取指定bpu core上缓冲任务的预估处理时间
hb_bpu_err_t bpu_est_time_test(uint32_t core_index, uint32_t prio, uint64_t *time)
{
	hb_bpu_err_t ret;
	hb_bpu_core_t core;

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_core_est_load(core_index, prio, time);
	if (ret < 0) {
		printf("Bpu get core est time failed \n");
		(void)hb_bpu_core_close(core);
		return (-1);
	}

	printf(" est time = %lx \r\n ", *time);
	(void)hb_bpu_core_close(core);

	return (0);
}

hb_bpu_err_t bpu_est_time_abnormal_test(uint32_t core_index, uint32_t prio, uint64_t *time)
{
	hb_bpu_err_t ret;
	hb_bpu_core_t core;

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		printf("Open bpu core failed\n");
		return (-1);
	}

	(void)hb_bpu_core_close(core);

	ret = hb_bpu_core_est_load(core_index, prio, time);
	if (ret < 0) {
		printf("Bpu get core est time failed \n");
		return (-1);
	}

	printf(" est time = %lx \r\n ", *time);

	return (0);
}



// mem
// 调用接口，分配/释放cpu可访问的内存空间
hb_bpu_err_t bpu_cpu_mem_alloc_test(uint32_t bpu_cache_flag , uint32_t size)
{
	hb_bpu_err_t ret;
	bpu_addr_t addr;

	addr = hb_bpu_cpumem_alloc(size, bpu_cache_flag);
	if (addr == 0) {
		printf("BPU cpu  mem alloc failed \r\n");
		return -1;
	}

	printf("BPU cpu  mem alloc successed \r\n");

	hb_bpu_mem_free(addr);
	return 0;
}

hb_bpu_err_t bpu_mem_is_cacheable_test(uint32_t bpu_cache_flag)
{
	hb_bpu_err_t ret;
	bpu_addr_t addr;
	uint32_t size;

	size = 0x100;

	addr = hb_bpu_cpumem_alloc(size, bpu_cache_flag);
	if (addr == 0) {
		printf("BPU cpu  mem alloc failed \r\n");
		return -1;
	}

	printf("BPU cpu  mem alloc successed \r\n");

	ret = hb_bpu_mem_is_cacheable(addr);

	hb_bpu_mem_free(addr);

	return ret;
}


hb_bpu_err_t bpu_cpu_mem_alloc_with_label_test(uint32_t bpu_cache_flag , uint32_t size, const char* label)
{
	hb_bpu_err_t ret;
	bpu_addr_t addr;

	addr = hb_bpu_mem_alloc_with_label(size, bpu_cache_flag, label);
	if (addr == 0) {
		printf("BPU cpu  mem alloc failed \r\n");
		return -1;
	}

	printf("BPU cpu  mem alloc successed \r\n");

	hb_bpu_mem_free(addr);
	return 0;
}

hb_bpu_err_t bpu_task_bind_invailed_data_test(void)
{
	hb_bpu_core_t core;
	hb_bpu_map_t tmp_map;
	hb_bpu_task_t task;
	uint64_t tmp_addr, addr;
	hbmem_addr_t hb_mem_hander;
	hb_bpu_err_t ret;
	uint64_t size;

	size = 0x1000;

	hb_mem_hander = hbmem_alloc(size, MEM_CACHEABLE, "ummaptester");
	if (hb_mem_hander == 0) {
		printf(" hb mem alloc common buf error \r\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)hbmem_free(hb_mem_hander);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_map(&tmp_map, core, hb_mem_hander, size);
	if (ret != BPU_OK) {
		printf("bpu map  failed \r\n");
		hbmem_free(hb_mem_hander);
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_CORE);
	if (ret != BPU_OK) {
		(void)hb_bpu_unmap(tmp_map);
		(void)hbmem_free(hb_mem_hander);
		(void)hb_bpu_core_close(core);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_bind(task, (void *)NULL, size);
	if (ret != BPU_OK) {
		(void)hb_bpu_unmap(tmp_map);
		(void)hbmem_free(hb_mem_hander);
		(void)hb_bpu_task_free(task);
		(void)hb_bpu_core_close(core);
		printf("bpu bind task failed\n");
		return (-1);
	}

	ret = hb_bpu_task_unbind(task);
	if (ret != BPU_OK) {
		(void)hb_bpu_unmap(tmp_map);
		(void)hbmem_free(hb_mem_hander);
		(void)hb_bpu_task_free(task);
		(void)hb_bpu_core_close(core);
		printf("bpu unbind task failed\n");
		return (-1);
	}

	(void)hb_bpu_unmap(tmp_map);
	(void)hbmem_free(hb_mem_hander);
	(void)hb_bpu_task_free(task);
	(void)hb_bpu_core_close(core);
	printf("bpu bind task successed \n");

	return (0);
}



hb_bpu_err_t bpu_task_bind_free_task_test(void)
{
	hb_bpu_core_t core;
	hb_bpu_map_t tmp_map;
	hb_bpu_task_t task;
	uint64_t tmp_addr, addr;
	hbmem_addr_t hb_mem_hander;
	hb_bpu_err_t ret;
	uint64_t size;

	size = 0x1000;

	hb_mem_hander = hbmem_alloc(size, MEM_CACHEABLE, "ummaptester");
	if (hb_mem_hander == 0) {
		printf(" hb mem alloc common buf error \r\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)hbmem_free(hb_mem_hander);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_map(&tmp_map, core, hb_mem_hander, size);
	if (ret != BPU_OK) {
		printf("bpu map  failed \r\n");
		hbmem_free(hb_mem_hander);
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_CORE);
	if (ret != BPU_OK) {
		(void)hb_bpu_unmap(tmp_map);
		(void)hbmem_free(hb_mem_hander);
		(void)hb_bpu_core_close(core);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	(void)hb_bpu_task_free(task);

	ret = hb_bpu_task_bind(task, (void *)NULL, size);
	if (ret != BPU_OK) {
		(void)hb_bpu_unmap(tmp_map);
		(void)hbmem_free(hb_mem_hander);
		(void)hb_bpu_core_close(core);
		printf("bpu bind task failed\n");
		return (-1);
	}

	ret = hb_bpu_task_unbind(task);
	if (ret != BPU_OK) {
		(void)hb_bpu_unmap(tmp_map);
		(void)hbmem_free(hb_mem_hander);
		(void)hb_bpu_core_close(core);
		printf("bpu unbind task failed\n");
		return (-1);
	}

	(void)hb_bpu_unmap(tmp_map);
	(void)hbmem_free(hb_mem_hander);
	(void)hb_bpu_core_close(core);
	printf("bpu bind task successed \n");

	return (0);
}

hb_bpu_err_t bpu_task_bind_test(void)
{
	hb_bpu_core_t core;
	hb_bpu_map_t tmp_map;
	hb_bpu_task_t task;
	uint64_t tmp_addr, addr;
	hbmem_addr_t hb_mem_hander;
	hb_bpu_err_t ret;
	uint64_t size;
	hbrt_task_t bpu_fc;

	ret = create_test_task(&bpu_fc);
	if (ret < 1) {
		printf("Create virtual bpu task failed\n");
		return -1;
	}
	size = 0x1000;

	hb_mem_hander = hbmem_alloc(size, MEM_CACHEABLE, "ummaptester");
	if (hb_mem_hander == 0) {
		(void)discard_test_task(&bpu_fc);
		printf(" hb mem alloc common buf error \r\n");
		return -1;
	}

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		(void)hbmem_free(hb_mem_hander);
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_map(&tmp_map, core, hb_mem_hander, size);
	if (ret != BPU_OK) {
		printf("bpu map  failed \r\n");
		hbmem_free(hb_mem_hander);
		(void)discard_test_task(&bpu_fc);
		return (-1);
	}

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_CORE);
	if (ret != BPU_OK) {
		(void)hb_bpu_unmap(tmp_map);
		(void)hbmem_free(hb_mem_hander);
		(void)hb_bpu_core_close(core);
		(void)discard_test_task(&bpu_fc);
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_bind(task, (void *)hb_mem_hander, size);
	if (ret != BPU_OK) {
		(void)hb_bpu_unmap(tmp_map);
		(void)hbmem_free(hb_mem_hander);
		(void)hb_bpu_task_free(task);
		(void)hb_bpu_core_close(core);
		(void)discard_test_task(&bpu_fc);
		printf("bpu bind task failed\n");
		return (-1);
	}

	ret = hb_bpu_task_config(task, &bpu_fc, 1);
	if (ret != BPU_OK) {
		(void)hb_bpu_unmap(tmp_map);
		(void)hbmem_free(hb_mem_hander);
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_task_free(task);
		(void)hb_bpu_core_close(core);
		printf("Config BPU Task failed\n");
		return (-1);
	}

	ret = hb_bpu_task_unbind(task);
	if (ret != BPU_OK) {
		(void)hb_bpu_unmap(tmp_map);
		(void)hbmem_free(hb_mem_hander);
		(void)hb_bpu_task_free(task);
		(void)discard_test_task(&bpu_fc);
		(void)hb_bpu_core_close(core);
		printf("bpu unbind task failed\n");
		return (-1);
	}

	(void)hb_bpu_unmap(tmp_map);
	(void)hbmem_free(hb_mem_hander);
	(void)discard_test_task(&bpu_fc);
	(void)hb_bpu_task_free(task);
	(void)hb_bpu_core_close(core);
	printf("bpu bind task successed \n");

	return (0);
}


hb_bpu_err_t bpu_task_multiple_free_test(void)
{
	hb_bpu_core_t core;
	hb_bpu_task_t task;
	hb_bpu_err_t ret;

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_CORE);
	if (ret != BPU_OK) {
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_free(task);
	if (ret != BPU_OK) {
		printf("bpu free task failed\n");
		return (-1);
	}

	ret = hb_bpu_task_free(task);
	if (ret != BPU_OK) {
		printf("bpu free task failed\n");
		return (-1);
	}

	return (0);
}

hb_bpu_err_t bpu_task_free_invailed_test(void)
{
	hb_bpu_core_t core;
	hb_bpu_task_t task;
	hb_bpu_task_t task1;
	hb_bpu_err_t ret;

	ret = hb_bpu_task_alloc(&task, TASK_TYPE_TRIG_CORE);
	if (ret != BPU_OK) {
		printf("Open bpu core alloc failed\n");
		return (-1);
	}

	ret = hb_bpu_task_free(task);
	if (ret != BPU_OK) {
		printf("bpu free task failed\n");
		return (-1);
	}

	ret = hb_bpu_task_free(task1);
	if (ret != BPU_OK) {
		printf("bpu free task failed\n");
		return (-1);
	}

	return (0);
}

hb_bpu_err_t bpu_hbmem_alloc_cache_test(int count)
{
	hb_bpu_core_t tmp_core;
	hb_bpu_map_t tmp_map[MAP_CNT_SIZE];
	uint64_t tmp_addr, addr;
	hbmem_addr_t hb_mem_hander;
	int32_t ret;
	uint64_t size, tmp_size;
	uint32_t i, tmp_num;

	size = 0x400000;

	hb_mem_hander = hbmem_alloc(size, MEM_CACHEABLE, "ummaptester");
	if (hb_mem_hander == 0) {
		printf(" hb mem alloc common buf error \r\n");
		return -1;
	}
	tmp_addr = hbmem_virtaddr(hb_mem_hander);
	printf("hbmem virt_addr = %lx  \r\n",tmp_addr);

	ret = hb_bpu_core_open(&tmp_core, 0x1, CHOOSE_BY_CAP);
	if (ret != BPU_OK) {
		printf("Open bpu core failed when bpu mem use\n");
		return -1;
	}

	srand((unsigned)time( NULL ) );


	while(count--) {

		for (i = 0; i < MAP_CNT_SIZE; i++) {
			tmp_num = rand() % 0x10000;
			addr = tmp_addr + tmp_num;
			tmp_size = size - 2 * tmp_num;
			printf("map[%d] 0x%lx 0x%lx\n",i, addr, tmp_size);
			ret = hb_bpu_map(&tmp_map[i], tmp_core, addr, tmp_size);
			if (ret != BPU_OK) {
				printf("bpu map %d failed \r\n",i);
				hbmem_free(hb_mem_hander);
				return (-1);
			}
		}

		for(i = 0; i < MAP_CNT_SIZE ; i++) {
			printf("unmap[%d] = %lu\n", i,tmp_map[i].base);
			ret = hb_bpu_unmap(tmp_map[i]);
	
			if (ret != BPU_OK) {
				printf("bpu unmap %d failed \r\n", i);
				hbmem_free(hb_mem_hander);
				return (-1);
			}
		}
	}

	hbmem_free(hb_mem_hander);
	ret = hb_bpu_core_close(tmp_core);
	if (ret < 0) {
		printf("BPU close core failed \n ");
		return (-1);
	}

	return 0;
}


// 调用接口，分配内存时传入cacheable/non-cacheable flag
hb_bpu_err_t bpu_mem_alloc_cache_test(uint32_t bpu_cache_flag)
{
	hb_bpu_err_t ret = 0;
	uint32_t size; 
	bpu_addr_t addr;

	size = 0x1000;

	addr = hb_bpu_mem_alloc(size, bpu_cache_flag);
	if (addr == 0) {
		printf("BPU alloc mem failed \r\n");
		return -1;
	}

	printf("BPU alloc mem successed \r\n");

	hb_bpu_mem_free(addr);

	return 0;
}

// 调用接口，分配内存时传入coherence flag
hb_bpu_err_t bpu_mem_alloc_coherence_test(void)
{
	int32_t ret = 0;
	uint32_t size; 
	bpu_addr_t addr ;

	size = 0x1000;

	addr = hb_bpu_mem_alloc(size, BPU_CONHERENCE);
	if (addr == 0) {
		printf("BPU alloc mem failed \r\n");
		return -1;
	}

	printf("BPU alloc mem successed \r\n");

	hb_bpu_mem_free(addr);

	return 0;
}

// 调用接口，分配内存，并使用拷贝功能进行数据拷贝
hb_bpu_err_t bpu_mem_copy_test(uint32_t direction)
{
	hb_bpu_err_t ret;
	uint32_t size; 
	uint32_t i;
	bpu_addr_t addr ;
	bpu_addr_t addr1;

	size = 0x10;

	addr = hb_bpu_mem_alloc(size, BPU_NON_CACHEABLE);
	if (addr == 0) {
		printf("BPU alloc mem failed \r\n");
		return -1;
	}

	addr1 = hb_bpu_mem_alloc(size, BPU_NON_CACHEABLE);
	if (addr1 == 0) {
		printf("BPU alloc mem failed \r\n");
		hb_bpu_mem_free(addr);
		return -1;
	}

	memset((bpu_addr_t *)addr , 0, size);
	memset((bpu_addr_t *)addr1, 1, size);

	ret = hb_bpu_memcpy(addr, addr1, size, direction);
	if (ret != 0) {
		printf("BPU  memcpy run failed \r\n");
		hb_bpu_mem_free(addr);
		hb_bpu_mem_free(addr1);
		return ret;
	}

	ret = memcmp((bpu_addr_t *)addr, (bpu_addr_t *)addr1, size);
	if (ret != 0) {
		printf("BPU  memcpy failed \r\n");
		hb_bpu_mem_free(addr);
		hb_bpu_mem_free(addr1);
		return ret;
	}

	printf("BPU cpy mem successed \r\n");

	hb_bpu_mem_free(addr);
	hb_bpu_mem_free(addr1);

	return 0;
}


// 调用接口，分配内存，并使用拷贝功能进行数据拷贝
hb_bpu_err_t bpu_mem_copy_abnormal_test(uint32_t direction)
{
	hb_bpu_err_t ret;
	uint32_t size; 
	uint32_t i;
	bpu_addr_t addr ;
	bpu_addr_t addr1;

	size = 0x10;

	addr = hb_bpu_mem_alloc(size, BPU_CONHERENCE);
	if (addr == 0) {
		printf("BPU alloc mem failed \r\n");
		return -1;
	}

	addr1 = hb_bpu_cpumem_alloc(size, BPU_CONHERENCE);
	if (addr1 == 0) {
		printf("BPU alloc mem failed \r\n");
		hb_bpu_mem_free(addr);
		return -1;
	}

	memset((bpu_addr_t *)addr , 0, size);
	memset((bpu_addr_t *)addr1, 1, size);

	ret = hb_bpu_memcpy(addr, addr1, size, direction);
	if (ret != 0) {
		printf("BPU  memcpy run failed \r\n");
		hb_bpu_mem_free(addr);
		hb_bpu_cpumem_free(addr1);
		return ret;
	}

	ret = memcmp((bpu_addr_t *)addr, (bpu_addr_t *)addr1, size);
	if (ret != 0) {
		printf("BPU  memcpy failed \r\n");
		hb_bpu_mem_free(addr);
		hb_bpu_cpumem_free(addr1);

		return ret;
	}

	printf("BPU cpy mem successed \r\n");

	hb_bpu_mem_free(addr);
	hb_bpu_cpumem_free(addr1);

	return 0;
}


hb_bpu_err_t bpu_mem_copy_crossing_boundaries_test(uint32_t direction)
{
	hb_bpu_err_t ret;
	uint32_t size;
	uint32_t i;
	bpu_addr_t addr;
	bpu_addr_t addr1;

	size = 0x10;

	addr = hb_bpu_mem_alloc(size, BPU_CONHERENCE);
	if (addr == 0) {
		printf("BPU alloc mem failed \r\n");
		return -1;
	}

	addr1 = hb_bpu_cpumem_alloc(size, BPU_CONHERENCE);
	if (addr1 == 0) {
		printf("BPU alloc mem failed \r\n");
		hb_bpu_mem_free(addr);
		return -1;
	}

	memset((bpu_addr_t *)addr , 0, size);
	memset((bpu_addr_t *)addr1, 1, size);

	ret = hb_bpu_memcpy(addr, addr1, (size * 10), direction);
	if (ret != 0) {
		printf("BPU  memcpy run failed \r\n");
		hb_bpu_mem_free(addr);
		hb_bpu_cpumem_free(addr1);
		return ret;
	}

	ret = memcmp((bpu_addr_t *)addr, (bpu_addr_t *)addr1, size);
	if (ret != 0) {
		printf("BPU  memcpy failed \r\n");
		hb_bpu_mem_free(addr);
		hb_bpu_cpumem_free(addr1);

		return ret;
	}

	printf("BPU cpy mem successed \r\n");

	hb_bpu_mem_free(addr);
	hb_bpu_cpumem_free(addr1);

	return 0;
}


hb_bpu_err_t bpu_mem_copy_invailed_addr_test(uint32_t direction)
{
	hb_bpu_err_t ret;
	uint32_t size;
	uint32_t i;
	bpu_addr_t addr;
	bpu_addr_t addr1;

	size = 0x10;

	addr = hb_bpu_mem_alloc(size, BPU_CONHERENCE);
	if (addr == 0) {
		printf("BPU alloc mem failed \r\n");
		return -1;
	}

	addr1 = 0;

	memset((bpu_addr_t *)addr , 0, size);

	ret = hb_bpu_memcpy(addr, addr1, (size ), direction);
	if (ret != 0) {
		printf("BPU  memcpy run failed \r\n");
		hb_bpu_mem_free(addr);

		return ret;
	}

	ret = memcmp((bpu_addr_t *)addr, (bpu_addr_t *)addr1, size);
	if (ret != 0) {
		printf("BPU  memcpy failed \r\n");
		hb_bpu_mem_free(addr);

		return ret;
	}

	printf("BPU cpy mem successed \r\n");

	hb_bpu_mem_free(addr);

	return 0;
}


// 使用不同flag分配bpu mem内存，使用内存拷贝功能进行不同内存空间的数据copy并对结果进行验证
hb_bpu_err_t bpu_mem_verify_test(uint32_t mem_type)
{
	hb_bpu_err_t ret;
	uint32_t size; 
	uint32_t i;
	bpu_addr_t addr ;
	bpu_addr_t addr1 ;

	if ((mem_type > BPU_CONHERENCE)) {
		printf("Invailed bpu mem type \r\n");
		return (-1);
	}

	size = 0x10;

	addr = hb_bpu_mem_alloc(size, mem_type);
	if (addr == 0) {
		printf("BPU alloc mem failed \r\n");
		return -1;
	}

	addr1 = hb_bpu_mem_alloc(size, mem_type);
	if (addr1 == 0) {
		printf("BPU alloc mem failed \r\n");
		hb_bpu_mem_free(addr);

		return -1;
	}

	memset((bpu_addr_t *)addr,  0, size);
	memset((bpu_addr_t *)addr1, 1, size);
	
	ret = hb_bpu_memcpy(addr, addr1, size, ARM_TO_CNN);
	if (ret != 0) {
		printf("BPU  memcpy run failed \r\n");
		hb_bpu_mem_free(addr);
		hb_bpu_mem_free(addr1);
		return ret;
	}
	
	ret = memcmp((bpu_addr_t *)addr, (bpu_addr_t *)addr1, size);
	if (ret != 0) {
		printf("BPU  memcpy failed \r\n");
		hb_bpu_mem_free(addr);
		hb_bpu_mem_free(addr1);
		
		return ret;
	}

	printf("BPU cpy mem successed \r\n");

	hb_bpu_mem_free(addr);
	hb_bpu_mem_free(addr1);

	return (0);
}

// 分配bpu mem, 调用接口，获取内存分配时的cacheable/coherence 状态
hb_bpu_err_t bpu_mem_cacheable_test(uint32_t status)
{
	uint32_t size; 
	uint32_t mem_status; 
	hb_bpu_err_t ret;

	bpu_addr_t addr;
	uint64_t paddr;

	size = 0x10;

	addr = hb_bpu_mem_alloc(size, status);
	if (addr == 0) {
		printf("BPU alloc mem failed \r\n");
		return -1;
	}

	mem_status = hb_bpu_mem_is_cacheable(addr);
	if (mem_status != status) {
		printf("BPU alloc mem failed \r\n");
		hb_bpu_mem_free(addr);
		return (-1);
	}
	
	hb_bpu_mem_free(addr);

	return (0);
}

// 分配bpu mem, 调用接口，获取bpu mem内存对应的物理内存地址
int32_t bpu_mem_phyaddr_test(uint32_t status)
{
	uint32_t size; 
	uint32_t mem_status; 
	hb_bpu_err_t ret;

	bpu_addr_t addr;
	bpu_addr_t phy_addr;

	size = 0x10;

	addr = hb_bpu_mem_alloc(size, status);
	if (addr == 0) {
		printf("BPU alloc mem failed \r\n");
		return -1;
	}

	phy_addr = hb_bpu_mem_phyaddr(addr);
	if (phy_addr == 0) {
		printf("BPU alloc mem failed \r\n");
		hb_bpu_mem_free(addr);
		return (-1);
	}

	hb_bpu_mem_free(addr);

	return (0);
}

// 调用接口，注册已知物理内存空间为bpu mem
int32_t bpu_mem_register_test(uint32_t flag, uint32_t size)
{
	uint32_t mem_status;
	bpu_addr_t tmp_addr = 0;
	bpu_addr_t addr;
	bpu_addr_t phy_addr;

	addr = hb_bpu_mem_alloc(size, flag);
	if (addr == 0) {
		printf("BPU alloc mem failed \r\n");
		return -1;
	}

	phy_addr = hb_bpu_mem_phyaddr(addr);
	if (phy_addr == 0) {
		printf("BPU alloc mem failed \r\n");
		hb_bpu_mem_free(addr);
		return (-1);
	}

	tmp_addr = hb_bpu_mem_register((void *)phy_addr, size);
	if (tmp_addr <= 0) {
		printf("BPU  mem register failed \r\n");
		hb_bpu_mem_free(addr);	
		return -1;
	}

	hb_bpu_mem_unregister(tmp_addr);
	hb_bpu_mem_free(addr);

	return (0);
}


int32_t bpu_mem_register_invailed_addr_test(uint32_t flag, uint32_t size)
{
	uint32_t mem_status;
	bpu_addr_t tmp_addr = 0;
	bpu_addr_t addr;
	bpu_addr_t phy_addr;
	bpu_addr_t lower_bound = 0x0;
	bpu_addr_t upper_bound = 0xffffffff;
	bpu_addr_t random_number;

	srand(time(NULL));

	random_number = (rand() % (upper_bound - lower_bound + 1)) + lower_bound;

	printf("random addr id: 0x%lx\n", random_number);

	tmp_addr = hb_bpu_mem_register((void *)random_number, size);
	if (tmp_addr <= 0) {
		printf("BPU  mem register failed \r\n");
		return -1;
	}

	hb_bpu_mem_unregister(tmp_addr);

	return (0);
}


int32_t bpu_mem_register_abnormal_test(uint32_t flag, uint32_t size)
{
	uint32_t mem_status; 
	bpu_addr_t tmp_addr  = 0;
	bpu_addr_t tmp_addr1 = 0;
	bpu_addr_t addr;
	bpu_addr_t phy_addr;

	addr = hb_bpu_mem_alloc(size, flag);
	if (addr == 0) {
		printf("BPU alloc mem failed \r\n");
		return -1;
	}
	printf("hb_bpu_mem_register0\n");
	phy_addr = hb_bpu_mem_phyaddr(addr);
	if (phy_addr == 0) {
		printf("BPU alloc mem failed \r\n");
		hb_bpu_mem_free(addr);
		return (-1);
	}
	printf("hb_bpu_mem_register\n");
	//连续对同一个地址映射
	tmp_addr = hb_bpu_mem_register((void *)phy_addr, size);
	if (tmp_addr <= 0) {
		printf("BPU  mem register failed \r\n");
		hb_bpu_mem_free(addr);
		return -1;
	}
	printf("hb_bpu_mem_register2\n");
	tmp_addr1 = hb_bpu_mem_register((void *)phy_addr, size);
	if (tmp_addr1 <= 0) {
		printf("BPU  mem register failed \r\n");
		hb_bpu_mem_unregister(tmp_addr);
		hb_bpu_mem_free(addr);
		return -1;
	}
	printf("hb_bpu_mem_register3\n");
	hb_bpu_mem_unregister(tmp_addr);
	hb_bpu_mem_free(addr);

	return (0);
}

int32_t bpu_mem_register_odd_address_test(uint32_t flag, uint32_t size)
{
	uint32_t mem_status;
	bpu_addr_t tmp_addr = 0;
	bpu_addr_t addr;
	bpu_addr_t phy_addr;

	addr = hb_bpu_mem_alloc((size + 0x01), flag);
	if (addr == 0) {
		printf("BPU alloc mem failed \r\n");
		return -1;
	}

	phy_addr = hb_bpu_mem_phyaddr(addr);
	if (phy_addr == 0) {
		printf("BPU alloc mem failed \r\n");
		hb_bpu_mem_free(addr);
		return (-1);
	}

	tmp_addr = hb_bpu_mem_register((void *)(phy_addr + 0x1), size);
	if (tmp_addr <= 0) {
		printf("BPU  mem register failed \r\n");
		hb_bpu_mem_free(addr);
		return -1;
	}

	hb_bpu_mem_unregister(tmp_addr);
	hb_bpu_mem_free(addr);

	return (0);
}


int32_t bpu_mem_alloc_test(uint32_t flag, uint32_t size)
{
	bpu_addr_t addr;

	addr = hb_bpu_mem_alloc(size, flag);
	if (addr == 0) {
		printf("BPU alloc mem failed \r\n");
		return -1;
	}

	hb_bpu_mem_free(addr);

	return (0);
}

// BPU Framework
// 检查bpu_framework驱动 sysfs 目录
int32_t bpu_framework_sys_test(void)
{
	struct stat st;
	char buffer[BUFF_SIZE] = {0};

	snprintf(buffer, BUFF_SIZE, "/sys/module/bpu_framework");

	if (stat(buffer, &st) == 0 && S_ISDIR(st.st_mode)) {
		printf("%s  directory is exists\n",buffer);
	} else {
		printf("Can not find %s \n",buffer);
		return (-1);
	}

	return (0);
}

// 检查bpu_framework驱动 sysfs 目录下core_num值
int32_t bpu_framework_sys_core_num_test(void)
{
	FILE *fp;
	int32_t core_num;
	char buffer[BUFF_SIZE] = {0};

	snprintf(buffer, BUFF_SIZE, "/sys/devices/system/bpu/core_num");

	if (access(buffer, F_OK) != -1) {
		printf("%s \n", buffer);
	} else {
		printf("Can't find  %s \n", buffer);
		return (-1);
	}

	snprintf(buffer, BUFF_SIZE, "cat /sys/devices/system/bpu/core_num");
	fp = popen(buffer,"r");
	if (!fp) {
		printf("BPU get bpu core num failed \n");
		return (-1);
	}

	while (fgets(buffer, sizeof(buffer), fp) != NULL) {
		core_num = atoi(buffer);
		printf("core_num is %d \r\n",core_num);
		pclose(fp);
		return core_num;
	}

	pclose(fp);

	return (-1);
}

// 检查bpu_framework驱动 sysfs 目录下ratio值
int32_t bpu_framework_sys_ratio_test(void)
{
	FILE *fp;
	int32_t ratio;
	char buffer[BUFF_SIZE] = {0};

	snprintf(buffer, BUFF_SIZE, "/sys/devices/system/bpu/ratio");

	if (access(buffer, F_OK) != -1) {
		printf("%s \n", buffer);
	} else {
		printf("Can't find  %s \n", buffer);
		return (-1);
	}

	snprintf(buffer, BUFF_SIZE, "cat /sys/devices/system/bpu/ratio");
	fp = popen(buffer,"r");
	if (!fp) {
		printf("BPU get bpu sys failed \n");
		return (-1);
	}

	while (fgets(buffer, sizeof(buffer), fp) != NULL) {
		ratio = atoi(buffer);
		printf("ratio is %d \r\n",ratio);
		pclose(fp);
		return ratio;
	}

	pclose(fp);

	return (-1);
}

// 检查bpu_framework驱动 sysfs 目录下group使用情况
int32_t bpu_framework_group_ratio_test(void)
{
	FILE *fp;
	int32_t group;
	char buffer[BUFF_SIZE] = {0};

	snprintf(buffer, BUFF_SIZE, "/sys/devices/system/bpu/group");

	if (access(buffer, F_OK) != -1) {
		printf("access %s failed\n", buffer);
	} else {
		printf("Can't find  %s \n", buffer);
		return (-1);
	}

	snprintf(buffer, BUFF_SIZE, "cat /sys/devices/system/bpu/group");
	fp = popen(buffer,"r");
	if (!fp) {
		printf("BPU get bpu sys failed \n");
		return (-1);
	}

	while (fgets(buffer, sizeof(buffer), fp) != NULL) {
		group = atoi(buffer);
		printf("group is %d \r\n",group);
		pclose(fp);
		return group;
	}

	pclose(fp);

	return (-1);

}


// 将bpu_core编译为模块，进行加载/卸载操作
int32_t bpu_core_module_insmod_test(const char *module_name, int action )
{
	char command[BUFF_SIZE];

	if (action != 0 && action != 1) {
		printf("Invalid action. Please provide 0 for unload or 1 for load.\n");
		return 1;
	}

	if (action == 0) {
		snprintf(command, sizeof(command), "rmmod %s", module_name);
		printf("Attempting to unload module %s\n", module_name);
	} else {
		snprintf(command, sizeof(command), "insmod %s", module_name);
		printf("Attempting to load module %s\n", module_name);
	}

	// Execute the command
	int result = system(command);
	if (result == 0) {
		if (action == 0)
			printf("Module %s unloaded successfully\n", module_name);
		else
			printf("Module %s loaded successfully\n", module_name);
		return 0;
	} else {
		if (action == 0)
			printf("Failed to unload module %s\n", module_name);
		else
			printf("Failed to load module %s\n", module_name);
		return 1;
	}

	return 0;
}

// 检查bpu_core 驱动sysfs 目录
int32_t bpu_core_module_test(void)
{
	struct stat st;
	char buffer[BUFF_SIZE] = {0};

	snprintf(buffer, BUFF_SIZE, "/sys/module/bpu_cores");

	if (stat(buffer, &st) == 0 && S_ISDIR(st.st_mode)) {
		printf("%s  directory is exists\n",buffer);
	} else {
		printf("Can not find %s \n",buffer);
		return (-1);
	}

	return (0);
}

// 检查bpu 驱动sysfs 目录
int32_t bpu_core_sys_test(uint32_t core_index)
{
	struct stat st;
	char buffer[BUFF_SIZE] = {0};

	snprintf(buffer, BUFF_SIZE, "/sys/devices/system/bpu/bpu%d",core_index);

	if (stat(buffer, &st) == 0) {
		printf("%s  directory is exists\n",buffer);
	} else {
		printf("Can not find %s \n",buffer);
		return (-1);
	}

	return (0);
}

// 使用bpu_core sysfs 节点，获取已处理task的运行情况
int32_t bpu_core_task_time_test(uint32_t core_index ,char *sys_name)
{
	FILE *fp;
	int32_t ret;
	char buffer[BUFF_SIZE] = {0};

	snprintf(buffer, BUFF_SIZE, "/sys/devices/system/bpu/bpu%d/%s",core_index, sys_name);

	// 检查设备节点是否存在
	if (access(buffer, F_OK) != -1) {
		printf("%s \n", buffer);
	} else {
		printf("Can't find  %s \n", buffer);
		return (-1);
	}

	snprintf(buffer, BUFF_SIZE, "cat /sys/devices/system/bpu/bpu%d/%s",core_index, sys_name);
	fp = popen(buffer,"r");
	if (!fp) {
		printf("BPU get bpu sys failed \n");
		return (-1);
	}

	while (fgets(buffer, sizeof(buffer), fp) != NULL) {
		printf("%s", buffer);
	}

	pclose(fp);

	return (0);
}


// 对devicetree中不同bpu 节点进行使能配置，检查bpu驱动驱动加载情况
int32_t bpu_core_dts_test(uint32_t core_index)
{
	FILE *fp;
	uint32_t temp = 0;
	struct stat st;
	char buffer[BUFF_SIZE] = {0};

	snprintf(buffer, BUFF_SIZE, "/proc/device-tree/soc/bpu@28108000/");

	if ((stat(buffer, &st) == 0) && S_ISDIR(st.st_mode)) {
		printf("%s  directory is exists\n",buffer);
	} else {
		printf("Can not find %s \n",buffer);
		return (-1);
	}

	snprintf(buffer, BUFF_SIZE, "/sys/devices/system/bpu/bpu0/power_enable");
	if (access(buffer, F_OK) != -1) {
		printf("%s \n", buffer);
	} else {
		printf("Can't find  %s \n", buffer);
		return (-1);
	}

	snprintf(buffer, BUFF_SIZE, "echo 1 >/sys/devices/system/bpu/bpu%d/power_enable",core_index);
	fp = popen(buffer,"r");
	if (!fp) {
		printf("BPU get bpu sys failed \n");
		return (-1);
	}

	while (fgets(buffer, sizeof(buffer), fp) != NULL) {
		printf("%s", buffer);
	}

	pclose(fp);

	snprintf(buffer, BUFF_SIZE, "echo 0 >/sys/devices/system/bpu/bpu%d/power_enable",core_index);
	fp = popen(buffer,"r");
	if (!fp) {
		printf("BPU get bpu sys failed \n");
		return (-1);
	}

	while (fgets(buffer, sizeof(buffer), fp) != NULL)
	{
		printf("%s", buffer);
	}
	pclose(fp);
	return (0);
}

// 通过调试方式，获取bpu core与acore之间交互时间差
int32_t bpu_comm_acore_delay_test(uint32_t core_index)
{
	FILE *fp;
	int32_t ret;
	int32_t temp = 0;
	char buffer[BUFF_SIZE] = {0};
	hb_bpu_core_t core;

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		printf("Open bpu core failed\n");
		return (-1);
	}

	snprintf(buffer, BUFF_SIZE, "/sys/devices/system/bpu/bpu%d/test",core_index);

	// 检查设备节点是否存在
	if (access(buffer, F_OK) != -1) {
		printf("%s \n", buffer);
	} else {
		printf("Can't find  %s \n", buffer);
		return (-1);
	}

	snprintf(buffer, BUFF_SIZE, "echo 1 > /sys/devices/system/bpu/bpu%d/test",core_index);
	fp = popen(buffer,"r");
	if (!fp) {
		printf("BPU get bpu sys failed \n");
		return (-1);
	}

	while (fgets(buffer, sizeof(buffer), fp) != NULL)
	{
		printf("%s", buffer);
		if (strstr(buffer, "Pass") != NULL) {
			temp++;
		}
	}

	pclose(fp);

	ret = hb_bpu_core_close(core);
	if (ret < 0) {
		printf("BPU close core failed core num is %d\n ",core_index);
		return (-1);
	}


	// if (temp == 0) {
	//	 printf("BPU test acore -> riscv delay failed \n ");
	//	 return (-1);
	// }

	return (0);
}



//BPU MAIN
// acore启动bpu riscv启动无异常，驱动过程串口log可以打印信息
int32_t bpu_fw_boot_test(uint32_t core_index)
{
	FILE *fp;
	int32_t ret = 0 ;
	int32_t temp = 0 ;
	char buffer[BUFF_SIZE] = {0};
	hb_bpu_core_t core;

	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != BPU_OK) {
		printf("Open bpu core failed\n");
		return (-1);
	}

	snprintf(buffer, BUFF_SIZE, "/proc/bpu%d_msg",core_index);

	// 检查设备节点是否存在
	if (access(buffer, F_OK) != -1) {
		printf("%s \n", buffer);
	} else {
		printf("Can't find  %s \n", buffer);
		(void)hb_bpu_core_close(core);
		return (-1);
	}

	snprintf(buffer, BUFF_SIZE, "echo \"0x21001000c4 8 0\" > /sys/devices/system/bpu/bpu%d/hw_debug",core_index);
	fp = popen(buffer, "r");
	if (!fp) {
		printf("BPU echo failed \n");
		(void)hb_bpu_core_close(core);
		return (-1);
	}

	pclose(fp);

	snprintf(buffer, BUFF_SIZE, "cat /proc/bpu%d_msg",core_index);

	fp = popen(buffer, "r");
	if (!fp) {
		printf("BPU get bpu sys failed \n");
		(void)hb_bpu_core_close(core);
		return (-1);
	}

	while (fgets(buffer, sizeof(buffer), fp) != NULL) {
		printf("%s", buffer);
		temp++;
	}

	if (temp == 0) {
		printf("Riscv log test failed \r\n");
		pclose(fp);
		(void)hb_bpu_core_close(core);
		return (-1);
	}

	pclose(fp);
	(void)hb_bpu_core_close(core);

	return (0);
}


// 调试方式测试调频功能
hb_bpu_err_t bpu_fw_frq_test(uint32_t core_index, int32_t level)
{
	hb_bpu_err_t ret; 
	int32_t temp;
	hb_bpu_core_t core;

	ret = hb_bpu_core_open(&core, (0x1 << core_index), 0);
	if (ret != BPU_OK) {
		printf("Open bpu core failed\n");
		return (-1);
	}

	ret = hb_bpu_set_frq_level(core_index, level);
	if (ret != BPU_OK) {
		printf("BPU set frq failed \n");
		(void)hb_bpu_core_close(core);
		return (-1);
	}

	ret = hb_bpu_get_frq_level(core_index, &temp);
	if (ret != BPU_OK) {
		printf("BPU get frq failed \n");
		(void)hb_bpu_core_close(core);
		return (-1);
	}

	if (temp != level) {
		printf("BPU set frq failed \n");
		(void)hb_bpu_core_close(core);
		return (-1);
	}
	(void)hb_bpu_core_close(core);
	return 0;
}
/**********************************TODO*********************************************/
// 系统执行suspend/resume操作后，bpu程序工作正常
int32_t bpu_core_suspend_test(void)
{
	//TODO
	int32_t ret;
	ret = check_bpu_module_insmod();
	if (ret < 0) {
		return ret;
	}
	return (0);
}


// 调用接口, 对指定bpu core进行开关时钟操作
int32_t bpu_set_clock_test(void)
{
	uint64_t val;
	//TODO
	int32_t ret;
	ret = check_bpu_module_insmod();
	if (ret < 0) {
		return ret;
	}
	hb_bpu_get_clk(0, &val);

	return 0;
}


// 构造bpu报错场景，触发错误现场记录功能
int32_t bpu_fault_test(void)
{
	int32_t ret;
	ret = check_bpu_module_insmod();
	if (ret < 0) {
		return ret;
	}
	//TODO
	return (0);
}


// 构造bpu framework报错，检查是否能够将错误上报诊断
int32_t bpu_framework_fault_test(void)
{
	int32_t ret;
	ret = check_bpu_module_insmod();
	if (ret < 0) {
		return ret;
	}
//TODO
	return (0);
}


// PAC模式下，运行bpu task处理流程测试
int32_t bpu_pac_test(void)
{
	int32_t ret;
	ret = check_bpu_module_insmod();
	if (ret < 0) {
		return ret;
	}
	//TODO
	return (0);
}

// 调用接口，分配/释放bpu core可访问的内存空间
int32_t bpu_pac_alloc_test(void)
{
	int32_t ret;
	ret = check_bpu_module_insmod();
	if (ret < 0) {
		return ret;
	}
	//TODO
	return (0);
}


// 构造bpu mem使用报错，检查是否能够将错误上报诊断
int32_t bpu_mem_fault_test(void)
{
	int32_t ret;
	ret = check_bpu_module_insmod();
	if (ret < 0) {
		return ret;
	}

	return (0);
}

// 构造bpu core驱动报错，检查是否能够将错误上报诊断
int32_t bpu_core_fault_test(void)
{
	int32_t ret;
	ret = check_bpu_module_insmod();
	if (ret < 0) {
		return ret;
	}
//TODO
	return (0);
}

// BPU HW IO
// 测试多core使用bpu
int32_t bpu_hw_io_multi_core_test(void)
{
	int32_t ret;
	ret = check_bpu_module_insmod();
	if (ret < 0) {
		return ret;
	}
//TODO
	return (0);
}

/*
* TODO
*/
// 构造bpu hw io报错，检查是否能够将错误上报诊断
int32_t bpu_hw_io_fault_test(void)
{
	int32_t ret;
	ret = check_bpu_module_insmod();
	if (ret < 0) {
		return ret;
	}
//TODO
	return (0);
}

// BPU STL
// 根据芯片注册测试能力，构造stl注册测试
int32_t bpu_stl_inject_test(void)
{
	int32_t ret;
	ret = check_bpu_module_insmod();
	if (ret < 0) {
		return ret;
	}
//TODO
	return (0);
}

// BPU COMM
// 通过调试方式，获取bpu core之间交互时间差
int32_t bpu_comm_cores_delay_test(void)
{
	int32_t ret;
	ret = check_bpu_module_insmod();
	if (ret < 0) {
		return ret;
	}
//TODO
	return (0);
}

//BPU MEM
// 通过fw的测试接口, 1. 测试fw内存分配；
// 2. 获取smmu映射地址；3. 切换coherency内存通路
int32_t bpu_fw_mem_test(void)
{
	int32_t ret;
	ret = check_bpu_module_insmod();
	if (ret < 0) {
		return ret;
	}
//TODO
	return (0);
}

// 通过fw的测试接口，触发vmid切换smmu映射
int32_t bpu_fw_vm_mem_test(void)
{
	int32_t ret;
	ret = check_bpu_module_insmod();
	if (ret < 0) {
		return ret;
	}
//TODO
	return (0);
}

// 通过fw的测试接口，测试l2dma地址转换功能和接口
int32_t bpu_fw_dma_mem_test(void)
{
	int32_t ret;
	ret = check_bpu_module_insmod();
	if (ret < 0) {
		return ret;
	}
//TODO
	return (0);
}

// acore hypervisor配置riscv启动
int32_t bpu_fw_hp_boot_test(void)
{
	int32_t ret;
	ret = check_bpu_module_insmod();
	if (ret < 0) {
		return ret;
	}
//TODO
	return (0);
}

// 调试方式关闭喂狗, 验证bpu core是否重启
int32_t bpu_fw_watchdog_test(uint32_t core_index)
{
	FILE *fp;
	int32_t ret = 0 ;
	char buffer[BUFF_SIZE] = {0};
	hb_bpu_core_t core;

	snprintf(buffer, BUFF_SIZE, "echo 1 >/sys/devices/system/bpu/bpu%d/power_enable",core_index);
	fp = popen(buffer, "r");
	if (!fp) {
		printf("BPU echo failed \n");

		return (-1);
	}

	pclose(fp);

	snprintf(buffer, BUFF_SIZE, "echo 7 >/sys/devices/system/bpu/bpu%d/test",core_index);
	fp = popen(buffer, "r");
	if (!fp) {
		printf("BPU echo failed \n");

		return (-1);
	}
	printf("############# BPU fw watch dog reset ################\n");

	sleep(10);
	pclose(fp);
	ret = hb_bpu_core_open(&core, 0x1, 0);
	if (ret != 0) {
		printf("BPU open  valid core failed ,open failed core mask is %d\n ",0x1);
		return (-1);
	}

	(void)hb_bpu_core_close(core);
	printf("############# BPU fw watch dog reset finished################\n");
	
	return (0);
}

// 调试方式触发riscv异常，测试异常是否能够上报
int32_t bpu_fw_fault_test(void)
{
	int32_t ret;
	ret = check_bpu_module_insmod();
	if (ret < 0) {
		return ret;
	}
//TODO
	return (0);
}

// 调试方式触发crash， 保存riscv异常现场
int32_t bpu_fw_crash_test(void)
{
	int32_t ret;
	ret = check_bpu_module_insmod();
	if (ret < 0) {
		return ret;
	}
//TODO
	return (0);
}

// 通过调试方式，1.测试riscv状态统计信息；2.测试时间同步；3.测试获取当前运行频率
int32_t bpu_fw_main_misc_test(void)
{
	int32_t ret;
	ret = check_bpu_module_insmod();
	if (ret < 0) {
		return ret;
	}
//TODO
	return (0);
}

// 调试方式测试piopt功能
int32_t bpu_fw_piopt_test(void)
{
	int32_t ret;
	ret = check_bpu_module_insmod();
	if (ret < 0) {
		return ret;
	}
//TODO
	return (0);
}

// 通过BPU FW注入接口触发注入测试
int32_t bpu_fw_stl_test(void)
{
	int32_t ret;
	ret = check_bpu_module_insmod();
	if (ret < 0) {
		return ret;
	}
//TODO
	return (0);
}

