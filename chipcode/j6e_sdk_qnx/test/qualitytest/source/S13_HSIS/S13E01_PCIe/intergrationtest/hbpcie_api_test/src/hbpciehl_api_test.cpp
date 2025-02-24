/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2016-2022 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <getopt.h>
#include <pthread.h>
#include <sys/time.h>
#include <stdio.h>
#include <gtest/gtest.h>
#include <hbmem.h>

#include "hb_pcie_hl.h"


#define VERSION 			"v1.0"
#define MAX_TOPIC_NUM		16
#define MAX_WEIGHT_NUM		32

int32_t g_chip_id			= 0; //-c --chip-id
int32_t g_topic_id			= 0; //-t --topic-id
int32_t g_filter 			= 0; //-g --gfilter
uint32_t g_buf_size 		= 1024 * 1024;
uint32_t g_send_size 		= 1024 * 1024;
uint32_t g_weight			= 1;
uint32_t g_max_buf_size		= 1024 * 1024;

void usage(char *prg)
{
	printf("%s %s - hbpcie api test\n", prg, VERSION);
	printf("usage:\n");
	printf("\t%s <chip_id> <topic_id> \n", prg);
	printf("\t -c <count>: chip id\n");
	printf("\t -t <count>: topic id\n");
	printf("\t -b <buf_size>: buf size\n");
	printf("\t -s <count>: send data size\n");
	printf("\t -w <count>: dma channel weight\n");
	printf("\t -m <count>: inner buf max size\n");
}

void parse_custom_opts(int argc, char *argv[])
{
	int ret;
	static const char short_options[] =
		"c:t:f:b:s:w:m";
	static const struct option long_options[] = {
		{"chip_id", 1, 0, 'c'},
		{"gtest_filter", 1, 0, 'f'},
		{"topic_id", 1, 0, 't'},
		{"buf_size", 1, 0, 'b'},
		{"send_size", 1, 0, 's'},
		{"weight", 1, 0, 'w'},
		{"max_buf_size", 1, 0, 'm'},
		{NULL, 0, 0, 0},
	};

	while (1) {
		ret = getopt_long(argc, argv, short_options, long_options, NULL);
		if (ret == -1) {
			break;
		}

		switch (ret) {
			case 'c': g_chip_id			= atoi(optarg); break;
			case 't': g_topic_id		= atoi(optarg); break;
			case 'b': g_buf_size		= atoi(optarg); break;
			case 's': g_send_size		= atoi(optarg); break;
			case 'w': g_weight			= atoi(optarg); break;
			case 'm': g_max_buf_size	= atoi(optarg); break;
			case 'f': g_filter			= 1; break;
			default: break;
		}
	}

	if (g_filter == 0) {
		printf("not support run without gtest_filter\n");
		exit(1);
	}
}

static void msleep(unsigned int ms)
{
	struct timeval tval;
	tval.tv_sec = ms / 1000;
	tval.tv_usec = (ms * 1000) % 1000000;
	select(0, NULL, NULL, NULL, &tval);
}

static void recvHandler(pcieHandler ph, uint32_t size, void *privateData)
{
	printf("recv success then exit\n");
	exit(0);
}

namespace test_pcieInit {
	class test_pcieInit: public::testing::Test {
	protected:
		int32_t i;
		pid_t pid;
		pcieErrCode err, err2;
		pcieHandler ph, ph2;
	};

	TEST_F(test_pcieInit, err_none) {
		err = pcieInit(&ph, g_chip_id, g_topic_id);
		ASSERT_EQ(err, ERR_NONE);
		pcieDeInit(ph);
	}

	TEST_F(test_pcieInit, err_none_all_topic) {
		for (i = 0; i < MAX_TOPIC_NUM; i++) {
			err = pcieInit(&ph, g_chip_id, i);
			ASSERT_EQ(err, ERR_NONE);
			//check the ability of driver to automatically deinit when the pcocess exits
		}
	}

	TEST_F(test_pcieInit, err_param_invalid) {
		err = pcieInit(NULL, g_chip_id, g_topic_id);
		ASSERT_EQ(err, ERR_PARAMETER_INVALID);
	}

