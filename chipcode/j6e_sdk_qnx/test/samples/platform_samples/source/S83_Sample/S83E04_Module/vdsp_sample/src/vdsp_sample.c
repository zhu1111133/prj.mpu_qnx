/*************************************************************************
 *					 COPYRIGHT NOTICE
 *			Copyright (C) 2016-2024, Horizon Robotics Co., Ltd.
 *					All rights reserved.
 *************************************************************************/

#include <getopt.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <hb_rpmsg_interface.h>
#include <hb_vdsp_mgr.h>

struct vdsp_sample_cxt_s {
	int32_t vdsp_id;
	int32_t timeout;
	const char* vdsp_pathname;
	uint32_t type;
};

struct vdsp_call_params_s {
	char cmd[40];
	uint32_t type;
	uint32_t buf_width;
	uint32_t buf_height;
	uint64_t vdsp_buf0;
	uint64_t vdsp_buf1;
};

static struct vdsp_sample_cxt_s cxt = {
	.vdsp_id = 0,
	.timeout = 1000,
	.vdsp_pathname = "/app/sample/S83_Sample/S83E04_Module/vdsp_sample/res/q8sample",
	.type = 1,
};

static const char short_options[] = "d:p:t:h";
static const struct option long_options[] = {
	{ "dsp_id", 1, 0, 'd' },
	{ "dsp_pathname", 1, 0, 'p' },
	{ "help", 0, 0, 'h' },
	{},
};

static void usage(const char *prog)
{
	printf("Usage: %s \n", prog);
	printf(
		"\t-d --dsp_id          vdsp id\n"
		"\t-p --vdsp_pathname    dump img\n"
		"\t-t --sample-type      sample type, 0:basic/1:full\n"
		"\t-h --help             print usage\n"
		"Example: %s -d 0 -p ./q8sample -t 1\n", prog
	);
	exit(1);
}

static void dump_vdsp_sample_cxt_s(struct vdsp_sample_cxt_s *cxt)
{
	printf("vdsp_sample_cxt_s:\n");
	printf("\tvdsp_id:%d\n", cxt->vdsp_id);
	printf("\tvdsp_pathname:%s\n", cxt->vdsp_pathname);
}

static void dump_vdsp_call_params_s(struct vdsp_call_params_s *params)
{
	printf("vdsp_call_params_s:\n");
	printf("\tcmd:%s\n", params->cmd);
	printf("\ttype:%d\n", params->type);
	printf("\tbuf_width:%d\n", params->buf_width);
	printf("\tbuf_height:%d\n", params->buf_height);
	printf("\tvdsp_buf0:0x%lx\n", params->vdsp_buf0);
	printf("\tvdsp_buf1:0x%lx\n", params->vdsp_buf1);
}

static void parse_opts(int argc, char **argv)
{
	while (1) {
		int ret;
		ret = getopt_long(argc, argv, short_options, long_options, NULL);
		if (ret == -1)
			break;

		switch (ret) {
			case 'd':
				cxt.vdsp_id = atoi(optarg);
				break;
			case 'p':
				cxt.vdsp_pathname = optarg;
				break;
			case 't':
				cxt.type = atoi(optarg);
				break;
			default:
				usage(argv[0]);
				break;
		}
	}

	if (!cxt.vdsp_pathname) {
		usage(argv[0]);
	}

	dump_vdsp_sample_cxt_s(&cxt);
}

