#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <stdint.h>
#include <dirent.h>

#include "gtest/gtest.h"
#include "hb_vin_data_info.h"
#include "hb_vpm_data_info.h"
#include "hb_vio_interface.h"
#include "hb_api_isp.h"
#include "hb_vpm_common.h"
#include "vapi_isp_case.h"
#include "vpm_test.h"
#include "common_utils.h"
#include "dp_worker.h"
#include "buf_info_convert.h"
#include "isp_test.h"
#include "hb_mem_mgr.h"
#include "hbn_vpf_interface.h"
#include "hbn_isp_cfg.h"
#include "hb_isp_internal.h"
#include "hb_comm_isp.h"
#include "hbn_api_isp.h"
#include "pr_comp.h"

#ifdef ENABLE_HBPLAYER
#include "hb_tool_server.h"
tool_event_t *vpm_isp_event;
#endif
#define vio_test_pr_fmt(fmt) "[VIO TEST ISP TC]:[%s][%d]" fmt, __func__, __LINE__
#define FPS_DELAY_US 33000u
int32_t image_compare = 0;
uint32_t load_raw_flag[32][10] = { 0 };
uint32_t fb_frame_id[32] = { 0 };
hb_vio_buffer_t pre_buf;

using namespace ::testing;

class VpmIspModuleTest : public testing::Test {
    protected:
	virtual void SetUp()
	{
		std::cout << "SetUp VpmIspModuleTest case" << std::endl;
		dp_worker_init();
#ifdef ENABLE_HBPLAYER
		vpm_isp_event = hb_tool_start_transfer(0);
		hb_tool_event_setcb(vpm_isp_event, NULL, NULL, NULL, NULL, NULL);
#endif
	}

	virtual void TearDown()
	{
		std::cout << "TearDown VpmIspModuleTest case" << std::endl;
		dp_worker_deinit();
#ifdef ENABLE_HBPLAYER
		hb_tool_stop_transfer(vpm_isp_event);
#endif
	}
};

#if 0
static void pause(const char *str)
{
	int32_t start = 0;
	printf("pause: %s, press  to start\n", str);
	while (1) {
		(void)scanf("%d", &start);
		if (start)
			break;
	}
}

int32_t g1_s32_dev_mem_fd;
static void *phy_vir(uint64_t phy_addr, uint32_t size)
{
	uint32_t u32Diff;
	uint64_t page_phy;
	uint8_t *page_addr;
	uint64_t page_size;

	//CHECK_DEV_MEM_OPEN();
	g1_s32_dev_mem_fd = open("/dev/mem", O_RDWR | O_SYNC);

	/**********************************************************
     PageSize will be 0 when u32size is 0 and u32Diff is 0,
     and then mmap will be error (error: Invalid argument)
     ***********************************************************/
	if (!size) {
		printf("Func: %s size can't be 0.\n", __FUNCTION__);
		return HB_NULL;
	}

	/* The mmap address should align with page */
	page_phy = phy_addr & 0xffffffffffff0000ULL;
	u32Diff = phy_addr - page_phy;

	/* The mmap size shuld be mutliples of 1024 */
	page_size = ((size + u32Diff - 1) & 0xfffff000UL) + 0x10000;

	page_addr =
		(uint8_t *)mmap((void *)0, page_size, PROT_READ | PROT_WRITE, MAP_SHARED, g1_s32_dev_mem_fd, page_phy);

	if (MAP_FAILED == page_addr) {
		perror("mmap error");
		return HB_NULL;
	}

	return (void *)(page_addr + u32Diff);
}

static void cim_tpg_stop()
{
	void *virt_addr;

	virt_addr = phy_vir(0x47060620, 4 * 20);
	*(uint32_t *)((unsigned long)virt_addr + 4) = 0;
}

static void cim_tpg_start(int32_t *cim_fd)
{
	void *virt_addr;

	//*cim_fd = open("/dev/cim", O_RDWR);
	virt_addr = phy_vir(0x47010000, 4 * 20);
	*(uint32_t *)virt_addr = 0xffffffff;
	virt_addr = phy_vir(0x4701000c, 4 * 20);
	*(uint32_t *)virt_addr = 0xffffffff;

	virt_addr = phy_vir(0x43840110, 4 * 20);
	*(uint32_t *)virt_addr = 0x1ffffdff;
	*(uint32_t *)((unsigned long)virt_addr + 4) = 0x1ffffdff;

	virt_addr = phy_vir(0x47060078, 4 * 20);
	*(uint32_t *)virt_addr = 0x99999;
	*(uint32_t *)((unsigned long)virt_addr + 4) = 0x99999;
	*(uint32_t *)((unsigned long)virt_addr + 8) = 0xff;

	virt_addr = phy_vir(0x4706007c, 4 * 20);
	*(uint32_t *)virt_addr = 0x99999;
	*(uint32_t *)((unsigned long)virt_addr + 4) = 0x99999;
	*(uint32_t *)((unsigned long)virt_addr + 8) = 0xff;

	virt_addr = phy_vir(0x47060620, 4 * 20);
	*(uint32_t *)((unsigned long)virt_addr + 8) = 0x8700f00;
	*(uint32_t *)((unsigned long)virt_addr + 0x0c) = 0x1bb81fa0; //0xbb80fa0 55fps;0x1bb81fa0 20fps
	*(uint32_t *)((unsigned long)virt_addr + 0x10) = 10;
	*(uint32_t *)((unsigned long)virt_addr + 0x14) = 0x1a2b3c4d;
	*(uint32_t *)((unsigned long)virt_addr + 0x18) = 0x51627384;

	*(uint32_t *)((unsigned long)virt_addr + 4) = 0x10011;
}
#endif

#define MAX_FILES (1024u)
#define MAX_PATH (512u)
#define CTX_SIZE (0x20000u)
static int32_t raw_filter(const struct dirent *entry)
{
	const char *ext = strrchr(entry->d_name, '.');
	return (ext && strcmp(ext, ".raw") == 0);
}

static int32_t ctx_filter(const struct dirent *entry)
{
	const char *ext = strrchr(entry->d_name, '.');
	return (ext && strcmp(ext, ".ctx") == 0);
}

static int32_t get_raw_files(const char *dir_path, char file_list[][MAX_PATH])
{
	struct dirent **namelist;
	int count;

	if (dir_path == NULL) {
		vio_gtest_err("dirtrory path is NULL");
		return -1;
	}

	count = scandir(dir_path, &namelist, raw_filter, alphasort);
	if (count < 0) {
		perror("scandir");
		return -1;
	}

	if (count > MAX_FILES) {
		vio_gtest_err("Too many files in directory!");
		count = MAX_FILES;
	}

	for (int i = 0; i < count; i++) {
		snprintf(file_list[i], MAX_PATH, "%s/%s", dir_path, namelist[i]->d_name);
		free(namelist[i]);
	}
	free(namelist);
	return count;
}

static int32_t get_ctx_files(const char *dir_path, char file_list[][MAX_PATH])
{
	struct dirent **namelist;
	int count;

	if (dir_path == NULL) {
		vio_gtest_err("dirtrory path is NULL");
		return -1;
	}

	count = scandir(dir_path, &namelist, ctx_filter, alphasort);
	if (count < 0) {
		perror("scandir");
		return -1;
	}

	if (count > MAX_FILES) {
		vio_gtest_err("Too many files in directory!");
		count = MAX_FILES;
	}

	for (int i = 0; i < count; i++) {
		snprintf(file_list[i], MAX_PATH, "%s/%s", dir_path, namelist[i]->d_name);
		free(namelist[i]);
	}
	free(namelist);
	return count;
}

