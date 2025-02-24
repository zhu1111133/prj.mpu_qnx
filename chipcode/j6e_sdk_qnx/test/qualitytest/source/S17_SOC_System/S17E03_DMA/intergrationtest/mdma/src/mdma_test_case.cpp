/**********************************************************************
 * J6 DMA driver tester.
 *
 * Copyright (c) 2020 Horizon Robotics, Inc.
 * All Rights Reserved. Horizon Robotics Proprietary and Confidential.
 */

#include <assert.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <time.h>
#include "gtest/gtest.h"

#define J6_DMA_IOC_MAGIC     0x83

/* The testing driver can manage a series of buffers.  These are
 * allocated and freed using these calls. */
struct j6_dma_alloc_req {
	int size;		/* Size of this request, in bytes. */
	int bufnum;		/* OUT: Number of buffer allocated. */
};
#define J6_DMA_IOALLOC _IOWR(J6_DMA_IOC_MAGIC, 2, struct j6_dma_alloc_req)

/* Free the specified buffer. */
#define J6_DMA_IOFREE _IOW(J6_DMA_IOC_MAGIC, 3, int)

/* Free all used buffers. */
#define J6_DMA_IOFREEALL  _IO(J6_DMA_IOC_MAGIC, 7)

/* Read/write data into kernel buffer. */
struct j6_dma_bufxfer {
	void *data;
	int size;
	int bufnum;
};
#define J6_DMA_IOWBUF _IOW(J6_DMA_IOC_MAGIC, 4, struct j6_dma_bufxfer)
#define J6_DMA_IORBUF _IOW(J6_DMA_IOC_MAGIC, 5, struct j6_dma_bufxfer)

/* Use the data mover to copy from one buffer to another. */
struct j6_dma_scopy {
	int srcbuf;
	int destbuf;
	int size;
	int dev_id;
	int chan_id;
	unsigned long timecost;
};
#define J6_DMA_IOSCOPY _IOWR(J6_DMA_IOC_MAGIC, 6, struct j6_dma_scopy)


#define HOBOT_DMA_TEST_DEV_NAME "/dev/hobot_dma_test"

#define BUFFER_SIZE 0x4000000
#define DMA_MAX_DEVICE 2
int dma_max_chan[DMA_MAX_DEVICE] = {2, 2};

int buf[2];

char tmp_buffer[2][BUFFER_SIZE];

extern uint32_t g_device;
extern uint32_t g_channel;
extern uint32_t g_size;
extern uint32_t g_run_time;
extern uint32_t g_test_mode;

static int64_t time_cost_ms(struct timeval *start, struct timeval *end)
{
	int64_t time_ms = -1;
	time_ms = (end->tv_sec - start->tv_sec) * 1000 + (end->tv_usec - start->tv_usec) / 1000;
	// test_vio_info("time cost %d ms", time_ms);
	return time_ms;
}

class MDMATest : public testing::Test {
protected:
	static void SetUpTestCase() {
		std::cout << "Setup CaseTest MDMATest" << std::endl;
	}

	static void TearDownTestCase() {
		std::cout << "Tear down CaseTest MDMATest" << std::endl;
	}

public:
	void SetUp() override {
		// init
	}

	void TearDown() override {
		// deinit
	}
};

/******************************************************************************/
/*-----------------------------------assistant function-----------------------*/
/******************************************************************************/

void set_pattern(char *buf, unsigned seed)
{
	uint32_t i;
	unsigned *lbuf = (unsigned *) buf;

	assert(((long) buf & 3) == 0);

	for (i = 0; i < g_size / 4; i++) {
		lbuf[i] = seed;
		if (seed & 1)
			seed = (seed >> 1) ^ 0x80000057;
		else
			seed >>= 1;
	}
}

int check_pattern(char *buf, unsigned seed)
{
	uint32_t i;
	unsigned *lbuf = (unsigned *) buf;

	assert(((long) buf & 3) == 0);

	for (i = 0; i < g_size / 4; i++) {
		if (lbuf[i] != seed) {
			printf("Buffer comparison mismatch\n");
			return -1;
		}
		if (seed & 1)
			seed = (seed >> 1) ^ 0x80000057;
		else
			seed >>= 1;
	}

	return 0;
}

int alloc_buffer(int fd, int size)
{
	int res;
	struct j6_dma_alloc_req req;

	req.size = size;
	res = ioctl(fd, J6_DMA_IOALLOC, &req);
	if (res != 0) {
		perror(__FUNCTION__);
		exit(1);
	}

	return req.bufnum;
}

int free_buffer(int fd, int32_t num)
{
	int res;

	res = ioctl(fd, J6_DMA_IOFREE, num);
	if (res != 0) {
		perror(__FUNCTION__);
		exit(1);
	}

	return 0;
}

