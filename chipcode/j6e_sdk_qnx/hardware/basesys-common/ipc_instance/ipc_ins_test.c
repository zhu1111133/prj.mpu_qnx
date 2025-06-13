#include <stdio.h>
#include <time.h>
#include <ipc_os.h>
#include <hb_ipc_interface.h>
#include <of_fdt.h>

int32_t hb_pl320_probe(struct platform_device *pdev);

//#define times (100)

// struct timespec start_test_g[times];
// struct timespec end_test_g[times];

#define IPC_BUF_DATA_SIZE 0x40

static int recv_count = 0;

uint32_t mpu_paddr = 0xB8000000;

uint32_t mcu_paddr = 0xB9000000;

uint32_t mpu_vaddr;

uint32_t mcu_vaddr;


void parse_received_data(uint32_t base_address, uint8_t *buf){

    uint32_t offset = 0x0;

    uint32_t size = 0x0;

    for(int i = 0 ; i < 4 ; i++){

		offset |= buf[i] << (8 * i);

        size |= buf[i + 4] << (8 * i) ;

	}

    printf("offset is 0x%x, size is 0x%x\n", offset , size);

    for(int i = 0 ; i < size ; i++){

		uint8_t * p = (uint8_t *)(base_address + offset + i);

		printf("num is %d, receive data is 0x%x , address is 0x%x\n", i , *p , base_address + offset + i);

	}
}

int check_mcu_is_continue(uint32_t base_address, uint8_t *buf){

    uint32_t offset = 0x0;

    uint32_t size = 0x0;

    for(int i = 0 ; i < 4 ; i++){

		offset |= buf[i] << (8 * i);

        size |= buf[i + 4] << (8 * i) ;

	}

    printf("offset is 0x%x, size is 0x%x\n", offset , size);

	uint8_t counter = 0;

    for(int i = 0 ; i < size ; i++){

		uint8_t * p = (uint8_t *)(base_address + offset + i);

		if(*p != counter++){
			return -1;
		}

	}
	return 0;
}

// void hb_test_performance_cb(uint8_t *flash, int32_t instance, int32_t chan_id, uint8_t *buf, uint64_t size)
// {
// 	struct timespec end_test;
// 	clock_gettime(CLOCK_MONOTONIC, &end_test);
// 	end_test_g[recv_count++] = end_test;
// 	ipc_info("IPCF: receive buf...\n");
// 	ipc_info("IPCF: receive buf from %d of %d, count is %d\n",chan_id,instance,recv_count);
// 	hb_ipc_release_buf(instance,chan_id,buf);
// }

void hb_ipc_cb(uint8_t *flash, int32_t instance, int32_t chan_id, uint8_t *buf, uint64_t size)
{
	//recv_count++;
	ipc_info("IPCF: receive buf from %d of %d\n",chan_id,instance);
	//parse_received_data(mcu_vaddr,buf);
	int ret = check_mcu_is_continue(mcu_vaddr,buf);
	if(ret < 0)
		printf("mcu is not continue!\n");
	else
		printf("mcu is continue!\n");
	hb_ipc_release_buf(instance,chan_id,buf);
}

static struct ipc_pool_info ipc_cfg_pool1 = {
	.num_bufs = 8,
	.buf_size = IPC_BUF_DATA_SIZE,
};
static struct ipc_pool_info ipc_cfg_pool2 = {
	.num_bufs = 8,
	.buf_size = IPC_BUF_DATA_SIZE,
};
static struct ipc_pool_info ipc_cfg_pool3 = {
	.num_bufs = 8,
	.buf_size = IPC_BUF_DATA_SIZE,
};
static struct ipc_pool_info ipc_cfg_pool4 = {
	.num_bufs = 8,
	.buf_size = IPC_BUF_DATA_SIZE,
};
static struct ipc_pool_info ipc_cfg_pool5 = {
	.num_bufs = 8,
	.buf_size = IPC_BUF_DATA_SIZE,
};
static struct ipc_pool_info ipc_cfg_pool6 = {
	.num_bufs = 8,
	.buf_size = IPC_BUF_DATA_SIZE,
};
static struct ipc_pool_info ipc_cfg_pool7 = {
	.num_bufs = 8,
	.buf_size = IPC_BUF_DATA_SIZE,
};
static struct ipc_pool_info ipc_cfg_pool8 = {
	.num_bufs = 8,
	.buf_size = IPC_BUF_DATA_SIZE,
};
static struct ipc_channel_info ipc_cfg_channel[8] = {
	{
		.num_pools = 1,
		.pools = &ipc_cfg_pool1,
		.recv_callback = hb_ipc_cb,
		.userdata = NULL,
	},
	{
		.num_pools = 1,
		.pools = &ipc_cfg_pool2,
		.recv_callback = hb_ipc_cb,
		.userdata = NULL,
	},
	{
		.num_pools = 1,
		.pools = &ipc_cfg_pool3,
		.recv_callback = hb_ipc_cb,
		.userdata = NULL,
	},
	{
		.num_pools = 1,
		.pools = &ipc_cfg_pool4,
		.recv_callback = hb_ipc_cb,
		.userdata = NULL,
	},
	{
		.num_pools = 1,
		.pools = &ipc_cfg_pool5,
		.recv_callback = hb_ipc_cb,
		.userdata = NULL,
	},
	{
		.num_pools = 1,
		.pools = &ipc_cfg_pool6,
		.recv_callback = hb_ipc_cb,
		.userdata = NULL,
	},
	{
		.num_pools = 1,
		.pools = &ipc_cfg_pool7,
		.recv_callback = hb_ipc_cb,
		.userdata = NULL,
	},
	{
		.num_pools = 1,
		.pools = &ipc_cfg_pool8,
		.recv_callback = hb_ipc_cb,
		.userdata = NULL,
	}
};