static int32_t load_ctx_from_file(char *ctx_file ,isp_context_t* isp_ctx)
{
	int32_t fd, ret;
	struct stat statbuf;

	(void)stat(ctx_file, &statbuf);
	if (0 == statbuf.st_size) {
		vio_gtest_err("cfg file size is zero");
		return -1;
	}

	fd = open(ctx_file, O_RDWR);
	if (fd < 0) {
		vio_gtest_err("open file %s fail", ctx_file);
		return -1;
	}

	ret = read(fd, &isp_ctx->crc16, sizeof(isp_ctx->crc16));
	if(ret != sizeof(isp_ctx->crc16)) {
		vio_gtest_err("read fail %d", ret);
		close(fd);
		return -1;
	}
	ret = read(fd, isp_ctx->ptr, CTX_SIZE);
	if (CTX_SIZE != ret) {
		vio_gtest_err("read fail %d", ret);
		close(fd);
		return -1;
	}
	isp_ctx->len = CTX_SIZE;
	close(fd);
	return 0;
}

TEST_F(VpmIspModuleTest, vapi_isp_set_context)
{
	vio_gtest_info("------- Test case VpmIsp hbn_isp_online -----\n");
	int32_t ret;
	uint32_t i;
	uint32_t raw_num;
	uint32_t ctx_num;
	char raw_list[MAX_FILES][MAX_PATH] = {0};
	char ctx_list[MAX_FILES][MAX_PATH] = {0};
	int32_t proctime;
	struct timeval time_start = { 0 };
	struct timeval time_proc = { 0 };
	hb_vio_buffer_t fb_data;
	hb_vio_buffer_t buf;
	isp_context_t	ptx_t;
	char yuv_file[50];

	pipe_id = 4;
	ptx_t.ptr = (void *)calloc(LEN_ADDR_ISP, 1);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ctx_num = get_ctx_files(".", ctx_list);
	if (ctx_num == 0) {
		vio_gtest_err("don't have ctx file");
		free(ptx_t.ptr);
		return;
	}
	raw_num = get_raw_files(".", raw_list);
	if (raw_num == 0) {
		vio_gtest_err("don't have raw file");
		free(ptx_t.ptr);
		return;
	}
	if (raw_num != ctx_num) {
		vio_gtest_err("raw_num=%d, ctx_num=%d, not equal", raw_num, ctx_num);
		free(ptx_t.ptr);
		return;
	}

	for (i = 0; i < raw_num; i++) {
		gettimeofday(&time_start, NULL);
		ret = hb_vio_get_data(pipe_id, HB_VIO_SIF_FEEDBACK_SRC_DATA, &fb_data);
		if (ret < 0) {
			vio_gtest_err("get isp raw buffer failed");
			free(ptx_t.ptr);
			return;
		}
		ret = load_file_2_buff_nosize(raw_list[i], fb_data.img_addr.addr[0]);
		if (ret < 0) {
			vio_gtest_err("load raw from file failed %d", ret);
			free(ptx_t.ptr);
			return;
		}
		ret = load_ctx_from_file(ctx_list[i], &ptx_t);
		if (ret < 0) {
			vio_gtest_err("load ctx from file failed %d", ret);
			free(ptx_t.ptr);
			return;
		}
		ret = hb_isp_set_context(pipe_id, &ptx_t);
		if (ret < 0) {
			vio_gtest_err("set ctx failed %d", ret);
			free(ptx_t.ptr);
			return;
		}

		fb_frame_id[pipe_id]++;
		fb_data.img_info.frame_id = fb_frame_id[pipe_id];
		ret = hb_mem_flush_buf_with_vaddr(
				(uint64_t)fb_data.img_addr.addr[0],
				fb_data.img_info.size[0]);
		ret = hb_vio_run_raw(pipe_id, &fb_data, 30000);
		if (ret < 0) {
			vio_gtest_err("run raw fail %d", ret);
			free(ptx_t.ptr);
			return;
		}

		ret = hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &buf);
		if (ret < 0) {
			vio_gtest_err("pipe(%u)get isp data failed index = %d\n", pipe_id, i);
			free(ptx_t.ptr);
			return;
		}
		ret = hb_mem_invalidate_buf_with_vaddr((uint64_t)buf.img_addr.addr[0],buf.img_info.size[0]);
		ret = hb_mem_invalidate_buf_with_vaddr((uint64_t)buf.img_addr.addr[1],buf.img_info.size[1]);

		dp_info_t dump_info;
		dump_info.pipe_id = pipe_id;
		dump_info.enable = NORMAL_BUF_DUMP;
		memcpy(&dump_info.buf, &buf, sizeof(hb_vio_buffer_t));
		dp_worker_data_process(&dump_info);

		hb_vio_free_ispbuf(pipe_id, &buf);
		gettimeofday(&time_proc, NULL);
		proctime = time_cost_ms(&time_start, &time_proc);
		if (proctime < 33) {
			proctime = 33 - proctime;
			usleep(proctime * 1000);
		}
	}

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}
int32_t vapi_isp_worker_func(vpm_test_context *context)
{
	isp_attr_t isp_attr;
	isp_ochn_attr_t ochn_attr;
	isp_ichn_attr_t ichn_attr;
	int32_t ret;
	int32_t size;
	work_info_t *info;
	hb_vio_buffer_t fb_buf;
	hb_vio_buffer_t buf;
	hbn_vnode_handle_t vnode_magic_id;
	char src_input_file[80];
	isp_context_t	ptx_t;
	char ctx_file[50] = { 0 };

	info = &context->work_info;
	info->work_count++;

	ret = get_isp_pipe(info->pipe_id, &vnode_magic_id);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)get_isp_pipe failed!\n", info->pipe_id);
		goto err;
	}

	ret = hbn_vnode_get_attr(vnode_magic_id, &isp_attr);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)hbn_vnode_get_attr failed!\n", info->pipe_id);
		goto err;
	}

	ret = hbn_vnode_get_ochn_attr(vnode_magic_id, 0, &ochn_attr);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)hbn_vnode_get_ochn_attr failed!\n", info->pipe_id);
		goto err;
	}

	ret = hbn_vnode_get_ichn_attr(vnode_magic_id, 0, &ichn_attr);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)hbn_vnode_get_ichn_attr failed!\n", info->pipe_id);
		goto err;
	}

	if ((context->vio_start_stop != 0) && (info->work_count % 5 == 0)) {
		ret = hb_vio_stop_pipeline(info->pipe_id);
		if (ret < 0) {
			goto err;
		}
		ret = hb_vio_start_pipeline(info->pipe_id);
		if (ret < 0) {
			goto err;
		}
		vio_gtest_info("pipe(%u)stop and start, work_count=%d\n",
			       info->pipe_id, info->work_count);
	}

	if (context->need_isp_fb && context->isp_src_pic && isp_attr.channel.slot_id >= 4) {
		strcpy(src_input_file, context->isp_src_pic);
		vio_gtest_info("pipe(%u)Raw file path %s\n", info->pipe_id, src_input_file);

		ret = hb_vio_get_data(info->pipe_id, HB_VIO_SIF_FEEDBACK_SRC_DATA, &fb_buf);
		if (ret < 0) {
			vio_gtest_err("pipe(%u)get raw feedback src failed!\n", info->pipe_id);
			goto err;
		} else {
			vio_gtest_dbg("Get pipe(%u) raw feedback src done !\n", info->pipe_id);
		}
		fb_buf.img_info.frame_id = ++fb_frame_id[info->pipe_id];
		if (load_raw_flag[info->pipe_id][fb_buf.img_info.buf_index] != 1) {
			vio_gtest_info("pipe(%u)filled raw buffer index%d\n", info->pipe_id, fb_buf.img_info.buf_index);
			size = load_file_2_buff_nosize(src_input_file, fb_buf.img_addr.addr[0]);
			load_raw_flag[info->pipe_id][fb_buf.img_info.buf_index] = 1;
		}
		// hb_mem_flush_buf_with_vaddr((uint64_t)fb_buf.img_addr.addr[0], size);
		ret = hb_vio_run_raw(info->pipe_id, &fb_buf, 1000);
		if (ret < 0) {
			vio_gtest_err("Get pipe(%u) raw feedback failed. !\n", info->pipe_id);
			goto err;
		}
	}

	if (ochn_attr.axi_output_mode != AXI_OUTPUT_MODE_DISABLE) {
		if (ochn_attr.axi_output_mode <= AXI_OUTPUT_MODE_RAW24) {
			info->data_type = HB_VIO_ISP_RAW_DATA;
		} else {
			info->data_type = HB_VIO_ISP_YUV_DATA;
		}
		ret = hb_vio_get_data(info->pipe_id, info->data_type, &buf);
		if (ret < 0) {
			printf("pipe(%u)get isp data failed index = %d\n", info->pipe_id, info->work_count);
			goto err;
		} else {
			// printf("pipe(%u)get isp data done index = %d\n", info->pipe_id, info->work_count);
		}
		if (context->isp_get_context != 0) {
			ptx_t.ptr = (void *)calloc(LEN_ADDR_ISP, 1);
			ptx_t.frame_id = buf.img_info.frame_id;
			ret = hb_isp_get_context(info->pipe_id, &ptx_t);
			if (ret < 0) {
				vio_gtest_err("get context failed");
				free(ptx_t.ptr);
				goto err;
			}
		}
//static rg bg print
		if (AXI_OUTPUT_MODE_YUV420 == ochn_attr.axi_output_mode) {
			uint32_t g_mean = 0;
			float rg = 0;
			float bg = 0;
			uint32_t check_size = buf.img_addr.height * buf.img_addr.stride_size;
			ret = yuv_pic_check(0, buf.img_addr.width, buf.img_addr.height, 17, 25,
					    (uint8_t *)buf.img_addr.addr[0], check_size,
					    (uint8_t *)buf.img_addr.addr[1], check_size / 2, &g_mean, &rg, &bg);
			if (ret < 0) {
				printf("yuv pic check failed, ret = %d", ret);
				return 0;
			}
			// printf("mean %d, rg %f, bg %f\n", g_mean, rg, bg);
		}
//end 0f static rg bg print
		if (context->need_dump) {
			for (int i = 0; i < HB_VIO_BUFFER_MAX_PLANES; i++) {
				if (buf.img_addr.addr[i] && buf.img_info.size[i]) {
					hb_mem_invalidate_buf_with_vaddr((uint64_t)buf.img_addr.addr[i],
									 buf.img_info.size[i]);
					vio_gtest_info("pipe(%u)Invalidate buf %d, size=%d ,addr=%p\n", info->pipe_id,
						       i, buf.img_info.size[i], buf.img_addr.addr[i]);
				}
			}
			dp_info_t dump_info;
			dump_info.pipe_id = info->pipe_id;
			dump_info.enable = NORMAL_BUF_DUMP;
			memcpy(&dump_info.buf, &buf, sizeof(hb_vio_buffer_t));
			dp_worker_data_process(&dump_info);
			if (context->isp_get_context) {
				snprintf(ctx_file, sizeof(ctx_file), "%ux%u_s%d_frame_%04d_%d.ctx",
						buf.img_addr.width, buf.img_addr.height, info->pipe_id, 
						buf.img_info.frame_id, info->work_count);
				dumpToFile(ctx_file, (char *)&ptx_t.crc16,
					   sizeof(ptx_t.crc16));
				dumpToFileAppend(ctx_file, (char*)ptx_t.ptr, 0x20000);
			}
		}
		// send data to pc
#ifdef ENABLE_HBPLAYER
		if (context->hbplayer_show) {
			vio_gtest_dbg("send Pipe(%u) data type(%d) (%s) to hbplayer\n", info->pipe_id, info->data_type,
				      buf_name[info->data_type]);
			normal_img_hbplayer_show((void *)vpm_isp_event, &buf);
		}
#endif
		if (image_compare) {
			if (pre_buf.img_addr.addr[0] != NULL) {
				double data;
				double data_rb;
				int32_t width = buf.img_addr.width;
				int32_t height = buf.img_addr.height;
				int32_t stride_size = buf.img_addr.stride_size;
				char *imgc_y = (char *)buf.img_addr.addr[0];
				char *imgc_uv = (char *)buf.img_addr.addr[1];
				char *imgp_y = (char *)pre_buf.img_addr.addr[0];
				char *imgp_uv = (char *)pre_buf.img_addr.addr[1];

				data = ssim_pic(width, height, stride_size, (uint8_t *)imgc_y,
						(uint8_t *)imgp_y); // Y & luma contrast structure
				data_rb = ssim_pic_rb(width, height, stride_size, (uint8_t *)imgc_uv,
						      (uint8_t *)imgp_uv); // UV & luma contrast structure
				vio_gtest_info("ssim_y=%f ssim_uv=%f, frame_id=%d\n", data, data_rb, buf.img_info.frame_id);
				if ((data < 0.75 || data_rb < 0.75) && buf.img_info.frame_id > 15) {
					vio_gtest_err("error pipe%d frame_id%d ssim_y=%f ssim_uv=%f\n", info->pipe_id,
						      buf.img_info.frame_id, data, data_rb);
					dp_info_t dump_info;
					dump_info.pipe_id = info->pipe_id;
					dump_info.enable = NORMAL_BUF_DUMP;
					memcpy(&dump_info.buf, &buf, sizeof(hb_vio_buffer_t));
					dp_worker_data_process(&dump_info);
					memcpy(&dump_info.buf, &pre_buf, sizeof(hb_vio_buffer_t));
					dp_worker_data_process(&dump_info);
					hb_vio_free_ispbuf(info->pipe_id, &pre_buf);
					goto err;
				}
				hb_vio_free_ispbuf(info->pipe_id, &pre_buf);
			}
			pre_buf = buf;
		} else {
			ret = hb_vio_free_ispbuf(info->pipe_id, &buf);
			if (ret) {
				vio_gtest_err("pipe_id %d free isp buffer failed ret = %d !\n", info->pipe_id, ret);
				goto err;
			}
		}
	}
	return 0;