	TEST_F(test_pcieInit, err_chip_invalid) {
		err = pcieInit(&ph, g_chip_id, g_topic_id);
		ASSERT_EQ(err, ERR_CHIP_ID_INVALID);
	}

	TEST_F(test_pcieInit, err_topic_invalid) {
		err = pcieInit(&ph, g_chip_id, g_topic_id);
		ASSERT_EQ(err, ERR_TOPIC_ID_INVALID);
	}

	TEST_F(test_pcieInit, err_config_not_exit) {
		err = pcieInit(&ph, g_chip_id, g_topic_id);
		ASSERT_EQ(err, ERR_CONFIG_FILE_NOT_EXIST);
	}

	TEST_F(test_pcieInit, err_same_topic) {
		pcieInit(&ph, g_chip_id, g_topic_id);
		err = pciePublish(ph, g_weight);
		EXPECT_EQ(err, ERR_NONE);
		pcieInit(&ph2, g_chip_id, g_topic_id);
		err = pciePublish(ph2, g_weight);
		ASSERT_EQ(err, ERR_TOPIC_NOT_AVAILABLE);
	}

	TEST_F(test_pcieInit, multiprocess) {
		pid = fork();

		if (pid == -1) {
			std::cerr << "Fork failed\n";
			exit(1);
		} else if (pid == 0) {
			pcieInit(&ph, g_chip_id, g_topic_id);
			pciePublish(ph, g_weight);
			msleep(200);
			exit(0);
		} else {
			msleep(100);
			pcieInit(&ph2, g_chip_id, g_topic_id);
			err = pciePublish(ph2, g_weight);
			ASSERT_EQ(err, ERR_TOPIC_NOT_AVAILABLE);
		}
	}
}

namespace test_pcieDeInit {
	class test_pcieDeInit: public::testing::Test {
	protected:
		int32_t i;
		pcieErrCode err;
		pcieHandler ph;

		virtual void SetUp() override {
			err = pcieInit(&ph, g_chip_id, g_topic_id);
			ASSERT_EQ(err, ERR_NONE);
		}

		virtual void TearDown() override {
			if (err != ERR_NONE) {
			}
		}
	};

	TEST_F(test_pcieDeInit, err_none_all_topic) {
		for (i = 0; i < MAX_TOPIC_NUM; i++) {
			err = pcieInit(&ph, g_chip_id, i);
			ASSERT_EQ(err, ERR_NONE);
			err = pcieDeInit(ph);
			ASSERT_EQ(err, ERR_NONE);
		}
	}

	TEST_F(test_pcieDeInit, err_none) {
		err = pcieDeInit(ph);
		ASSERT_EQ(err, ERR_NONE);
	}

	TEST_F(test_pcieDeInit, err_handle_invalid) {
		pcieDeInit(ph);
		err = pcieDeInit(ph);
		ASSERT_EQ(err, ERR_HANDLER_INVALID);
	}

	TEST_F(test_pcieDeInit, err_handle_null) {
		err = pcieDeInit(NULL);
		ASSERT_EQ(err, ERR_HANDLER_INVALID);
	}
}

namespace test_pcieGetMaxTopicSize {
	class test_pcieGetMaxTopicSize: public::testing::Test {
	protected:
		pcieErrCode err;
		pcieHandler ph;
		uint8_t topicSize;
		virtual void SetUp() override {
			err = pcieInit(&ph, g_chip_id, g_topic_id);
			ASSERT_EQ(err, ERR_NONE);
		}

		virtual void TearDown() override {
			if (err != ERR_NONE) {
				pcieDeInit(ph);
			}
		}
	};

	TEST_F(test_pcieGetMaxTopicSize, err_none) {
		err = pcieGetMaxTopicSize(ph, &topicSize);
		EXPECT_EQ(err, ERR_NONE);
		ASSERT_EQ(topicSize, MAX_TOPIC_NUM);
	}