static struct ipc_instance_cfg ipc_cfg_instance = {
	.timeout = 2000,		/* ms, no effect when async */
	.trans_flags = 0,		/* async */
	.mbox_chan_idx = 5,
	.custom_cfg = {
		.data_local_addr = 0,
		.data_remote_addr = 0,
		.data_size = 0,
		.ctrl_local_addr = 0,
		.ctrl_remote_addr = 0,
		.ctrl_size = 0,
		.num_chans = 8,
		.chans = &ipc_cfg_channel,
	},
};
// /*
// 	check api function
// */
// void func_test(){

// 	uint8_t *thread_tx_buf = NULL;

// 	int32_t ret = 0;

// 	ipc_info("IPCF: func_test init...\n");

// 	qnx_drv_register_device("mailbox0", NULL, hb_pl320_probe);

// 	ipc_info("IPCF: func_test mailbox init: OK\n");

// 	qnx_drv_register_device("ipc_instance5", NULL, hb_ipc_probe);

// 	ipc_info("IPCF: func_test init: OK\n");

// 	hb_ipc_open_instance(5, &ipc_cfg_instance);

// 	printf("IPCF: IPC test ins 5 start\n"); 

// 	for (int i = 0; i < 5; i++){

// 		ret = hb_ipc_acquire_buf(5, 0, TEST_BUF_SIZE, &thread_tx_buf);

// 		if (ret < 0) {
// 			printf("ERROR: IPC hb_ipc_acquire_buf error:%d\n", ret);
// 			return;
// 		}

// 		thread_tx_buf[0]='s';

// 		ret = hb_ipc_send(5, 0, thread_tx_buf, TEST_BUF_SIZE);

// 		if (ret) {
// 			printf("ERROR: IPC test error:%d\n", ret);
// 		} else {
// 			printf("OK: IPC test success\n");
// 		}
// 	}

// 	sleep(1);

// 	hb_ipc_close_instance(5);
// }
/*
	check send rate
*/
// void performance_test(){

// 	int32_t ret = 0;

// 	uint8_t *thread_tx_buf = NULL;

// 	uint64_t avg_ts = 0;

// 	ipc_info("IPCF: performance_test init...\n");

// 	qnx_drv_register_device("mailbox0", NULL, hb_pl320_probe);

// 	ipc_info("IPCF: mailbox init: OK\n");

// 	qnx_drv_register_device("ipc_instance5", NULL, hb_ipc_probe);

// 	ipc_info("IPCF: performance_test init: OK\n");

// 	hb_ipc_open_instance(5, &ipc_cfg_instance);

// 	printf("IPCF: IPC ins 5 open\n"); 

// 	for (int i = 0; i < times; i++){

// 		struct timespec start_test;

// 		ret = hb_ipc_acquire_buf(5, 0, TEST_BUF_SIZE, &thread_tx_buf);

// 		if (ret < 0) {
// 			printf("ERROR: IPC hb_ipc_acquire_buf error:%d\n", ret);
// 			return;
// 		}

// 		thread_tx_buf[0]='s';
		
// 		clock_gettime(CLOCK_MONOTONIC, &start_test);