err:
	context->error[info->data_type]++;
	return -1;
}

void *vapi_isp_worker_thread(void *arg)
{
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;

	while (info->running) {
		ret = vapi_isp_worker_func(context);
		if (ret < 0) {
			vio_gtest_err("pipe(%u)Test isp_worker_func faild, total %u \n", info->pipe_id,
				      context->error[info->data_type]);
		}
		usleep(TEST_SLEEP_TIME);

		if (context->loop_cnt != 0 && context->work_info.work_count >= context->loop_cnt) {
			return NULL;
		}
	}
	return NULL;
}

TEST_F(VpmIspModuleTest, vapi_isp_multi_test)
{
	vio_gtest_info("------- Test case VpmIsp isp_multi_test -----\n");
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX];
	int32_t loop_flag = 0;

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_ISP_YUV_DATA;
		TestContext[id].work_info.running = 1;
		TestContext[id].isp_src_pic = "/app/testcase/S09_VPS/testsuite/res/4k.raw";
		context_info_check(&TestContext[id]);
	}
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(0, cam_cfg_file), 0);
	}
	//cim_tpg_start(&cim_fd);
	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		vio_gtest_dbg("------- id = %d -pipe_mask-%d---\n", id, pipe_mask);
		if (TestContext[id].loop_cnt != 0) {
			loop_flag = 1;
		} else {
			loop_flag = 0;
		}

		(void)pthread_create(&TestContext[id].work_info.thid, NULL, vapi_isp_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_dbg("pipe(%d)Test isp work thread %lu---running.\n", id, TestContext[id].work_info.thid);
	}

	if (!loop_flag) {
		sleep(TestContext[0].run_time);
		for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
			if (((pipe_mask >> id) & 0x0001) == 0)
				continue;
			TestContext[id].work_info.running = 0;
			vio_gtest_dbg("pipe(%d)Test isp work thread %lu---try stop.\n", id,
				      TestContext[id].work_info.thid);
		}
	}

	// cim_tpg_stop();
	// close(g1_s32_dev_mem_fd);
	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test isp work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}

	ASSERT_EQ(hb_vio_deinit(), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	//ASSERT_EQ(hb_cam_deinit(cam_index), 0);
}

