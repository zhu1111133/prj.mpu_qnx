#include <getopt.h>
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <gtest/gtest.h>
#include "hb_mem_mgr.h"
#include "hb_mem_err.h"
#include "hbmem.h"
#include "log.h"
#include "common_log.h"
#include "idu_interface.h"

#define TEST_MEM_PIX_FMT_NV12_PATH "./input_1920x1080_nv12_0.yuv"
#define DISPLAY_TAG "DISPLAY_API"
#define TEST_LOOP 1000
#define MAX_IDU_NUM (2)
#define MAX_LAYER_NUM (6)

using namespace ::testing;
using namespace ::std;

namespace TEST_DISPLAY_API_SPACE
{

    class TEST_DISPLAY_API : public ::testing::Test
    {
    protected:
        static void SetUpTestCase()
        {
            std::cout << "Setup DisplayAPI test case" << std::endl;
        }

        static void TearDownTestCase()
        {
            std::cout << "Tear down DisplayAPI test case" << std::endl;
        }
    };

    const char *iar_cfg_file = "./idu_config.json";
    const char *iar_idu0_cfg_file = "./idu0_config.json";
    const char *iar_oneshot_cfg_file = "./idu_config_one_shot.json";
    uint32_t disp_id[2] = {0, 1};
    int32_t i;
    int32_t loop;
    int32_t layer_num;
    channel_base_cfg_t set_channel_base_cfg_0;
    channel_base_cfg_t get_channel_base_cfg_0;
    channel_base_cfg_t get_channel_base_cfg_1;
    hb_mem_graphic_buf_t graph_buf_y = {0};
    hb_mem_graphic_buf_t graph_buf_c = {0};
    output_cfg_t set_out_cfg;
    output_cfg_t set_out_cfg1;
    output_cfg_t get_out_cfg;
    upscaling_cfg_t set_upscaling_cfg;
    upscaling_cfg_t get_upscaling_cfg;
    uint64_t rel_seq = 1;
    uint32_t hbp = 950;
    uint32_t hfp = 1000;
    uint32_t hs = 5;
    uint32_t vbp = 31;
    uint32_t vfp = 205;
    uint32_t vs = 5;
    uint32_t vfp_cnt = 0;
    uint32_t pix_rate = 153600;
    disp_timing_t user_timing = {
        hbp,
        hfp,
        hs,
        vbp,
        vfp,
        vs,
        vfp_cnt,
        pix_rate,
    };

    static void init_and_start_display_id()
    {
        for (i = 0; i < MAX_IDU_NUM; i++)
        {

            EXPECT_EQ(hb_disp_init_dev_cfg(disp_id[i], iar_cfg_file), 0);
            EXPECT_EQ(hb_disp_start_id(disp_id[i]), 0);
        }
    }

    static void stop_and_close_display_id()
    {
        for (i = 0; i < MAX_IDU_NUM; i++)
        {
            EXPECT_EQ(hb_disp_stop_id(disp_id[i]), 0);
            EXPECT_EQ(hb_disp_close_id(disp_id[i]), 0);
        }
    }

    static void init_and_start_display()
    {
        EXPECT_EQ(hb_disp_init_cfg(iar_idu0_cfg_file), 0);
        EXPECT_EQ(hb_disp_start(), 0);
    }

    static void stop_and_close_display()
    {
        EXPECT_EQ(hb_disp_stop(), 0);
        EXPECT_EQ(hb_disp_close(), 0);
    }

    static void set_get_out_cfg_params(output_cfg_t *cfg, uint32_t enable, uint32_t out_sel,
                                       uint32_t width, uint32_t height, uint32_t bgmode, uint32_t bgcolor, uint32_t out_format)
    {
        cfg->enable = enable;
        cfg->out_sel = out_sel;
        cfg->width = width;
        cfg->height = height;
        cfg->bgmode = bgmode;
        cfg->bgcolor = bgcolor;
        cfg->out_format = out_format;
    }

    static void set_get_upscaling_cfg_params(upscaling_cfg_t *cfg, uint32_t enable, uint32_t layer_no,
                                             uint32_t src_width, uint32_t src_height, uint32_t tgt_width, uint32_t tgt_height)
    {
        cfg->enable = enable;
        cfg->layer_no = layer_no;
        cfg->src_width = src_width;
        cfg->src_height = src_height;
        cfg->tgt_width = tgt_width;
        cfg->tgt_height = tgt_height;
    }