// 		ret = hb_ipc_send(5, 0, thread_tx_buf, TEST_BUF_SIZE);

// 		start_test_g[i] = start_test;

// 		if (ret) {
// 			printf("ERROR: IPC test error:%d\n", ret);
// 		} else {
// 			printf("OK: IPC test success\n");
// 		}

// 		usleep(500000);
// 	}
// 	for (int i = 0; i < times; i++){

// 		uint64_t tmp_ts = (end_test_g[i].tv_sec - start_test_g[i].tv_sec) *1000000000 + (end_test_g[i].tv_nsec - start_test_g[i].tv_nsec);

// 		printf("tmp_ts is [%lu]\n",tmp_ts); 

// 		avg_ts += tmp_ts;
// 	}

// 	printf("avg time is [%lu]\n",avg_ts/times); 

// 	sleep(1);

// 	hb_ipc_close_instance(5);
// }
// reserved mem V1
// /*
// 	check reserved mem
// */
// int check_reserved_mem(uint64_t address,uint64_t size){

// 	struct device_node *res_root_node;

// 	struct device_node *ipc_test_ddr_node;

// 	struct resource ipc_test_res;

// 	//printf("root is %d\n",of_have_populated_dt());

// 	res_root_node = of_find_node_by_path("/reserved-memory");

// 	if (res_root_node == NULL) {
// 			ipc_err("ipc can't find reserved mem\n");
// 			return -1;
// 	}

// 	ipc_test_ddr_node = of_find_compatible_node(res_root_node, NULL, "ipc_test_ddr");

// 	if(ipc_test_ddr_node == NULL){
// 		printf("node is null\n");
// 		return -2;
// 	}

// 	printf("find ipc_test_ddr\n");

// 	int ret =of_address_to_resource(ipc_test_ddr_node, 0, &ipc_test_res);

// 	if(ret != 0){
// 		ipc_err("ipc can't get resource\n");
// 		return -3;
// 	}

// 	if(address<ipc_test_res.start || address>ipc_test_res.end || size>(ipc_test_res.end -ipc_test_res.start)){
// 		ipc_err("check address|size failed\n");
// 		printf("address is %llx, start is %llx, end is %llx\n",address,ipc_test_res.start,ipc_test_res.end);
// 		return -4;
// 	}else{
// 		return 0;
// 	}
	
// }
// /*
// 	get and set reserved mem
// */
// int get_and_set_reserved_mem(uint64_t address,uint64_t size,uint8_t* data,void * virtual_add){

// 	int ret =check_reserved_mem(address,size);
	
// 	if(ret<0){
// 		printf("check reserved mem failed\n");
// 		return ret;
// 	}

// 	int fd = posix_typed_mem_open("/memory/below4G/ram/ipc_test", O_RDWR, POSIX_TYPED_MEM_ALLOCATE);

// 	if(fd < 0){
// 		printf("open failed\n");
// 		return -5;
// 	}

// 	void* vaddr = mmap(address,size,PROT_READ|PROT_WRITE,MAP_PRIVATE,fd,0);

// 	//printf("vaddr is %llx\n",(int *)vaddr);

// 	uint8_t *p =(uint8_t *)vaddr;

// 	for(int i=0;i<size;i++){
// 		p[i]=data[i];
// 	}
	
// 	// munmap(address,size);

// 	// close(fd);
	
// 	return fd;
// }
// /*
// 	reserved nem
// */
// void reserved_mem_test(){

// 	int32_t ret = 0;

// 	uint8_t *thread_tx_buf = NULL;
	
// 	uint64_t address = 0xB8000000;
	
// 	uint64_t size = 0x100;

// 	uint8_t send_value[size];

// 	for(int i=0;i<size;i++){
// 		send_value[i]='m';
// 	}

// 	ipc_info("IPCF: reserved_mem_test init...\n");

// 	qnx_drv_register_device("mailbox0", NULL, hb_pl320_probe);

// 	ipc_info("IPCF: mailbox init: OK\n");

// 	qnx_drv_register_device("ipc_instance5", NULL, hb_ipc_probe);

// 	ipc_info("IPCF: reserved_mem_test init: OK\n");

// 	hb_ipc_open_instance(5, &ipc_cfg_instance);

// 	printf("IPCF: IPC ins 5 open\n"); 

// 	int fd = get_and_set_reserved_mem(address,size,send_value);

// 	if (fd < 0) {
// 		printf("ERROR:get_and_set_reserved_mem error:%d\n", ret);
// 		return;
// 	}