	TEST_F(test_pcieGetMaxTopicSize, err_handle_null) {
		err = pcieGetMaxTopicSize(NULL, &topicSize);
		ASSERT_EQ(err, ERR_HANDLER_INVALID);
	}

	TEST_F(test_pcieGetMaxTopicSize, err_tpsize_invalid) {
		err = pcieGetMaxTopicSize(ph, NULL);
		ASSERT_EQ(err, ERR_PARAMETER_INVALID);
	}

	TEST_F(test_pcieGetMaxTopicSize, err_handle_invalid) {
		pcieDeInit(ph);
		err = pcieGetMaxTopicSize(ph, &topicSize);
		ASSERT_EQ(err, ERR_HANDLER_INVALID);
	}
}

namespace test_pciePublish {
	class test_pciePublish: public::testing::Test {
	protected:
		int32_t i;
		pcieErrCode err;
		pcieHandler ph;
		uint8_t topicSize;
		void *virtualAddr;
		uint64_t physAddr;
		virtual void SetUp() override {
			err = pcieInit(&ph, g_chip_id, g_topic_id);
			ASSERT_EQ(err, ERR_NONE);
		}

		virtual void TearDown() override {
			if (err != ERR_NONE) {
				pcieDeInit(ph);
			}
		}
	};

	TEST_F(test_pciePublish, err_none) {
		err = pciePublish(ph, g_weight);
		ASSERT_EQ(err, ERR_NONE);
	}

	TEST_F(test_pciePublish, err_handle_invalid) {
		pcieDeInit(ph);
		err = pciePublish(ph, g_weight);
		ASSERT_EQ(err, ERR_HANDLER_INVALID);
	}

	TEST_F(test_pciePublish, err_handle_null) {
		err = pciePublish(NULL, g_weight);
		ASSERT_EQ(err, ERR_HANDLER_INVALID);
	}

	TEST_F(test_pciePublish, err_operation_invalid) {
		pciePublish(ph, g_weight);
		err = pciePublish(ph, g_weight);
		ASSERT_EQ(err, ERR_OPERATION_INVALID);
	}

	TEST_F(test_pciePublish, err_weight_invalid) {
		err = pciePublish(ph, g_weight);
		ASSERT_EQ(err, ERR_NONE);
		err = pcieAllocInnerBuf(ph, g_buf_size, &virtualAddr, &physAddr);
		ASSERT_EQ(err, ERR_NONE);
		err = pcieSendData(ph, g_send_size);
		ASSERT_EQ(err, ERR_DMA_XFER_FAIL);
	}

	TEST_F(test_pciePublish, err_none_all_weight) {
		pcieDeInit(ph);

		for (i = 0; i < MAX_WEIGHT_NUM; i++) {
			err = pcieInit(&ph, g_chip_id, g_topic_id);
			ASSERT_EQ(err, ERR_NONE);
			err = pciePublish(ph, i);
			ASSERT_EQ(err, ERR_NONE);

			err = pcieDeInit(ph);
			ASSERT_EQ(err, ERR_NONE);
		}
	}

	TEST_F(test_pciePublish, err_chip_not_ready) {
		err = pciePublish(ph, g_weight);
		ASSERT_EQ(err, ERR_CHIP_NOT_READY);
	}
}

namespace test_pcieSubscribe {
	class test_pcieSubscribe: public::testing::Test {
	protected:
		pcieErrCode err;
		pcieHandler ph;
		uint8_t topicSize;
		virtual void SetUp() override {
			err = pcieInit(&ph, g_chip_id, g_topic_id);
			ASSERT_EQ(err, ERR_NONE);
		}

		virtual void TearDown() override {
			if (err != ERR_NONE) {
				pcieDeInit(ph);
			}
		}
	};

	TEST_F(test_pcieSubscribe, err_none) {
		err = pcieSubscribe(ph);
		ASSERT_EQ(err, ERR_NONE);
	}

	TEST_F(test_pcieSubscribe, err_handle_null) {
		err = pcieSubscribe(NULL);
		ASSERT_EQ(err, ERR_HANDLER_INVALID);
	}

