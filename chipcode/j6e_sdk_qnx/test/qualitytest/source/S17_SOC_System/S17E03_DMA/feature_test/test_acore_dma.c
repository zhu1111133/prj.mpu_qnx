/*
 * Copyright (c) 2023 Horizon Robotics. All Rights Reserved.
 * @brief This file is primarily used for user space testing of the DMA memory-to-memory driver.
 * The purpose is to load as a module.
 * @date 25/NOV/2023
 * @author liying.wang
 */

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <pthread.h>
#include <fcntl.h>
#include <getopt.h>
#include <stdint.h>
#include "hbmem.h"
#include "hb_mem_mgr.h"
#include "test_acore_dma_utils.h"
/*
 * Use export TESTLOGLEVEL=xx to control the level (0~4)
 */
#include "../../../../common/include/common_log.h"
#define ALIGN16(x) (((x) + 15) & ~15)
#define TAG "test_acore_dma"


#define DMA_MAX_DEVICE 2


//#ifdef J6E_SOC
	#define DMA_DEV1_MAX_CHN 2
	#define DMA_DEV2_MAX_CHN 2
	//#define DMA_DEV2_MAX_CHN 2
//#endif

#ifdef J6P_SOC
	#define DMA_DEV1_MAX_CHN 2
	#define DMA_DEV2_MAX_CHN 2
#endif


/* Define the cpy_size size copied in DMA transfer */
#define DEV1_BUF_SIZE 262144       //256kb
#define DEV2_BUF_SIZE_MAX 3145728  //3M
#define DEV2_BUF_SIZE_TEST 131072  //128kb
//#define DEV2_BUF_SIZE 524288       //512kb

#ifndef BIT
#define BIT(n)  (1UL << (n))
#endif


uint32_t test_chn=0; //J6E:dev0 0-1bit, dev1 2-3bit； J6P: dev0 0-3bit, dev1 4-7bit
uint32_t test_loop=1;
uint32_t test_dma_direct=0; //0: mem_to_mem, 1: mem_to_dev, 2: dev_to_mem
uint32_t test_buf_alloc=0; //0: dma_alloc_coherent, 1: dma_pool, 2: api, kmalloc
uint32_t test_buf_map=0; //0: dma_map_page, 1: dma_map_single
uint32_t max_buf_size=0; //0: test dma transfer: dma1 not max buf size, 1: dma1 use max buf size
int32_t test_dma_pace=-1; //DMA transfer address space. 0: DDR->SRAM, 1: SRAM->DDR, 2: DDR->DDR, 3: SRAM->SRAM

#define MAX_DMA_DATA 1000  //Defines the maximum number of DMA data structures
/* Define an array in the global scope to store the allocated memory addresses */
void *dma_buffer_addr[MAX_DMA_DATA];

typedef struct dma_data_s{
	int fd;
	uint32_t dev_id;
	uint32_t chn_id;
	uint32_t block_size; //the size of a contiguous memory block processed in one DMA transfer.
	uint32_t cpy_size; //The size of the actual data to be copied during a memory-to-memory transfer.
	char* test_data; //data used for memory-to-memory test
	uint32_t loops;
	pthread_t thid;
	uint32_t direct;
	uint32_t buf_alloc;
	uint32_t buf_map;
	uint32_t dma_place; //DMA transfer address space. 0: DDR->SRAM, 1: SRAM->DDR, 2: DDR->DDR, 3: SRAM->SRAM
}dma_data_t;

/*
 * Fills the character array with a contiguous sequence of characters starting with the letter 'A'.
 */

//用hb_get_hwrng
int32_t random_data(char *buf, uint32_t size)
{
	for(int i=0; i<size; i++) {
		buf[i] = (char)(random() % 256);
	}
	return 0;
}

/*
 * Generate test data
 */
int32_t gen_test_data_new(dma_data_t *data, uint32_t cnt)
{
	hb_mem_common_buf_t dma_buffer;
	if (cnt > MAX_DMA_DATA) {
		test_err(TAG, "Test data count exceeds max limit.");
		return -1;
	}
	for(int i = 0; i < cnt; i++) {
		data[i].cpy_size = ALIGN16(data[i].cpy_size);
		hb_mem_alloc_com_buf(data[i].cpy_size, HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN, &dma_buffer);
		data[i].test_data = dma_buffer.virt_addr;
		random_data(data[i].test_data, data[i].cpy_size);
		/* Save the allocated memory addresses into an array */
		dma_buffer_addr[i] = dma_buffer.virt_addr;
	}
	return 0;
}