// 	for (int i = 0; i < 10; i++){

// 		ret = hb_ipc_acquire_buf(5, 0, TEST_BUF_SIZE, &thread_tx_buf);

// 		if (ret < 0) {
// 			printf("ERROR: IPC hb_ipc_acquire_buf error:%d\n", ret);
// 			return;
// 		}

// 		thread_tx_buf[0] = 0xB8;
// 		thread_tx_buf[1] = 0x00;
// 		thread_tx_buf[2] = 0x00;
// 		thread_tx_buf[3] = 0x00;
// 		thread_tx_buf[4] = 0x00;
// 		thread_tx_buf[5] = 0x00;
// 		thread_tx_buf[6] = 0x01;
// 		thread_tx_buf[7] = 0x00;

// 		ret = hb_ipc_send(5, 0, thread_tx_buf, TEST_BUF_SIZE);

// 		if (ret) {
// 			printf("ERROR: IPC test error:%d\n", ret);
// 		} else {
// 			printf("OK: IPC test success\n");
// 		}

// 		usleep(500000);
// 	}

// 	sleep(1);

// 	hb_ipc_close_instance(5);

// 	close(fd);
// }
// //reserved nem v2
// /*
// 	get mem
// */
// int get_reseved_mem(uint32_t size, uint32_t *paddr, uint32_t * vaddr){

// 	void* tmp_vaddr;

// 	void* tmp_paddr;

// 	int fd = posix_typed_mem_open("/memory/below4G/ram/ipc_test", O_RDWR, POSIX_TYPED_MEM_ALLOCATE_CONTIG);

// 	if (fd < 0) {
// 		printf("ERROR: no typed mem\n");
// 		return -1;
// 	}

// 	tmp_vaddr = mmap(NULL,size,PROT_READ|PROT_WRITE,MAP_PRIVATE,fd,0);

// 	if (tmp_vaddr == MAP_FAILED) {
// 		printf("ERROR: cannot get vaddr\n");
// 		close(fd);
// 		return -2;
// 	}

// 	//Obtain physical address from virtual address
// 	int ret = mem_offset64(tmp_vaddr, NOFD, 1, (off64_t *)tmp_paddr, NULL);

// 	if (ret != 0) {
// 		printf("ERROR: cannot get paddr\n");
// 		munmap(tmp_vaddr, size);
// 		close(fd);
// 		return -3;
// 	}

// 	printf("Get vaddr is 0x%llx, paddr is 0x%llx\n",(uint32_t)tmp_vaddr,(uint32_t)tmp_paddr);

// 	*paddr = (uint64_t)tmp_paddr;

// 	*vaddr = (uint64_t)tmp_vaddr;

// 	return fd;
// }
// /*
// 	release mem
// */
// void release_reserved_mem(int fd, uint32_t size, uint32_t vaddr){
// 	munmap((void *)vaddr, size);
// 	close(fd);
// }
// /*
// 	reserved mem v2
// */
// void reserved_mem_test(){

// 	uint32_t ret = 0;

// 	uint8_t *thread_tx_buf = NULL;
	
// 	uint32_t paddr;

// 	uint32_t vaddr;
	
// 	uint32_t size = 0x100;

// 	ipc_info("IPCF: reserved_mem_test init...\n");

// 	qnx_drv_register_device("mailbox0", NULL, hb_pl320_probe);

// 	ipc_info("IPCF: mailbox init: OK\n");

// 	qnx_drv_register_device("ipc_instance5", NULL, hb_ipc_probe);

// 	ipc_info("IPCF: ipc_instance5 init: OK\n");

// 	hb_ipc_open_instance(5, &ipc_cfg_instance);

// 	printf("IPCF: IPC ins 5 open\n"); 

// 	int fd = get_reseved_mem(size,&paddr,&vaddr);

// 	if (fd < 0) {
// 		printf("ERROR: get_reseved_mem error:%d\n", ret);
// 		return;
// 	}

// 	uint32_t * p =(uint32_t *)vaddr;
// 	*p = 0x12345678;
// 	paddr += 0xB8000000;

// 	printf("Get vaddr is 0x%llx, paddr is 0x%llx\n",vaddr,paddr);

// 	for (int i = 0; i < 10; i++){

// 		ret = hb_ipc_acquire_buf(5, 0, TEST_BUF_SIZE, &thread_tx_buf);

// 		if (ret < 0) {
// 			printf("ERROR: IPC hb_ipc_acquire_buf error:%d\n", ret);
// 			return;
// 		}