	TEST_F(test_pcieSubscribe, err_handle_invalid) {
		pcieDeInit(ph);
		err = pcieSubscribe(ph);
		ASSERT_EQ(err, ERR_HANDLER_INVALID);
	}

	TEST_F(test_pcieSubscribe, err_operation_invalid) {
		pcieSubscribe(ph);
		err = pcieSubscribe(ph);
		ASSERT_EQ(err, ERR_OPERATION_INVALID);
	}
}

namespace test_pcieGetMaxInnerBufSize {
	class test_pcieGetMaxInnerBufSize: public::testing::Test {
	protected:
		pcieErrCode err;
		pcieHandler ph;
		uint32_t size;
		virtual void SetUp() override {
			err = pcieInit(&ph, g_chip_id, g_topic_id);
			ASSERT_EQ(err, ERR_NONE);
		}

		virtual void TearDown() override {
			if (err != ERR_NONE) {
				pcieDeInit(ph);
			}
		}
	};

	TEST_F(test_pcieGetMaxInnerBufSize, err_none) {
		err = pcieGetMaxInnerBufSize(ph, &size);
		EXPECT_EQ(err, ERR_NONE);
		ASSERT_EQ(size, g_max_buf_size);
		printf("MaxInnerBufSize:%x\n", size);
	}

	TEST_F(test_pcieGetMaxInnerBufSize, err_handle_null) {
		err = pcieGetMaxInnerBufSize(NULL, &size);
		ASSERT_EQ(err, ERR_HANDLER_INVALID);
	}

	TEST_F(test_pcieGetMaxInnerBufSize, err_handle_invalid) {
		pcieDeInit(ph);
		err = pcieGetMaxInnerBufSize(ph, &size);
		ASSERT_EQ(err, ERR_HANDLER_INVALID);
	}

	TEST_F(test_pcieGetMaxInnerBufSize, err_size_null) {
		err = pcieGetMaxInnerBufSize(ph, NULL);
		ASSERT_EQ(err, ERR_PARAMETER_INVALID);
	}
}

namespace test_pcieAllocInnerBuf {
	class test_pcieAllocInnerBuf: public::testing::Test {
	protected:
		pcieErrCode err;
		pcieHandler ph;
		uint32_t size;
		void *virtualAddr;
		uint64_t physAddr;
		virtual void SetUp() override {
			err = pcieInit(&ph, g_chip_id, g_topic_id);
			ASSERT_EQ(err, ERR_NONE);
			err = pcieGetMaxInnerBufSize(ph, &size);
			ASSERT_EQ(err, ERR_NONE);
		}

		virtual void TearDown() override {
			pcieDeInit(ph);
		}
	};

	TEST_F(test_pcieAllocInnerBuf, subscribe_err_none) {
		err = pcieSubscribe(ph);
		ASSERT_EQ(err, ERR_NONE);
		err = pcieAllocInnerBuf(ph, size, &virtualAddr, &physAddr);
		ASSERT_EQ(err, ERR_NONE);
	}

	TEST_F(test_pcieAllocInnerBuf, publish_err_none) {
		err = pciePublish(ph, g_weight);
		ASSERT_EQ(err, ERR_NONE);
		err = pcieAllocInnerBuf(ph, size, &virtualAddr, &physAddr);
		ASSERT_EQ(err, ERR_NONE);
	}

	TEST_F(test_pcieAllocInnerBuf, err_handle_null) {
		err = pciePublish(ph, g_weight);
		ASSERT_EQ(err, ERR_NONE);
		err = pcieAllocInnerBuf(NULL, size, &virtualAddr, &physAddr);
		ASSERT_EQ(err, ERR_HANDLER_INVALID);
	}

	TEST_F(test_pcieAllocInnerBuf, err_handle_invalid) {
		pcieDeInit(ph);
		err = pcieAllocInnerBuf(NULL, size, &virtualAddr, &physAddr);
		ASSERT_EQ(err, ERR_HANDLER_INVALID);
	}