int32_t free_test_data_new(dma_data_t *data, uint32_t cnt)
{
	for(int i = 0; i < cnt; i++) {
		hb_mem_free_buf_with_vaddr((uint64_t)(dma_buffer_addr[i]));
	}
	return 0;
}

/*
 * Tested DMA's memory-to-memory transfer under different conditions,
 * and verified the correctness of the transfer by comparing the read and written data.
 */
void* mem_to_mem_worker(void *arg){
	hb_mem_common_buf_t dma_buffer;
	unsigned int crc = 0, crc2 = 0;
	dma_data_t *info = (dma_data_t *)arg;
	uint32_t cnt=0;
	int32_t buf_num=0, buf_num2=0;
	uint8_t* read_buf=NULL;
	test_debug(TAG, "mem_to_mem_worker start! thid=%lu, dev_id=dma%u, chn_id=%u, block_size=%d, cpy_size=%d, test_data[0]=%c", info->thid, info->dev_id, info->chn_id, info->block_size, info->cpy_size, info->test_data[0]);
	if((info->dev_id != 0) && (info->dev_id != 1) && (info->dev_id != 2)) {
		test_err(TAG, "info->dev_id=dma%d, error!  mem_to_mem_worker TEST FAILED!", info->dev_id);
		return NULL;
	}

	while(cnt < info->loops) {
		test_debug(TAG, "test_loop=%u, cnt=%u, thid=%lu", info->loops, cnt, info->thid);
		buf_num = alloc_buffer(info->fd, info->cpy_size, info->buf_alloc);
		if (buf_num < 0) {
			test_err(TAG, "Failed to allocate buffer");
			return NULL;
		}
		test_debug(TAG, "alloc buffer buf_num:%d", buf_num);
		write_data(info->fd, buf_num, info->test_data, info->cpy_size);
		crc = crc32((unsigned char *)info->test_data, info->cpy_size);

		int ret = hb_mem_alloc_com_buf(info->cpy_size, HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN, &dma_buffer);
		if (ret < 0) {
			test_err(TAG, "Failed to allocate DMA buffer");
			goto cleanup;
		}
		read_buf = (uint8_t*)dma_buffer.virt_addr;
		test_debug(TAG, "read_buf = %p", read_buf);
		read_data(info->fd, buf_num, read_buf, info->cpy_size);

		crc2 = crc32((unsigned char *)read_buf, info->cpy_size);
		if (crc != crc2) {
			test_err(TAG, "read and write data CRC check fail.  dev_id=dma%d, chn_id=%d", info->dev_id, info->chn_id);
			goto cleanup;
		}else{
			test_pass(TAG, "read and write data CRC check pass.  dev_id=dma%d, chn_id=%d", info->dev_id, info->chn_id);
		}

		buf_num2 = alloc_buffer(info->fd, info->cpy_size, info->buf_alloc);
		if (buf_num2 < 0) {
			goto cleanup;
		}
		test_debug(TAG, "alloc buffer buf_num2:%d", buf_num2);
		copy_buffer(info->fd, buf_num, buf_num2, info->cpy_size, info->dev_id, info->chn_id);
		read_data(info->fd, buf_num2, read_buf, info->cpy_size);
		crc2 = crc32((unsigned char *)read_buf, info->cpy_size);

		if (crc != crc2) {
			test_err(TAG, "mem_to_mem_worker copy_buffer CRC check fail.  dev_id=dma%d, chn_id=%d", info->dev_id, info->chn_id);
			goto cleanup;

		}else{
			test_pass(TAG, "mem_to_mem_worker copy_buffer CRC check pass.  dev_id=dma%d, chn_id=%d", info->dev_id, info->chn_id);
		}
		hb_mem_free_buf_with_vaddr((uint64_t)dma_buffer.virt_addr);
		read_buf=NULL;
		free_buffer(info->fd, buf_num, info->buf_alloc);
		free_buffer(info->fd, buf_num2, info->buf_alloc);
		test_debug(TAG, "mem_to_mem_worker done!!!");
		cnt++;
		continue;

	cleanup:
		if (dma_buffer.virt_addr) {
			hb_mem_free_buf_with_vaddr((uint64_t)dma_buffer.virt_addr);
		}
		if (buf_num >= 0) {
			free_buffer(info->fd, buf_num, info->buf_alloc);
		}
		if (buf_num2 >= 0) {
			free_buffer(info->fd, buf_num2, info->buf_alloc);
		}
		cnt++;
	}
	return NULL;
}