static int32_t vdsp_call(char *data, ssize_t data_size)
{
	int32_t ret = 0;
	struct rpmsg_handle *handle = NULL;
	const char *server_name = "dcore0_rpmsg_op";
	char recv_buf[128] = {0};

	ret = hb_rpmsg_connect_server(server_name, RPMSG_F_BLOCK, 0, &handle);
	if (0 != ret) {
		printf("rpmsg connect to server(%s) fail:%d\n", server_name, ret);
		return -1;
	}

	ret = hb_rpmsg_send(handle, data, data_size);
	if (ret < 0) {
		printf("rpmsg send fail:%d\n", ret);
		return -2;
	}

	ret = hb_rpmsg_recv(handle, recv_buf, sizeof(recv_buf));
	if (ret < 0) {
		printf("rpmsg recv fail:%d\n", ret);
		return -3;
	}
	printf("recv_buf: %s\n", recv_buf);

	ret = hb_rpmsg_disconnect_server(handle);
	if (0 != ret) {
		printf("rpmsg disconnect to server(%s) fail:%d\n", server_name, ret);
		return -4;
	}

	return ret;
}

void vdsp_bufs_setup(
	char *buf_src, char *buf_dst, uint32_t buf_width, uint32_t buf_height, ssize_t size)
{
	memset(buf_src, 0x80, size);
	memset(buf_dst, 0x80, size);
	for (size_t h_idx = 0; h_idx < buf_height; h_idx++) {
		for (size_t w_idx = 0; w_idx < buf_width; w_idx++) {
			buf_src[buf_width * h_idx + w_idx] = w_idx;
		}
	}
}

static int32_t vdsp_sample()
{
	int32_t ret = 0;
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_SRAM;
	uint32_t buf_width = 128;
	uint32_t buf_height = 128;
	uint64_t buf_size = buf_width * buf_height * 1.5;  // NV12
	uint64_t input_va, output_va;
	uint64_t input_vdspiova, output_vdspiova;

	ret = hb_vdsp_init(cxt.vdsp_id);
	if (0 != ret) {
		printf("vdsp init fail:%d\n", ret);
		return -1;
	}

	ret = hb_vdsp_mem_alloc(cxt.vdsp_id, buf_size, hbmem_flags, &input_va, &input_vdspiova);
	if (0 != ret) {
		printf("vdsp mem alloc input fail:%d\n", ret);
		return -2;
	}

	ret = hb_vdsp_mem_alloc(cxt.vdsp_id, buf_size, hbmem_flags, &output_va, &output_vdspiova);
	if (0 != ret) {
		printf("vdsp mem alloc output fail:%d\n", ret);
		return -3;
	}
	vdsp_bufs_setup((char *)input_va, (char *)output_va, buf_width, buf_height, buf_size);

	ret = hb_vdsp_start(cxt.vdsp_id, cxt.timeout, cxt.vdsp_pathname);
	if (0 != ret) {
		printf("vdsp start fail:%d\n", ret);
		return -4;
	}

	struct vdsp_call_params_s vdsp_call_params = {
		.cmd = "xi-sample-flip",
		.type = cxt.type,
		.buf_width = buf_width,
		.buf_height = buf_height,
		.vdsp_buf0 = input_vdspiova,
		.vdsp_buf1 = output_vdspiova,
	};
	dump_vdsp_call_params_s(&vdsp_call_params);
	ret = vdsp_call((char *)&vdsp_call_params, sizeof(vdsp_call_params));
	if (0 != ret) {
		printf("vdsp call fail:%d\n", ret);
	}

	ret = hb_vdsp_stop(cxt.vdsp_id);
	if (0 != ret) {
		printf("vdsp stop fail:%d\n", ret);
	}

	ret = hb_vdsp_mem_free(cxt.vdsp_id, input_va);
	if (0 != ret) {
		printf("vdsp mem free input_va fail:%d\n", ret);
	}

	ret = hb_vdsp_mem_free(cxt.vdsp_id, output_va);
	if (0 != ret) {
		printf("vdsp mem free output_va fail:%d\n", ret);
	}

	ret = hb_vdsp_deinit(cxt.vdsp_id);
	if (0 != ret) {
		printf("vdsp deinit fail:%d\n", ret);
	}

	return ret;
}

int main(int argc, char **argv)
{
	parse_opts(argc, argv);

	return vdsp_sample();
}