	TEST_F(test_pcieAllocInnerBuf, err_vaddr_null) {
		err = pciePublish(ph, g_weight);
		ASSERT_EQ(err, ERR_NONE);
		err = pcieAllocInnerBuf(ph, size, NULL, &physAddr);
		ASSERT_EQ(err, ERR_PARAMETER_INVALID);
	}

	TEST_F(test_pcieAllocInnerBuf, err_paddr_null) {
		err = pciePublish(ph, g_weight);
		ASSERT_EQ(err, ERR_NONE);
		err = pcieAllocInnerBuf(ph, size, &virtualAddr, NULL);
		ASSERT_EQ(err, ERR_PARAMETER_INVALID);
	}

	TEST_F(test_pcieAllocInnerBuf, err_size_invalid) {
		err = pciePublish(ph, g_weight);
		ASSERT_EQ(err, ERR_NONE);
		err = pcieAllocInnerBuf(ph, g_buf_size, &virtualAddr, &physAddr);
		ASSERT_EQ(err, ERR_PARAMETER_INVALID);
	}

	TEST_F(test_pcieAllocInnerBuf, size_err_none) {
		err = pciePublish(ph, g_weight);
		ASSERT_EQ(err, ERR_NONE);
		err = pcieAllocInnerBuf(ph, g_buf_size, &virtualAddr, &physAddr);
		ASSERT_EQ(err, ERR_NONE);
	}

	TEST_F(test_pcieAllocInnerBuf, err_operation_invalid) {
		err = pcieAllocInnerBuf(ph, size, &virtualAddr, &physAddr);
		ASSERT_EQ(err, ERR_OPERATION_INVALID);
	}
}

namespace test_pcieRegisterUserBuf {
	class test_pcieRegisterUserBuf: public::testing::Test {
	protected:
		pcieErrCode err;
		pcieHandler ph;
		hbmem_addr_t hbmem;
		uint64_t physAddr;
		uint32_t alloc_size = g_buf_size;
		virtual void SetUp() override {
			err = pcieInit(&ph, g_chip_id, g_topic_id);
			ASSERT_EQ(err, ERR_NONE);
			if (alloc_size == 0) {
				alloc_size = g_max_buf_size;
			}
			hbmem = hbmem_alloc(alloc_size, MEM_CACHEABLE, "pcie_api_test");
			ASSERT_NE(hbmem, (hbmem_addr_t)0);
			physAddr = hbmem_phyaddr(hbmem);
		}

		virtual void TearDown() override {
			pcieDeInit(ph);
			if (hbmem != 0) {
				hbmem_free(hbmem);
			}
		}
	};

	TEST_F(test_pcieRegisterUserBuf, subscribe_err_none) {
		err = pcieSubscribe(ph);
		ASSERT_EQ(err, ERR_NONE);
		err = pcieRegisterUserBuf(ph, physAddr, g_buf_size);
		ASSERT_EQ(err, ERR_NONE);
	}

	TEST_F(test_pcieRegisterUserBuf, publish_err_none) {
		err = pciePublish(ph, g_weight);
		ASSERT_EQ(err, ERR_NONE);
		err = pcieRegisterUserBuf(ph, physAddr, g_buf_size);
		ASSERT_EQ(err, ERR_NONE);
	}

	TEST_F(test_pcieRegisterUserBuf, err_handle_null) {
		err = pciePublish(ph, g_weight);
		ASSERT_EQ(err, ERR_NONE);
		err = pcieRegisterUserBuf(NULL, physAddr, g_buf_size);
		ASSERT_EQ(err, ERR_HANDLER_INVALID);
	}

	TEST_F(test_pcieRegisterUserBuf, err_handle_invalid) {
		pcieDeInit(ph);
		err = pcieRegisterUserBuf(ph, physAddr, g_buf_size);
		ASSERT_EQ(err, ERR_HANDLER_INVALID);
	}

	TEST_F(test_pcieRegisterUserBuf, err_size_invalid) {
		err = pciePublish(ph, g_weight);
		ASSERT_EQ(err, ERR_NONE);
		err = pcieRegisterUserBuf(ph, physAddr, g_buf_size);
		ASSERT_EQ(err, ERR_PARAMETER_INVALID);
	}