// Test DMA to transfer data in different address spaces.
void* test_dma_pace_func(void *arg) {
	unsigned int crc = 0, crc2 = 0;
	hb_mem_common_buf_t dma_buffer_src, dma_buffer_dest;
	dma_data_t *info = (dma_data_t *)arg;
	int32_t src_addr=0, dest_addr=0;
	uint32_t cnt=0;
	test_debug(TAG, "test_dma_pace_func start! thid=%lu, dev_id=dma%d, chn_id=%d, block_size=%d, cpy_size=%d, test_data[0]=%c", info->thid, info->dev_id, info->chn_id, info->block_size, info->cpy_size, info->test_data[0]);
	if((info->dev_id != 0) && (info->dev_id != 1) && (info->dev_id != 2)){
		test_err(TAG, "info->dev_id=dma%d, error!  mem_to_mem_worker ended!", info->dev_id);
		return NULL;
	}
	while(cnt < info->loops)
	{
		test_debug(TAG, "test_loop=%u, cnt=%u, thid=%lu", info->loops, cnt++, info->thid);
		switch (test_dma_pace) {
			case 0:  // DDR -> SRAM
				hb_mem_alloc_com_buf(ALIGN16(info->cpy_size), HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_RESERVERD, &dma_buffer_src);
				src_addr = dma_buffer_src.phys_addr;
				test_debug(TAG, "alloc buffer src_addr:%d", src_addr);
				hb_mem_alloc_com_buf(ALIGN16(info->cpy_size), HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_SRAM, &dma_buffer_dest);
				dest_addr = dma_buffer_dest.phys_addr;
				test_debug(TAG, "alloc buffer dest_addr:%d", dest_addr);
				break;
			case 1:  // SRAM -> DDR
				hb_mem_alloc_com_buf(ALIGN16(info->cpy_size), HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_SRAM, &dma_buffer_src);
				src_addr = dma_buffer_src.phys_addr;
				test_debug(TAG, "alloc buffer src_addr:%d", src_addr);
				hb_mem_alloc_com_buf(ALIGN16(info->cpy_size), HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_RESERVERD, &dma_buffer_dest);
				dest_addr = dma_buffer_dest.phys_addr;
				test_debug(TAG, "alloc buffer dest_addr:%d", dest_addr);
				break;
			case 2:  // DDR -> DDR
				hb_mem_alloc_com_buf(ALIGN16(info->cpy_size), HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_RESERVERD, &dma_buffer_src);
				src_addr = dma_buffer_src.phys_addr;
				test_debug(TAG, "alloc buffer src_addr:%d", src_addr);
				hb_mem_alloc_com_buf(ALIGN16(info->cpy_size), HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_RESERVERD, &dma_buffer_dest);
				dest_addr = dma_buffer_dest.phys_addr;
				test_debug(TAG, "alloc buffer dest_addr:%d", dest_addr);
				break;
			case 3:  // SRAM -> SRAM
				hb_mem_alloc_com_buf(ALIGN16(info->cpy_size), HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_SRAM, &dma_buffer_src);
				/* Determine whether the allocated memory meets expectations */
				src_addr = dma_buffer_src.phys_addr;
				test_debug(TAG, "alloc buffer src_addr:%d", src_addr);
				hb_mem_alloc_com_buf(ALIGN16(info->cpy_size), HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_SRAM, &dma_buffer_dest);
				dest_addr = dma_buffer_dest.phys_addr;
				test_debug(TAG, "alloc buffer dest_addr:%d", dest_addr);
				break;
			default:
				test_err(TAG, "Invalid test_dma_pace value: %d", test_dma_pace);
				return NULL;
		}

		/* DMA memory copy in different address spaces. */
		write_data(info->fd, src_addr, info->test_data, info->cpy_size);
		crc = crc32((unsigned char *)info->test_data, info->cpy_size);
		copy_buffer(info->fd, src_addr, dest_addr, info->cpy_size, info->dev_id, info->chn_id);
		crc2 = crc32((unsigned char *)dest_addr, info->cpy_size);
		if (crc != crc2) {
			test_err(TAG, "test_dma_pace_func copy_buffer CRC check fail.  dev_id=dma%d, chn_id=%d", info->dev_id, info->chn_id);
			return NULL;
		}else{
			test_pass(TAG, "test_dma_pace_func copy_buffer CRC check pass.  dev_id=dma%d, chn_id=%d", info->dev_id, info->chn_id);
		}
		hb_mem_free_buf_with_vaddr((uint64_t)dma_buffer_src.virt_addr);
		hb_mem_free_buf_with_vaddr((uint64_t)dma_buffer_dest.virt_addr);
		cnt++;
	}
	test_debug(TAG, "Test different address space MDMA transmission done");
	return NULL;
}