void write_data(int fd, int bufnum, void *data, int size)
{
	int res;
	struct j6_dma_bufxfer req;

	req.data = data;
	req.size = size;
	req.bufnum = bufnum;

	res = ioctl(fd, J6_DMA_IOWBUF, &req);
	if (res != 0) {
		perror(__FUNCTION__);
		exit(1);
	}
}

void read_data(int fd, int bufnum, void *data, int size)
{
	int res;
	struct j6_dma_bufxfer req;

	req.data = data;
	req.size = size;
	req.bufnum = bufnum;

	res = ioctl(fd, J6_DMA_IORBUF, &req);
	if (res != 0) {
		perror(__FUNCTION__);
		exit(1);
	}
}

int copy_buffer(int fd, int src, int dest, int size, int dev, int chan)
{
	struct j6_dma_scopy req;
	int ret = 0;
	unsigned long int speed;
	req.srcbuf = src;
	req.destbuf = dest;
	req.size = size;
	req.dev_id = dev;
	req.chan_id = chan;

	ret = ioctl(fd, J6_DMA_IOSCOPY, &req);
	if (ret != 0)
		perror(__FUNCTION__);

	speed = ((unsigned long int)size * 1000000 ) / req.timecost; // KB/sec
	// printf("==============================================\n");
	// printf("Mdma test: time cost %lu, data size = %u\n", req.timecost, size);
	printf("this is DMA%d, channel %d, speed:%lu.%lu MB/s\n", dev, chan, speed / 1000, speed - (speed / 1000) * 1000);
	// printf("==============================================\n");

	return ret;
}

int dma_copy_buffer_check(int fd) {
	int ret = 0;

	set_pattern(tmp_buffer[0], 1);
	set_pattern(tmp_buffer[1], 2);

	write_data(fd, buf[0], tmp_buffer[0], g_size);
	write_data(fd, buf[1], tmp_buffer[1], g_size);

	memset(tmp_buffer[0], 0, g_size);
	memset(tmp_buffer[1], 0, g_size);

	read_data(fd, buf[0], tmp_buffer[0], g_size);
	ret = check_pattern(tmp_buffer[0], 1);
	if (ret) {
		printf("dma%dchan%d: write and read buffer 0 failed\n", g_device, g_channel);
		return ret;
	}

	read_data(fd, buf[1], tmp_buffer[0], g_size);
	ret = check_pattern(tmp_buffer[0], 2);
	if (ret) {
		printf("dma%dchan%d: write and read buffer 1 failed\n", g_device, g_channel);
		return ret;
	}

	memset(tmp_buffer[0], 0, g_size);
	memset(tmp_buffer[1], 0, g_size);

	ret = copy_buffer(fd, buf[0], buf[1], (int32_t)g_size, (int32_t)g_device, (int32_t)g_channel);
	if (ret) {
		if (ret != 1) {
			printf("dma%dchan%d: copy buffer failed, ret:%d\n", g_device, g_channel, ret);
			return ret;
		}
		printf("WARNING: dma%dchan%d: request chan failed\n", g_device, g_channel);
		return ret;
	}

	read_data(fd, buf[0], tmp_buffer[0], g_size);
	ret = check_pattern(tmp_buffer[0], 1);
	if (ret) {
		printf("dma%dchan%d: write and read buffer 0 failed\n", g_device, g_channel);
		return ret;
	}

	read_data(fd, buf[1], tmp_buffer[1], g_size);
	ret = check_pattern(tmp_buffer[1], 1);
	if (ret) {
		printf("dma%dchan%d: dma memcpy failed\n", g_device, g_channel);
		return ret;
	}


	return 0;
}

TEST_F(MDMATest, test_mdma_all_channels)
{
	int fd;
	int i;
	int ret = 0;
	struct timeval time_now;
	struct timeval time_start;
	int64_t time_cost;

	printf("Test DMA transfer start with data size %u\n", g_size);

	fd = open(HOBOT_DMA_TEST_DEV_NAME, O_RDWR | O_NONBLOCK);
	ASSERT_GE(fd, 0);
	if (fd < 0) {
		printf("Unable to open %s, fd = %d\n", HOBOT_DMA_TEST_DEV_NAME, fd);
		exit(1);
	}

	for (i = 0; i < 2; i++) {
		buf[i] = alloc_buffer(fd, g_size);
		// printf("Got user buffer %d for %d\n", buf[i], i);
	}

	gettimeofday(&time_start, NULL);

	while (1) {
		EXPECT_EQ(0, ret = dma_copy_buffer_check(fd));
		gettimeofday(&time_now, NULL);
		if (g_run_time == 0)
			break;
		time_cost = time_cost_ms(&time_start, &time_now);
		if (time_cost < 0 ||time_cost > (int64_t)g_run_time * 1000)
			break;

	}

	for (i = 0; i < 2; i++) {
		free_buffer(fd, buf[i]);
	}

	close(fd);

	if (ret) {
		printf("dma memcpy test failed!\n");
		exit(1);
	} else {
		printf("dma memcpy test pass!\n");
		exit(0);
	}
}
