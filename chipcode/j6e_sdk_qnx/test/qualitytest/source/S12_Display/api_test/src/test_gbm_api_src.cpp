#include <thread>
#include <gtest/gtest.h>
#include <gbm/gbm.h>
#include <stdint.h>
#include <string.h>
#include <algorithm>
#include <hb_mem_mgr.h>
#include <time.h>
#include <stdlib.h>
#include <fcntl.h>
#include <vector>
#include <unistd.h>
#include <libdrm/drm_fourcc.h>
#include "common_log.h"

#define LOOP_TIMES (1000)
#define THREAD_TIMES (10)
#define PROCESS_TIMES (10)
#define DRM_FORMAT_RGB565	fourcc_code('R', 'G', '1', '6') /* [15:0] R:G:B 5:6:5 little endian */
#define DRM_FORMAT_YUV444   fourcc_code('Y', 'U', '2', '4') /* non-subsampled Cb (1) and Cr (2) planes */
#define DRM_FORMAT_MOD_LINEAR     fourcc_mod_code(NONE, 0)
#define DRM_FORMAT_YUV420 fourcc_code('Y', 'U', '1', '2') /* 2x2 subsampled Cb (1) and Cr (2) planes */
#define TAG_ERR "ERROR"
#define ASSERT_TRUE_WITH_RETURN_VAL(x, val)                                                                            \
	do                                                                                                             \
	{                                                                                                              \
		if (!(x))                                                                                              \
		{                                                                                                      \
			printf("[ERROR] %s:%d (%s) not satisfied\n", __FILE__, __LINE__, #x);                          \
			return val;										       \
		}                                                                                                      \
	} while (0)

namespace TEST_GBM_API_SPACE {

    class gbm_device_initialization {
        public:
        enum {
            INVALID_DRM_FD = -1,
            INIT_SUCCESS = 0,
            DRM_ERROR,
            GBM_ERROR
        };
        const char *default_drm_device = "/dev/dri/card0";
        int32_t init(void) {
            valid_drm_fd = open(default_drm_device, O_RDWR);
            ASSERT_TRUE_WITH_RETURN_VAL(valid_drm_fd > INVALID_DRM_FD, -DRM_ERROR);

            gbm_device = gbm_create_device(valid_drm_fd);
            ASSERT_TRUE_WITH_RETURN_VAL(gbm_device != nullptr, -GBM_ERROR);

            return INIT_SUCCESS;
        }
        void deinit(void) {
            if (valid_drm_fd >= 0) {
                close(valid_drm_fd);
            }
            if (gbm_device != nullptr) {
                gbm_device_destroy(gbm_device);
                gbm_device = nullptr;
            }
        }

        gbm_device_initialization(void)
            : gbm_device(nullptr)
            , valid_drm_fd(INVALID_DRM_FD)
        {}

        struct gbm_device *gbm_device;
        int32_t valid_drm_fd;
    };
    
    class api_gbm_bo_create : public gbm_device_initialization, public ::testing::Test {
        public:
        api_gbm_bo_create(void)
            : gbm_device_initialization()
            , ret_gbm_bo(nullptr)
        {}

        const struct {
            uint32_t width = 10;
            uint32_t height = 10;
            uint32_t format = DRM_FORMAT_RGB565;
            uint32_t flags = GBM_BO_USE_RENDERING;
        } valid_gbm_bo_info;
        struct gbm_bo *ret_gbm_bo;

        private:
        void SetUp(void) override {
            ASSERT_TRUE(gbm_device_initialization::init() == gbm_device_initialization::INIT_SUCCESS);
        }
        void TearDown(void) override {
            if (ret_gbm_bo != nullptr) {
                gbm_bo_destroy(ret_gbm_bo);
            }
            gbm_device_initialization::deinit();
        }
    };

    class api_gbm_create_device : public ::testing::Test {
        public:
        api_gbm_create_device(void)
        : invalid_drm_fd(-1)
        , gbm_device(nullptr)
        , drm_class()
        {}

        int32_t invalid_drm_fd;
        struct gbm_device *gbm_device;
        gbm_device_initialization drm_class;

        private:
        void SetUp(void) override {
            ASSERT_TRUE(drm_class.init() == gbm_device_initialization::INIT_SUCCESS);
        }

        void TearDown(void) override {
            if (gbm_device != nullptr) {
                gbm_device_destroy(gbm_device);
            }
        }
    };
    
    class api_gbm_bo_create_with_modifiers : public gbm_device_initialization, public ::testing::Test {
        public:
        api_gbm_bo_create_with_modifiers(void)
            : gbm_device_initialization()
            , ret_gbm_bo(nullptr)
        {}

        const struct {
            uint32_t width = 10;
            uint32_t height = 10;
            uint32_t format = DRM_FORMAT_RGB565;
            uint64_t modifier = DRM_FORMAT_MOD_LINEAR;
            uint32_t count = 1;
        } valid_gbm_bo_info;
        struct gbm_bo *ret_gbm_bo;

        private:
        void SetUp(void) override {
            ASSERT_TRUE(gbm_device_initialization::init() == gbm_device_initialization::INIT_SUCCESS);
        }
        void TearDown(void) override {
            if (ret_gbm_bo != nullptr) {
                gbm_bo_destroy(ret_gbm_bo);
            }
            gbm_device_initialization::deinit();
        }
    };
        
    class api_gbm_bo_initialization : public gbm_device_initialization {
        public:
        enum {
            SUCCESS,
            GBM_DEVICE_INITIALIZATION_FAILED,
            GBM_BO_CREATE_FAILED
        };
        const struct {
            uint32_t width = 10;
            uint32_t height = 10;
            uint32_t format = DRM_FORMAT_RGB565; // gbm_bo_map supports this format
            uint32_t flags = GBM_BO_USE_RENDERING;
            int32_t plane = 0; // DRM_FORMAT_R8 has only one plane, 0 is its plane index
            int32_t plane_cnt = 1;
            uint32_t bpp = 16; // DRM_FORMAT_RGB565 is 8 bit per pixel
        } valid_gbm_bo_info;

        api_gbm_bo_initialization(void)
            : gbm_device_initialization()
            , gbm_bo(nullptr)
        {}

        int32_t init(void) {
            ASSERT_TRUE_WITH_RETURN_VAL(gbm_device_initialization::init() ==
                            gbm_device_initialization::INIT_SUCCESS,
                            -GBM_DEVICE_INITIALIZATION_FAILED);

            gbm_bo = gbm_bo_create(gbm_device, valid_gbm_bo_info.width,
                        valid_gbm_bo_info.height, valid_gbm_bo_info.format,
                        valid_gbm_bo_info.flags);

            ASSERT_TRUE_WITH_RETURN_VAL(gbm_bo != nullptr, -GBM_BO_CREATE_FAILED);

            return SUCCESS;
        }
        void deinit(void) {
            if (gbm_bo != nullptr) {
                gbm_bo_destroy(gbm_bo);
            }
            gbm_device_initialization::deinit();
        }

        struct gbm_bo *gbm_bo;
    };

    class api_gbm_bo_map: public api_gbm_bo_initialization, public ::testing::Test {
        public:
        api_gbm_bo_map(void)
            : api_gbm_bo_initialization()
            , map_addr(nullptr)
        {}

        struct {
            struct gbm_bo *bo = nullptr;
            uint32_t x = 0;
            uint32_t y = 0;
            uint32_t width = 0;
            uint32_t height = 0;
            uint32_t flags = 0;
            uint32_t stride = 0;
            void *map_data = nullptr;
        } ref_gbm_bo_map_info;

        uint8_t *map_addr;

        private:
        void SetUp(void) override {
            ASSERT_TRUE(api_gbm_bo_initialization::init() == api_gbm_bo_initialization::SUCCESS);

            /* Initialize struct ref_gbm_bo_map_info */
            ref_gbm_bo_map_info.bo = gbm_bo;
            ref_gbm_bo_map_info.x = 0;
            ref_gbm_bo_map_info.y = 0;
            ref_gbm_bo_map_info.width = valid_gbm_bo_info.width;
            ref_gbm_bo_map_info.height = valid_gbm_bo_info.height;
            ref_gbm_bo_map_info.flags = 0;
            ref_gbm_bo_map_info.stride = valid_gbm_bo_info.width;
        }
        void TearDown(void) override {
            if (map_addr != nullptr) {
                gbm_bo_unmap(ref_gbm_bo_map_info.bo, ref_gbm_bo_map_info.map_data);
                map_addr = nullptr;
            }
            api_gbm_bo_initialization::deinit();
        }
    };

    class api_gbm_surface_create : public gbm_device_initialization, public ::testing::Test {
        public:
        const struct {
            int32_t width = 10;
            int32_t height = 10;
            uint32_t gbm_format = GBM_FORMAT_RGB888;
            uint32_t flags = GBM_BO_USE_SCANOUT | GBM_BO_USE_RENDERING;
            uint64_t modifier = DRM_FORMAT_MOD_LINEAR;
            uint32_t modifier_cnt = 1;
        } valid_gbm_surface_info;
        const uint32_t invalid_gbm_format = DRM_FORMAT_XRGB16161616;
        const uint64_t invalid_modifier = DRM_FORMAT_MOD_INVALID;

        struct gbm_surface *gbm_surface = nullptr;

        private:
        void SetUp(void) override {
            ASSERT_TRUE(gbm_device_initialization::init() == gbm_device_initialization::INIT_SUCCESS);
        }
        void TearDown(void) override {
            gbm_device_initialization::deinit();
        }
    };

    class api_gbm_bo_import : public gbm_device_initialization, public ::testing::Test {
        public:
        const struct {
            uint64_t buffer_size = 4096;
            uint32_t width = 10;
            uint32_t height = 10;
            uint32_t stride = 11;
            uint32_t type = GBM_BO_IMPORT_HBMEM_COMMON;
            uint32_t format = DRM_FORMAT_RGB565;
            uint8_t buffer_content = 3;

        } imported_com_buf_info;

        const struct {
            uint32_t width = 10;
            uint32_t height = 10;
            uint32_t stride = 11;
            uint32_t type = GBM_BO_IMPORT_HBMEM_GRAPHIC;
            uint32_t format = DRM_FORMAT_YUV444;
            int32_t hb_format = MEM_PIX_FMT_YUV444P;
            uint32_t plane_cnt = 3;
            uint8_t buffer_content = 3;

        } imported_graph_buf_info;

        api_gbm_bo_import(void)
            : gbm_device_initialization()
            , ret_gbm_bo(nullptr)
        {
            com_buf = {0, };
            graph_buf = {0, };
            gbm_com_import_data = {0, };
            gbm_graph_import_data = {0, };
        }

        struct gbm_bo *ret_gbm_bo;
        hb_mem_common_buf_t com_buf;
        hb_mem_graphic_buf_t graph_buf;
        struct gbm_import_fd_data gbm_com_import_data;
        struct gbm_import_fd_modifier_data gbm_graph_import_data;

        private:
        void SetUp(void) override {
            const int64_t buffer_flags =
                HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
            const uint64_t buffer_offset = 0;

            ASSERT_TRUE(gbm_device_initialization::init() == gbm_device_initialization::INIT_SUCCESS);

            ASSERT_EQ(hb_mem_module_open(), 0);

            /* Alloc common buffer */
            ASSERT_EQ(hb_mem_alloc_com_buf(imported_com_buf_info.buffer_size, buffer_flags, &com_buf), 0);
            for (uint64_t i = 0; i < imported_com_buf_info.buffer_size; ++i) {
                com_buf.virt_addr[i] = imported_com_buf_info.buffer_content;
            }
            /* Alloc graphic buffer */
            ASSERT_EQ(hb_mem_alloc_graph_buf(imported_graph_buf_info.width, imported_graph_buf_info.height,
                imported_graph_buf_info.hb_format, buffer_flags, imported_graph_buf_info.stride,
                imported_graph_buf_info.height, &graph_buf), 0);

            ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, buffer_offset, com_buf.size), (int32_t)0);
            for (uint64_t i = 0; i < imported_com_buf_info.buffer_size; ++i) {
                ASSERT_EQ(com_buf.virt_addr[i], imported_com_buf_info.buffer_content);
            }

            gbm_com_import_data = {
                .fd = com_buf.fd,
                .width = imported_com_buf_info.width,
                .height = imported_com_buf_info.height,
                .stride = imported_com_buf_info.stride,
                .format = imported_com_buf_info.format
            };

            gbm_graph_import_data.num_fds = imported_graph_buf_info.plane_cnt;
            gbm_graph_import_data.width = imported_graph_buf_info.width;
            gbm_graph_import_data.height = imported_graph_buf_info.height;
            gbm_graph_import_data.format = imported_graph_buf_info.format;
            for (uint32_t i = 0; i < gbm_graph_import_data.num_fds; ++i) {
                gbm_graph_import_data.fds[i] = graph_buf.fd[i];
                gbm_graph_import_data.strides[i] = imported_graph_buf_info.stride;
                gbm_graph_import_data.offsets[i] = 0;
            }

        }
        void TearDown(void) override {
            if (ret_gbm_bo != nullptr) {
                gbm_bo_destroy(ret_gbm_bo);
            }
            gbm_device_initialization::deinit();
            if (0 != com_buf.fd) {
                EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
            }
            if (0 != graph_buf.fd[0]) {
                EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
            }
            ASSERT_EQ(hb_mem_module_close(), 0);
        }
    };

    static void api_common_bo(struct gbm_device *gbm_device) {
        struct gbm_bo *gbm_bo = nullptr;
        const uint32_t return_value = 0;
        int32_t null_gbm_bo_plane_cnt_ret = 0;
        int32_t plane = 0;
        uint32_t format = DRM_FORMAT_RGB565;
        uint32_t bpp = 16;
        const int32_t INVALID_DAM_BUF_FD = -1;
        int32_t tmp_fd = INVALID_DAM_BUF_FD;
        union gbm_bo_handle ret;
        const int32_t GBM_WRITE_SUCCESS = 0;
        struct {
            struct gbm_bo *bo = nullptr;
            uint8_t *buf_ptr = nullptr;
            uint32_t buf_size = 0;
            } gbm_bo_write_info;

        const void *null_gbm_bo_ret = nullptr;
        ASSERT_EQ(gbm_bo_get_width(nullptr), return_value);
        ASSERT_EQ(gbm_bo_get_height(nullptr), return_value);
        ASSERT_TRUE(gbm_bo_get_stride(nullptr) == 0U);
        ASSERT_EQ(gbm_bo_get_stride_for_plane(nullptr, plane), return_value);
        ASSERT_TRUE(gbm_bo_get_format(nullptr) != format);
        ASSERT_TRUE(gbm_bo_get_bpp(nullptr) != bpp);
        ASSERT_NE(gbm_bo_get_device(nullptr), gbm_device);
        ASSERT_EQ(gbm_bo_get_handle(nullptr).u32, return_value);
        tmp_fd = gbm_bo_get_fd(nullptr);
        EXPECT_EQ(tmp_fd, INVALID_DAM_BUF_FD);
        EXPECT_EQ(gbm_bo_get_modifier(nullptr), return_value);
        ASSERT_EQ(gbm_bo_get_plane_count(nullptr), null_gbm_bo_plane_cnt_ret);
        ret = gbm_bo_get_handle_for_plane(nullptr, plane);
        ASSERT_EQ(ret.u32, 0U);
        tmp_fd = gbm_bo_get_fd_for_plane(nullptr, plane);
        EXPECT_EQ(tmp_fd, INVALID_DAM_BUF_FD);
        ASSERT_NE(gbm_bo_write(gbm_bo_write_info.bo, gbm_bo_write_info.buf_ptr, 0), GBM_WRITE_SUCCESS);
        gbm_bo_set_user_data(gbm_bo, nullptr, nullptr);
        EXPECT_EQ(gbm_bo_get_user_data(nullptr), null_gbm_bo_ret);
    }

    static void api_common_surface() {
        struct gbm_bo * ret_bo = nullptr;
        struct wl_egl_window *egl_window = nullptr;
        int32_t ret = -1;
        const int32_t BUFFER_NUM_ZERO = 0;
        gbm_surface_release_buffer((struct gbm_surface *)egl_window, ret_bo);
        ret_bo = gbm_surface_lock_front_buffer((struct gbm_surface *)egl_window);
        EXPECT_EQ(ret_bo, nullptr);

        ret = gbm_surface_has_free_buffers(nullptr);
        ASSERT_EQ(ret, BUFFER_NUM_ZERO);
    }

    static void gbm_device_creat_and_destroy_loop(gbm_device_initialization drm_class){
        const uint32_t repeat_times = LOOP_TIMES;
        int32_t ret_drm_fd = -1;
        const char *tmp_backend_name_ptr = nullptr;
        uint32_t gbm_format = DRM_FORMAT_RGB565;
        int32_t ret = 0;
        int32_t ret_pc = -1;
        const struct {
            uint32_t gbm_format = DRM_FORMAT_YUV420;
            uint64_t modifier = DRM_FORMAT_MOD_LINEAR;
            int32_t plane_count = 3;
        } gbm_format_yuv420_plane_info;

        struct gbm_device *gbm_device[LOOP_TIMES] = {nullptr};

        for (uint32_t i = 0; i < repeat_times; ++i) {
            gbm_device[i] = gbm_create_device(drm_class.valid_drm_fd);
            ASSERT_TRUE(gbm_device[i] != nullptr);
            ret_drm_fd = gbm_device_get_fd(nullptr);
            ASSERT_TRUE(ret_drm_fd == -1);
            tmp_backend_name_ptr = gbm_device_get_backend_name(nullptr);
            ASSERT_TRUE(tmp_backend_name_ptr == nullptr);
            ret = gbm_device_is_format_supported(nullptr, gbm_format, 0);
            ASSERT_TRUE(ret == 0);
            ret_pc = gbm_device_get_format_modifier_plane_count(nullptr, gbm_format_yuv420_plane_info.gbm_format, gbm_format_yuv420_plane_info.modifier);
            EXPECT_TRUE(ret_pc == gbm_format_yuv420_plane_info.plane_count);
            gbm_device_destroy(gbm_device[i]);
        }
    }

    static void gbm_bo_create_and_destroy_loop(struct gbm_bo *ret_gbm_bo, struct gbm_device *gbm_device, uint32_t width, uint32_t height, uint32_t format, uint32_t flags) {
        for (int i = 0; i < LOOP_TIMES; i++) {
            ret_gbm_bo = gbm_bo_create(gbm_device, width, height, format, flags);
            ASSERT_TRUE(ret_gbm_bo != nullptr);
            api_common_bo(gbm_device);
            gbm_bo_destroy(ret_gbm_bo);
        }
    }

    static void gbm_bo_create_with_modifiers_and_destroy_loop(struct gbm_bo *ret_gbm_bo, struct gbm_device *gbm_device, uint32_t width, uint32_t height, uint32_t format, const uint64_t *modifier, const unsigned int count) {
        for (int i = 0; i < LOOP_TIMES; i++) {
            ret_gbm_bo = gbm_bo_create_with_modifiers(gbm_device, width, height,  format, modifier, count);
            ASSERT_TRUE(ret_gbm_bo != nullptr);
            api_common_bo(gbm_device);
            gbm_bo_destroy(ret_gbm_bo);
        }
    }

    static void gbm_bo_import_and_destroy_loop(struct gbm_bo *ret_gbm_bo, struct gbm_device *gbm_device, uint32_t type, void *buffer) {
        for (int i = 0; i < LOOP_TIMES; i++) {
            ret_gbm_bo = gbm_bo_import(gbm_device, type, buffer, 0);
            ASSERT_TRUE(ret_gbm_bo != nullptr);
            api_common_bo(gbm_device);
            gbm_bo_destroy(ret_gbm_bo);
            ret_gbm_bo = nullptr;
        }
    }

    static void gbm_bo_map_and_unmap_loop(uint8_t *map_addr, struct gbm_bo *bo, uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t flags, uint32_t *stride) {
        const uint32_t repeat_times = LOOP_TIMES;
        void *map_data = NULL;

        for (uint32_t i = 0; i < repeat_times; ++i) {
            map_addr = (uint8_t *)gbm_bo_map(bo, x, y, width, height, flags, stride, &map_data);
            ASSERT_TRUE(map_addr != nullptr);
            gbm_bo_unmap(bo, map_data);
        }
    }

    static void gbm_surface_create_and_destroy_loop(struct gbm_surface *gbm_surface,struct gbm_device *gbm_device, uint32_t width, uint32_t height, uint32_t format, uint32_t flags) {
        for (int i = 0; i < LOOP_TIMES; i++) {
            gbm_surface = gbm_surface_create(gbm_device, width, height, format, flags);
            EXPECT_NE(gbm_surface, nullptr);
            api_common_surface();
            if (gbm_surface != nullptr) {
                gbm_surface_destroy(gbm_surface);
            }
        }
    }

    static void gbm_surface_create_with_modifiers_and_destroy(struct gbm_surface *gbm_surface, struct gbm_device *gbm_device, uint32_t width, uint32_t height, uint32_t format, const uint64_t *modifiers, const unsigned int count) {
        for (int i = 0; i < LOOP_TIMES; i++) {
            gbm_surface = gbm_surface_create_with_modifiers(gbm_device, width, height, format, modifiers, count);
            EXPECT_NE(gbm_surface, nullptr);
            api_common_surface();
            if (gbm_surface != nullptr) {
                gbm_surface_destroy(gbm_surface);
            }
        }
    }

    TEST_F(api_gbm_create_device, repeat_call_gbm_device_multiThread) {
        const int numThreads = THREAD_TIMES;
        std::thread threads[numThreads];

        for (int i = 0; i < numThreads; ++i) {
            threads[i] = std::thread(std::bind(gbm_device_creat_and_destroy_loop,drm_class));
        }

        for (int i = 0; i < numThreads; ++i) {
            threads[i].join();
        }
    }
    
    TEST_F(api_gbm_bo_create, repeat_call_gbm_bo_multiThread) {
        const int numThreads = THREAD_TIMES;
        std::thread threads[numThreads];

        for (int i = 0; i < numThreads; ++i) {
            threads[i] = std::thread(std::bind(gbm_bo_create_and_destroy_loop,ret_gbm_bo,gbm_device, valid_gbm_bo_info.width, valid_gbm_bo_info.height, valid_gbm_bo_info.format, valid_gbm_bo_info.flags));
        }

        for (int i = 0; i < numThreads; ++i) {
            threads[i].join();
        }
    }

    TEST_F(api_gbm_bo_create_with_modifiers, repeat_call_gbm_bo_with_modifiers_multiThread) {
        const int numThreads = THREAD_TIMES;
        std::thread threads[numThreads];

        for (int i = 0; i < numThreads; ++i) {
            threads[i] = std::thread(std::bind(gbm_bo_create_with_modifiers_and_destroy_loop, ret_gbm_bo, gbm_device,valid_gbm_bo_info.width, valid_gbm_bo_info.height, valid_gbm_bo_info.format, &(valid_gbm_bo_info.modifier), valid_gbm_bo_info.count));
        }

        for (int i = 0; i < numThreads; ++i) {
            threads[i].join();
        }
    }

    TEST_F(api_gbm_bo_import, repeat_call_gbm_bo_import_multiThread) {
        const int numThreads = THREAD_TIMES;
        std::thread threads[numThreads];

        for (int i = 0; i < numThreads; ++i) {
            threads[i] = std::thread(std::bind(gbm_bo_import_and_destroy_loop, ret_gbm_bo,gbm_device, imported_com_buf_info.type, &gbm_com_import_data));
        }

        for (int i = 0; i < numThreads; ++i) {
            threads[i].join();
        }
    }

    TEST_F(api_gbm_bo_map, repeat_call_gbm_bo_multiThread) {
        const int numThreads = THREAD_TIMES;
        std::thread threads[numThreads];

        for (int i = 0; i < numThreads; ++i) {
            threads[i] = std::thread(std::bind(gbm_bo_map_and_unmap_loop, map_addr, ref_gbm_bo_map_info.bo, ref_gbm_bo_map_info.x, ref_gbm_bo_map_info.y, ref_gbm_bo_map_info.width, ref_gbm_bo_map_info.height, ref_gbm_bo_map_info.flags, &ref_gbm_bo_map_info.stride));
        }

        for (int i = 0; i < numThreads; ++i) {
            threads[i].join();
        }
    }

    TEST_F(api_gbm_surface_create, repeat_call_gbm_surface_multiThread) {
       const int numThreads = THREAD_TIMES;
        std::thread threads[numThreads];

        for (int i = 0; i < numThreads; ++i) {
            threads[i] = std::thread(std::bind(gbm_surface_create_and_destroy_loop, gbm_surface, gbm_device, valid_gbm_surface_info.width, valid_gbm_surface_info.height, valid_gbm_surface_info.gbm_format, valid_gbm_surface_info.flags));
        }

        for (int i = 0; i < numThreads; ++i) {
            threads[i].join();
        } 
    }

    TEST_F(api_gbm_surface_create, repeat_call_gbm_surface_with_modifiers_multiThread) {
        const int numThreads = THREAD_TIMES;
        std::thread threads[numThreads];

        for (int i = 0; i < numThreads; ++i) {
            threads[i] = std::thread(std::bind(gbm_surface_create_with_modifiers_and_destroy, gbm_surface, gbm_device, valid_gbm_surface_info.width, valid_gbm_surface_info.height, valid_gbm_surface_info.gbm_format, &valid_gbm_surface_info.modifier, valid_gbm_surface_info.modifier_cnt));
        }

        for (int i = 0; i < numThreads; ++i) {
            threads[i].join();
        } 
    }

    TEST_F(api_gbm_create_device, repeat_call_gbm_device_multiFork) {
        const int numProcess = PROCESS_TIMES;
        for (int i = 0; i < numProcess; ++i) {
            pid_t pid = fork();

            if (pid < 0) {
                test_err(TAG_ERR,"fork() failed...");
                exit(1);
            } else if (pid == 0) {
                gbm_device_creat_and_destroy_loop(drm_class);
                exit(0);
            } 

        }
        for (int i = 0; i < numProcess; ++i) {
            wait(NULL);
        }
    }

    TEST_F(api_gbm_bo_create, repeat_call_gbm_bo_multiFork) {
        const int numProcess = PROCESS_TIMES;
        for (int i = 0; i < numProcess; ++i) {
            pid_t pid = fork();
            if (pid < 0) {
                test_err(TAG_ERR,"fork() failed...");
                exit(1);
            } else if (pid == 0) {
                gbm_bo_create_and_destroy_loop(ret_gbm_bo, gbm_device, valid_gbm_bo_info.width, valid_gbm_bo_info.height, valid_gbm_bo_info.format, valid_gbm_bo_info.flags);
                exit(0);
            }
        }
        for (int i = 0; i < numProcess; ++i) {
            wait(NULL);
        }
    }

    TEST_F(api_gbm_bo_create_with_modifiers, repeat_call_gbm_bo_with_modifiers_multiFork) {
        const int numProcess = PROCESS_TIMES;
        for (int i = 0; i < numProcess; ++i) {
            pid_t pid = fork();
            if (pid < 0) {
                test_err(TAG_ERR,"fork() failed...");
                exit(1);
            } else if (pid == 0) {
                gbm_bo_create_with_modifiers_and_destroy_loop(ret_gbm_bo, gbm_device,valid_gbm_bo_info.width, valid_gbm_bo_info.height, valid_gbm_bo_info.format, &(valid_gbm_bo_info.modifier), valid_gbm_bo_info.count);
                exit(0);
            }
        }
        for (int i = 0; i < numProcess; ++i) {
            wait(NULL);
        }
    }

    TEST_F(api_gbm_bo_import,repeat_call_gbm_bo_import_multiFork) {
        const int numProcess = PROCESS_TIMES;
        for (int i = 0; i < numProcess; ++i) {
            pid_t pid = fork();
            if (pid < 0) {
                test_err(TAG_ERR,"fork() failed...");
                exit(1);
            } else if (pid == 0) {
                gbm_bo_import_and_destroy_loop(ret_gbm_bo,gbm_device, imported_com_buf_info.type, &gbm_com_import_data);
                exit(0);
            }
        }
        for (int i = 0; i < numProcess; ++i) {
            wait(NULL);
        }
    }

    TEST_F(api_gbm_bo_map, repeat_call_gbm_bo_multiFork) {
        const int numProcess = PROCESS_TIMES;
        for (int i = 0; i < numProcess; ++i) {
            pid_t pid = fork();
            if (pid < 0) {
                test_err(TAG_ERR,"fork() failed...");
                exit(1);
            } else if (pid == 0) {
                gbm_bo_map_and_unmap_loop(map_addr, ref_gbm_bo_map_info.bo, ref_gbm_bo_map_info.x, ref_gbm_bo_map_info.y, ref_gbm_bo_map_info.width, ref_gbm_bo_map_info.height, ref_gbm_bo_map_info.flags, &ref_gbm_bo_map_info.stride);
                exit(0);
            }
        }
        for (int i = 0; i < numProcess; ++i) {
            wait(NULL);
        }
    }

    TEST_F(api_gbm_surface_create, repeat_call_gbm_surface_multiFork) {
        const int numProcess = PROCESS_TIMES;
        for (int i = 0; i < numProcess; ++i) {
            pid_t pid = fork();
            if (pid < 0) {
                test_err(TAG_ERR,"fork() failed...");
                exit(1);
            } else if (pid == 0) {
                gbm_surface_create_and_destroy_loop(gbm_surface, gbm_device, valid_gbm_surface_info.width, valid_gbm_surface_info.height, valid_gbm_surface_info.gbm_format, valid_gbm_surface_info.flags);
                exit(0);
            }
        }
        for (int i = 0; i < numProcess; ++i) {
            wait(NULL);
        }
    }

    TEST_F(api_gbm_surface_create, repeat_call_gbm_surface_with_modifiers_multiFork) {
        const int numProcess = PROCESS_TIMES;
        for (int i = 0; i < numProcess; ++i) {
            pid_t pid = fork();
            if (pid < 0) {
                test_err(TAG_ERR,"fork() failed...");
                exit(1);
            } else if (pid == 0) {
                gbm_surface_create_with_modifiers_and_destroy(gbm_surface, gbm_device, valid_gbm_surface_info.width, valid_gbm_surface_info.height, valid_gbm_surface_info.gbm_format, &valid_gbm_surface_info.modifier, valid_gbm_surface_info.modifier_cnt);
                exit(0);
            }
        }

        for (int i = 0; i < numProcess; ++i) {
            wait(NULL);
        }
    }

    TEST_F(api_gbm_create_device, repeat_call_gbm_device_multiFork_kill) {
        const int numProcess = PROCESS_TIMES;
        for (int i = 0; i < numProcess; ++i) {
            pid_t pid = fork();
            if (pid < 0) {
                test_err(TAG_ERR,"fork() failed...");
                exit(1);
            } else if (pid == 0) {
                gbm_device_creat_and_destroy_loop(drm_class);
            } else {
                if (kill(pid, SIGKILL) != 0) {
                    exit(1);
                }

                waitpid(pid, nullptr, 0);

                if (fork() == 0) {
                    gbm_device_creat_and_destroy_loop(drm_class);
                    exit(0);
                }
            }
        }
        for (int i = 0; i < numProcess; ++i) {
            wait(NULL);
        }
    }

    TEST_F(api_gbm_bo_create, repeat_call_gbm_bo_multiFork_kill) {
        const int numProcess = PROCESS_TIMES;
        for (int i = 0; i < numProcess; ++i) {
            pid_t pid = fork();
            if (pid < 0) {
                test_err(TAG_ERR,"fork() failed...");
                exit(1);
            } else if (pid == 0) {
                gbm_bo_create_and_destroy_loop(ret_gbm_bo, gbm_device, valid_gbm_bo_info.width, valid_gbm_bo_info.height, valid_gbm_bo_info.format, valid_gbm_bo_info.flags);
            } else {
                if (kill(pid, SIGKILL) != 0) {
                    exit(1);
                }

                waitpid(pid, nullptr, 0);

                if (fork() == 0) {
                    gbm_bo_create_and_destroy_loop(ret_gbm_bo, gbm_device, valid_gbm_bo_info.width, valid_gbm_bo_info.height, valid_gbm_bo_info.format, valid_gbm_bo_info.flags);
                    exit(0);
                }
            }
        }
        for (int i = 0; i < numProcess; ++i) {
            wait(NULL);
        }
    }

    TEST_F(api_gbm_bo_create_with_modifiers, repeat_call_gbm_bo_with_modifiers_multiFork_kill) {
        const int numProcess = PROCESS_TIMES;
        for (int i = 0; i < numProcess; ++i) {
            pid_t pid = fork();
            if (pid < 0) {
                test_err(TAG_ERR,"fork() failed...");
                exit(1);
            } else if (pid == 0) {
                gbm_bo_create_with_modifiers_and_destroy_loop(ret_gbm_bo, gbm_device,valid_gbm_bo_info.width, valid_gbm_bo_info.height, valid_gbm_bo_info.format, &(valid_gbm_bo_info.modifier), valid_gbm_bo_info.count);
            } else {
                if (kill(pid, SIGKILL) != 0) {
                    exit(1);
                }

                waitpid(pid, nullptr, 0);

                if (fork() == 0) {
                    gbm_bo_create_with_modifiers_and_destroy_loop(ret_gbm_bo, gbm_device,valid_gbm_bo_info.width, valid_gbm_bo_info.height, valid_gbm_bo_info.format, &(valid_gbm_bo_info.modifier), valid_gbm_bo_info.count);
                    exit(0);
                }
            }
        }
        for (int i = 0; i < numProcess; ++i) {
            wait(NULL);
        }
    }

    TEST_F(api_gbm_bo_import, repeat_call_gbm_bo_import_multiFork_kill) {
        const int numProcess = PROCESS_TIMES;
        for (int i = 0; i < numProcess; ++i) {
            pid_t pid = fork();
            if (pid < 0) {
                test_err(TAG_ERR,"fork() failed...");
                exit(1);
            } else if (pid == 0) {
                gbm_bo_import_and_destroy_loop(ret_gbm_bo,gbm_device, imported_com_buf_info.type, &gbm_com_import_data);
            } else {
                if (kill(pid, SIGKILL) != 0) {
                    exit(1);
                }

                waitpid(pid, nullptr, 0);

                if (fork() == 0) {
                    gbm_bo_import_and_destroy_loop(ret_gbm_bo,gbm_device, imported_com_buf_info.type, &gbm_com_import_data);
                    exit(0);
                }
            }
        }
        for (int i = 0; i < numProcess; ++i) {
            wait(NULL);
        }
    }

    TEST_F(api_gbm_bo_map, repeat_call_gbm_bo_multiFork_kill) {
        const int numProcess = PROCESS_TIMES;
        for (int i = 0; i < numProcess; ++i) {
            pid_t pid = fork();
            if (pid < 0) {
                test_err(TAG_ERR,"fork() failed...");
                exit(1);
            } else if (pid == 0) {
                gbm_bo_map_and_unmap_loop(map_addr, ref_gbm_bo_map_info.bo, ref_gbm_bo_map_info.x, ref_gbm_bo_map_info.y, ref_gbm_bo_map_info.width, ref_gbm_bo_map_info.height, ref_gbm_bo_map_info.flags, &ref_gbm_bo_map_info.stride);
            } else {
                if (kill(pid, SIGKILL) != 0) {
                    exit(1);
                }

                waitpid(pid, nullptr, 0);

                if (fork() == 0) {
                    gbm_bo_map_and_unmap_loop(map_addr, ref_gbm_bo_map_info.bo, ref_gbm_bo_map_info.x, ref_gbm_bo_map_info.y, ref_gbm_bo_map_info.width, ref_gbm_bo_map_info.height, ref_gbm_bo_map_info.flags, &ref_gbm_bo_map_info.stride);
                    exit(0);
                }
            }
        }
        for (int i = 0; i < numProcess; ++i) {
            wait(NULL);
        }
    }

    TEST_F(api_gbm_surface_create, repeat_call_gbm_surface_multiFork_kill) {
        const int numProcess = PROCESS_TIMES;
        for (int i = 0; i < numProcess; ++i) {
            pid_t pid = fork();
            if (pid < 0) {
                test_err(TAG_ERR,"fork() failed...");
                exit(1);
            } else if (pid == 0) {
                gbm_surface_create_and_destroy_loop(gbm_surface, gbm_device, valid_gbm_surface_info.width, valid_gbm_surface_info.height, valid_gbm_surface_info.gbm_format, valid_gbm_surface_info.flags);
            } else {
                if (kill(pid, SIGKILL) != 0) {
                    exit(1);
                }

                waitpid(pid, nullptr, 0);

                if (fork() == 0) {
                    gbm_surface_create_and_destroy_loop(gbm_surface, gbm_device, valid_gbm_surface_info.width, valid_gbm_surface_info.height, valid_gbm_surface_info.gbm_format, valid_gbm_surface_info.flags);
                    exit(0);
                }
            }
        }
        for (int i = 0; i < numProcess; ++i) {
            wait(NULL);
        }
    }

    TEST_F(api_gbm_surface_create, repeat_call_gbm_surface_with_modifiers_multiFork_kill) {
        const int numProcess = PROCESS_TIMES;
        for (int i = 0; i < numProcess; ++i) {
            pid_t pid = fork();
            if (pid < 0) {
                test_err(TAG_ERR,"fork() failed...");
                exit(1);
            } else if (pid == 0) {
                gbm_surface_create_with_modifiers_and_destroy(gbm_surface, gbm_device, valid_gbm_surface_info.width, valid_gbm_surface_info.height, valid_gbm_surface_info.gbm_format, &valid_gbm_surface_info.modifier, valid_gbm_surface_info.modifier_cnt);
            } else {
                if (kill(pid, SIGKILL) != 0) {
                    exit(1);
                }

                waitpid(pid, nullptr, 0);

                if (fork() == 0) {
                    gbm_surface_create_with_modifiers_and_destroy(gbm_surface, gbm_device, valid_gbm_surface_info.width, valid_gbm_surface_info.height, valid_gbm_surface_info.gbm_format, &valid_gbm_surface_info.modifier, valid_gbm_surface_info.modifier_cnt);
                    exit(0);
                }
            }
        }
        for (int i = 0; i < numProcess; ++i) {
            wait(NULL);
        }
    }

} // namespace TEST_GBM_API_SPACE
