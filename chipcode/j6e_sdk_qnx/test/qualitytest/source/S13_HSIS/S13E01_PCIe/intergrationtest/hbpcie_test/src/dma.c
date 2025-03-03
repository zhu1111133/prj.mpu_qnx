/************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2016-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <pthread.h>

#include "hb_pcie.h"
#include "common.h"


struct dma_addr_info {
	uint64_t local_iova;
	uint64_t remote_iova;
	uint64_t dma_size;
	void *vaddr;
};

struct init_status_data {
	int32_t magic_num;
	int32_t init_status;
};

struct threadInfo {
	pthread_t send_thread;
	pthread_t recv_thread;
	int32_t handle;
	struct dma_addr_info dma_addr;
} g_thread_info[PCIE_DMA_CHANNEL_MAX];

pthread_t send_status_thread;
pthread_t recv_status_thread;
pthread_t recv_daemon_thread;

_Atomic unsigned long send_frames = 0;
_Atomic unsigned long recv_frames = 0;

pthread_mutex_t dma_recv_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t send_fram_mutex = PTHREAD_MUTEX_INITIALIZER;

uint64_t psize = TEST_DMA_BUF_SIZE;
struct test_information *dma_test_info;

unsigned long CurrentTs()
{
	struct timeval tv;
	gettimeofday(&tv, NULL);
	return tv.tv_sec * 1000 + tv.tv_usec / 1000;
}

static int32_t get_init_status(int32_t handle, int32_t channel)
{
	struct init_status_data init_data;
	int32_t init_status;
	uint32_t ret;

	ret = hb_pcie_bar_read(handle, PCIE_TEST_INIT_STATUS_OFFSET +
		channel * sizeof(struct init_status_data), &init_data, sizeof(struct init_status_data));
	if (ret) {
		printf("hb_pcie_bar_read %d\n", ret);
		return ret;
	}

	if (init_data.magic_num == PCIE_MAGIC_NUM)
		init_status = init_data.init_status;
	else
		init_status = INVALID_STATE;

	return init_status;
}

static int set_init_status(int32_t handle, int32_t channel, int32_t status)
{
	struct init_status_data init_data;

	init_data.magic_num = PCIE_MAGIC_NUM;
	init_data.init_status = status;
	// printf("write status %d\n", init_data.init_status);

	return hb_pcie_bar_write(handle, PCIE_TEST_INIT_STATUS_OFFSET +
		 channel * sizeof(struct init_status_data), &init_data, sizeof(struct init_status_data));
}

static void perf_dma_receive_handler(int chan, const struct element *elist, int nr, void *d)
{
	int i;
	unsigned int crc, crc2;
	int offset;
	static uint32_t frame_id[PCIE_DMA_CHANNEL_MAX] = {0};
	uint32_t frame_id_remote = 0;
	struct dma_addr_info dma_recv_addr;

	pthread_mutex_lock(&dma_recv_mutex);

	if ((dma_test_info->rc_mode) && ((dma_test_info->dma_info.dma_test_mode == DMA_WRITE_READ_TEST))) {
		dma_recv_addr.local_iova = g_thread_info[chan].dma_addr.local_iova + psize;
		dma_recv_addr.remote_iova = g_thread_info[chan].dma_addr.remote_iova + psize;
		dma_recv_addr.vaddr = g_thread_info[chan].dma_addr.vaddr +psize;
	} else {
		dma_recv_addr.local_iova = g_thread_info[chan].dma_addr.local_iova;
		dma_recv_addr.remote_iova = g_thread_info[chan].dma_addr.remote_iova;
		dma_recv_addr.vaddr = g_thread_info[chan].dma_addr.vaddr;
	}

	for (i = 0; i < nr; i++) {
		offset = elist[i].dest - dma_recv_addr.local_iova;
		if (dma_test_info->verify_check) {
			hb_pcie_mem_cache_invaid(g_thread_info[chan].handle, dma_recv_addr.local_iova + offset, elist[i].size);
			crc = crc32(dma_recv_addr.vaddr + offset, elist[i].size - 4);
		} else {
			hb_pcie_mem_cache_invaid(g_thread_info[chan].handle, dma_recv_addr.local_iova + offset, 4);
			crc = *(unsigned int *)(dma_recv_addr.vaddr + offset);
		}

		crc2 = *(unsigned int *)(dma_recv_addr.vaddr + offset + elist[i].size - 4);
		
		if (crc != crc2) {
			printf("CRC check fail @element%d\n", i);
			exit(0);
		}
		pthread_mutex_unlock(&dma_recv_mutex);
	}

	if(dma_test_info->frame_check) {
		struct PCIeHeader *header = (struct PCIeHeader *)(dma_recv_addr.vaddr);
		frame_id_remote = header->frame_id;
		if (frame_id_remote != frame_id[chan]) {
			printf("%2x:%2x miss frame: chan%d %d@%d \n", dma_test_info->cd_id,
							dma_test_info->bus_id, chan, frame_id_remote, frame_id[chan]);
		}
		frame_id[chan]++;
	}

	if (dma_test_info->wait_ack) {
		set_receiver_ack(g_thread_info[chan].handle, chan, 1);
	}

	if (recv_frames++ >	dma_test_info->dma_info.dma_receive_cnt) {
		g_exit_flag = 1;
	}
}

int perf_dma_write(struct test_information *dma_info)
{
	int i;
	int ret;
	int offset = 0;
	int ele_nr;
	struct element ele_list[8];
	uint64_t src_buf_phys, dest_buf_phys;
	char *dma_buf;
	unsigned int crc = 0;
	uint64_t id;
	static uint64_t cnt = 100;
	int32_t handle = dma_info->handle;
	int32_t channel = dma_info->dma_info.channel;
	int32_t buf_size = dma_info->buf_size;

	src_buf_phys = dma_info->dma_info.local_dma_buf_phys;
	dest_buf_phys = dma_info->dma_info.remote_dma_buf_phys;
	dma_buf = dma_info->dma_info.local_dma_buf;
	struct PCIeHeader *header = (struct PCIeHeader *)(dma_buf);

	if (dma_info->verify_check) {
		random_buf(dma_buf, buf_size);
		hb_pcie_mem_cache_clean(handle, src_buf_phys, buf_size);
	}

	ele_nr = 1;

	for (i = 0; i < ele_nr; i++) {
		ele_list[i].size = buf_size;
		ele_list[i].src = src_buf_phys + offset;
		ele_list[i].dest = dest_buf_phys + offset;

		if (dma_info->verify_check) {
			crc = crc32(dma_buf + offset, buf_size - 4);
		} else {
			crc = *(unsigned int *)(dma_buf + offset);
		}

		*(int *)(dma_buf + offset + buf_size - 4) = crc;

		offset += ele_list[i].size;
	}

	if (dma_info->dma_info.dma_ts) {
		id = ((uint64_t)channel << 62) | (cnt++);
		hb_pcie_dbg_dma_write_set_id(handle, id);
	}

	if (dma_info->frame_check) {
		header->frame_id = dma_info->fram_id;
		header->channel_id = channel;
		header->dest_adrr = ele_list[i].dest;
		//printf("send frame_id: %ld, channel%ld, dest: %lx\n", header->frame_id, channel, ele_list[i].dest);
	}

	if (dma_info->dma_info.strict_mode) {
		if (hb_pcie_remote_recevier_installed(handle, channel) == 0) {
			ret = hb_pcie_dma_write_strict(handle, ele_list, ele_nr, 1);
		} else {
			ret = -1;
		}
	} else {
		ret = hb_pcie_dma_write(handle, ele_list, ele_nr, 1);
	}

	return ret;
}

void perf_dma_test_deinit(uint32_t channel) {
	int handle = g_thread_info[channel].handle;

	set_init_status(handle, channel, INITIAL_STATE);

	if ((dma_test_info->dma_info.dma_test_mode == DMA_RECV_TEST) ||
				(dma_test_info->dma_info.dma_test_mode == DMA_WRITE_READ_TEST)) {
		hb_pcie_uninstall_receiver(handle);
	}
	hb_pcie_release_dma(handle);
	hb_pcie_bar_release(handle);

	hb_pcie_mem_free(handle, g_thread_info[channel].dma_addr.dma_size,
				g_thread_info[channel].dma_addr.local_iova, g_thread_info[channel].dma_addr.vaddr);

	hb_pcie_deinit(handle);
}

int32_t wait_init_status_handshake(uint32_t handle, uint32_t channel) {
	int32_t test_init_status;

	test_init_status = get_init_status(handle, channel);
	if ((test_init_status > TEST_STATUS_MAX_VAL) || (test_init_status < INITIAL_STATE)) {
		set_init_status(handle, channel, INITIAL_STATE);
	}

	test_init_status = get_init_status(handle, channel);
	if (test_init_status == INITIAL_STATE) {
		set_init_status(handle, channel, ONE_END_READY_STATE);
	} else if (test_init_status == ONE_END_READY_STATE) {
		set_init_status(handle, channel, HANDSHAKE_SUC_STATE);
	} else {
		printf("init status abnorm:%d\n", test_init_status);
		set_init_status(handle, channel, INITIAL_STATE);
		return -1;
	}

	while(get_init_status(handle, channel) < HANDSHAKE_SUC_STATE) {
		msleep(1000);
		printf("wait init handshake \n");
	}

	return 0;
}

int32_t perf_dma_test_init(uint32_t channel)
{
	int ret = -1;
	int handle;
	struct test_information perf_test_info;
	uint64_t alloc_size;
	uint64_t local_dma_buf_phys, remote_dma_buf_phys;
	char *local_dma_buf = NULL;

	memcpy(&perf_test_info, dma_test_info, sizeof(perf_test_info));
	perf_test_info.bar_info.bar_name_index = channel;
	alloc_size = (perf_test_info.dma_info.dma_test_mode == DMA_WRITE_READ_TEST) ? psize * 2: psize;

	perf_test_info.bar_info.bar_flag = HB_PCIE_BAR_FLAG_CLEAR;
	handle = test_dma_info_init(&perf_test_info, alloc_size);
	if (handle < 0) {
		return -1;
	}
	local_dma_buf = perf_test_info.dma_info.local_dma_buf;

	ret = hb_pcie_request_dma(handle, channel);
	if (ret) {
		printf("bar request fail: %d\n", ret);
		goto err_dma_request;
	}

	if ((perf_test_info.dma_info.dma_test_mode == DMA_RECV_TEST) ||
				(perf_test_info.dma_info.dma_test_mode == DMA_WRITE_READ_TEST)) {
		ret = hb_pcie_install_receiver(handle, perf_dma_receive_handler, NULL);
		if (ret != HB_PCIE_ERR_NONE) {
			printf("install_receiver failed: %d\n", ret);
			goto err_install_recv;
		}
	}

	ret = wait_init_status_handshake(handle, channel);
	if(ret) {
		goto err_init_status;
	}

	dma_test_info->init_status[channel] = HANDSHAKE_SUC_STATE;

	if (perf_test_info.rc_mode) {
		ret = get_dma_buf_phys(handle, &local_dma_buf_phys, &remote_dma_buf_phys, perf_test_info.rc_mode);
	} else {
		ret = get_dma_buf_phys(handle, &remote_dma_buf_phys, &local_dma_buf_phys, perf_test_info.rc_mode);
	}
	if (ret != HB_PCIE_ERR_NONE) {
		printf("get dma buf phy failed: %d\n", ret);
		goto err_get_dma_buf;
	}

	g_thread_info[channel].dma_addr.local_iova = local_dma_buf_phys;
	g_thread_info[channel].dma_addr.vaddr = (void *)local_dma_buf;
	g_thread_info[channel].dma_addr.remote_iova = remote_dma_buf_phys;
	g_thread_info[channel].dma_addr.dma_size = alloc_size;
	g_thread_info[channel].handle = handle;

	return 0;

err_get_dma_buf:
err_init_status:
	hb_pcie_uninstall_receiver(handle);
err_install_recv:
	hb_pcie_release_dma(handle);
err_dma_request:
	hb_pcie_bar_release(handle);
	hb_pcie_deinit(handle);

	return ret;
}

void *thread_send(void *arg)
{
	int ret = -1;
	uint32_t channel = (uint64_t)arg;
	uint64_t frame_id = 0;
	struct test_information dma_xmit_info;

	ret = perf_dma_test_init(channel);
	if (ret) {
		printf("dma test init fail\n");
		exit(1);
	}
	printf("remote_iova: %lx, local_iova: %lx\n", g_thread_info[channel].dma_addr.remote_iova,
														g_thread_info[channel].dma_addr.local_iova);
	msleep(2000);
	if (dma_test_info->dma_info.dma_test_mode == DMA_WRITE_READ_TEST) {
		if (dma_test_info->rc_mode) {
			dma_xmit_info.dma_info.remote_dma_buf_phys = g_thread_info[channel].dma_addr.remote_iova;
			dma_xmit_info.dma_info.local_dma_buf_phys = g_thread_info[channel].dma_addr.local_iova;
			dma_xmit_info.dma_info.local_dma_buf = g_thread_info[channel].dma_addr.vaddr;
		} else {
			dma_xmit_info.dma_info.remote_dma_buf_phys = g_thread_info[channel].dma_addr.remote_iova + psize;
			dma_xmit_info.dma_info.local_dma_buf_phys = g_thread_info[channel].dma_addr.local_iova + psize;
			dma_xmit_info.dma_info.local_dma_buf = g_thread_info[channel].dma_addr.vaddr + psize;
		}
	} else {
		dma_xmit_info.dma_info.remote_dma_buf_phys = g_thread_info[channel].dma_addr.remote_iova;
		dma_xmit_info.dma_info.local_dma_buf_phys = g_thread_info[channel].dma_addr.local_iova;
		dma_xmit_info.dma_info.local_dma_buf = g_thread_info[channel].dma_addr.vaddr;
	}
	dma_xmit_info.buf_size = psize;
	dma_xmit_info.dma_info.channel = channel;
	dma_xmit_info.dma_info.dma_test_mode = dma_test_info->dma_info.dma_test_mode;
	dma_xmit_info.dma_info.dma_ts = 0;
	dma_xmit_info.frame_check = dma_test_info->frame_check;
	dma_xmit_info.dma_info.strict_mode = dma_test_info->dma_info.strict_mode;
	dma_xmit_info.handle = g_thread_info[channel].handle;
	dma_xmit_info.verify_check = dma_test_info->verify_check;

	while (1) {
		//clock_gettime(CLOCK_REALTIME, &pkg[channel]->ts);
		dma_xmit_info.fram_id = frame_id;

		ret = perf_dma_write(&dma_xmit_info);
		if(ret) {
			printf("hb_pcie_dma_write failed,channel:%d, error: %d\n", channel, ret);
			exit(1);
		}
		if(dma_xmit_info.frame_check == 1) {
			frame_id++;
		}

		if (dma_test_info->wait_ack) {
			wait_receiver_ack(g_thread_info[channel].handle, channel);
			set_receiver_ack(g_thread_info[channel].handle, channel, 0);
		}

		pthread_mutex_lock(&send_fram_mutex);
		if (send_frames++ > dma_test_info->dma_info.dma_write_cnt) {
			g_exit_flag = 1;
		}
		pthread_mutex_unlock(&send_fram_mutex);

		if (g_exit_flag != 0) {
			perf_dma_test_deinit(channel);
			break;
		}
	}

	return NULL;
}

void *thread_recv(void *arg)
{
	int ret = -1;
	uint32_t channel = (uint64_t)arg;

	ret = perf_dma_test_init(channel);
	if (ret) {
		printf("dma test init fail\n");
		exit(1);
	}
	printf("remote_iova: %lx, local_iova: %lx\n", g_thread_info[channel].dma_addr.remote_iova,
														g_thread_info[channel].dma_addr.local_iova);
	while (1) {
		if(g_exit_flag !=0) {
			perf_dma_test_deinit(channel);
			return NULL;
		}
		msleep(50);
	}
}

void *send_status_print(void *arg)
{
	uint32_t i;
	while (1) {
		for(i = 0; i< dma_test_info->dma_info.chan_num; i++) {
			if (dma_test_info->init_status[i] != HANDSHAKE_SUC_STATE) {
				msleep(100);
				break;
			}
		}
		if ((i == dma_test_info->dma_info.chan_num) || (g_exit_flag != 0)) {
			break;
		}
	}

	while (1) {
		unsigned long start_ts = CurrentTs();
		unsigned long frame_start_count = send_frames;
		msleep(2000);
		unsigned long end_ts = CurrentTs();
		unsigned long frame_count = send_frames - frame_start_count;
		unsigned long duration = end_ts - start_ts;

		printf("%2x:%2x: Send frames%ld, speed:%f MB/s \n", dma_test_info->cd_id, dma_test_info->bus_id,
										send_frames, frame_count * psize / (duration / 1000.0) / 1024 / 1024);
		if (g_exit_flag != 0) {
			break;
		}
	}

	return NULL;
}

void dma_perf_test_send(struct test_information *test_info)
{
	printf("Test send start with dma pkt %lx \n", psize);
	dma_test_info = test_info;

	for (uint32_t i = 0; i < test_info->dma_info.chan_num; i++)
		pthread_create(&g_thread_info[i].send_thread, NULL, thread_send, (void*)(uint64_t)i);

	pthread_create(&send_status_thread, NULL, send_status_print, NULL);

	for (uint32_t i = 0; i < test_info->dma_info.chan_num; i++) {
		(void)pthread_join(g_thread_info[i].send_thread, NULL);
	}

	(void)pthread_join(send_status_thread, NULL);
}

static void *recv_status_print(void *arg)
{
	uint32_t i;
	printf("recv_status_print start\n");

	while (1) {
		for(i = 0; i< dma_test_info->dma_info.chan_num; i++) {
			if (dma_test_info->init_status[i] != HANDSHAKE_SUC_STATE) {
				msleep(100);
				break;
			}
		}
		if ((i == dma_test_info->dma_info.chan_num) || (g_exit_flag != 0)) {
			break;
		}
	}

	while (1) {
		unsigned long start_ts = CurrentTs();
		unsigned long frame_start_count = recv_frames;
		msleep(2000);
		unsigned long end_ts = CurrentTs();
		unsigned long frame_count = recv_frames - frame_start_count;
		unsigned long duration = end_ts - start_ts;

		printf("%2x:%2x: Recv frames:%ld, speed:%f MB/s \n", dma_test_info->cd_id, dma_test_info->bus_id,
										recv_frames, frame_count * psize / (duration / 1000.0) / 1024 / 1024);
		if (g_exit_flag != 0) {
			return NULL;
		}
	}
}

void dma_perf_test_recv(struct test_information *test_info)
{
	printf("Test recv start with dma pkt %lx \n", psize);
	dma_test_info = test_info;

	for (uint32_t i = 0; i < test_info->dma_info.chan_num; i++) {
		pthread_create(&g_thread_info[i].recv_thread, NULL, thread_recv, (void*)(uint64_t)i);
	}

	(void)pthread_create(&recv_status_thread, NULL, recv_status_print, NULL);

	for (uint32_t i = 0; i < test_info->dma_info.chan_num; i++) {
		(void)pthread_join(g_thread_info[i].recv_thread, NULL);
	}

	(void)pthread_join(recv_status_thread, NULL);
}


void dma_perf_test_recv_send(struct test_information *test_info)
{
	dma_test_info = test_info;

	for (uint32_t i = 0; i < test_info->dma_info.chan_num; i++) {
		pthread_create(&g_thread_info[i].send_thread, NULL, thread_send, (void*)(uint64_t)i);
	}
	pthread_create(&recv_status_thread, NULL, recv_status_print, NULL);
	msleep(1000);
	pthread_create(&send_status_thread, NULL, send_status_print, NULL);

	for (uint32_t i = 0; i < test_info->dma_info.chan_num; i++) {
		(void)pthread_join(g_thread_info[i].send_thread, NULL);
	}

	(void)pthread_join(recv_status_thread, NULL);
	(void)pthread_join(send_status_thread, NULL);
}

int dma_write_test(int handle, int chan, char *local_dma_buf, uint64_t local_dma_buf_phys,
		uint64_t remote_dma_buf_phys, int buf_size, int strict_mode, int verify_check, int dma_ts)
{
	int i;
	int ret;
	int offset = 0;
	int size;
	int ele_nr;
	struct element ele_list[8];
	uint64_t src_buf_phys, dest_buf_phys;
	char *dma_buf;
	unsigned int crc = 0;
	uint64_t id;
	static uint64_t cnt = 100;

	src_buf_phys = local_dma_buf_phys + chan * buf_size / 32;
	dest_buf_phys = remote_dma_buf_phys + chan * buf_size / 32;
	dma_buf = local_dma_buf + chan * buf_size / 32;

	if (verify_check) {
		random_buf(dma_buf, buf_size / 32);
	}

	ele_nr = random_size(1, 8);

	for (i = 0; i < ele_nr; i++) {
		size = random_size(4, buf_size / 32 /ele_nr) / 4 * 4;
		ele_list[i].size = size;
		ele_list[i].src = src_buf_phys + offset;
		ele_list[i].dest = dest_buf_phys + offset;

		/* last 32bit store crc32 */
		if (verify_check) {
			crc = crc32(dma_buf + offset, size - 4);
			hb_pcie_mem_cache_clean(handle, src_buf_phys + offset, size);
		} else {
			crc = *(unsigned int *)(dma_buf + offset);
			hb_pcie_mem_cache_clean(handle, src_buf_phys + offset, 4);
		}

		*(int *)(dma_buf + offset + size - 4) = crc;
		printf("ch%d write ele%02d/%02d %lx -> %lx (%lx) crc:%08x %08x\n", chan, i, ele_nr,
				ele_list[i].src, ele_list[i].dest, ele_list[i].size,
				crc, *(unsigned int *)(dma_buf + offset));
		offset += ele_list[i].size;
	}

	if (dma_ts) {
		id = ((uint64_t)chan << 62) | (cnt++);
		hb_pcie_dbg_dma_write_set_id(handle, id);
	}

	if (strict_mode) {
		if (hb_pcie_remote_recevier_installed(handle, chan) == 0) {
			ret = hb_pcie_dma_write_strict(handle, ele_list, ele_nr, 1);
		} else {
			ret = -1;
		}
	} else {
		ret = hb_pcie_dma_write(handle, ele_list, ele_nr, 1);
	}

	return ret;
}