void test_parse_opts(int argc, char *argv[]){
	int cmd_ret;
	while(1){
		static const char short_opts[] = "c:l:d:a:m:s:p:";
		static const struct option long_opts[] = {
			{"test_chn", 		   1, 0, 'c'},
			{"test_loop", 		   1, 0, 'l'},
			{"test_dma_direct",    1, 0, 'd'},
			{"test_buf_alloc", 	   1, 0, 'a'},
			{"test_buf_map", 	   1, 0, 'm'},
			{"max_buf_size", 	   1, 0, 's'},
			{"test_dma_pace",      1, 0, 'p'},
			{ 0, 0, 0, 0 } // Correct termination of long options structure
		};
		cmd_ret = getopt_long(argc, argv, short_opts, long_opts, NULL);
		if(cmd_ret == -1){
			break;
		}
		switch(cmd_ret){
			case 'c':
				test_chn = atoi(optarg);
				break;
			case 'l':
				test_loop = atoi(optarg);
				break;
			case 'd':
				test_dma_direct = atoi(optarg);
				break;
			case 'a':
				test_buf_alloc = atoi(optarg);
				break;
			case 'm':
				test_buf_map = atoi(optarg);
				break;
			case 's':
				max_buf_size = atoi(optarg);
				break;
			case 'p':
				test_dma_pace = atoi(optarg);
				break;
		default:
			test_debug(TAG, "Unknown option: %c\n", cmd_ret);
			exit(-1);
		}
	}
}

void print_info(void) {
    test_debug(TAG, "Usage: test_acore_dma <options>\n"
			"Options:\n"
			"	-c, --channel <channel number>   Specify channel number (default: 0)\n"
			"	-l, --loop <number of loops>     Specify number of loops (default: 1)\n"
			"	-d, --direct <0 or 1>            Enable or disable direct mode (default: 0)\n"
			"	-b, --buf_alloc <0 or 1>         Enable or disable buffer allocation (default: 0)\n"
			"	-m, --buf_map <0 or 1>           Enable or disable buffer mapping (default: 0)\n"
			"	-p, --dma_pace <pace value>      Specify DMA pace (default: -1)\n"
			"	-h, --help                       Display this help message\n");
}

void print_param_info(){
	test_debug(TAG, "test_chn=%d, test_loop=%d", test_chn, test_loop);
	for(int i=0; i<DMA_DEV1_MAX_CHN; i++){
		if(BIT(i)&test_chn){
			test_debug(TAG, "test: dma0_chn%d", i);
		}
	}
	for(int i=0; i<DMA_DEV2_MAX_CHN; i++){
		if(BIT(i+DMA_DEV1_MAX_CHN)&test_chn){
			test_debug(TAG, "test: dma1_chn%d", i);
		}
	}
	/* for(int i=0; i<DMA_DEV2_MAX_CHN; i++){
		//Check if the i-th bit of test_chn is set to 1
		if(BIT(i)&test_chn){
			test_debug(TAG, "test: dma2_chn%d", i);
		}
	}*/
}