	TEST_F(test_pcieRegisterUserBuf, err_phy_invalid) {
		err = pciePublish(ph, g_weight);
		ASSERT_EQ(err, ERR_NONE);
		err = pcieRegisterUserBuf(ph, 0xFFFFFFFFFFFFFF00, g_buf_size);
		ASSERT_EQ(err, ERR_IOMMU_MAP_FAIL);
	}

	TEST_F(test_pcieRegisterUserBuf, err_operation_invalid) {
		err = pcieRegisterUserBuf(ph, physAddr, g_buf_size);;
		ASSERT_EQ(err, ERR_OPERATION_INVALID);
	}

	TEST_F(test_pcieRegisterUserBuf, err_change_user_buf) {
		pcieSubscribe(ph);
		pcieRegisterUserBuf(ph, physAddr, g_buf_size);
		hbmem = hbmem_alloc(alloc_size, MEM_CACHEABLE, "pcie_api_test_new");
		ASSERT_NE(hbmem, (hbmem_addr_t)0);
		physAddr = hbmem_phyaddr(hbmem);
		err = pcieRegisterUserBuf(ph, physAddr, g_buf_size);
		ASSERT_EQ(err, ERR_OPERATION_INVALID);
	}
}

namespace test_pcieStartRecv {
	class test_pcieStartRecv: public::testing::Test {
	protected:
		pcieErrCode err;
		pcieHandler ph;
		uint32_t data;
		void *virtualAddr;
		uint64_t physAddr;
		hbmem_addr_t hbmem;
		virtual void SetUp() override {
			err = pcieInit(&ph, g_chip_id, g_topic_id);
			ASSERT_EQ(err, ERR_NONE);
			err = pcieSubscribe(ph);
			ASSERT_EQ(err, ERR_NONE);
		}

		virtual void TearDown() override {
			if (err != ERR_NONE) {
				pcieDeInit(ph);
			}
		}
	};

	TEST_F(test_pcieStartRecv, err_none) {
		pcieAllocInnerBuf(ph, g_buf_size, &virtualAddr, &physAddr);
		ASSERT_EQ(err, ERR_NONE);
		err = pcieStartRecv(ph, recvHandler, &data);
		ASSERT_EQ(err, ERR_NONE);
	}

	TEST_F(test_pcieStartRecv, err_handle_null) {
		err = pcieStartRecv(NULL, recvHandler, &data);
		ASSERT_EQ(err, ERR_HANDLER_INVALID);
	}

	TEST_F(test_pcieStartRecv, err_handle_invalid) {
		pcieDeInit(ph);
		err = pcieStartRecv(ph, recvHandler, &data);
		ASSERT_EQ(err, ERR_HANDLER_INVALID);
	}

	TEST_F(test_pcieStartRecv, err_none_data_null) {
		pcieAllocInnerBuf(ph, g_buf_size, &virtualAddr, &physAddr);
		ASSERT_EQ(err, ERR_NONE);
		err = pcieStartRecv(ph, recvHandler, NULL);
		ASSERT_EQ(err, ERR_NONE);
	}

	TEST_F(test_pcieStartRecv, err_recvHandler_invalid) {
		err = pcieStartRecv(ph, NULL, &data);
		ASSERT_EQ(err, ERR_PARAMETER_INVALID);
	}

	TEST_F(test_pcieStartRecv, err_no_available_buffer) {
		err = pcieStartRecv(ph, recvHandler, &data);
		ASSERT_EQ(err, ERR_BUFFER_NOT_AVAILABLE);
	}

	TEST_F(test_pcieStartRecv, start_recv_inner_buf) {
		pcieAllocInnerBuf(ph, g_buf_size, &virtualAddr, &physAddr);
		ASSERT_EQ(err, ERR_NONE);
		err = pcieStartRecv(ph, recvHandler, &data);
		EXPECT_EQ(err, ERR_NONE);
		msleep(1000);
	}