TEST_F(VpmIspModuleTest, vapi_isp_test)
{
	vio_gtest_info("------- Test case vapi_isp_test -----\n");
	int32_t ret;
	// uint64_t start, end, elapsed_time;
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_ISP_YUV_DATA;
	TestContext.work_info.running = 1;
	TestContext.isp_src_pic = "/app/testcase/S09_VPS/testsuite/res/4k.raw";
	context_info_check(&TestContext);
	isp_cmd_api_t cmd_api;
	hbn_vnode_handle_t vnode_magic_id;
	isp_module_ctrl_u mod_ctrl = { 0 };

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(0, cam_cfg_file), 0);
	}
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	if (TestContext.isp_freeze_firmware) {
		ASSERT_EQ(get_isp_pipe(pipe_id, &vnode_magic_id), 0);
		cmd_api.dir = ISP_CMD_DIR_SET;
		cmd_api.cmd = ISP_CMD_SYSTEM_FREEZE_FIRMWARE;
		cmd_api.set_value = 1;
		ASSERT_EQ(hbn_isp_command(vnode_magic_id, &cmd_api), 0);
		ASSERT_EQ(hbn_isp_get_module_control(vnode_magic_id, &mod_ctrl), 0);
		mod_ctrl.isp_module_ctrl_reg1.bitBypassIridix = 1;
		mod_ctrl.isp_module_ctrl_reg1.bitBypassDigitalGainIridix = 1;
		ASSERT_EQ(hbn_isp_set_module_control(vnode_magic_id, &mod_ctrl), 0);
	}
	// cim_tpg_start(&cim_fd);

	printf("==================== start finished============\n");
	if (TestContext.loop_cnt > 0) {
		while (TestContext.work_info.work_count < TestContext.loop_cnt) {
			// start = vio_test_gettime_us();
			ret = vapi_isp_worker_func(&TestContext);
			if (ret < 0) {
				vio_gtest_err("pipe(%u)Test isp_worker_func faild, total %u \n", pipe_id,
					TestContext.error[TestContext.work_info.data_type]);
			}
			// end = vio_test_gettime_us();
			// elapsed_time = end - start;
			// usleep(FPS_DELAY_US - elapsed_time);

			/*
			isp_context_t isp_context = {0};
			isp_context.ptr = malloc(LEN_ADDR_ISP);
			EXPECT_EQ(hb_isp_get_context(pipe_id, &isp_context), HB_SUCCESS);

			printf("frame_id = %#x, timestamp = %#x\n", isp_context.frame_id, isp_context.timestamp);
			printf("isp_context.crc16 = %#x\n", isp_context.crc16);
			printf("isp_context.ptr = %px\n", isp_context.ptr);
			printf("isp_context.len = %#x\n", isp_context.len);

			EXPECT_EQ(hb_isp_set_context(pipe_id, &isp_context), HB_SUCCESS);

			mod_ctrl = {0};
			ASSERT_EQ(hb_isp_get_module_control(pipe_id, &mod_ctrl), 0);

			printf("size:%d\n", sizeof(mod_ctrl));

			printf("mod_ctrl.isp_module_ctrl_reg1.u32Key = %#x\n", mod_ctrl.isp_module_ctrl_reg1.u32Key);
			printf("mod_ctrl.isp_module_ctrl_reg2.u32Key = %#x\n", mod_ctrl.isp_module_ctrl_reg2.u32Key);
			*/
		}
	} else {
		pthread_create(&TestContext.work_info.thid, NULL, vapi_isp_worker_thread, (void *)(&TestContext));
		sleep(TestContext.run_time);
		TestContext.work_info.running = 0;
		pthread_join(TestContext.work_info.thid, NULL);
	}

	ASSERT_EQ(TestContext.error[TestContext.work_info.data_type], (uint32_t)0);
	// cim_tpg_stop();
	// close(g1_s32_dev_mem_fd);

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(0), 0);
	}
	ASSERT_EQ(hb_vio_deinit(), 0);
}

#define COND_CHECK_CNT 100u
#define COND_DELAY_MS 150u
static int32_t g_frameid[COND_CHECK_CNT][2] = {0};
int32_t vapi_isp_cond_worker_func(vpm_test_context *context)
{
	isp_attr_t isp_attr;
	isp_ochn_attr_t ochn_attr;
	isp_ichn_attr_t ichn_attr;
	int32_t ret;
	work_info_t *info;
	hb_vio_buffer_t buf;
	hbn_vnode_handle_t vnode_magic_id;
	char src_input_file[80];

	info = &context->work_info;

	ret = get_isp_pipe(info->pipe_id, &vnode_magic_id);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)get_isp_pipe failed!\n", info->pipe_id);
		goto err;
	}

	ret = hbn_vnode_get_attr(vnode_magic_id, &isp_attr);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)hbn_vnode_get_attr failed!\n", info->pipe_id);
		goto err;
	}

	ret = hbn_vnode_get_ochn_attr(vnode_magic_id, 0, &ochn_attr);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)hbn_vnode_get_ochn_attr failed!\n", info->pipe_id);
		goto err;
	}

	if (ochn_attr.axi_output_mode != AXI_OUTPUT_MODE_DISABLE) {
		if (ochn_attr.axi_output_mode <= AXI_OUTPUT_MODE_RAW24) {
			info->data_type = HB_VIO_ISP_RAW_DATA;
		} else {
			info->data_type = HB_VIO_ISP_YUV_DATA;
		}
		vio_gtest_dbg("pipe(%u)prepare to get isp condition\n", info->pipe_id);
		ret = hb_vio_get_data_conditional(info->pipe_id, info->data_type, &buf, context->condition_time);
		if (ret < 0) {
			vio_gtest_err("pipe(%u)get data type(%d) failed!\n", info->pipe_id, info->data_type);
			goto err;
		}
		vio_gtest_info("pipe(%u)isp get condition, time=%d, frame_id=%d\n", info->pipe_id, context->condition_time,
					buf.img_info.frame_id);
		if (info->work_count < COND_CHECK_CNT) {
			g_frameid[info->work_count][0] = buf.img_info.frame_id;
		}
		ret = hb_vio_free_ispbuf(info->pipe_id, &buf);
		if (ret) {
			vio_gtest_err("pipe_id %d free isp buffer failed ret = %d !\n", info->pipe_id, ret);
			goto err;
		}
	}
	info->work_count++;
	return 0;
err:
	context->error[info->data_type]++;
	return -1;
}

