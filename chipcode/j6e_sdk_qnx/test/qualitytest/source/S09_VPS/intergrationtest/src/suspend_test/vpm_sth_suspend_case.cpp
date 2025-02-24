#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include "common_utils.h"
#include "stitch_process.h"
#include "hb_videostitch_interface.h"
#include <stdlib.h>
#include <time.h>
#include <string>
#include <stdint.h>
#include "hb_powerctl.h"
#include "gtest/gtest.h"

#define vio_test_pr_fmt(fmt) "[SUSPEND STH TC]:[%s][%d]" fmt, __func__, __LINE__

using namespace ::testing;

class VpmSthSuspendTest : public testing::Test {
	protected:
	virtual void SetUp()
	{
		std::cout << "SetUp VpmSthSuspendTest case" << std::endl;
	}

	virtual void TearDown()
	{
		std::cout << "TearDown VpmSthSuspendTest case" << std::endl;
	}

	public:
};

uint32_t g_thread_runing = 1;

pthread_t g_thread_id = 0;
stitch_resource_t stitch_res;

void* stitch_feadback_worker(void *)
{
    hbn_vnode_image_t src_img[4];
    hbn_vnode_image_t dst_img;
    uint32_t i;
    frameinfo_t *frameinfo = &(stitch_res.src_img);
    frame_t dst_frame;
    char name[30];

    for (i = 0; i < (int32_t)stitch_res.src_nums; i++) {
        alloc_graphic_buffer(&src_img[i], stitch_res.src_w[i], stitch_res.src_h[i], 1, MEM_PIX_FMT_NV12);
        read_yuv420_file(stitch_res.test_image_file[i], (char *)src_img[i].buffer.virt_addr[0],
                 (char *)src_img[i].buffer.virt_addr[1], src_img[i].buffer.size[0]);
        hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[0], src_img[i].buffer.size[0]);
        hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[1], src_img[i].buffer.size[1]);
        vio_gtest_info("frame[%d]vaddr0=%llx, paddr0=%llx\n", i, src_img[i].buffer.virt_addr[0],
                src_img[i].buffer.phys_addr[0]);
        vio_gtest_info("frame[%d]vaddr1=%llx, paddr1=%llx\n", i, src_img[i].buffer.virt_addr[1],
                src_img[i].buffer.phys_addr[1]);
        frameinfo->frame[i].buf_index = 0;
        frameinfo->frame[i].pic_id = 0;
        frameinfo->frame_num = stitch_res.src_nums;
        frameinfo->frame[i].virt_y_addr = (char *)src_img[i].buffer.virt_addr[0];
        frameinfo->frame[i].virt_uv_addr = (char *)src_img[i].buffer.virt_addr[1];
    }

    while (g_thread_runing) {
        alloc_graphic_buffer(&dst_img, stitch_res.out_w, stitch_res.out_h, 1, MEM_PIX_FMT_NV12);
        hb_mem_flush_buf_with_vaddr((uint64_t)dst_img.buffer.virt_addr[0], dst_img.buffer.size[0]);
        hb_mem_flush_buf_with_vaddr((uint64_t)dst_img.buffer.virt_addr[1], dst_img.buffer.size[1]);

        dst_frame.buf_index = 0;
        dst_frame.virt_y_addr = (char *)dst_img.buffer.virt_addr[0];
        dst_frame.virt_uv_addr = (char *)dst_img.buffer.virt_addr[1];
        if (hb_videostitch_blending_process(frameinfo->frame_num, frameinfo->frame, &dst_frame) != 0)
            vio_gtest_info("hb_videostitch_blending_process fiald\n");
        hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_img.buffer.virt_addr[0], dst_img.buffer.size[0]);
        hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_img.buffer.virt_addr[1], dst_img.buffer.size[1]);
        sprintf(name, "dst_w%d_h%d_cnt%d.yuv", stitch_res.out_w, stitch_res.out_h, i);
        if (stitch_res.ctx.need_dump)
            dumpToFile2plane(name, (char *)(dst_img.buffer.virt_addr[0]),
                     (char *)(dst_img.buffer.virt_addr[1]), dst_img.buffer.size[0],
                     dst_img.buffer.size[1]);
        hb_mem_free_buf(dst_img.buffer.fd[0]);
    }
    vio_gtest_info("thread exit\n");
    return NULL;
}