int dma_rw_test(int handle, int chan, char *local_dma_buf, uint64_t local_dma_buf_phys,
											   uint64_t remote_dma_buf_phys, int buf_size)
{
	int i;
	int ret;
	int offset;
	int ele_nr;
	struct element ele_list[8];
	uint64_t src_buf_phys, dest_buf_phys;
	char *dma_buf;

	ele_nr = 8;
	dma_buf = local_dma_buf + chan * buf_size / 32;
	random_buf(dma_buf, buf_size / 64);
	random_buf(dma_buf + buf_size / 64, buf_size / 64);

	/* write data */
	offset = 0;
	src_buf_phys = local_dma_buf_phys + chan * buf_size / 32;
	dest_buf_phys = remote_dma_buf_phys + chan * buf_size / 32;
	// src_buf_phys = local_dma_buf_phys;
	// dest_buf_phys = remote_dma_buf_phys;

	for (i = 0; i < ele_nr; i++) {
		ele_list[i].size = random_size(32, buf_size / 64 / ele_nr) /32 * 32;
		//ele_list[i].size = random_size(32, buf_size / 2 / ele_nr) /32 * 32;
		ele_list[i].src = src_buf_phys + offset;
		ele_list[i].dest = dest_buf_phys + offset;

		printf("ch%d write ele%02d/%02d %lx -> %lx (%lx) \n", chan, i, ele_nr,
				ele_list[i].src, ele_list[i].dest, ele_list[i].size);
		offset += ele_list[i].size;
	}

	ret = hb_pcie_dma_write(handle, ele_list, ele_nr, 1);
	if (ret != 0) {
		printf("dma write fail %d\n", ret);
		return -1;
	}

	/* read data */
	offset = 0;
	src_buf_phys = remote_dma_buf_phys + chan * buf_size / 32;
	dest_buf_phys = local_dma_buf_phys + chan * buf_size / 32 + buf_size / 64;
	// src_buf_phys = remote_dma_buf_phys;
	// dest_buf_phys = local_dma_buf_phys + buf_size / 2;

	for (i = 0; i < ele_nr; i++) {
		ele_list[i].src = src_buf_phys + offset;
		ele_list[i].dest = dest_buf_phys + offset;

		printf("ch%d read ele%02d/%02d %lx -> %lx (%lx)\n", chan, i, ele_nr,
				ele_list[i].src, ele_list[i].dest, ele_list[i].size);
		offset += ele_list[i].size;
	}

	ret = hb_pcie_dma_read(handle, ele_list, ele_nr, 1);
	if (ret != 0) {
		printf("dma read fail %d\n", ret);
		return -1;
	}

	printf("offset size:%d \n", offset);
	if (memcmp((char *)dma_buf, (char *)(dma_buf + (buf_size / 64)), offset)) {
		printf("dma data compare fail\n");
		printf("dma data compare len : %d\n", offset);
		for(i = 0; i < offset; i++) {
			printf("compare data[%d]: %d: %d\n", i, *(dma_buf+i), *(dma_buf+ (buf_size / 64)+i));
		}

		return -1;
	}

	return 0;
}