int32_t vapi_pym_cond_worker_func(vpm_test_context *context)
{
	int32_t ret = 0;
	work_info_t *info;
	pym_buffer_v3_t pym_buf;

	info = &context->work_info;
	int cond_time = context->condition_time;

	ret = hb_vio_get_data_conditional(info->pipe_id, info->data_type, &pym_buf, cond_time);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)get data type(%d) failed!\n", info->pipe_id, info->data_type);
		goto err;
	}

	vio_gtest_info("pipe(%u)pym get condition, time=%d, frame_id=%d\n", info->pipe_id, context->condition_time,
					pym_buf.pym_img_info.frame_id);
	if (info->work_count < COND_CHECK_CNT) {
		g_frameid[info->work_count][1] = pym_buf.pym_img_info.frame_id;
	}

	ret = hb_vio_free_pymbuf(info->pipe_id, info->data_type, &pym_buf);
	if (ret < 0) {
		vio_gtest_dbg("vpm pym free failed.\n");
		goto err;
	}
	info->work_count++;
	return 0;
err:
	context->error[info->data_type]++;
	return -1;
}

void *vapi_isp_cond_worker_thread(void *arg)
{
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;

	while (info->running) {
		ret = vapi_isp_cond_worker_func(context);
		if (ret < 0) {
			vio_gtest_err("pipe(%u)Test vapi_isp_cond_worker_func faild, total %u \n", info->pipe_id,
				      context->error[info->data_type]);
		}
		usleep(COND_DELAY_MS * 1000);

		if (context->loop_cnt != 0 && context->work_info.work_count >= context->loop_cnt) {
			return NULL;
		}
	}
	return NULL;
}

void *vapi_pym_cond_worker_thread(void *arg)
{
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;

	while (info->running) {
		ret = vapi_pym_cond_worker_func(context);
		if (ret < 0) {
			vio_gtest_err("pipe(%u)Test vapi_pym_cond_worker_func faild, total %u \n", info->pipe_id,
				      context->error[info->data_type]);
		}
		usleep(COND_DELAY_MS * 1000);

		if (context->loop_cnt != 0 && context->work_info.work_count >= context->loop_cnt) {
			return NULL;
		}
	}
	return NULL;
}

TEST_F(VpmIspModuleTest, vapi_isp_cond_test)
{
	vio_gtest_info("------- Test case vapi_isp_cond_test -----\n");
	int32_t ret;
	int32_t diff = 1;
	uint64_t start, end, elapsed_time;
	vpm_test_context TestContext[2];

	memset(TestContext, 0x0, sizeof(vpm_test_context)*2);
	TestContext[0].run_time = 10;
	TestContext[0].need_dump = 0;
	TestContext[0].work_info.pipe_id = pipe_id;
	TestContext[0].work_info.running = 1;
	context_info_check(&TestContext[0]);
	TestContext[0].work_info.data_type = HB_VIO_ISP_YUV_DATA;

	TestContext[1].run_time = 10;
	TestContext[1].need_dump = 0;
	TestContext[1].work_info.pipe_id = pipe_id;
	TestContext[1].work_info.running = 1;
	context_info_check(&TestContext[1]);
	TestContext[1].work_info.data_type = HB_VIO_PYM_DATA_V3;

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(0, cam_cfg_file), 0);
	}
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	printf("==================== start finished============\n");

	pthread_create(&TestContext[0].work_info.thid, NULL, vapi_isp_cond_worker_thread, (void *)(&TestContext[0]));
	pthread_create(&TestContext[1].work_info.thid, NULL, vapi_pym_cond_worker_thread, (void *)(&TestContext[1]));
	sleep(TestContext[0].run_time);
	TestContext[0].work_info.running = 0;
	TestContext[1].work_info.running = 0;
	pthread_join(TestContext[0].work_info.thid, NULL);
	pthread_join(TestContext[1].work_info.thid, NULL);

	ASSERT_EQ(TestContext[0].error[TestContext[0].work_info.data_type], (uint32_t)0);
	ASSERT_EQ(TestContext[1].error[TestContext[1].work_info.data_type], (uint32_t)0);
	for (int i = 0; i < TestContext[0].work_info.work_count; i++) {
		if ((g_frameid[i][0] - g_frameid[i][1] > diff) || (g_frameid[i][1] - g_frameid[i][0] > diff)) {
			vio_gtest_err("index%d isp_frameid=%d, pym_frameid=%d, diff more than%d, failed",
					i, g_frameid[i][0], g_frameid[i][1], diff);
			exit(1);
		}
	}
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(0), 0);
	}
	ASSERT_EQ(hb_vio_deinit(), 0);
}