// 		thread_tx_buf[0] = (paddr>>24)&0xff;
// 		thread_tx_buf[1] = (paddr>>16)&0xff;
// 		thread_tx_buf[2] = (paddr>>8)&0xff;
// 		thread_tx_buf[3] = (paddr)&0xff;
// 		thread_tx_buf[4] = (size>>24)&0xff;
// 		thread_tx_buf[5] = (size>>16)&0xff;
// 		thread_tx_buf[6] = (size>>8)&0xff;
// 		thread_tx_buf[7] = (size)&0xff;

// 		ret = hb_ipc_send(5, 0, thread_tx_buf, TEST_BUF_SIZE);

// 		if (ret) {
// 			printf("ERROR: IPC test error:%d\n", ret);
// 		} else {
// 			printf("OK: IPC test success\n");
// 		}

// 		usleep(500000);
// 	}

// 	sleep(1);

// 	release_reserved_mem(fd,size,vaddr);

// 	hb_ipc_close_instance(5);

// }
//reserved nem v3
/*
	init mem
*/
int init_reseved_mem(uint32_t* mpu_base_vaddr, uint32_t* mcu_base_vaddr, int* mpu_fd, int* mcu_fd){

	int tmp_mpu_fd = posix_typed_mem_open("/memory/below4G/ram/ipc_mpu", O_RDWR, POSIX_TYPED_MEM_ALLOCATE_CONTIG);

	int tmp_mcu_fd = posix_typed_mem_open("/memory/below4G/ram/ipc_mcu", O_RDWR, POSIX_TYPED_MEM_ALLOCATE_CONTIG);

	if (tmp_mpu_fd < 0 || tmp_mcu_fd < 0) {

		printf("ERROR: No typed mem\n");

		return -1;

	}

	void* tmp_mpu_vaddr = mmap(NULL,0x00100000,PROT_READ|PROT_WRITE|PROT_NOCACHE,MAP_SHARED,tmp_mpu_fd,0);

	void* tmp_mcu_vaddr = mmap(NULL,0x00100000,PROT_READ|PROT_NOCACHE,MAP_SHARED,tmp_mcu_fd,0);

	if (tmp_mpu_vaddr == MAP_FAILED || tmp_mcu_vaddr == MAP_FAILED) {

		printf("ERROR: Cannot get vaddr\n");

		close(tmp_mpu_fd);

		close(tmp_mcu_fd);

		return -2;

	}

	// uint32_t tmp_paddr = 0;

	// int ret = mem_offset(tmp_mpu_vaddr, NOFD, 1, (off64_t *) &tmp_paddr, NULL);

	// printf("Get mpu_vaddr is 0x%x, mpu_paddr_offset is 0x%llx\n",(uint32_t)tmp_mpu_vaddr,tmp_paddr);

	printf("Get mpu_vaddr is 0x%x, mcu_vaddr is 0x%x\n",(uint32_t)tmp_mpu_vaddr,(uint32_t)tmp_mcu_vaddr);

	*mpu_base_vaddr = (uint32_t)tmp_mpu_vaddr;

	*mcu_base_vaddr = (uint32_t)tmp_mcu_vaddr;

	*mpu_fd = tmp_mpu_fd;

	*mcu_fd = tmp_mcu_fd;

	return 0;
}
/*
	set send data
*/
void set_send_data(uint32_t base_address, uint32_t offset, uint32_t size){

	for(int i = 0 ; i < size ; i++ ){

		uint8_t * p =(uint8_t *)(base_address + offset + i);

		*p = 0x22;

		// uint32_t tmp_paddr = 0;

		// int ret = mem_offset((void *)(base_address + offset + i), NOFD, 1, (off64_t *) &tmp_paddr, NULL);

		// printf("send mpu_paddr is 0x%llx\n",tmp_paddr);

		printf("send address is 0x%x, data is 0x%x\n",base_address + offset + i,*p);

	}
}
/*
	parse address
*/
void parse_address(uint32_t offset, uint32_t size , uint8_t* tx_buffer){

	for(int i = 0 ; i < 4 ; i++){

		tx_buffer[i] = (offset >> (8 * i)) & 0xFF;

        tx_buffer[i + 4] = (size >> (8 * i)) & 0xFF;

	}
}
/*
	release mem
*/
void release_mem(uint32_t mpu_vaddr, uint32_t mcu_vaddr, int mpu_fd, int mcu_fd){

	munmap((void *)mpu_vaddr, 0x00100000);

	munmap((void *)mcu_vaddr, 0x00100000);

	close(mpu_fd);

	close(mcu_fd);
}
/*
	reserved mem v3
*/
void reserved_mem_test(){

	uint32_t ret = 0;

	uint8_t* thread_tx_buf = NULL;
	
	int mpu_fd;

	int mcu_fd;

	ipc_info("IPCF: reserved_mem_test init...\n");

	qnx_drv_register_device("mailbox0", NULL, hb_pl320_probe);

	ipc_info("IPCF: mailbox init: OK\n");

	qnx_drv_register_device("ipc_instance5", NULL, hb_ipc_probe);

	ipc_info("IPCF: ipc_instance5 init: OK\n");

	hb_ipc_open_instance(5, &ipc_cfg_instance);

	printf("IPCF: IPC ins 5 open\n"); 

	ret = init_reseved_mem(&mpu_vaddr,&mcu_vaddr,&mpu_fd,&mcu_fd);

	if (ret < 0) {

		printf("ERROR: int memory error:%d\n", ret);

		return;

	}

	for (int i = 0; i < 5; i++){

		ret = hb_ipc_acquire_buf(5, 0, IPC_BUF_DATA_SIZE, &thread_tx_buf);

		if (ret < 0) {
			printf("ERROR: IPC hb_ipc_acquire_buf error:%d\n", ret);
			return;
		}

		set_send_data(mpu_vaddr, 0x1000 + i * 8, 8);

		parse_address(0x1000 + i * 8, 8, thread_tx_buf);

		ret = hb_ipc_send(5, 0, thread_tx_buf, IPC_BUF_DATA_SIZE);

		if (ret) {
			printf("ERROR: IPC test error:%d\n", ret);
		} else {
			printf("OK: IPC test success\n");
		}

		usleep(500000);
	}

	sleep(5);

	release_mem(mpu_vaddr,mcu_vaddr,mpu_fd,mcu_fd);

	hb_ipc_close_instance(5);

}
//continue mem test
/*
	set send data
*/
void set_mem(uint32_t base_address, uint32_t offset, uint32_t size , uint8_t* tx_buffer){

	uint8_t counter = 0;

	for(int i = 0 ; i < size ; i++ ){

		uint8_t * p =(uint8_t *)(base_address + offset + i);

		*p = counter++;

		//printf("send address is 0x%x, data is 0x%x\n",base_address + offset + i,*p);

	}

	for(int i = 0 ; i < 4 ; i++){

		tx_buffer[i] = (offset >> (8 * i)) & 0xFF;

        tx_buffer[i + 4] = (size >> (8 * i)) & 0xFF;

	}
}
/*
	continue memory test
*/
void con_mem_test(){

	uint32_t ret = 0;

	uint8_t* thread_tx_buf = NULL;
	
	int mpu_fd;

	int mcu_fd;

	ipc_info("IPCF: reserved_mem_test init...\n");

	qnx_drv_register_device("mailbox0", NULL, hb_pl320_probe);

	ipc_info("IPCF: mailbox init: OK\n");

	qnx_drv_register_device("ipc_instance5", NULL, hb_ipc_probe);

	ipc_info("IPCF: ipc_instance5 init: OK\n");

	hb_ipc_open_instance(5, &ipc_cfg_instance);

	printf("IPCF: IPC ins 5 open\n"); 

	ret = init_reseved_mem(&mpu_vaddr,&mcu_vaddr,&mpu_fd,&mcu_fd);

	if (ret < 0) {

		printf("ERROR: int memory error:%d\n", ret);

		return;

	}

	ret = hb_ipc_acquire_buf(5, 0, IPC_BUF_DATA_SIZE, &thread_tx_buf);

	if (ret < 0) {
		printf("ERROR: IPC hb_ipc_acquire_buf error:%d\n", ret);
		return;
	}

	set_mem(mpu_vaddr, 0 , 0x00100000 , thread_tx_buf);

	ret = hb_ipc_send(5, 0, thread_tx_buf, IPC_BUF_DATA_SIZE);

	if (ret) {
		printf("ERROR: IPC test error:%d\n", ret);
	} else {
		printf("OK: IPC test success\n");
	}

	sleep(5);

	release_mem(mpu_vaddr,mcu_vaddr,mpu_fd,mcu_fd);

	hb_ipc_close_instance(5);

}

int32_t main(int32_t argc, char *argv[])
{
	// performance_test();
	// func_test();
	//reserved_mem_test();
	con_mem_test();
	return 0;
}