int get_dma_buf_phys(int handle, uint64_t *rc_dma_buf_phys, uint64_t *ep_dma_buf_phys, int rc_mode)
{
	int ret;

	while (1) {
		ret = hb_pcie_bar_read(handle, RC_DMA_BUF_PHYS_OFFSET, rc_dma_buf_phys, 8);
		if (ret) {
			return -1;
		}

		ret = hb_pcie_bar_read(handle, EP_DMA_BUF_PHYS_OFFSET, ep_dma_buf_phys, 8);
		if (ret) {
			return -1;
		}

		if (*rc_dma_buf_phys == 0 || *rc_dma_buf_phys == 0xffffffffffffffff) {
			if (rc_mode == 0) {
				printf("get rc dma buf fail, waiting for RC execu hbpcie_test\n");
				msleep(2000);
			} else {
				return -1;
			}
		} else if (*ep_dma_buf_phys == 0 || *ep_dma_buf_phys == 0xffffffffffffffff) {
			if (rc_mode) {
				printf("get ep dma buf fail, waiting for EP execu hbpcie_test\n");
				msleep(2000);
			} else {
				return -1;
			}
		} else {
			break;
		}
	}
	return 0;
}

void dma_receiver_handler(int chan, const struct element *elist, int nr, void *d)
{
	int i;
	unsigned int crc, crc2;
	int offset;
	uint64_t id;
	struct timespec *times;
	uint64_t local_dma_buf_phys;
	char *local_dma_buf;

	struct test_information *dma_test_info = (struct test_information*)d;
	if (dma_test_info == NULL) {
		return;
	}

	local_dma_buf_phys = dma_test_info->dma_info.local_dma_buf_phys;
	local_dma_buf = dma_test_info->dma_info.local_dma_buf;

	if (dma_test_info->dma_info.dma_receive_cnt) {
		dma_test_info->dma_info.dma_receive_cnt--;
	}

	printf("test ch%d receive dma data %d\n", chan, nr);

	if (dma_test_info->dma_info.dma_ts) {
		printf("cg dma info ts test\n");
		if (hb_pcie_dbg_dma_write_get_times(dma_test_info->handle, &id, &times) == HB_PCIE_ERR_NONE) {
			for (i = 0; i < DMA_DEBUG_TS_SIZE; i++) {
				printf("[%lx][%d] %lu.%09lu\n", id, i, (times + i)->tv_sec, (times + i)->tv_nsec);
			}
		}
	}

	for (i = 0; i < nr; i++) {
		offset = elist[i].dest - local_dma_buf_phys;
		hb_pcie_mem_cache_invaid(dma_test_info->handle, local_dma_buf_phys  + offset, elist[i].size);
		if (dma_test_info->verify_check) {
			crc = crc32(local_dma_buf + offset, elist[i].size - 4);
		} else {
			crc = *(unsigned int *)(local_dma_buf + offset);
		}
		printf("ch%d receive ele%02d/%02d %lx -> %lx (%lx) crc:%08x %08x\n", chan, i, nr,
					elist[i].src, elist[i].dest, elist[i].size, crc,
					*(unsigned int *)(local_dma_buf + offset));
		crc2 = *(unsigned int *)(local_dma_buf + offset + elist[i].size - 4);
		if (crc != crc2) {
			printf("CRC check fail @element%d\n", i);
			exit(0);
		}
	}
	if (dma_test_info->wait_ack) {
		set_receiver_ack(dma_test_info->handle, chan, 1);
	}
}