int32_t vapi_isp_statistics_worker_func(vpm_test_context *context)
{
	isp_attr_t isp_attr;
	isp_ochn_attr_t ochn_attr;
	isp_ichn_attr_t ichn_attr;
	int32_t ret;
	int32_t size;
	work_info_t *info;
	hb_vio_buffer_t fb_buf;
	hb_vio_buffer_t buf;
	hbn_vnode_handle_t vnode_magic_id;
	char src_input_file[80];
	isp_context_t	ptx_t;
	char ctx_file[50] = { 0 };

	info = &context->work_info;
	info->work_count++;

	ret = get_isp_pipe(info->pipe_id, &vnode_magic_id);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)get_isp_pipe failed!\n", info->pipe_id);
		goto err;
	}

	ret = hbn_vnode_get_attr(vnode_magic_id, &isp_attr);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)hbn_vnode_get_attr failed!\n", info->pipe_id);
		goto err;
	}

	ret = hbn_vnode_get_ochn_attr(vnode_magic_id, 0, &ochn_attr);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)hbn_vnode_get_ochn_attr failed!\n", info->pipe_id);
		goto err;
	}

	ret = hbn_vnode_get_ichn_attr(vnode_magic_id, 0, &ichn_attr);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)hbn_vnode_get_ichn_attr failed!\n", info->pipe_id);
		goto err;
	}

	if (context->need_isp_fb && context->isp_src_pic && isp_attr.channel.slot_id >= 4) {
		strcpy(src_input_file, context->isp_src_pic);
		vio_gtest_info("pipe(%u)Raw file path %s\n", info->pipe_id, src_input_file);

		ret = hb_vio_get_data(info->pipe_id, HB_VIO_SIF_FEEDBACK_SRC_DATA, &fb_buf);
		if (ret < 0) {
			vio_gtest_err("pipe(%u)get raw feedback src failed!\n", info->pipe_id);
			goto err;
		} else {
			vio_gtest_dbg("Get pipe(%u) raw feedback src done !\n", info->pipe_id);
		}
		fb_buf.img_info.frame_id = ++fb_frame_id[info->pipe_id];
		if (load_raw_flag[info->pipe_id][fb_buf.img_info.buf_index] != 1) {
			vio_gtest_info("pipe(%u)filled raw buffer index%d\n", info->pipe_id, fb_buf.img_info.buf_index);
			size = load_file_2_buff_nosize(src_input_file, fb_buf.img_addr.addr[0]);
			load_raw_flag[info->pipe_id][fb_buf.img_info.buf_index] = 1;
		}
		// hb_mem_flush_buf_with_vaddr((uint64_t)fb_buf.img_addr.addr[0], size);
		ret = hb_vio_run_raw(info->pipe_id, &fb_buf, 1000);
		if (ret < 0) {
			vio_gtest_err("Get pipe(%u) raw feedback failed. !\n", info->pipe_id);
			goto err;
		}
	}

	if (ochn_attr.axi_output_mode != AXI_OUTPUT_MODE_DISABLE) {
		if (ochn_attr.axi_output_mode <= AXI_OUTPUT_MODE_RAW24) {
			info->data_type = HB_VIO_ISP_RAW_DATA;
		} else {
			info->data_type = HB_VIO_ISP_YUV_DATA;
		}
		ret = hb_vio_get_data(info->pipe_id, info->data_type, &buf);
		if (ret < 0) {
			printf("pipe(%u)get isp data failed index = %d\n", info->pipe_id, info->work_count);
			return -1;
		}

		isp_statistics_t ae_statistics;
		ret = hb_isp_get_ae_statistics(info->pipe_id, &ae_statistics, 1000);
		if (ret < 0) {
			printf("pipe(%u)get isp ae_statistics failed index = %d\n", info->pipe_id, info->work_count);
			goto err;
		} else {
			vio_gtest_info("pipe(%u)ae frame_id=%d. timestamp=%ld", info->pipe_id, ae_statistics.frame_id, ae_statistics.timestamp);
		}
		ret = hb_isp_release_ae_statistics(info->pipe_id, &ae_statistics);

		isp_statistics_t awb_statistics;
		ret = hb_isp_get_awb_statistics(info->pipe_id, &awb_statistics, 1000);
		if (ret < 0) {
			printf("pipe(%u)get isp awb_statistics failed index = %d\n", info->pipe_id, info->work_count);
			goto err;
		} else {
			vio_gtest_info("pipe(%u)awb frame_id=%d. timestamp=%ld", info->pipe_id, awb_statistics.frame_id, awb_statistics.timestamp);
		}
		ret = hb_isp_release_awb_statistics(info->pipe_id, &awb_statistics);

		isp_algo_type_e algo_type;
		opt_mode_e opt_mode;
		algo_type = ISP_ALGO_AE;
		opt_mode = OPT_MODE_MANUAL;
		ret = hb_isp_pause_algo(info->pipe_id);
		if (ret < 0) {
			printf("pipe(%u)pause alog failed index = %d\n", info->pipe_id, info->work_count);
			goto err;
		}
		ae_info_t ae_info;
		ae_info.ae_exposure = 10000000;
		ae_info.again = 11;
		ae_info.dgain = 12;
		ae_info.ispgain = 13;
		ae_info.sys_exposure = 14;
		ae_info.status_info_exp_log2 = 10;
		ae_info.cur_lux = 10;
		ret = hb_isp_set_ae_info(info->pipe_id, &ae_info);
		if (ret < 0) {
			printf("pipe(%u)set ae info failed index = %d\n", info->pipe_id, info->work_count);
			goto err;
		}
		ret = hb_isp_get_ae_info(info->pipe_id, &ae_info);
		if (ret < 0) {
			printf("pipe(%u)get ae info failed index = %d\n", info->pipe_id, info->work_count);
			goto err;
		}

		awb_info_t awb_info = {0};
		awb_info.rgain = 10;
		awb_info.bgain = 11;
		awb_info.cct = 12;
		ret = hb_isp_set_awb_info(info->pipe_id, &awb_info);
		if (ret < 0) {
			printf("pipe(%u)set awb info failed index = %d\n", info->pipe_id, info->work_count);
			goto err;
		}
		ret = hb_isp_get_awb_info(info->pipe_id, &awb_info);
		if (ret < 0) {
			printf("pipe(%u)get awb info failed index = %d\n", info->pipe_id, info->work_count);
			goto err;
		}

		isp_module_ctrl_u ctrl;
		ret = hb_isp_get_module_control(info->pipe_id, &ctrl);
		if (ret < 0) {
			printf("pipe(%u)get module ctrl failed index = %d\n", info->pipe_id, info->work_count);
			goto err;
		}
		ret = hb_isp_set_module_control(info->pipe_id, &ctrl);
		if (ret < 0) {
			printf("pipe(%u)set module control failed index = %d\n", info->pipe_id, info->work_count);
			goto err;
		}

		isp_ae5bin_stats_t isp_ae5bin_stats;
		isp_ae5bin_stats.ae_5bin_ptr = (void *)malloc(ISP_AE_5BIN_LEN);
		ret = hb_isp_get_ae5bin_statistics(info->pipe_id, &isp_ae5bin_stats);
		if (ret < 0) {
			printf("pipe(%u)get isp ae5bin_statistics failed index = %d\n", info->pipe_id, info->work_count);
			free(isp_ae5bin_stats.ae_5bin_ptr);
			goto err;
		} else {
			vio_gtest_info("pipe(%u)ae5bin frame_id=%d. timestamp=%ld", info->pipe_id, isp_ae5bin_stats.frame_id, isp_ae5bin_stats.timestamp);
		}
		free(isp_ae5bin_stats.ae_5bin_ptr);
		ret = hb_vio_free_ispbuf(info->pipe_id, &buf);
		if (ret) {
			vio_gtest_err("pipe_id %d free isp buffer failed ret = %d !\n", info->pipe_id, ret);
			goto err;
		}

		isp_context_t ptx;
		ptx.ptr = malloc(LEN_ADDR_ISP);
		ptx.frame_id = buf.img_info.frame_id;
		ret = hb_isp_get_context(info->pipe_id, &ptx);
		if (ret < 0) {
			printf("pipe(%u)get context failed index = %d\n", info->pipe_id, info->work_count);
			free(ptx.ptr);
			goto err;
		}
		ret = hb_isp_set_context(info->pipe_id, &ptx);
		if (ret < 0) {
			printf("pipe(%u)set context failed index = %d\n", info->pipe_id, info->work_count);
			free(ptx.ptr);
			goto err;
		}
		free(ptx.ptr);
	}
	return 0;
err:
	hb_vio_free_ispbuf(info->pipe_id, &buf);
	context->error[info->data_type]++;
	return -1;
}
TEST_F(VpmIspModuleTest, vapi_isp_statistics_test)
{
	vio_gtest_info("------- Test case vapi_isp_statistics_test -----\n");
	int32_t ret;
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_ISP_YUV_DATA;
	TestContext.work_info.running = 1;
	TestContext.isp_src_pic = "/app/testcase/S09_VPS/testsuite/res/4k.raw";
	context_info_check(&TestContext);
	isp_cmd_api_t cmd_api;
	hbn_vnode_handle_t vnode_magic_id;
	isp_module_ctrl_u mod_ctrl = { 0 };

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(0, cam_cfg_file), 0);
	}
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	printf("==================== start finished============\n");
	while (TestContext.work_info.work_count < TestContext.loop_cnt) {
		ret = vapi_isp_statistics_worker_func(&TestContext);
		if (ret < 0) {
			vio_gtest_err("pipe(%u)Test isp_worker_func faild, total %u \n",
			    pipe_id, TestContext.error[TestContext.work_info.data_type]);
			break;
		}
	}
	ASSERT_EQ(TestContext.error[TestContext.work_info.data_type], (uint32_t)0);

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(0), 0);
	}
	ASSERT_EQ(hb_vio_deinit(), 0);
}