	TEST_F(test_pcieStartRecv, start_recv_user_buf) {
		hbmem = hbmem_alloc(g_buf_size, MEM_CACHEABLE, "pcie_api_test");
		ASSERT_NE(hbmem, (hbmem_addr_t)0);
		physAddr = hbmem_phyaddr(hbmem);

		err = pcieRegisterUserBuf(ph, physAddr, g_buf_size);
		EXPECT_EQ(err, ERR_NONE);

		err = pcieStartRecv(ph, recvHandler, &data);
		EXPECT_EQ(err, ERR_NONE);
		msleep(1000);
	}
}

namespace test_pcieSendData {
	class test_pcieSendData: public::testing::Test {
	protected:
		pcieErrCode err;
		pcieHandler ph;
		uint32_t data;
		void *virtualAddr;
		uint64_t physAddr;
		hbmem_addr_t hbmem;
		virtual void SetUp() override {
			err = pcieInit(&ph, g_chip_id, g_topic_id);
			ASSERT_EQ(err, ERR_NONE);
			err = pciePublish(ph, g_weight);
			ASSERT_EQ(err, ERR_NONE);
		}

		virtual void TearDown() override {
			if (err != ERR_NONE) {
				pcieDeInit(ph);
			}
		}
	};

	TEST_F(test_pcieSendData, err_none) {
		pcieAllocInnerBuf(ph, g_buf_size, &virtualAddr, &physAddr);
		ASSERT_EQ(err, ERR_NONE);
		err = pcieSendData(ph, g_send_size);
		ASSERT_EQ(err, ERR_NONE);
	}

	TEST_F(test_pcieSendData, err_handle_null) {
		err = pcieSendData(NULL, g_send_size);
		ASSERT_EQ(err, ERR_HANDLER_INVALID);
	}

	TEST_F(test_pcieSendData, err_handle_invalid) {
		pcieDeInit(ph);
		err = pcieSendData(ph, g_send_size);
		ASSERT_EQ(err, ERR_HANDLER_INVALID);
	}

	TEST_F(test_pcieSendData, err_size_invalid) {
		pcieAllocInnerBuf(ph, g_buf_size, &virtualAddr, &physAddr);
		ASSERT_EQ(err, ERR_NONE);
		err = pcieSendData(ph, g_send_size);
		ASSERT_EQ(err, ERR_SEND_SIZE_INVALID);
	}

	TEST_F(test_pcieSendData, err_operation_invalid) {
		pcieDeInit(ph);
		err = pcieInit(&ph, g_chip_id, g_topic_id);
		ASSERT_EQ(err, ERR_NONE);
		err = pcieSendData(ph, g_send_size);
		ASSERT_EQ(err, ERR_OPERATION_INVALID);
	}

	TEST_F(test_pcieSendData, err_buffer_not_available) {
		err = pcieSendData(ph, g_send_size);
		ASSERT_EQ(err, ERR_BUFFER_NOT_AVAILABLE);
	}

	TEST_F(test_pcieSendData, err_subscribe_not_exist) {
		err = pcieSendData(ph, g_send_size);
		ASSERT_EQ(err, ERR_SUBSCRIBE_NOT_EXIST);
	}

	TEST_F(test_pcieSendData, err_none_user_buf) {
		pcieDeInit(ph);
		err = pcieInit(&ph, g_chip_id, g_topic_id);
		ASSERT_EQ(err, ERR_NONE);
		err = pciePublish(ph, g_weight);
		ASSERT_EQ(err, ERR_NONE);

		hbmem = hbmem_alloc(g_buf_size, MEM_CACHEABLE, "pcie_api_test");
		ASSERT_NE(hbmem, (hbmem_addr_t)0);
		physAddr = hbmem_phyaddr(hbmem);

		err = pcieRegisterUserBuf(ph, physAddr, g_buf_size);
		EXPECT_EQ(err, ERR_NONE);

		err = pcieSendData(ph, g_send_size);
		ASSERT_EQ(err, ERR_NONE);
	}
}

int main(int argc, char* argv[])
{
	if (argc < 3) {
		usage(argv[0]);
		return -1;
	}
	parse_custom_opts(argc, argv);

	::testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
}
