/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2016-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <signal.h>
#include <stdbool.h>

#include "hb_pcie.h"
#include "common.h"


#define VERSION "v0.1"

int g_exit_flag = 0;

void test_param_init(struct test_information *test_info)
{
	memset((char *)test_info, 0x0, sizeof(struct test_information));
	test_info->intval = 1000;
	test_info->dma_info.chan_num = 1;
	test_info->uirq_info.trigger_irq_id = -1;
	test_info->uirq_info.install_handler_id = -1;
	test_info->dma_info.strict_mode = 0;
}

void abortHandler(int sig)
{
	printf("user abort\n");
	g_exit_flag = 1;
	msleep(100);
	exit(1);
}

void print_usage(char *cmd)
{
	printf("hbpcie_test %s - Hobot PCIe tester\n", VERSION);
	printf("USAGE:\n");
	printf("%s <cd_id> <bus_id> [p_cd_id] [p_bus_id] [options]\n", cmd);
	printf("\tcd_id: PCIe control id on EP side; on RC side is domain id, can be obtained by 'lspci'\n");
	printf("\tbus_id: PCIe bus id of device, on EP side always be '0', on RC side can be obtained by 'lspci'\n");
	printf("\tp_cd_id: p2p: domain id of peer EP\n");
	printf("\tp_bus_id: p2p: bus id of of peer EP\n");
	printf("options:\n");
	printf("\t-c <id>: select DMA virtual channel, if not specified, use channel 0\n");
	printf("\t-w <count>: execute DMA write test\n");
	printf("\t-r <count>: execute DMA receive test\n");
	printf("\t-a <count>: execute DMA write and read test, conflict with '-w' and '-r'\n");
	printf("\t-s: next operation wait remote ACK\n");
	printf("\t-t <id>: trigger interrupt\n");
	printf("\t-h <id>: install handler for interruptRC\n");
	printf("\t-m: execture map RC memory test without unmap, only support on EP\n");
	printf("\t-g: execture memory alloc/free test\n");
	printf("\t-u: work with map RC memory test, invoke the unmap API, only support on EP\n");
	printf("\t-i: DMA write use strict mode\n");
	printf("\t-p: p2p bar&uirq test\n");
	printf("\t-j <ms> DMA write or IRQ trigger loop interval in ms\n");
	printf("\t-v verify dma data\n");
	printf("\t-d show DMA timestamps\n");
	printf("\t-b <count>: execute BAR write and read test times\n");
	printf("\t-f: frame check, only use in dma test\n");
	printf("\t-e: perf dma test\n");
	printf("\t-l <count>: BAR write or read test loop\n");
	printf("\t-z <mode>: bar test mode\n");
	printf("\t-y <mode>: time sync test mode\n");
}

int main(int argc, char **argv)
{
	int32_t opt;
	int32_t chan = 0;
	struct test_information test_info;
	int32_t ret = -1;

	enum pcie_test_type test_type = INVALID_TYPE;

	test_param_init(&test_info);

	signal(SIGINT, abortHandler);
	signal(SIGTERM, abortHandler);

	if (argc < 3) {
		print_usage(argv[0]);
		return -1;
	}
	test_info.cd_id = atoi(argv[1]);
	test_info.bus_id = atoi(argv[2]);

	if (argc > 5) {
		test_info.p2p_info.p_cdid = atoi(argv[3]);
		test_info.p2p_info.p_bid = atoi(argv[4]);
	}

	if (test_info.bus_id) {
		test_info.rc_mode = 1;
	}

	while((opt = getopt(argc , argv , "c:b:w:r:a:st:h:mipj:vudefl:n:z:y:")) != -1) {
		switch(opt) {
		case 'c':
			chan = atoi(optarg);
			test_info.dma_info.channel = chan;
			break;
		case 'w':
			test_info.dma_info.dma_write_cnt = atoi(optarg);
			test_info.dma_info.dma_test_mode = DMA_WRITE_TEST;
			test_type = DMA_TEST_TYPE;
			break;
		case 'r':
			test_info.dma_info.dma_receive_cnt = atoi(optarg);
			test_info.dma_info.dma_test_mode = DMA_RECV_TEST;
			test_type = DMA_TEST_TYPE;
			break;
		case 'a':
			test_info.dma_info.dma_rw_cnt = atoi(optarg);
			test_info.dma_info.dma_receive_cnt = atoi(optarg);
			test_info.dma_info.dma_write_cnt = atoi(optarg);
			test_info.dma_info.dma_test_mode = DMA_WRITE_READ_TEST;
			test_type = DMA_TEST_TYPE;
			break;
		case 's':
			test_info.wait_ack = 1;
			break;
		case 't':
			test_info.uirq_info.trigger_irq_id = atoi(optarg);
			test_type = UIRQ_TEST_TYPE;
			break;
		case 'h':
			test_info.uirq_info.install_handler_id = atoi(optarg);
			test_type = UIRQ_TEST_TYPE;
			break;
		case 'm':
			if (test_info.rc_mode) {
				printf("RC not support map RC memory test\n");
				return -1;
			}
			test_type = MAP_TEST_TYPE;
			break;
		case 'u':
			test_info.unmap_flag = 1;
			break;
		case 'i':
			test_info.dma_info.strict_mode = 1;
			break;
		case 'p':
			if (test_info.rc_mode) {
				printf("RC not support p2p test\n");
				return -1;
			}
			test_info.p2p_info.p2p_test_flag = true;
			break;
		case 'j':
			test_info.intval = atoi(optarg);
			break;
		case 'v':
			test_info.verify_check = 1;
			break;
		case 'd':
			test_info.dma_info.dma_ts = 1;
			break;
		case 'b':
			test_info.bar_info.bar_loop = atoi(optarg);
			test_type = BAR_TEST_TYPE;
			break;
		case 'f':
			test_info.frame_check = 1;
			break;
		case 'e':
			test_info.dma_info.dma_perf_test = 1;
			break;
		case 'n':
			test_info.dma_info.chan_num = atoi(optarg);
			break;
		case 'z':
			test_info.bar_info.bar_test_mode = atoi(optarg);
			break;
		case 'y':
			test_info.time_test_mode = atoi(optarg);
			test_type = TIME_TEST_TYPE;
			break;
		default:
			print_usage(argv[0]);
			return -1;
		}
	}

	srand(time(NULL));

	switch (test_type) {
		case DMA_TEST_TYPE:
			ret = pcie_dma_test(&test_info);
			break;
		case BAR_TEST_TYPE:
			ret = pcie_bar_test(&test_info);
			break;
		case UIRQ_TEST_TYPE:
			ret = pcie_uirq_test(&test_info);
			break;
		case MAP_TEST_TYPE:
			ret = map_rc_test(&test_info);
			break;
		case TIME_TEST_TYPE:
			ret = time_sync_test(&test_info);
			break;
		default:
			ret = pcie_test_guard_init(&test_info);
			break;
	}

	return ret;
}