int32_t vapi_isp_act_worker_func(vpm_test_context *context)
{
	isp_attr_t isp_attr;
	isp_ochn_attr_t ochn_attr;
	isp_ichn_attr_t ichn_attr;
	int32_t ret;
	int32_t size;
	work_info_t *info;
	hb_vio_buffer_t fb_buf;
	hb_vio_buffer_t buf;
	hbn_vnode_handle_t vnode_magic_id;
	char src_input_file[80];
	isp_context_t	ptx_t;
	char ctx_file[50] = { 0 };

	info = &context->work_info;
	info->work_count++;

	ret = get_isp_pipe(info->pipe_id, &vnode_magic_id);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)get_isp_pipe failed!\n", info->pipe_id);
		goto err;
	}

	ret = hbn_vnode_get_attr(vnode_magic_id, &isp_attr);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)hbn_vnode_get_attr failed!\n", info->pipe_id);
		goto err;
	}

	ret = hbn_vnode_get_ochn_attr(vnode_magic_id, 0, &ochn_attr);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)hbn_vnode_get_ochn_attr failed!\n", info->pipe_id);
		goto err;
	}

	ret = hbn_vnode_get_ichn_attr(vnode_magic_id, 0, &ichn_attr);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)hbn_vnode_get_ichn_attr failed!\n", info->pipe_id);
		goto err;
	}

	if (context->need_isp_fb && context->isp_src_pic && isp_attr.channel.slot_id >= 4) {
		strcpy(src_input_file, context->isp_src_pic);
		vio_gtest_info("pipe(%u)Raw file path %s\n", info->pipe_id, src_input_file);

		ret = hb_vio_get_data(info->pipe_id, HB_VIO_SIF_FEEDBACK_SRC_DATA, &fb_buf);
		if (ret < 0) {
			vio_gtest_err("pipe(%u)get raw feedback src failed!\n", info->pipe_id);
			goto err;
		} else {
			vio_gtest_dbg("Get pipe(%u) raw feedback src done !\n", info->pipe_id);
		}
		fb_buf.img_info.frame_id = ++fb_frame_id[info->pipe_id];
		if (load_raw_flag[info->pipe_id][fb_buf.img_info.buf_index] != 1) {
			vio_gtest_info("pipe(%u)filled raw buffer index%d\n", info->pipe_id, fb_buf.img_info.buf_index);
			size = load_file_2_buff_nosize(src_input_file, fb_buf.img_addr.addr[0]);
			load_raw_flag[info->pipe_id][fb_buf.img_info.buf_index] = 1;
		}
		// hb_mem_flush_buf_with_vaddr((uint64_t)fb_buf.img_addr.addr[0], size);
		ret = hb_vio_run_raw(info->pipe_id, &fb_buf, 1000);
		if (ret < 0) {
			vio_gtest_err("Get pipe(%u) raw feedback failed. !\n", info->pipe_id);
			goto err;
		}
	}

	if (ochn_attr.axi_output_mode != AXI_OUTPUT_MODE_DISABLE) {
		if (ochn_attr.axi_output_mode <= AXI_OUTPUT_MODE_RAW24) {
			info->data_type = HB_VIO_ISP_RAW_DATA;
		} else {
			info->data_type = HB_VIO_ISP_YUV_DATA;
		}
		ret = hb_vio_get_data(info->pipe_id, info->data_type, &buf);
		if (ret < 0) {
			vio_gtest_err("pipe(%u)get isp data failed index = %d\n", info->pipe_id, info->work_count);
			goto err;
		}
		hb_vio_free_ispbuf(info->pipe_id, &buf);

		const char *name = NULL;
		uint32_t param_size = 0;
		uint32_t ptr[32];
		uint32_t param_type = 3;

		name = "CALIBRATION_STATIC_WB";
		param_type = 2;
		param_size = 4;
		ptr[0] = 3;
		ptr[1] = 256;
		ptr[2] = 256;
		ptr[3] = 400;
		ret = hb_isp_set_calibration_param(info->pipe_id, name, param_type, param_size, &ptr);
		if (ret < 0) {
			vio_gtest_err("pipe(%u)set calibration failed index = %d\n", info->pipe_id, info->work_count);
			goto err;
		}
		ret = hb_isp_get_calibration_param(info->pipe_id, name, param_type, param_size, &ptr);
		if (ret < 0) {
			vio_gtest_err("pipe(%u)get calibration failed index = %d\n", info->pipe_id, info->work_count);
			goto err;
		}

		name = "CALIBRATION_CMOS_CONTROL";
		param_type = 4;
		param_size = 24;
		ptr[20] = 1;
		ret = hb_isp_set_calibration_param(info->pipe_id, name, param_type, param_size, &ptr);
		if (ret < 0) {
			vio_gtest_err("pipe(%u)set calibration failed index = %d\n", info->pipe_id, info->work_count);
			goto err;
		}

		name = "CALIBRATION_YNR_CONFIG";
		param_type = 2;
		param_size = 1;
		ret = hb_isp_get_calibration_param(info->pipe_id, name, param_type, param_size, &ptr);

		char isp_ver[100] = { 0 };
		char algo_ver[100] = { 0 };
		char calib_ver[100] = { 0 };
		ret = hb_isp_get_version(pipe_id, isp_ver, algo_ver, calib_ver);

		isp_cmd_api_t cmd_api;
		cmd_api.cmd = ISP_CMD_SYSTEM_FREEZE_FIRMWARE;
		cmd_api.dir = ISP_CMD_DIR_SET;
		cmd_api.cmd_type = ISP_CMD_TYPE_TGENERAL;
		cmd_api.set_value = 0;
		ret = hb_isp_command(pipe_id, &cmd_api);

		cmd_api.cmd = ISP_CMD_REGISTERS_VALUE_ID;
		cmd_api.dir = ISP_CMD_DIR_GET;
		cmd_api.cmd_type = ISP_CMD_TYPE_TGENERAL;
		ret = hb_isp_command(pipe_id, &cmd_api);
		cmd_api.set_value = cmd_api.ret_value;
		cmd_api.dir = ISP_CMD_DIR_SET;
		ret = hb_isp_command(pipe_id, &cmd_api);

	}
	return 0;
err:
	context->error[info->data_type]++;
	return -1;
}

TEST_F(VpmIspModuleTest, vapi_isp_act_test)
{
	vio_gtest_info("------- Test case vapi_isp_act_test -----\n");
	int32_t ret;
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_ISP_YUV_DATA;
	TestContext.work_info.running = 1;
	TestContext.isp_src_pic = "/app/testcase/S09_VPS/testsuite/res/4k.raw";
	context_info_check(&TestContext);
	isp_cmd_api_t cmd_api;
	hbn_vnode_handle_t vnode_magic_id;
	isp_module_ctrl_u mod_ctrl = { 0 };

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(0, cam_cfg_file), 0);
	}
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	printf("==================== start finished============\n");
	while (TestContext.work_info.work_count < TestContext.loop_cnt) {
		ret = vapi_isp_act_worker_func(&TestContext);
		if (ret < 0) {
			vio_gtest_err("pipe(%u)Test isp_worker_func faild, total %u \n",
			    pipe_id, TestContext.error[TestContext.work_info.data_type]);
			break;
		}
	}
	ASSERT_EQ(TestContext.error[TestContext.work_info.data_type], (uint32_t)0);

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(0), 0);
	}
	ASSERT_EQ(hb_vio_deinit(), 0);
}