int main(int argc, char *argv[]){
	int fd;
	int ret = 0;
	/* Define the size of DMA channel block_size */
	int dma1_chn_size[4] = {65535, 131072, 65535, 131072};
	int dma2_chn_size[4] = {65535, 4194304, 131072, 131072};
	//int dma2_chn_size[2] = {65536, 262144};

	if(argc<2){
		print_info();
		exit(1);
	}
	test_parse_opts(argc, argv);
	print_param_info();

	fd = open("/dev/j6_dma_test", O_RDWR);
	test_debug(TAG, "fd=%d", fd);
	if (fd < 0) {
		perror("Unable to open /dev/j6_dma_test");
		free_all(fd, test_buf_alloc);
		exit(1);
	}

	dma_data_t dma1_data[DMA_DEV1_MAX_CHN]={0};
	dma_data_t dma2_data[DMA_DEV2_MAX_CHN]={0};
	//dma_data_t dma2_data[DMA_DEV2_MAX_CHN]={0};

	for(int i=0; i<DMA_DEV1_MAX_CHN; i++){
		dma1_data[i].fd = fd;
		dma1_data[i].dev_id = 1;
		dma1_data[i].chn_id = i;
		dma1_data[i].block_size = dma1_chn_size[i];
		dma1_data[i].cpy_size = ALIGN16(DEV1_BUF_SIZE);
		dma1_data[i].loops = test_loop;
		dma1_data[i].direct = test_dma_direct;
		dma1_data[i].buf_alloc = test_buf_alloc;
		dma1_data[i].buf_map = test_buf_map;
	}

	for(int i=0; i<DMA_DEV2_MAX_CHN; i++){
		dma2_data[i].fd = fd;
		dma2_data[i].dev_id = 2;
		dma2_data[i].chn_id = i;
		/*
		 * max_buf_size == 0 means that the user does not specify a specific buffer size,
		 * then use DEV2_BUF_SIZE_TEST as the DMA device 1 buffer size.
		 */
		if(max_buf_size == 0){
			dma2_data[i].cpy_size = ALIGN16(DEV2_BUF_SIZE_TEST);
			dma2_data[i].block_size = ALIGN16(DEV2_BUF_SIZE_TEST);
		}
		else{
			dma2_data[i].cpy_size = ALIGN16(DEV2_BUF_SIZE_MAX);
			dma2_data[i].block_size = ALIGN16(DEV2_BUF_SIZE_MAX);
		}
		dma2_data[i].loops = test_loop;
		dma2_data[i].direct = test_dma_direct;
		dma2_data[i].buf_alloc = test_buf_alloc;
		dma2_data[i].buf_map = test_buf_map;
	}
	/*
	for(int i=0; i<DMA_DEV2_MAX_CHN; i++){
		dma2_data[i].fd = fd;
		dma2_data[i].dev_id = 2;
		dma2_data[i].chn_id = i;
		dma2_data[i].block_size = dma2_chn_size[i];
		dma2_data[i].cpy_size = DEV2_BUF_SIZE;
		dma2_data[i].loops = test_loop;
		dma2_data[i].direct = test_dma_direct;
		dma2_data[i].buf_alloc = test_buf_alloc;
		dma2_data[i].buf_map = test_buf_map;
	}
	*/

	hb_mem_module_open();
	/*
	 * Generate test data for each channel.
	 */
	ret +=gen_test_data_new(dma1_data, DMA_DEV1_MAX_CHN);
	ret +=gen_test_data_new(dma2_data, DMA_DEV2_MAX_CHN);
	//ret +=gen_test_data_new(dma2_data, DMA_DEV2_MAX_CHN);

	if(ret != 0){
		test_err(TAG, "gen_test_data failed!");
		free_all(fd, test_buf_alloc);
		exit(1);
	}

	for(int i=0; i<DMA_DEV1_MAX_CHN; i++){
		test_debug(TAG, "dma0_chn%d: test_data[0]=%c, cpy_size=%d", i, dma1_data[i].test_data[0], dma1_data[i].cpy_size);
	}
	for(int i=0; i<DMA_DEV2_MAX_CHN; i++){
		test_debug(TAG, "dma1_chn%d: test_data[0]=%c, cpy_size=%d", i, dma2_data[i].test_data[0], dma2_data[i].cpy_size);
	}
	/*
	for(int i=0; i<DMA_DEV2_MAX_CHN; i++){
		test_debug(TAG, "dma2_chn%d: test_data[0]=%c, test_data[%d]=%c, cpy_size=%d", i, dma2_data[i].test_data[0], dma2_chn_size[i]-1, dma2_data[i].test_data[dma2_chn_size[i]-1], dma2_data[i].cpy_size);
	}
	*/


/* (BIT(i)&test_chn) uses 8421 code and decimal conversion to represent each DMA channel
 * This way of using to implement DMA multi-channel concurrency scenarios.
 */
	if (test_dma_pace >= 0){
		for(int i=0; i<DMA_DEV1_MAX_CHN; i++){
			if(BIT(i)&test_chn){
				test_debug(TAG, "dma0, chn%d", i);
				/* Create a thread for each DMA channel and execute the mem_to_mem_worker function in the new thread */
				ret += pthread_create(&(dma1_data[i].thid), NULL, (void *)test_dma_pace_func, (void*)(dma1_data+i));
				if (ret != 0) {
					test_err(TAG, "Failed to create thread for dma1_chn%d", i);
					free_all(fd, test_buf_alloc);
					exit(1);
				}
			}
		}
		for(int i=0; i<DMA_DEV2_MAX_CHN; i++){
			if(BIT(i+DMA_DEV1_MAX_CHN)&test_chn){
				test_debug(TAG, "dma1, chn%d", i);
				ret += pthread_create(&(dma2_data[i].thid), NULL, (void *)test_dma_pace_func, (void*)(dma2_data+i));
				if (ret != 0) {
					test_err(TAG, "Failed to create thread for dma2_chn%d", i);
					free_all(fd, test_buf_alloc);
					exit(1);
				}
			}
		}
		/*for(int i=0; i<DMA_DEV2_MAX_CHN; i++){
			if(BIT(i+DMA_DEV1_MAX_CHN+DMA_DEV2_MAX_CHN)&test_chn){
				test_debug(TAG, "dma2, chn%d", i);
				ret += pthread_create(&(dma2_data[i].thid), NULL, (void *)test_dma_pace_func, (void*)(dma2_data+i));
			}
		}*/
	}
	else
	{
		for(int i=0; i<DMA_DEV1_MAX_CHN; i++){
			if(BIT(i)&test_chn){
				test_debug(TAG, "dma0_chn%d", i);
				/* Create a thread for each DMA channel and execute the mem_to_mem_worker function in the new thread */
				ret += pthread_create(&(dma1_data[i].thid), NULL, (void *)mem_to_mem_worker, (void*)(dma1_data+i));
				if (ret != 0) {
					test_err(TAG, "Failed to create thread for dma1_chn%d", i);
					free_all(fd, test_buf_alloc);
					exit(1);
				}
			}
		}
		for(int i=0; i<DMA_DEV2_MAX_CHN; i++){
			if(BIT(i+DMA_DEV1_MAX_CHN)&test_chn){
				test_debug(TAG, "dma1_chn%d", i);
				ret += pthread_create(&(dma2_data[i].thid), NULL, (void *)mem_to_mem_worker, (void*)(dma2_data+i));
				if (ret != 0) {
					test_err(TAG, "Failed to create thread for dma2_chn%d", i);
					free_all(fd, test_buf_alloc);
					exit(1);
				}
				}
			}
		}
		/*
		for(int i=0; i<DMA_DEV2_MAX_CHN; i++){
			if(BIT(i+DMA_DEV1_MAX_CHN+DMA_DEV2_MAX_CHN)&test_chn){
				test_debug(TAG, "dma2, chn%d", i);
				ret += pthread_create(&(dma2_data[i].thid), NULL, (void *)mem_to_mem_worker, (void*)(dma2_data+i));
			}
		}
		*/

	/* It ensures that the main thread will wait for all worker threads to finish executing before continuing to the next step. */
	for(int i=0; i<DMA_DEV1_MAX_CHN; i++){
		if(BIT(i)&test_chn){
			ret += pthread_join(dma1_data[i].thid, NULL);
			if (ret != 0) {
				test_err(TAG, "Failed to join thread for dma1_chn%d", i);
				free_all(fd, test_buf_alloc);
				exit(1);
			}
		}
	}
	for(int i=0; i<DMA_DEV2_MAX_CHN; i++){
		if(BIT(i+DMA_DEV1_MAX_CHN)&test_chn){
			ret += pthread_join(dma2_data[i].thid, NULL);
			if (ret != 0) {
				test_err(TAG, "Failed to join thread for dma2_chn%d", i);
				free_all(fd, test_buf_alloc);
				exit(1);
			}
		}
	}
	/*
	for(int i=0; i<DMA_DEV2_MAX_CHN; i++){
		if(BIT(i+DMA_DEV1_MAX_CHN+DMA_DEV2_MAX_CHN)&test_chn){
			ret += pthread_join(dma2_data[i].thid, NULL);
		}
	}
	*/

	free_all(fd, test_buf_alloc);
	close(fd);

	ret +=free_test_data_new(dma1_data, DMA_DEV1_MAX_CHN);
	ret +=free_test_data_new(dma2_data, DMA_DEV2_MAX_CHN);
	//ret +=free_test_data_new(dma2_data,DMA_DEV2_MAX_CHN);
	if (ret != 0) {
		test_err(TAG, "Failed to free test data");
		free_all(fd, test_buf_alloc);
		exit(1);
	}
	if (ret) {
		test_err(TAG, "dma memcpy test failed! \r\n");
		free_all(fd, test_buf_alloc);
		exit(1);
	}else {
		test_pass(TAG, "dma memcpy test pass! \r\n");
	}
	hb_mem_module_close();
}
