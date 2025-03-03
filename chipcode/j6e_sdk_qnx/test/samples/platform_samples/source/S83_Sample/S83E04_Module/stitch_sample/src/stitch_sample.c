#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include "hb_videostitch_interface.h"
#include "hb_mem_mgr.h"
#include "stitch_utils.h"


uint32_t g_loop = 5;
uint32_t g_need_dump = 0;
uint32_t g_debug = 0;
const char *g_cfg_file = NULL;

void print_usage(const char *prog)
{
	printf("Usage: %s \n", prog);
	puts("  -l --loop             need while/loop\n"
		 "  -d --dump             dump img\n"
		 "  -s --stitch_cfg       stitch_cfg file\n"
		 "  -D --debug            print cfg\n");
	exit(1);
}

void parse_opts(int argc, char *argv[])
{
	int cmd_ret;
	static const char short_options[] =
			"l:d:s:D:h";
	static const struct option long_options[] = {
		{ "loop", 1, 0, 'l' },
		{ "dump", 1, 0, 'd' },
		{ "stitch_cfg", 1, 0, 's' },
		{ "debug", 1, 0, 'D' },
		{ "help", 1, 0, 'h' },
		{ NULL, 0, 0, 0 },
	};


	while (1) {
		cmd_ret = getopt_long(argc, argv, short_options, long_options, NULL);
		if (cmd_ret == -1)
			break;

		switch (cmd_ret) {
			case 'l':
				g_loop = atoi(optarg);
				printf("loop = %d\n", g_loop);
				break;
			case 'd':
				g_need_dump = atoi(optarg);
				printf("need_dump = %d\n", g_need_dump);
				break;
			case 's':
				g_cfg_file = optarg;
				printf("cfg_file = %s\n", g_cfg_file);
				break;
			case 'D':
				g_debug = atoi(optarg);
				printf("debug = %d\n", g_debug);
				break;
			default:
				print_usage(argv[0]);
				break;
		}
	}
	if (g_cfg_file == NULL)
		print_usage(argv[0]);
}