uint32_t pcie_dma_test(struct test_information *test_info)
{
	uint64_t local_dma_buf_phys, remote_dma_buf_phys;
	int32_t handle;
	int32_t ret;

	printf("pcie_dma_test perf: %d\n", test_info->dma_info.dma_perf_test);

	if (test_info->dma_info.dma_perf_test) {
		if (test_info->dma_info.dma_test_mode == DMA_RECV_TEST) {
			dma_perf_test_recv(test_info);
		} else if (test_info->dma_info.dma_test_mode == DMA_WRITE_TEST) {
			dma_perf_test_send(test_info);
		} else {
			dma_perf_test_recv_send(test_info);
		}
	} else {
		test_info->bar_info.bar_name_index = 0;
		handle = test_dma_info_init(test_info, TEST_DMA_BUF_SIZE);
		if (handle < 0) {
			return -1;
		}

		ret = hb_pcie_request_dma(handle, test_info->dma_info.channel);
		if (ret < 0) {
			printf("request DMA failed: %d\n", ret);
			return -1;
		}

		ret = hb_pcie_install_receiver(handle, dma_receiver_handler, test_info);
		if (ret != HB_PCIE_ERR_NONE) {
			printf("install_receiver failed: %d\n", ret);
			hb_pcie_deinit(handle);
			return -1;
		}

		if (test_info->rc_mode) {
			ret = get_dma_buf_phys(handle, &local_dma_buf_phys, &remote_dma_buf_phys, test_info->rc_mode);
		} else {
			ret = get_dma_buf_phys(handle, &remote_dma_buf_phys, &local_dma_buf_phys, test_info->rc_mode);
		}
		test_info->dma_info.local_dma_buf_phys = local_dma_buf_phys;
		if (test_info->dma_info.dma_test_mode == DMA_WRITE_TEST) {
			msleep(2200);
		}

		if (ret != HB_PCIE_ERR_NONE) {
			printf("get DMA buf phys failed\n");
			hb_pcie_deinit(handle);
			return -1;
		}

		if (!test_info->dma_info.local_dma_buf) {
			printf("mmap dma buf 0x%lx failed %d\n", local_dma_buf_phys, errno);
			hb_pcie_deinit(handle);
			return -1;
		}
		printf("local dma buf 0x%lx mapped to %p\n", local_dma_buf_phys, (void *)test_info->dma_info.local_dma_buf);

		if (test_info->dma_info.dma_write_cnt && test_info->wait_ack) {
			set_receiver_ack(handle, test_info->dma_info.channel, 1);
		}

		while (test_info->dma_info.dma_write_cnt--) {
			if (test_info->wait_ack) {
				wait_receiver_ack(handle, test_info->dma_info.channel);
				set_receiver_ack(handle, test_info->dma_info.channel, 0);
			}
			ret = dma_write_test(handle, test_info->dma_info.channel, (void *)test_info->dma_info.local_dma_buf,
							local_dma_buf_phys, remote_dma_buf_phys, TEST_DMA_BUF_SIZE, test_info->dma_info.strict_mode,
																		test_info->verify_check, test_info->dma_info.dma_ts);
			if (ret != HB_PCIE_ERR_NONE) {
				printf("DMA write failed: %d\n", ret);
				//hb_pcie_deinit(handle);
				//mumap_phys(map_fd, local_dma_buf, dma_buf_size);
				return ret;
			}
			if (!test_info->wait_ack) {
				msleep(test_info->intval);
			}
		}

		while (test_info->dma_info.dma_rw_cnt--) {
			ret = dma_rw_test(handle, test_info->dma_info.channel, (void *)test_info->dma_info.local_dma_buf,
										local_dma_buf_phys, remote_dma_buf_phys, TEST_DMA_BUF_SIZE);
			if (ret != HB_PCIE_ERR_NONE) {
				printf("DMA read&write failed: %d\n", ret);
				hb_pcie_deinit(handle);
				return ret;
			} else {
				if (test_info->dma_info.dma_rw_cnt == 0) {
					ret = hb_pcie_trigger_interrupt(handle, TEST_GUARD_URIQ_ID);
					if (ret != HB_PCIE_ERR_NONE) {
						printf("trigger int %d failed: %d\n", TEST_GUARD_URIQ_ID, ret);
						return -1;
					}
					printf("DMA read&write test success\n");
					return ret;
				}
			}
		}

		while (test_info->dma_info.dma_receive_cnt) {
			msleep(100);
		}
	}

	return 0;
}