int32_t stitch_init(void)
{
    if (stitch_cfg_parser("/app/testcase/S09_VPS/testsuite/cfg/4v_cpe4_ddr_stitch_1080p/stitch_config.json", &stitch_res) != 0)
        return -1;

    uint32_t roinum = stitch_res.roi_num;
    roi_cfg_t *roi_cfg = stitch_res.roi_cfg;
    cgp_addr_t *cgp_addr = &(stitch_res.cgp_addr);
    lut_table_t *lut_table = &(stitch_res.lut_table);
    hb_mem_common_buf_t alpha_buffer;
    hb_mem_common_buf_t beta_buffer;

    if (stitch_res.alpha_file_size != 0) {
        alloc_com_buffer(&alpha_buffer, stitch_res.alpha_file_size, 1);
        load_file_2_buff(stitch_res.alpha_file, (char *)alpha_buffer.virt_addr, stitch_res.alpha_file_size);
        hb_mem_flush_buf_with_vaddr((uint64_t)alpha_buffer.virt_addr, stitch_res.alpha_file_size);
        lut_table->alpha_lut_table.lut_parameter = (char*)alpha_buffer.virt_addr;
        lut_table->alpha_lut_table.pa_lut = alpha_buffer.phys_addr;
        lut_table->alpha_lut_table.size = stitch_res.alpha_file_size;
    }
    if (stitch_res.beta_file_size != 0) {
        alloc_com_buffer(&beta_buffer, stitch_res.beta_file_size, 1);
        load_file_2_buff(stitch_res.beta_file, (char *)beta_buffer.virt_addr, stitch_res.beta_file_size);
        hb_mem_flush_buf_with_vaddr((uint64_t)beta_buffer.virt_addr, stitch_res.beta_file_size);
        lut_table->beta_lut_table.lut_parameter = (char*)beta_buffer.virt_addr;
        lut_table->beta_lut_table.pa_lut = beta_buffer.phys_addr;
        lut_table->beta_lut_table.size = stitch_res.beta_file_size;
    }
    sth_mode_ctrl_t mode_ctrl;
    mode_ctrl.working_mode = STITCH_MODE_EXTERNAL_BUF;
    mode_ctrl.obuf_num = 0;
    if (hb_videostitch_init() != 0)
        return -1;

    if (hb_videostitch_set_cfg(mode_ctrl, roinum, roi_cfg, lut_table, NULL) != 0)
        return -1;
    g_thread_runing = 1;
    pthread_create(&g_thread_id, NULL, stitch_feadback_worker, NULL);
    return 0;
}

int32_t hb_pwr_callback(pwr_act_t act, void *arg)
{
    vio_gtest_info("%s, act: %d, arg: %p\n", __func__, act, arg);
    if (act == 0) {
        g_thread_runing = 0;
        pthread_join(g_thread_id, NULL);
        hb_videostitch_deinit();
        vio_gtest_info("deinit done\n");
    } else {
        stitch_init();
        vio_gtest_info("init done\n");
    }
    return 0;
}

TEST_F(VpmSthSuspendTest, vpm_sth_suspend_test) {
    struct hb_power_cb_handle *chandle;

    chandle = hb_powerctl_register_notify(hb_pwr_callback, NULL);
    if (!chandle) {
        perror("failed to register callback");
        ASSERT_EQ(0, -1);
    }
    stitch_init();
    sleep(300);
    (void)hb_powerctl_unregister_notify(chandle);

    g_thread_runing = 0;
    pthread_join(g_thread_id, NULL);
    hb_videostitch_deinit();
}