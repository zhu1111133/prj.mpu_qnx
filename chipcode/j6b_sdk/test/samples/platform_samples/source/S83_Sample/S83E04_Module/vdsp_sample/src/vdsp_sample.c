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
#include <signal.h>
#include <sys/types.h>
#include <unistd.h>
#include <hb_rpmsg_interface.h>
#include <hb_vdsp_mgr.h>
#include "vdsp_sample.h"

struct vdsp_sample_cxt {
	int32_t running;
	int32_t vdsp_id;
	int32_t timeout;
	const char* vdsp_pathname;
	uint32_t type;
	const char* case_name;
	int32_t threadcnt;
	int32_t testtime;
	int32_t loading;
};

static struct vdsp_sample_cxt cxt = {
	.running = 0,
	.vdsp_id = 0,
	.timeout = 1000,
	.vdsp_pathname = "/app/sample/S83_Sample/S83E04_Module/vdsp_sample/res/vdsp0",
	.type = 1,
	.case_name = "xi-sample-flip",
	.threadcnt = 1,
	.testtime = 5,
	.loading = 80,
};

static const char short_options[] = "d:p:t:c:h";
static const struct option long_options[] = {
	{ "dsp_id", 1, 0, 'd' },
	{ "dsp_pathname", 1, 0, 'p' },
	{ "sample-type", 1, 0, 't' },
	{ "case", 1, 0, 'c' },
	{ "test_time", 1, 0, 0 },
	{ "loading", 1, 0, 0 },
	{ "help", 0, 0, 'h' },
	{},
};

static void usage(const char *prog)
{
	printf("Usage: %s \n", prog);
	printf(
		"\t-d --dsp_id           vdsp core id\n"
		"\t-p --dsp_pathname     vdsp fw path name\n"
		"\t-t --sample-type      sample type, 0:basic/1:full\n"
		"\t-c --case             case name, default(xi-sample-flip)\n"
		"\t   --test_time        for stress, unit(s)\n"
		"\t   --loading          for stress, percent(0-100)\n"
		"\t-h --help             print usage\n"
		"Example: %s\n", prog
	);
	exit(1);
}

static void dump_vdsp_sample_cxt(struct vdsp_sample_cxt *cxt)
{
	printf("vdsp_sample_cxt:\n");
	printf("\tvdsp_id:%d\n", cxt->vdsp_id);
	printf("\tcase_name:%s\n", cxt->case_name);
	printf("\tdsp_pathname:%s\n", cxt->vdsp_pathname);
}

static void dump_vdsp_call_params(struct vdsp_call_params *params)
{
	printf("vdsp_call_params:\n");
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
		int option_index = 0;
		ret = getopt_long(argc, argv, short_options, long_options, &option_index);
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
			case 'c':
				cxt.case_name = optarg;
				break;
			case 0: {
				const char *opt = long_options[option_index].name;
				if (!strcmp(opt, "test_time")) {
					cxt.testtime = atoi(optarg);
				} else if (!strcmp(opt, "loading")) {
					cxt.loading = atoi(optarg);
				}
				break;
			}
			default:
				usage(argv[0]);
				break;
		}
	}
}

static int32_t vdsp_call(int32_t vdsp_id, char *data, ssize_t data_size)
{
	int32_t ret = 0;
	struct rpmsg_handle *handle = NULL;
	char server_name[40];
	char recv_buf[128] = {0};

	snprintf(server_name, sizeof(server_name), "dcore%d_rpmsg_op", vdsp_id);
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
	printf("result: %s\n", recv_buf);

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

static void vdsp_build_call_params(
	struct vdsp_call_params *params, const char*cmd,
	uint32_t buf_width, uint32_t buf_height, uint32_t input_vdspiova, uint32_t output_vdspiova)
{
	if (!strcmp(cmd, "xi-sample-flip")) {
		struct vdsp_call_params tmp = {
			.cmd = "xi-sample-flip",
			.type = cxt.type,
			.buf_width = buf_width,
			.buf_height = buf_height,
			.vdsp_buf0 = input_vdspiova,
			.vdsp_buf1 = output_vdspiova,
		};
		*params = tmp;
		dump_vdsp_call_params(params);
	} else if (!strcmp(cmd, "flip_stress")) {
		struct vdsp_call_params tmp = {
			.cmd = "flip_stress",
			.flip_stress = {
				.src_img_va = input_vdspiova,
				.dst_img_va = output_vdspiova,
				.threadcnt = cxt.threadcnt,
				.testtime = cxt.testtime,
				.loading = cxt.loading,
			},
		};
		*params = tmp;
	} else if (!strcmp(cmd, "flops_stress")) {
		struct vdsp_call_params tmp = {
			.cmd = "flops_stress",
			.flops_stress = {
				.testtime = cxt.testtime,
				.loading = cxt.loading,
			},
		};
		*params = tmp;
	}
}

static int32_t vdsp_sample()
{
	int32_t ret = 0;
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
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

	cxt.running = 1;

	struct vdsp_call_params vdsp_call_params;
	vdsp_build_call_params(&vdsp_call_params, cxt.case_name,
		buf_width, buf_height, input_vdspiova, output_vdspiova);

	ret = vdsp_call(cxt.vdsp_id, (char *)&vdsp_call_params, sizeof(vdsp_call_params));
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

static void signal_handler(int32_t sig)
{
	signal(sig, SIG_IGN);
	printf("pid(%d) handle signal(%d)\n", getpid(), sig);

	if (cxt.running) {
		printf("vdsp%d stop and deinit \n", cxt.vdsp_id);
		(void)hb_vdsp_stop(cxt.vdsp_id);
		(void)hb_vdsp_deinit(cxt.vdsp_id);
		exit(0);
	}
}

static void init_signal()
{
	int32_t signals[] = {SIGHUP, SIGINT, SIGTERM, SIGQUIT, SIGILL, SIGABRT, SIGFPE, SIGKILL, SIGSEGV, SIGPIPE};
	for (int32_t i = 0; i < sizeof(signals)/sizeof(signals[0]); i++) {
		signal(signals[i], signal_handler);
	}
}

int main(int argc, char **argv)
{
	init_signal();

	parse_opts(argc, argv);

	dump_vdsp_sample_cxt(&cxt);

	return vdsp_sample();
}