int32_t hbn_isp_worker_func(vpm_test_context *context)
{
	int32_t ret;
	int32_t size;
	isp_attr_t isp_attr;
	isp_ochn_attr_t ochn_attr;
	work_info_t *info;
	hbn_vnode_handle_t vnode_fd;
	hbn_vnode_image_t src_img;
	hbn_vnode_image_group_t out_img_group;
	char src_input_file[80] = "/app/testcase/S09_VPS/testsuite/res/4k.raw";
	char dst_file[50];

	info = &context->work_info;
	info->work_count++;
	vnode_fd = context->vnode_fd;

	ret = hbn_vnode_get_attr(vnode_fd, &isp_attr);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)hbn_vnode_get_attr failed!\n", info->pipe_id);
		return -1;
	}

	ret = hbn_vnode_get_ochn_attr(vnode_fd, 0, &ochn_attr);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)hbn_vnode_get_ochn_attr failed!\n", info->pipe_id);
		return -1;
	}

	if (isp_attr.channel.slot_id >= 4 && isp_attr.channel.slot_id < 16) {
		alloc_graphic_buffer(&src_img, isp_attr.size.width, isp_attr.size.height, 1, MEM_PIX_FMT_RAW24);
		size = load_file_2_buff_nosize(src_input_file, (char *)src_img.buffer.virt_addr[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[0], size);
		ret = hbn_vnode_sendframe(vnode_fd, 0, &src_img);
		if (ret < 0) {
			vio_gtest_err("hbn_send_frame failed\n");
			return -1;
		}
		hb_mem_free_buf(src_img.buffer.fd[0]);
	}

	if (ochn_attr.axi_output_mode != AXI_OUTPUT_MODE_DISABLE) {
		ret = hbn_vnode_getframe_group(vnode_fd, 0, 1000, &out_img_group);
		if (ret < 0) {
			vio_gtest_err("hbn_get_frame failed, index = %d\n", info->work_count);
			return -1;
		}
		if (context->need_dump) {
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img_group.buf_group.graph_group[0].virt_addr[0],
							 out_img_group.buf_group.graph_group[0].size[0]);
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img_group.buf_group.graph_group[0].virt_addr[1],
							 out_img_group.buf_group.graph_group[0].size[1]);
			snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.yuv", isp_attr.channel.slot_id,
				 info->work_count);
			dumpToFile2plane(dst_file, (char *)(out_img_group.buf_group.graph_group[0].virt_addr[0]),
					 (char *)(out_img_group.buf_group.graph_group[0].virt_addr[1]),
					 out_img_group.buf_group.graph_group[0].size[0], out_img_group.buf_group.graph_group[0].size[1]);
			if (out_img_group.buf_group.bit_map >> 1) {
				snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.raw",
					 isp_attr.channel.slot_id, info->work_count);
				dumpToFile(dst_file, (char *)(out_img_group.buf_group.graph_group[1].virt_addr[0]),
					   out_img_group.buf_group.graph_group[1].size[0]);
			}
		}
		hbn_vnode_releaseframe_group(vnode_fd, 0, &out_img_group);
	}
	return 0;
}

void *hbn_isp_worker_thread(void *arg)
{
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;

	while (info->running) {
		ret = hbn_isp_worker_func(context);
		if (ret < 0) {
			context->error[info->data_type]++;
			vio_gtest_err("pipe(%u)Test isp_worker_func faild, total %u \n", info->pipe_id,
				      context->error[info->data_type]);
		}
		usleep(TEST_SLEEP_TIME);
	}
	return NULL;
}

TEST_F(VpmIspModuleTest, hbn_isp_test)
{
	vio_gtest_info("------- Test case VpmIsp hbn_isp_test -----\n");
	hbn_vnode_handle_t vnode_fd;
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX]{ 0 };
	isp_cmd_api_t cmd_api;
	isp_module_ctrl_u mod_ctrl = { 0 };
	uint32_t i;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	ASSERT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);
	for (i = 0; i < HB_VIO_PIPELINE_MAX; i++) {
		vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_ISP, 0);
		if (vnode_fd > 0) {
			break;
		}
	}
	if (i == HB_VIO_PIPELINE_MAX) {
		vio_gtest_err("Don't find vnode_fd\n");
		FAIL();
	}
	ASSERT_EQ(hbn_vflow_start(vflow_fd[i]), 0);
	TestContext.vnode_fd = vnode_fd;
	if (TestContext.isp_freeze_firmware) {
		cmd_api.dir = ISP_CMD_DIR_SET;
		cmd_api.cmd = ISP_CMD_SYSTEM_FREEZE_FIRMWARE;
		cmd_api.set_value = 1;
		ASSERT_EQ(hbn_isp_command(vnode_fd, &cmd_api), 0);
		ASSERT_EQ(hbn_isp_get_module_control(vnode_fd, &mod_ctrl), 0);
		mod_ctrl.isp_module_ctrl_reg1.bitBypassIridix = 1;
		mod_ctrl.isp_module_ctrl_reg1.bitBypassDigitalGainIridix = 1;
		ASSERT_EQ(hbn_isp_set_module_control(vnode_fd, &mod_ctrl), 0);
	}

	// cim_tpg_start(&cim_fd);

	if (TestContext.loop_cnt > 0) {
		while (TestContext.work_info.work_count < TestContext.loop_cnt) {
			ASSERT_EQ(hbn_isp_worker_func(&TestContext), (int32_t)0);
		}
	} else {
		pthread_create(&TestContext.work_info.thid, NULL, hbn_isp_worker_thread, (void *)(&TestContext));
		sleep(TestContext.run_time);
		TestContext.work_info.running = 0;
		pthread_join(TestContext.work_info.thid, NULL);
		ASSERT_EQ(TestContext.error[TestContext.work_info.data_type], (uint32_t)0);
	}

	// cim_tpg_stop();
	// close(g1_s32_dev_mem_fd);

	ASSERT_EQ(hbn_vflow_stop(vflow_fd[i]), 0);
	hbn_vflow_destroy(vflow_fd[i]);
}

TEST_F(VpmIspModuleTest, hbn_isp_multi_test)
{
	vio_gtest_info("------- Test case VpmIsp hbn_isp_test -----\n");
	hbn_vnode_handle_t vnode_fd[HBN_VFLOW_PIPELINE_MAX]{ 0 };
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX]{ 0 };
	isp_cmd_api_t cmd_api;
	isp_module_ctrl_u mod_ctrl = { 0 };

	vpm_test_context TestContext[HBN_VFLOW_PIPELINE_MAX];

	for (uint32_t i = 0; i < HB_VIO_PIPELINE_MAX; i++) {
		memset(&TestContext[i], 0x0, sizeof(vpm_test_context));
		TestContext[i].run_time = 10;
		TestContext[i].work_info.running = 1;
		TestContext[i].work_info.pipe_id = i;
		context_info_check(&TestContext[i]);
	}
	ASSERT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);

	for (uint32_t i = 0; i < HB_VIO_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0)
			continue;
		vnode_fd[i] = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_ISP, 0);
		if (vnode_fd[i] < 0) {
			FAIL();
		}
		ASSERT_EQ(hbn_vflow_start(vflow_fd[i]), 0);
		TestContext[i].vnode_fd = vnode_fd[i];
		if (TestContext[i].isp_freeze_firmware) {
			cmd_api.dir = ISP_CMD_DIR_SET;
			cmd_api.cmd = ISP_CMD_SYSTEM_FREEZE_FIRMWARE;
			cmd_api.set_value = 1;
			ASSERT_EQ(hbn_isp_command(vnode_fd[i], &cmd_api), 0);
			ASSERT_EQ(hbn_isp_get_module_control(vnode_fd[i], &mod_ctrl), 0);
			mod_ctrl.isp_module_ctrl_reg1.bitBypassIridix = 1;
			mod_ctrl.isp_module_ctrl_reg1.bitBypassDigitalGainIridix = 1;
			ASSERT_EQ(hbn_isp_set_module_control(vnode_fd[i], &mod_ctrl), 0);
		}

		// cim_tpg_start(&cim_fd);
		pthread_create(&TestContext[i].work_info.thid, NULL, hbn_isp_worker_thread, (void *)(&TestContext[i]));
	}

	sleep(TestContext[0].run_time);

	for (uint32_t i = 0; i < HB_VIO_PIPELINE_MAX; i++) {
		if (vnode_fd[i] == 0)
			continue;
		TestContext[i].work_info.running = 0;
		pthread_join(TestContext[i].work_info.thid, NULL);
		ASSERT_EQ(TestContext[i].error[TestContext[i].work_info.data_type], (uint32_t)0);
		ASSERT_EQ(hbn_vflow_stop(vflow_fd[i]), 0);
		hbn_vflow_destroy(vflow_fd[i]);
	}
	// cim_tpg_stop();
	// close(g1_s32_dev_mem_fd);
}