    static void set_get_channel_cfg_params(channel_base_cfg_t *cfg, uint32_t channel, uint32_t enable,
                                           uint32_t width, uint32_t height, uint32_t format, uint32_t crop_width, uint32_t crop_height)
    {
        cfg->channel = channel;
        cfg->enable = enable;
        cfg->width = width;
        cfg->height = height;
        cfg->format = format;
        cfg->crop_width = crop_width;
        cfg->crop_height = crop_height;
    }

    static void cmp_set_get_output_cfg(output_cfg_t *get_out_cfg, output_cfg_t *set_out_cfg)
    {
        EXPECT_EQ(get_out_cfg->enable, set_out_cfg->enable);
        EXPECT_EQ(get_out_cfg->out_sel, set_out_cfg->out_sel);
        EXPECT_EQ(get_out_cfg->width, set_out_cfg->width);
        EXPECT_EQ(get_out_cfg->height, set_out_cfg->height);
        EXPECT_EQ(get_out_cfg->bgmode, set_out_cfg->bgmode);
        EXPECT_EQ(get_out_cfg->bgcolor, set_out_cfg->bgcolor);
        EXPECT_EQ(get_out_cfg->out_format, set_out_cfg->out_format);
    }

    static void cmp_set_get_upscaling_cfg(upscaling_cfg_t *get_upscaling_cfg, upscaling_cfg_t *set_upscaling_cfg)
    {
        EXPECT_EQ(get_upscaling_cfg->enable, set_upscaling_cfg->enable);
        EXPECT_EQ(get_upscaling_cfg->layer_no, set_upscaling_cfg->layer_no);
        EXPECT_EQ(get_upscaling_cfg->src_width, set_upscaling_cfg->src_width);
        EXPECT_EQ(get_upscaling_cfg->src_height, set_upscaling_cfg->src_height);
        EXPECT_EQ(get_upscaling_cfg->tgt_width, set_upscaling_cfg->tgt_width);
        EXPECT_EQ(get_upscaling_cfg->tgt_height, set_upscaling_cfg->tgt_height);
    }

    static void cmp_set_get_channel_cfg(channel_base_cfg_t *get_channel_base_cfg_0, channel_base_cfg_t *set_channel_base_cfg_0)
    {
        EXPECT_EQ(get_channel_base_cfg_0->channel, set_channel_base_cfg_0->channel);
        EXPECT_EQ(get_channel_base_cfg_0->width, set_channel_base_cfg_0->width);
        EXPECT_EQ(get_channel_base_cfg_0->height, set_channel_base_cfg_0->height);
        EXPECT_EQ(get_channel_base_cfg_0->format, set_channel_base_cfg_0->format);
        EXPECT_EQ(get_channel_base_cfg_0->crop_width, set_channel_base_cfg_0->crop_width);
        EXPECT_EQ(get_channel_base_cfg_0->crop_height, set_channel_base_cfg_0->crop_height);
    }

    uint32_t get_file_bufaddr(const char *path, char **buff)
    {
        FILE *file = NULL;
        struct stat statbuf;

        file = fopen(path, "r");
        test_debug(DISPLAY_TAG, "fopen  End");
        if (NULL == file)
            return -1;
        stat(path, &statbuf);
        if (0 == statbuf.st_size)
        {
            fclose(file);
            return -1;
        }
        *buff = (char *)malloc(statbuf.st_size);
        if (NULL == *buff)
        {
            fclose(file);
            return 0;
        }
        fread(*buff, statbuf.st_size, 1, file);
        test_debug(DISPLAY_TAG, "fread OK End");
        fclose(file);
        test_debug(DISPLAY_TAG, "File Process End");
        return statbuf.st_size;
    }