int main(int argc, char *argv[]) {

	int32_t i = 0;
	int32_t ret = 0;
	char name[64] = { 0 };
	hb_mem_graphic_buf_t src_buf[FRAME_MAX] = {0};
	hb_mem_graphic_buf_t dst_buf = {0};
	hb_mem_common_buf_t alpha_buffer;
	hb_mem_common_buf_t beta_buffer;
	stitch_test_ctx_t test_ctx = {0};

	hb_mem_module_open();
	parse_opts(argc, argv);

	// parser cfg json flie
	if (stitch_cfg_parser(g_cfg_file, &test_ctx) != 0) {
		printf("parser stitch cfg file faild, cfg_file = %s\n", g_cfg_file);
		return -1;
	}
	if (g_debug) {
		show_cfg(&test_ctx);
	}
	// Prepare src img buf
	for (i = 0; i < test_ctx.src_nums; i++) {
		hb_mem_alloc_graph_buf(test_ctx.src_w[i], test_ctx.src_h[i], MEM_PIX_FMT_NV12,
								HB_MEM_USAGE_MAP_INITIALIZED | HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD |
								HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN |
								HB_MEM_USAGE_CACHED, test_ctx.src_w[i], test_ctx.src_h[i], &src_buf[i]);
		read_yuv420_file(test_ctx.test_image_file[i], (char *)src_buf[i].virt_addr[0],
				 (char *)src_buf[i].virt_addr[1], src_buf[i].size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_buf[i].virt_addr[0], src_buf[i].size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_buf[i].virt_addr[1], src_buf[i].size[1]);
		test_ctx.src_frames[i].pic_id = 0;
		test_ctx.src_frames[i].buf_index = 0;
		test_ctx.src_frames[i].virt_y_addr = (char *)src_buf[i].virt_addr[0];
		test_ctx.src_frames[i].virt_uv_addr = (char *)src_buf[i].virt_addr[1];
		test_ctx.src_frames[i].y_size = src_buf[i].size[0];
		test_ctx.src_frames[i].uv_size = src_buf[i].size[1];
	}

	// Prepare dst img buf
	hb_mem_alloc_graph_buf(test_ctx.dst_w, test_ctx.dst_h, MEM_PIX_FMT_NV12,
							HB_MEM_USAGE_MAP_INITIALIZED | HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD |
							HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN |
							HB_MEM_USAGE_CACHED, test_ctx.dst_w, test_ctx.dst_h, &dst_buf);
	hb_mem_flush_buf_with_vaddr((uint64_t)dst_buf.virt_addr[0], dst_buf.size[0]);
	hb_mem_flush_buf_with_vaddr((uint64_t)dst_buf.virt_addr[1], dst_buf.size[1]);
	test_ctx.dst_frame.virt_y_addr = (char *)dst_buf.virt_addr[0];
	test_ctx.dst_frame.virt_uv_addr = (char *)dst_buf.virt_addr[1];
	test_ctx.dst_frame.y_size = dst_buf.size[0];
	test_ctx.dst_frame.uv_size = dst_buf.size[1];

	// Prepare blending lut buf
	if (test_ctx.alpha_file_size != 0) {
		ret = hb_mem_alloc_com_buf(test_ctx.alpha_file_size, HB_MEM_USAGE_MAP_INITIALIZED |
								HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD | HB_MEM_USAGE_CPU_READ_OFTEN |
								HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED, &alpha_buffer);
		if (ret < 0) {
			printf("hb_mem_alloc_com_buf alpha_lut faild, ret = %d\n", ret);
			return 1;
		}
		load_file_2_buff(test_ctx.alpha_file, (char *)alpha_buffer.virt_addr, test_ctx.alpha_file_size);
		hb_mem_flush_buf_with_vaddr((uint64_t)alpha_buffer.virt_addr, test_ctx.alpha_file_size);
		test_ctx.lut_table.alpha_lut_table.pa_lut = alpha_buffer.phys_addr;
		test_ctx.lut_table.alpha_lut_table.lut_parameter = (char *)alpha_buffer.virt_addr;
		test_ctx.lut_table.alpha_lut_table.size = test_ctx.alpha_file_size;
	}
	if (test_ctx.beta_file_size != 0) {
		ret = hb_mem_alloc_com_buf(test_ctx.beta_file_size, HB_MEM_USAGE_MAP_INITIALIZED |
								HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD | HB_MEM_USAGE_CPU_READ_OFTEN |
								HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED, &beta_buffer);
		if (ret < 0) {
			printf("hb_mem_alloc_com_buf beta_lut faild, ret = %d\n", ret);
			return 1;
		}
		load_file_2_buff(test_ctx.beta_file, (char *)beta_buffer.virt_addr, test_ctx.beta_file_size);
		hb_mem_flush_buf_with_vaddr((uint64_t)beta_buffer.virt_addr, test_ctx.beta_file_size);
		test_ctx.lut_table.beta_lut_table.pa_lut = beta_buffer.phys_addr;
		test_ctx.lut_table.beta_lut_table.lut_parameter = (char *)beta_buffer.virt_addr;
		test_ctx.lut_table.beta_lut_table.size = test_ctx.beta_file_size;
	}

	// init and cfg stitch
	ret = hb_videostitch_init();
	if (ret < 0) {
		printf("hb_videostitch_init faild, ret = %d\n", ret);
		return 1;
	}
	test_ctx.mode_ctrl.working_mode = STITCH_MODE_EXTERNAL_BUF;
	ret = hb_videostitch_set_cfg(test_ctx.mode_ctrl, test_ctx.roi_num, test_ctx.roi_cfg, &test_ctx.lut_table, NULL);
	if (ret < 0) {
		printf("hb_videostitch_set_cfg faild, ret = %d\n", ret);
		return 1;
	}

	// blending process
	for (i = 0; i < g_loop; i++) {
		ret = hb_videostitch_blending_process(test_ctx.src_nums, test_ctx.src_frames, &test_ctx.dst_frame);
		if (ret < 0) {
			printf("hb_videostitch_blending_processe faild, ret = %d\n", ret);
			return 1;
		}
		sprintf(name, "dst_w%d_h%d_cnt%d.yuv", test_ctx.dst_w, test_ctx.dst_h, i);
		if (g_need_dump) {
			dumpToFile2plane(name, (char *)(test_ctx.dst_frame.virt_y_addr),
							(char *)(test_ctx.dst_frame.virt_uv_addr), test_ctx.dst_frame.y_size,
							test_ctx.dst_frame.uv_size);
		}
	}

	ret = hb_videostitch_deinit();
	if (ret < 0) {
		printf("hb_videostitch_deinit faild, ret = %d\n", ret);
		return 1;
	}
	printf("STITCH TEST PASSED\n");
	return 0;
}