    static void allocate_and_copy_graphic_buffers(const char *file_path, bool allocate_c_buf)
    {
        int32_t w = 1920, h = 1080, format = 8, stride = 0, vstride = 0;
        int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
        void *addr_y = NULL, *addr_c = NULL;
        char *framebuf[2];
        get_file_bufaddr(file_path, &framebuf[0]);
        get_file_bufaddr(file_path, &framebuf[1]);
        addr_y = framebuf[0];
        addr_c = framebuf[1];

        EXPECT_EQ(hb_mem_module_open(), 0);
        EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf_y), 0);
        memcpy((void *)graph_buf_y.virt_addr[0], (void *)addr_y, graph_buf_y.size[0]);
        memcpy(graph_buf_y.virt_addr[1], (char *)(addr_y) + graph_buf_y.size[0], graph_buf_y.size[1]);

        if (allocate_c_buf)
        {
            EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf_c), 0);
            memcpy((void *)graph_buf_c.virt_addr[0], (void *)addr_c, graph_buf_c.size[0]);
            memcpy(graph_buf_c.virt_addr[1], (char *)(addr_c) + graph_buf_c.size[0], graph_buf_c.size[1]);
        }
    }

    static void display_setup_id()
    {
        init_and_start_display_id();

        memset(&get_channel_base_cfg_0, 0x00, sizeof(channel_base_cfg_t));
        memset(&get_channel_base_cfg_1, 0x00, sizeof(channel_base_cfg_t));

        for (i = 0; i < MAX_IDU_NUM; i++)
        {
            EXPECT_EQ(hb_disp_get_channel_cfg_id(0, &get_channel_base_cfg_0, disp_id[i]), 0);
            EXPECT_EQ(hb_disp_get_channel_cfg_id(1, &get_channel_base_cfg_1, disp_id[i]), 0);

            set_get_channel_cfg_params(&get_channel_base_cfg_0, 0, 1, 1280, 720, 13, 1280, 720);
            set_get_channel_cfg_params(&get_channel_base_cfg_1, 1, 1, 800, 480, 7, 800, 480);

            EXPECT_EQ(hb_disp_set_channel_cfg_id(0, &get_channel_base_cfg_0, disp_id[i]), 0);
            EXPECT_EQ(hb_disp_set_channel_cfg_id(1, &get_channel_base_cfg_1, disp_id[i]), 0);

            for (layer_num = 0; layer_num < MAX_LAYER_NUM; layer_num++)
            {
                EXPECT_EQ(hb_disp_layer_on_id(layer_num, disp_id[i]), 0);
                EXPECT_EQ(hb_disp_layer_on_id(layer_num, disp_id[i]), 0);
            }

            EXPECT_EQ(hb_disp_check_video_bufaddr_valid_id(1280 * 720 * 16, 0, disp_id[i]), 0);
            EXPECT_EQ(hb_disp_check_video_bufaddr_valid_id(800 * 480 * 12, 1, disp_id[i]), 0);
        }
    }

    static void display_setup()
    {
        init_and_start_display();

        memset(&get_channel_base_cfg_0, 0x00, sizeof(channel_base_cfg_t));
        memset(&get_channel_base_cfg_1, 0x00, sizeof(channel_base_cfg_t));

        EXPECT_EQ(hb_disp_get_channel_cfg(0, &get_channel_base_cfg_0), 0);
        EXPECT_EQ(hb_disp_get_channel_cfg(1, &get_channel_base_cfg_1), 0);

        set_get_channel_cfg_params(&get_channel_base_cfg_0, 0, 1, 1280, 720, 13, 1280, 720);
        set_get_channel_cfg_params(&get_channel_base_cfg_1, 1, 1, 800, 480, 7, 800, 480);

        EXPECT_EQ(hb_disp_set_channel_cfg(0, &get_channel_base_cfg_0), 0);
        EXPECT_EQ(hb_disp_set_channel_cfg(1, &get_channel_base_cfg_1), 0);

        for (layer_num = 0; layer_num < MAX_LAYER_NUM; layer_num++)
        {
            EXPECT_EQ(hb_disp_layer_on(layer_num), 0);
        }

        EXPECT_EQ(hb_disp_check_video_bufaddr_valid(1280 * 720 * 16, 0), 0);
        EXPECT_EQ(hb_disp_check_video_bufaddr_valid(800 * 480 * 12, 1), 0);
    }

    /*----------------------------*
     * interface with id
     *----------------------------*/

    TEST_F(TEST_DISPLAY_API, loop_init_dev_start_stop_close)
    {
        for (loop = 0; loop < TEST_LOOP; loop++)
        {
            test_debug(DISPLAY_TAG, "Test loop %d", loop);
            init_and_start_display_id();
            stop_and_close_display_id();
        }
    }

    TEST_F(TEST_DISPLAY_API, loop_layer_on_layer_off_id)
    {
        init_and_start_display_id();
        for (loop = 0; loop < TEST_LOOP; loop++)
        {
            for (layer_num = 0; layer_num < MAX_LAYER_NUM; layer_num++)
            {
                for (i = 0; i < MAX_IDU_NUM; i++)
                {
                    EXPECT_EQ(hb_disp_layer_on_id(layer_num, disp_id[i]), 0);
                    EXPECT_EQ(hb_disp_layer_off_id(layer_num, disp_id[i]), 0);
                }
            }
        }
        stop_and_close_display_id();
    }

    // TEST_F(TEST_DISPLAY_API, loop_set_get_output_cfg_id)
    // {
    //     memset(&set_out_cfg, 0x00, sizeof(output_cfg_t));
    //     memset(&get_out_cfg, 0x00, sizeof(output_cfg_t));
    //     set_get_out_cfg_params(&set_out_cfg, 1, 0, 1920, 1080, 2, 0, 0);
    //     for (i = 0; i < MAX_IDU_NUM; i++)
    //     {
    //         EXPECT_EQ(hb_disp_init_dev_cfg(disp_id[i], iar_cfg_file), 0);
    //         for (loop = 0; loop < TEST_LOOP; loop++)
    //         {
    //             EXPECT_EQ(hb_disp_set_output_cfg_id(&set_out_cfg, disp_id[i]), 0);
    //             EXPECT_EQ(hb_disp_get_output_cfg_id(&get_out_cfg, disp_id[i]), 0);
    //             cmp_set_get_output_cfg(&get_out_cfg, &set_out_cfg);
    //         }
    //         EXPECT_EQ(hb_disp_start_id(disp_id[i]), 0);
    //     }
    //     stop_and_close_display_id();
    // }
    TEST_F(TEST_DISPLAY_API, loop_set_get_output_cfg_id)
    {
        memset(&set_out_cfg, 0x00, sizeof(output_cfg_t));
        memset(&set_out_cfg1, 0x00, sizeof(output_cfg_t));
        memset(&get_out_cfg, 0x00, sizeof(output_cfg_t));
        for (i = 0; i < MAX_IDU_NUM; i++)
        {
            EXPECT_EQ(hb_disp_init_dev_cfg(disp_id[i], iar_cfg_file), 0);
            EXPECT_EQ(hb_disp_get_output_cfg_id(&set_out_cfg, disp_id[i]), 0);
            set_get_out_cfg_params(&set_out_cfg, 1, 0, 1920, 1080, 2, 0, 0);
            EXPECT_EQ(hb_disp_get_output_cfg_id(&set_out_cfg1, disp_id[i]), 0);
            set_get_out_cfg_params(&set_out_cfg1, 0, 0, 0, 0, 0, 0, 0);
            for (loop = 0; loop < TEST_LOOP; loop++)
            {
                EXPECT_EQ(hb_disp_set_output_cfg_id(&set_out_cfg, disp_id[i]), 0);
                EXPECT_EQ(hb_disp_get_output_cfg_id(&get_out_cfg, disp_id[i]), 0);
                cmp_set_get_output_cfg(&get_out_cfg, &set_out_cfg);
                EXPECT_EQ(hb_disp_set_output_cfg_id(&set_out_cfg1, disp_id[i]), 0);
                EXPECT_EQ(hb_disp_get_output_cfg_id(&get_out_cfg, disp_id[i]), 0);
                cmp_set_get_output_cfg(&get_out_cfg, &set_out_cfg1);
            }
            EXPECT_EQ(hb_disp_start_id(disp_id[i]), 0);
        }
		stop_and_close_display_id();
    }

    TEST_F(TEST_DISPLAY_API, loop_set_get_upscaling_cfg_id)
    {
        set_get_upscaling_cfg_params(&set_upscaling_cfg, 1, 0, 1920, 1080, 1920, 1080);
        init_and_start_display_id();
        for (loop = 0; loop < TEST_LOOP; loop++)
        {
            for (i = 0; i < MAX_IDU_NUM; i++)
            {
                EXPECT_EQ(hb_disp_set_upscaling_cfg_id(&set_upscaling_cfg, disp_id[i]), 0);
                test_debug(DISPLAY_TAG, "&set_upscaling_cfg: %d", set_upscaling_cfg.enable);
                test_debug(DISPLAY_TAG, "&set_upscaling_cfg: %d", set_upscaling_cfg.layer_no);
                test_debug(DISPLAY_TAG, "&set_upscaling_cfg: %d", set_upscaling_cfg.src_width);
                test_debug(DISPLAY_TAG, "&set_upscaling_cfg: %d", set_upscaling_cfg.src_height);
                test_debug(DISPLAY_TAG, "&set_upscaling_cfg: %d", set_upscaling_cfg.tgt_width);
                test_debug(DISPLAY_TAG, "&set_upscaling_cfg: %d", set_upscaling_cfg.tgt_height);

                EXPECT_EQ(hb_disp_get_upscaling_cfg_id(&get_upscaling_cfg, disp_id[i]), 0);
                test_debug(DISPLAY_TAG, "&get_upscaling_cfg: %d", get_upscaling_cfg.enable);
                test_debug(DISPLAY_TAG, "&get_upscaling_cfg: %d", get_upscaling_cfg.layer_no);
                test_debug(DISPLAY_TAG, "&get_upscaling_cfg: %d", get_upscaling_cfg.src_width);
                test_debug(DISPLAY_TAG, "&get_upscaling_cfg: %d", get_upscaling_cfg.src_height);
                test_debug(DISPLAY_TAG, "&get_upscaling_cfg: %d", get_upscaling_cfg.tgt_width);
                test_debug(DISPLAY_TAG, "&get_upscaling_cfg: %d", get_upscaling_cfg.tgt_height);
                cmp_set_get_upscaling_cfg(&get_upscaling_cfg, &set_upscaling_cfg);
            }
        }
        stop_and_close_display_id();
    }

    TEST_F(TEST_DISPLAY_API, loop_set_get_channel_cfg_id)
    {
        set_get_channel_cfg_params(&set_channel_base_cfg_0, 0, 1, 800, 480, 8, 800, 480);
        init_and_start_display_id();
        for (loop = 0; loop < TEST_LOOP; loop++)
        {
            for (i = 0; i < MAX_IDU_NUM; i++)
            {
                EXPECT_EQ(hb_disp_set_channel_cfg_id(0, &set_channel_base_cfg_0, disp_id[i]), 0);
                EXPECT_EQ(hb_disp_get_channel_cfg_id(0, &get_channel_base_cfg_0, disp_id[i]), 0);
                cmp_set_get_channel_cfg(&get_channel_base_cfg_0, &set_channel_base_cfg_0);
            }
        }
        stop_and_close_display_id();
    }

    TEST_F(TEST_DISPLAY_API, loop_set_timing_id)
    {
        init_and_start_display_id();
        for (loop = 0; loop < TEST_LOOP; loop++)
        {
            for (i = 0; i < MAX_IDU_NUM; i++)
            {
                EXPECT_EQ(hb_disp_set_timing_id(&user_timing, disp_id[i]), -10017);
            }
        }
        stop_and_close_display_id();
    }

    TEST_F(TEST_DISPLAY_API, loop_set_get_gamma_id)
    {
        init_and_start_display_id();
        for (loop = 0; loop < TEST_LOOP; loop++)
        {
            float32_t gamma = loop;
            for (i = 0; i < MAX_IDU_NUM; i++)
            {
                EXPECT_EQ(hb_disp_set_gamma_cfg_id(gamma, disp_id[i]), 0);
                EXPECT_EQ(hb_disp_get_gamma_cfg_id(&gamma, disp_id[i]), 0);
            }
        }
        stop_and_close_display_id();
    }

    TEST_F(TEST_DISPLAY_API, loop_set_layer_cfg_id)
    {
        init_and_start_display_id();
        for (loop = 0; loop < TEST_LOOP; loop++)
        {
            for (i = 0; i < MAX_IDU_NUM; i++)
            {
                EXPECT_EQ(hb_disp_set_layer_cfg_id(0, 100, 200, 400, 500, disp_id[i]), 0);
            }
        }
        stop_and_close_display_id();
    }

    TEST_F(TEST_DISPLAY_API, loop_out_upscale_id)
    {
        init_and_start_display_id();
        for (loop = 0; loop < TEST_LOOP; loop++)
        {
            for (i = 0; i < MAX_IDU_NUM; i++)
            {
                EXPECT_EQ(hb_disp_out_upscale_id(100, 200, 400, 500, disp_id[i]), 0);
            }
        }
        stop_and_close_display_id();
    }

    TEST_F(TEST_DISPLAY_API, loop_check_video_bufaddr_valid_id)
    {
        for (i = 0; i < MAX_IDU_NUM; i++)
        {

            EXPECT_EQ(hb_disp_init_dev_cfg(disp_id[i], iar_oneshot_cfg_file), 0);
            EXPECT_EQ(hb_disp_start_id(disp_id[i]), 0);
        }
        // display_setup_id();

        memset(&get_channel_base_cfg_0, 0x00, sizeof(channel_base_cfg_t));
        memset(&get_channel_base_cfg_1, 0x00, sizeof(channel_base_cfg_t));

        for (i = 0; i < MAX_IDU_NUM; i++)
        {
            EXPECT_EQ(hb_disp_get_channel_cfg_id(0, &get_channel_base_cfg_0, disp_id[i]), 0);
            set_get_channel_cfg_params(&get_channel_base_cfg_0, 0, 1, 1920, 1080, 8, 1920, 1080);
            EXPECT_EQ(hb_disp_set_channel_cfg_id(0, &get_channel_base_cfg_0, disp_id[i]), 0);
        }

        allocate_and_copy_graphic_buffers(TEST_MEM_PIX_FMT_NV12_PATH, true);

        for (loop = 0; loop < TEST_LOOP; loop++)
        {
            test_debug(DISPLAY_TAG, "Test loop %d", loop);
            EXPECT_EQ(hb_disp_check_video_bufaddr_valid_id((graph_buf_y.size[0] + graph_buf_y.size[1]) * 8, 0, disp_id[0]), 0);
            EXPECT_EQ(hb_disp_set_video_bufaddr_id(disp_id[0], 0, graph_buf_y.virt_addr[0], graph_buf_y.virt_addr[1]), 0);
            hb_disp_set_disp_oneshot_trigger_id(disp_id[0]);
            EXPECT_EQ(hb_disp_get_display_done_id(disp_id[0]), 1);
            EXPECT_EQ(hb_disp_check_video_bufaddr_valid_id((graph_buf_c.size[0] + graph_buf_c.size[1]) * 8, 0, disp_id[1]), 0);
            EXPECT_EQ(hb_disp_set_video_bufaddr_id(disp_id[1], 0, graph_buf_c.virt_addr[0], graph_buf_c.virt_addr[1]), 0);
            hb_disp_set_disp_oneshot_trigger_id(disp_id[1]);
            EXPECT_EQ(hb_disp_get_display_done_id(disp_id[1]), 1);
        }
        stop_and_close_display_id();
    }

    TEST_F(TEST_DISPLAY_API, loop_check_video_bufaddr_valid_id_sync)
    {
        display_setup_id();

        memset(&get_channel_base_cfg_0, 0x00, sizeof(channel_base_cfg_t));
        memset(&get_channel_base_cfg_1, 0x00, sizeof(channel_base_cfg_t));

        for (i = 0; i < MAX_IDU_NUM; i++)
        {
            EXPECT_EQ(hb_disp_get_channel_cfg_id(0, &get_channel_base_cfg_0, disp_id[i]), 0);
            set_get_channel_cfg_params(&get_channel_base_cfg_0, 0, 1, 1920, 1080, 8, 1920, 1080);
            EXPECT_EQ(hb_disp_set_channel_cfg_id(0, &get_channel_base_cfg_0, disp_id[i]), 0);
        }

        allocate_and_copy_graphic_buffers(TEST_MEM_PIX_FMT_NV12_PATH, true);

        for (loop = 0; loop < TEST_LOOP; loop++)
        {
            test_debug(DISPLAY_TAG, "Test loop %d", loop);
            EXPECT_EQ(hb_disp_check_video_bufaddr_valid_id((graph_buf_y.size[0] + graph_buf_y.size[1]) * 8, 0, disp_id[0]), 0);
            EXPECT_EQ(hb_disp_set_video_bufaddr_id(disp_id[0], 0, graph_buf_y.virt_addr[0], graph_buf_y.virt_addr[1]), 0);
            // EXPECT_EQ(hb_disp_get_video_display_done_id(0, disp_id[0]), 1);
            EXPECT_EQ(hb_disp_get_disp_done_sync_id(disp_id[0], rel_seq), 0);
            EXPECT_EQ(hb_disp_check_video_bufaddr_valid_id((graph_buf_c.size[0] + graph_buf_c.size[1]) * 8, 0, disp_id[1]), 0);
            EXPECT_EQ(hb_disp_set_video_bufaddr_id(disp_id[1], 0, graph_buf_c.virt_addr[0], graph_buf_c.virt_addr[1]), 0);
            // EXPECT_EQ(hb_disp_get_video_display_done_id(0, disp_id[1]), 1);
            EXPECT_EQ(hb_disp_get_disp_done_sync_id(disp_id[1], rel_seq), 0);
        }
        stop_and_close_display_id();
    }

    /*----------------------------*
     * interface without id
     *----------------------------*/

    TEST_F(TEST_DISPLAY_API, loop_init_start_stop_close)
    {
        for (loop = 0; loop < TEST_LOOP; loop++)
        {
            init_and_start_display();
            stop_and_close_display();
        }
    }

    TEST_F(TEST_DISPLAY_API, loop_layer_on_layer_off)
    {
        init_and_start_display();
        for (loop = 0; loop < TEST_LOOP; loop++)
        {
            for (layer_num = 0; layer_num < MAX_LAYER_NUM; layer_num++)
            {
                EXPECT_EQ(hb_disp_layer_on(layer_num), 0);
                EXPECT_EQ(hb_disp_layer_off(layer_num), 0);
            }
        }
        stop_and_close_display();
    }

    // TEST_F(TEST_DISPLAY_API, loop_set_get_output_cfg)
    // {
    //     memset(&set_out_cfg, 0x00, sizeof(output_cfg_t));
    //     memset(&get_out_cfg, 0x00, sizeof(output_cfg_t));
    //     set_get_out_cfg_params(&set_out_cfg, 1, 0, 1920, 1080, 2, 0, 0);
    //     for (i = 0; i < MAX_IDU_NUM; i++)
    //     {
    //         EXPECT_EQ(hb_disp_init_dev_cfg(disp_id[i], iar_cfg_file), 0);
    //         for (loop = 0; loop < TEST_LOOP; loop++)
    //         {
    //             EXPECT_EQ(hb_disp_set_output_cfg(&set_out_cfg), 0);
    //             EXPECT_EQ(hb_disp_get_output_cfg(&get_out_cfg), 0);
    //             cmp_set_get_output_cfg(&get_out_cfg, &set_out_cfg);
    //         }
    //         EXPECT_EQ(hb_disp_start_id(disp_id[i]), 0);
    //     }
    //     stop_and_close_display();
    // }
    TEST_F(TEST_DISPLAY_API, loop_set_get_output_cfg)
    {
        memset(&set_out_cfg, 0x00, sizeof(output_cfg_t));
        memset(&set_out_cfg1, 0x00, sizeof(output_cfg_t));
        memset(&get_out_cfg, 0x00, sizeof(output_cfg_t));

		EXPECT_EQ(hb_disp_init_cfg(iar_cfg_file), 0);
		EXPECT_EQ(hb_disp_get_output_cfg(&set_out_cfg), 0);
		set_get_out_cfg_params(&set_out_cfg, 1, 0, 1920, 1080, 2, 0, 0);
		EXPECT_EQ(hb_disp_get_output_cfg(&set_out_cfg1), 0);
		set_get_out_cfg_params(&set_out_cfg1, 0, 0, 0, 0, 0, 0, 0);
		for (loop = 0; loop < TEST_LOOP; loop++)
		{
			EXPECT_EQ(hb_disp_set_output_cfg(&set_out_cfg), 0);
			EXPECT_EQ(hb_disp_get_output_cfg(&get_out_cfg), 0);
			cmp_set_get_output_cfg(&get_out_cfg, &set_out_cfg);
			EXPECT_EQ(hb_disp_set_output_cfg(&set_out_cfg1), 0);
			EXPECT_EQ(hb_disp_get_output_cfg(&get_out_cfg), 0);
			cmp_set_get_output_cfg(&get_out_cfg, &set_out_cfg1);
		}
		EXPECT_EQ(hb_disp_start_id(disp_id[i]), 0);
		stop_and_close_display();

    }

    TEST_F(TEST_DISPLAY_API, loop_set_get_upscaling_cfg)
    {
        set_get_upscaling_cfg_params(&set_upscaling_cfg, 1, 0, 1920, 1080, 1920, 1080);
        init_and_start_display();
        for (loop = 0; loop < TEST_LOOP; loop++)
        {
            EXPECT_EQ(hb_disp_set_upscaling_cfg(&set_upscaling_cfg), 0);
            EXPECT_EQ(hb_disp_get_upscaling_cfg(&get_upscaling_cfg), 0);
            cmp_set_get_upscaling_cfg(&get_upscaling_cfg, &set_upscaling_cfg);
        }
        stop_and_close_display();
    }

    TEST_F(TEST_DISPLAY_API, loop_set_get_channel_cfg)
    {
        set_get_channel_cfg_params(&set_channel_base_cfg_0, 0, 1, 800, 480, 8, 800, 480);
        init_and_start_display();
        for (loop = 0; loop < TEST_LOOP; loop++)
        {
            EXPECT_EQ(hb_disp_set_channel_cfg(0, &set_channel_base_cfg_0), 0);
            EXPECT_EQ(hb_disp_get_channel_cfg(0, &get_channel_base_cfg_0), 0);
            cmp_set_get_channel_cfg(&get_channel_base_cfg_0, &set_channel_base_cfg_0);
        }
        stop_and_close_display();
    }

    TEST_F(TEST_DISPLAY_API, loop_set_timing)
    {
        init_and_start_display();
        for (loop = 0; loop < TEST_LOOP; loop++)
        {
            EXPECT_EQ(hb_disp_set_timing(&user_timing), -10017);
        }
        stop_and_close_display();
    }

    TEST_F(TEST_DISPLAY_API, loop_set_get_gamma)
    {
        init_and_start_display();
        for (loop = 0; loop < TEST_LOOP; loop++)
        {
            float32_t gamma = loop;
            EXPECT_EQ(hb_disp_set_gamma_cfg(gamma), 0);
            EXPECT_EQ(hb_disp_get_gamma_cfg(&gamma), 0);
        }
        stop_and_close_display();
    }

    TEST_F(TEST_DISPLAY_API, loop_set_layer_cfg)
    {
        init_and_start_display();
        for (loop = 0; loop < TEST_LOOP; loop++)
        {
            EXPECT_EQ(hb_disp_set_layer_cfg(0, 100, 200, 400, 500), 0);
        }
        stop_and_close_display();
    }

    TEST_F(TEST_DISPLAY_API, loop_out_upscale)
    {
        init_and_start_display();
        for (loop = 0; loop < TEST_LOOP; loop++)
        {
            EXPECT_EQ(hb_disp_out_upscale(100, 200, 400, 500), 0);
        }
        stop_and_close_display();
    }

    TEST_F(TEST_DISPLAY_API, loop_check_video_bufaddr_valid)
    {
        // display_setup();

		EXPECT_EQ(hb_disp_init_cfg(iar_oneshot_cfg_file), 0);
		EXPECT_EQ(hb_disp_start(), 0);

        memset(&get_channel_base_cfg_0, 0x00, sizeof(channel_base_cfg_t));
        EXPECT_EQ(hb_disp_get_channel_cfg(0, &get_channel_base_cfg_0), 0);
        set_get_channel_cfg_params(&get_channel_base_cfg_0, 0, 1, 1920, 1080, 8, 1920, 1080);
        EXPECT_EQ(hb_disp_set_channel_cfg(0, &get_channel_base_cfg_0), 0);

        // allocate_and_copy_graphic_buffers(TEST_MEM_PIX_FMT_NV12_PATH, false);
        int32_t w = 1920, h = 1080, format = 8, stride = 0, vstride = 0;
        int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
        void *addr_y = NULL;
        char *framebuf[2];
        get_file_bufaddr(TEST_MEM_PIX_FMT_NV12_PATH, &framebuf[0]);
        get_file_bufaddr(TEST_MEM_PIX_FMT_NV12_PATH, &framebuf[1]);
        addr_y = framebuf[0];

        for (loop = 0; loop < TEST_LOOP; loop++)
        {
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf_y), 0);
            memcpy((void *)graph_buf_y.virt_addr[0], (void *)addr_y, graph_buf_y.size[0]);
            memcpy(graph_buf_y.virt_addr[1], (char *)(addr_y) + graph_buf_y.size[0], graph_buf_y.size[1]);
            EXPECT_EQ(hb_disp_check_video_bufaddr_valid((graph_buf_y.size[0] + graph_buf_y.size[1]) * 8, 0), 0);
            EXPECT_EQ(hb_disp_set_video_bufaddr(0, graph_buf_y.virt_addr[0], graph_buf_y.virt_addr[1]), 0);
            hb_disp_set_disp_oneshot_trigger_id(disp_id[0]);
            EXPECT_EQ(hb_disp_get_display_done(), 1);
            EXPECT_EQ(hb_mem_free_buf(graph_buf_y.fd[0]), 0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }
        stop_and_close_display();
    }

    TEST_F(TEST_DISPLAY_API, loop_check_video_bufaddr_valid_v)
    {
        display_setup();

        memset(&get_channel_base_cfg_0, 0x00, sizeof(channel_base_cfg_t));
        EXPECT_EQ(hb_disp_get_channel_cfg(0, &get_channel_base_cfg_0), 0);
        set_get_channel_cfg_params(&get_channel_base_cfg_0, 0, 1, 1920, 1080, 8, 1920, 1080);
        EXPECT_EQ(hb_disp_set_channel_cfg(0, &get_channel_base_cfg_0), 0);

        allocate_and_copy_graphic_buffers(TEST_MEM_PIX_FMT_NV12_PATH, false);

        for (loop = 0; loop < TEST_LOOP; loop++)
        {
            test_debug(DISPLAY_TAG, "Test loop %d", loop);
            EXPECT_EQ(hb_disp_check_video_bufaddr_valid((graph_buf_y.size[0] + graph_buf_y.size[1]) * 8, 0), 0);
            EXPECT_EQ(hb_disp_set_video_bufaddr(0, graph_buf_y.virt_addr[0], graph_buf_y.virt_addr[1]), 0);
            EXPECT_EQ(hb_disp_get_disp_done_sync_id(0, rel_seq), 0);
        }
        stop_and_close_display();
    }

} // TEST_DISPLAY_SRC_SPACE
