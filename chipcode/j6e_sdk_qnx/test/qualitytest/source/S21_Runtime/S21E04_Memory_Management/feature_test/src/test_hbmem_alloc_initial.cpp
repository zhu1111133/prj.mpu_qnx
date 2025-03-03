/**
 * @file test_hbmem_alloc_initial.cpp
 * @author kun.xu (kun.xu@horizon.cc)
 * @brief hbmem alloc verify process call
 * @date 2023-11-03
 * @copyright Copyright (c) 2023
 */

#include "hb_mem_mgr.h"
#include "hb_mem_err.h"
#include <pthread.h>
#include <unistd.h>
#include <fcntl.h>
#include <hbmem.h>
#include <sys/syscall.h>
#include "include/common.h"
#include <string.h>

namespace hbmem{
    namespace hbmem_alloc_test{
        class ClassHbmemAllocInitial: public :: testing::Test{
        protected:
            ClassHbmemAllocInitial(){
            }
            ~ClassHbmemAllocInitial(){
            }
        };

        static uint64_t g_size = 1024 * 1024 * 10;
        static int32_t g_width = 1920;
        static int32_t g_height = 1080;
        static uint8_t g_vaddr_date = 22;
        static int64_t g_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
        static int32_t g_format = MEM_PIX_FMT_YUV422P;
        static int32_t g_group_width[HB_MEM_MAXIMUM_GRAPH_BUF] = {1920,1920,1920,1920,1920,1920,1920,1920};
		static int32_t g_group_height[HB_MEM_MAXIMUM_GRAPH_BUF] = {1080,1080,1080,1080,1080,1080,1080,1080};
		static int32_t g_group_format[HB_MEM_MAXIMUM_GRAPH_BUF] = {g_format,g_format,g_format,g_format,g_format,g_format,g_format,g_format};
		static int64_t g_group_flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {g_flags,g_flags,g_flags,g_flags,g_flags,g_flags,g_flags,g_flags};
		static int32_t g_group_stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0,0,0,0,0,0,0,0};
		static int32_t g_group_vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0,0,0,0,0,0,0,0};
        static uint32_t g_bitmap = 255;

        //verify flag with read only
        TEST_F(ClassHbmemAllocInitial,verify_flags_read_only){
            hb_mem_common_buf_t m_com_buf;
            hb_mem_graphic_buf_t m_graph_buf;
            int64_t m_flags = HB_MEM_USAGE_CPU_READ_OFTEN;
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,m_flags,&m_com_buf),0);
                test_info(TAG,"debug with m_com_buf.virt_addr=%d ",m_com_buf.virt_addr[0]);
                memset(m_com_buf.virt_addr,g_vaddr_date,m_com_buf.size);
                EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,m_flags,0,0,&m_graph_buf), 0);
                test_info(TAG,"debug with m_graph_buf.virt_addr[0]=%d ",m_graph_buf.virt_addr[0][0]);
                memset(m_graph_buf.virt_addr[0],g_vaddr_date,m_graph_buf.size[0]);
                EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify flag with write only
        TEST_F(ClassHbmemAllocInitial,verify_flags_write_only){
            hb_mem_common_buf_t m_com_buf;
            hb_mem_graphic_buf_t m_graph_buf;
            int64_t m_flags = HB_MEM_USAGE_CPU_WRITE_OFTEN;
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,m_flags,&m_com_buf),0);
                memset(m_com_buf.virt_addr,g_vaddr_date,m_com_buf.size);
                EXPECT_EQ(m_com_buf.virt_addr[0],g_vaddr_date);
                EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,m_flags,0,0,&m_graph_buf), 0);
                memset(m_graph_buf.virt_addr[0],g_vaddr_date,m_graph_buf.size[0]);
                EXPECT_EQ(m_graph_buf.virt_addr[0][0],g_vaddr_date);
                EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify flag with write and read
        TEST_F(ClassHbmemAllocInitial,verify_flags_write_and_read){
            hb_mem_common_buf_t m_com_buf;
            hb_mem_graphic_buf_t m_graph_buf;
            hb_mem_buffer_type_t m_type;
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
                memset(m_com_buf.virt_addr + 1024,g_vaddr_date,m_com_buf.size - 1024);
                EXPECT_EQ(m_com_buf.virt_addr[1024],g_vaddr_date);
                EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)m_com_buf.virt_addr,&m_type),0);
                EXPECT_EQ(m_type,HB_MEM_BUFFER_TYPE_COMMON);
                EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf), 0);
                for (int32_t m_i = 0; m_i < m_graph_buf.plane_cnt; m_i++){
                    memset(m_graph_buf.virt_addr[m_i] + 1024,g_vaddr_date,m_graph_buf.size[m_i] - 1024);
                    EXPECT_EQ(m_graph_buf.virt_addr[m_i][1024],g_vaddr_date);
                }
                EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)m_graph_buf.virt_addr[0],&m_type),0);
                EXPECT_EQ(m_type,HB_MEM_BUFFER_TYPE_GRAPHIC);
                EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify flag initialized
        TEST_F(ClassHbmemAllocInitial,verify_flags_initialized){
            hb_mem_common_buf_t m_com_buf;
            hb_mem_graphic_buf_t m_graph_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_MAP_INITIALIZED,&m_com_buf),0);
                for (uint64_t m_i = 0; m_i < m_com_buf.size; m_i++){
                    EXPECT_EQ(m_com_buf.virt_addr[m_i],0);
                }
                EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags | HB_MEM_USAGE_MAP_INITIALIZED,0,0,&m_graph_buf), 0);
                for (int32_t m_i = 0; m_i < m_graph_buf.plane_cnt; m_i++){
                    for (uint64_t m_j = 0; m_j < m_graph_buf.size[m_i]; m_j++){
                        EXPECT_EQ(m_graph_buf.virt_addr[m_i][m_j],0);
                    }
                }
                EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify flag uninitialized
        TEST_F(ClassHbmemAllocInitial,verify_flags_uninitialized){
            hb_mem_common_buf_t m_com_buf;
            hb_mem_graphic_buf_t m_graph_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_MAP_UNINITIALIZED,&m_com_buf),0);
                test_info(TAG,"debug with m_com_buf.virt_addr=%d ",m_com_buf.virt_addr[0]);
                EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags | HB_MEM_USAGE_MAP_UNINITIALIZED,0,0,&m_graph_buf), 0);
                for (int32_t m_i = 0; m_i < m_graph_buf.plane_cnt; m_i++){
                    test_info(TAG,"debug with m_graph_buf.virt_addr[%d]=%d ",m_i,m_graph_buf.virt_addr[m_i][0]);
                }
                EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify flag with cache using fd in single process
        TEST_F(ClassHbmemAllocInitial,verify_flags_cache_single_process){
            hb_mem_common_buf_t m_com_buf;
            hb_mem_graphic_buf_t m_graph_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_CACHED,&m_com_buf),0);
                memset(m_com_buf.virt_addr,g_vaddr_date,m_com_buf.size);
                if (g_hbmem_get_way == 0){
                    EXPECT_EQ(hb_mem_flush_buf(m_com_buf.fd,m_com_buf.offset,m_com_buf.size),0);
                    test_info(TAG,"debug with m_com_buf.virt_addr=%d ",m_com_buf.virt_addr[0]);
                    EXPECT_EQ(hb_mem_invalidate_buf(m_com_buf.fd,m_com_buf.offset,m_com_buf.size),0);
                    test_info(TAG,"debug with m_com_buf.virt_addr=%d ",m_com_buf.virt_addr[0]);
                }
                else{
                    EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)m_com_buf.virt_addr,m_com_buf.size),0);
                    test_info(TAG,"debug with m_com_buf.virt_addr=%d ",m_com_buf.virt_addr[0]);
                    EXPECT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)m_com_buf.virt_addr,m_com_buf.size),0);
                    test_info(TAG,"debug with m_com_buf.virt_addr=%d ",m_com_buf.virt_addr[0]);
                }
                EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf), 0);
                if (g_hbmem_get_way == 0){
                    for (int32_t m_i = 0; m_i < m_graph_buf.plane_cnt; m_i++){
                        memset(m_graph_buf.virt_addr[m_i],g_vaddr_date,m_graph_buf.size[m_i]);
                        EXPECT_EQ(hb_mem_flush_buf(m_graph_buf.fd[m_i],m_graph_buf.offset[m_i],m_graph_buf.size[m_i]),0);
                        test_info(TAG,"debug with m_graph_buf.virt_addr[%d]=%d ",m_i,m_graph_buf.virt_addr[m_i][0]);
                        EXPECT_EQ(hb_mem_invalidate_buf(m_graph_buf.fd[m_i],m_graph_buf.offset[m_i],m_graph_buf.size[m_i]),0);
                        test_info(TAG,"debug with m_graph_buf.virt_addr[%d]=%d ",m_i,m_graph_buf.virt_addr[m_i][0]);
                    }
                }
                else{
                    for (int32_t m_i = 0; m_i < m_graph_buf.plane_cnt; m_i++){
                        memset(m_graph_buf.virt_addr[m_i],g_vaddr_date,m_graph_buf.size[m_i]);
                        EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)m_graph_buf.virt_addr[m_i],m_graph_buf.size[m_i]),0);
                        test_info(TAG,"debug with m_graph_buf.virt_addr[%d]=%d ",m_i,m_graph_buf.virt_addr[m_i][0]);
                        EXPECT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)m_graph_buf.virt_addr[m_i],m_graph_buf.size[m_i]),0);
                        test_info(TAG,"debug with m_graph_buf.virt_addr[%d]=%d ",m_i,m_graph_buf.virt_addr[m_i][0]);
                    }
                }
                EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify flag HB_MEM_USAGE_HW_CIM
        TEST_F(ClassHbmemAllocInitial,verify_flags_HB_MEM_USAGE_HW_CIM){
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_CIM ,&m_com_buf),0);
            char *m_tt = (char *)"cimdma";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify flag HB_MEM_USAGE_HW_PYRAMID
        TEST_F(ClassHbmemAllocInitial,verify_flags_HB_MEM_USAGE_HW_PYRAMID){
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_PYRAMID ,&m_com_buf),0);
            char *m_tt = (char *)"pymdata";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify flag HB_MEM_USAGE_HW_GDC
        TEST_F(ClassHbmemAllocInitial,verify_flags_HB_MEM_USAGE_HW_GDC){
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_GDC ,&m_com_buf),0);
            char *m_tt = (char *)"gdcfb";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify flag HB_MEM_USAGE_HW_STITCH
        TEST_F(ClassHbmemAllocInitial,verify_flags_HB_MEM_USAGE_HW_STITCH){
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_STITCH,&m_com_buf),0);
            char *m_tt = (char *)"stitch";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify flag HB_MEM_USAGE_HW_OPTICAL_FLOW
        TEST_F(ClassHbmemAllocInitial,verify_flags_HB_MEM_USAGE_HW_OPTICAL_FLOW){
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_OPTICAL_FLOW,&m_com_buf),0);
            char *m_tt = (char *)"lkof";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify flag HB_MEM_USAGE_HW_BPU
        TEST_F(ClassHbmemAllocInitial,verify_flags_HB_MEM_USAGE_HW_BPU){
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_BPU,&m_com_buf),0);
            char *m_tt = (char *)"bpu";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify flag HB_MEM_USAGE_HW_ISP
        TEST_F(ClassHbmemAllocInitial,verify_flags_HB_MEM_USAGE_HW_ISP){
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_ISP,&m_com_buf),0);
            char *m_tt = (char *)"ispyuv";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify flag HB_MEM_USAGE_HW_DISPLAY
        TEST_F(ClassHbmemAllocInitial,verify_flags_HB_MEM_USAGE_HW_DISPLAY){
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_DISPLAY,&m_com_buf),0);
            char *m_tt = (char *)"idu";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify flag HB_MEM_USAGE_HW_VIDEO_CODEC
        TEST_F(ClassHbmemAllocInitial,verify_flags_HB_MEM_USAGE_HW_VIDEO_CODEC){
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_VIDEO_CODEC,&m_com_buf),0);
            char *m_tt = (char *)"vpu";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify flag HB_MEM_USAGE_HW_JPEG_CODEC
        TEST_F(ClassHbmemAllocInitial,verify_flags_HB_MEM_USAGE_HW_JPEG_CODEC){
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_JPEG_CODEC,&m_com_buf),0);
            char *m_tt = (char *)"jpu";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify flag HB_MEM_USAGE_HW_VDSP
        TEST_F(ClassHbmemAllocInitial,verify_flags_HB_MEM_USAGE_HW_VDSP){
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_VDSP,&m_com_buf),0);
            char *m_tt = (char *)"vdsp";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify flag HB_MEM_USAGE_HW_GDC_OUT
        TEST_F(ClassHbmemAllocInitial,verify_flags_HB_MEM_USAGE_HW_GDC_OUT){
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_GDC_OUT,&m_com_buf),0);
            char *m_tt = (char *)"gdc";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify flag HB_MEM_USAGE_MEM_POOL
        TEST_F(ClassHbmemAllocInitial,verify_flags_HB_MEM_USAGE_MEM_POOL){
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_MEM_POOL,&m_com_buf),0);
            char *m_tt = (char *)"other";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify flag HB_MEM_USAGE_MEM_SHARE_POOL
        TEST_F(ClassHbmemAllocInitial,verify_flags_HB_MEM_USAGE_MEM_SHARE_POOL){
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_MEM_SHARE_POOL,&m_com_buf),0);
            char *m_tt = (char *)"other";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify flag with heap
        TEST_F(ClassHbmemAllocInitial,verify_flags_heap){
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD,&m_com_buf),0);
            EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_RESERVERD),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify L2SRAM
        TEST_F(ClassHbmemAllocInitial,verify_L2SRAM_1){
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_SRAM,&m_com_buf),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify L2SRAM
        TEST_F(ClassHbmemAllocInitial,verify_L2SRAM_2){
            uint64_t m_size = 1024 * 1024 * 25;
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(m_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_SRAM | HB_MEM_USAGE_HW_YNR,&m_com_buf),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify L2SRAM
        TEST_F(ClassHbmemAllocInitial,verify_L2SRAM_3){
            hb_mem_common_buf_t m_com_buf_1;
            hb_mem_common_buf_t m_com_buf_2;
            hb_mem_common_buf_t m_com_buf_3;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_SRAM,&m_com_buf_1),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_SRAM,&m_com_buf_2),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_1.fd),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size * 2,g_flags | HB_MEM_USAGE_PRIV_HEAP_SRAM,&m_com_buf_3),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_2.fd),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_3.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify L2SRAM
        TEST_F(ClassHbmemAllocInitial,verify_L2SRAM_4){
            uint64_t m_size = 1024 * 1024 * 24;
            hb_mem_common_buf_t m_com_buf_1;
            hb_mem_common_buf_t m_com_buf_2;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(m_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_SRAM,&m_com_buf_1),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_SRAM,&m_com_buf_2),HB_MEM_ERR_INSUFFICIENT_MEM);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_1.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify graph buf all format
        TEST_F(ClassHbmemAllocInitial,verify_graph_format){
            hb_mem_graphic_buf_t m_graph_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_RGB565,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,1);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_RGB24,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,1);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_BGR24,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,1);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_ARGB,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,1);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_RGBA,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,1);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_ABGR,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,1);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_BGRA,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,1);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_YUV420P,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,3);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_NV12,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,2);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_NV21,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,2);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_YUV422P,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,3);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_NV16,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,2);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_NV61,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,2);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_YVYU422,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,1);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_UYVY422,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,1);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_VYUY422,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,1);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_YUV444,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,1);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_NV24,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,2);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_NV42,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,2);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_YUV440P,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,3);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_YUV400,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,1);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_RAW8,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,1);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_RAW10,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,1);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_RAW12,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,1);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_RAW14,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,1);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_RAW16,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,1);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_RAW20,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,1);
            EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_RAW24,g_flags,0,0,&m_graph_buf), 0);
            EXPECT_EQ(m_graph_buf.plane_cnt,1);
            EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //com buf verifying multiple requests to release small memory using fd
        TEST_F(ClassHbmemAllocInitial,verify_many_alloc_small_mem_free_fd){
            uint64_t m_size = 1024 * 4;
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            if (g_hbmem_get_way == 0){
                for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                    EXPECT_EQ(hb_mem_alloc_com_buf(m_size,g_flags,&m_com_buf),0);
                    EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
                }
            }
            else{
                for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                    EXPECT_EQ(hb_mem_alloc_com_buf(m_size,g_flags,&m_com_buf),0);
                    EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf.virt_addr),0);
                }
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //com buf verifying multiple requests to release large memory using fd
        TEST_F(ClassHbmemAllocInitial,verify_many_alloc_large_mem_free_fd){
            uint64_t m_size = 1024 * 1024 * 100;
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            if (g_hbmem_get_way == 0){
                for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                    EXPECT_EQ(hb_mem_alloc_com_buf(m_size,g_flags,&m_com_buf),0);
                    EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
                }
            }
            else{
                for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                    EXPECT_EQ(hb_mem_alloc_com_buf(m_size,g_flags,&m_com_buf),0);
                    EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf.virt_addr),0);
                }
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //graph buf verifying multiple requests to yuv memory using fd
        TEST_F(ClassHbmemAllocInitial,verify_yuv_alloc_mem_free_fd){
            hb_mem_graphic_buf_t m_graph_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            if (g_hbmem_get_way == 0){
                for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                    EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_YUV420P,g_flags,0,0,&m_graph_buf), 0);
                    EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
                }
            }
            else{
                for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                    EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_YUV420P,g_flags,0,0,&m_graph_buf), 0);
                    EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_graph_buf.virt_addr[0]),0);
                }
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //graph buf verifying multiple requests to rgb memory using fd
        TEST_F(ClassHbmemAllocInitial,verify_rgb_alloc_mem_free_fd){
            hb_mem_graphic_buf_t m_graph_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            if (g_hbmem_get_way == 0){
                for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                    EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_RGBA,g_flags,0,0,&m_graph_buf), 0);
                    EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
                }
            }
            else{
                for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                    EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_RGBA,g_flags,0,0,&m_graph_buf), 0);
                    EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_graph_buf.virt_addr[0]),0);
                }
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //graph buf verifying multiple requests to raw memory using fd
        TEST_F(ClassHbmemAllocInitial,verify_raw_alloc_mem_free_fd){
            hb_mem_graphic_buf_t m_graph_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            if (g_hbmem_get_way == 0){
                for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                    EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_RAW24,g_flags,0,0,&m_graph_buf), 0);
                    EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
                }
            }
            else{
                for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                    EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_RAW24,g_flags,0,0,&m_graph_buf), 0);
                    EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_graph_buf.virt_addr[0]),0);
                }
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

		//thread: get buf info with fd and vaddr
        static void *do_get_buf_info_thread(void *m_buf){
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                hb_mem_common_buf_t *m_local_com_buf = (hb_mem_common_buf_t *)m_buf;
                hb_mem_common_buf_t m_local_get_com_buf;
                if (g_hbmem_get_way == 0){
                    EXPECT_EQ(hb_mem_get_com_buf(m_local_com_buf->fd,&m_local_get_com_buf),0);
                }
                else {
                    EXPECT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)m_local_com_buf->virt_addr,&m_local_get_com_buf),0);
                }
                compare_get_common_buf(m_local_com_buf,&m_local_get_com_buf);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                hb_mem_graphic_buf_t *m_local_graph_buf = (hb_mem_graphic_buf_t *)m_buf;
                hb_mem_graphic_buf_t m_local_get_graph_buf;
                for(int32_t m_j = 0;m_j < m_local_graph_buf->plane_cnt;m_j++){
                    if (g_hbmem_get_way == 0){
                        EXPECT_EQ(hb_mem_get_graph_buf(m_local_graph_buf->fd[m_j],&m_local_get_graph_buf),0);
                    }
                    else {
                        EXPECT_EQ(hb_mem_get_graph_buf_with_vaddr((uint64_t)m_local_graph_buf->virt_addr[m_j],&m_local_get_graph_buf),0);
                    }
                    compare_get_graphic_buf(m_local_graph_buf,&m_local_get_graph_buf,m_local_graph_buf->plane_cnt);
                }
            }
            return NULL;
        }

        //verifying the use of fd multithreading to get buf information
        TEST_F(ClassHbmemAllocInitial,verify_multithreading_get_info){
            hb_mem_common_buf_t m_com_buf[g_hbmem_num];
            hb_mem_graphic_buf_t m_graph_buf[g_hbmem_num];
            pthread_t m_getInfo[g_hbmem_num];
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                for(int32_t m_i = 0;m_i < g_hbmem_num;m_i++){
                    EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf[m_i]),0);
                    pthread_create(&m_getInfo[m_i], NULL, do_get_buf_info_thread, (void *)&m_com_buf[m_i]);
                }
                for(int32_t m_i = 0;m_i < g_hbmem_num;m_i++){
                    pthread_join(m_getInfo[m_i],NULL);
                }
                for(int32_t m_i = 0;m_i < g_hbmem_num;m_i++){
                    EXPECT_EQ(hb_mem_free_buf(m_com_buf[m_i].fd),0);
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                for(int32_t m_i = 0;m_i < g_hbmem_num;m_i++){
                    EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf[m_i]), 0);
                    pthread_create(&m_getInfo[m_i], NULL, do_get_buf_info_thread,(void *)&m_graph_buf[m_i]);
                }
                for(int32_t m_i = 0;m_i < g_hbmem_num;m_i++){
                    pthread_join(m_getInfo[m_i],NULL);
                }
                for(int32_t m_i = 0;m_i < g_hbmem_num;m_i++){
                    EXPECT_EQ(hb_mem_free_buf(m_graph_buf[m_i].fd[1]),0);
                }
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

		//thread: Obtain the starting virtual address and buffer size information corresponding to the input virtual address
        static void *do_get_buf_size_and_start_virt_addr_thread_with_vaddr(void *m_buf){
            uint64_t m_start;
            uint64_t m_size;
            int64_t m_flags;
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                hb_mem_common_buf_t *m_local_com_buf = (hb_mem_common_buf_t *)m_buf;
                EXPECT_EQ(hb_mem_get_buf_info((uint64_t)m_local_com_buf->virt_addr,&m_start,&m_size,&m_flags),0);
                EXPECT_EQ((uint64_t)m_local_com_buf->virt_addr,m_start);
                EXPECT_EQ(m_local_com_buf->size,m_size);
                EXPECT_EQ(m_local_com_buf->flags,m_flags);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                hb_mem_graphic_buf_t *m_local_graph_buf = (hb_mem_graphic_buf_t *)m_buf;
                for(int32_t m_j = 0;m_j < m_local_graph_buf->plane_cnt;m_j++){
                    EXPECT_EQ(hb_mem_get_buf_info((uint64_t)m_local_graph_buf->virt_addr[m_j],&m_start,&m_size,&m_flags),0);
                    EXPECT_EQ((uint64_t)m_local_graph_buf->virt_addr[m_j],m_start);
                    EXPECT_EQ(m_local_graph_buf->size[m_j],m_size);
                    EXPECT_EQ(m_local_graph_buf->flags,m_flags);
                }
            }
            return NULL;
        }

        //verifying the use of vaddr multithreading to get buf information
        TEST_F(ClassHbmemAllocInitial,verify_get_buf_size_and_start_virt_addr_with_vaddr_thread){
            hb_mem_common_buf_t m_com_buf[g_hbmem_num];
            hb_mem_graphic_buf_t m_graph_buf[g_hbmem_num];
            pthread_t m_getInfo[g_hbmem_num];
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                for(int32_t m_i = 0;m_i < g_hbmem_num;m_i++){
                    EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf[m_i]),0);
                    pthread_create(&m_getInfo[m_i], NULL, do_get_buf_size_and_start_virt_addr_thread_with_vaddr, (void *)&m_com_buf[m_i]);
                }
                for(int32_t m_i = 0;m_i < g_hbmem_num;m_i++){
                    pthread_join(m_getInfo[m_i],NULL);
                }
                for(int32_t m_i = 0;m_i < g_hbmem_num;m_i++){
                    EXPECT_EQ(hb_mem_free_buf(m_com_buf[m_i].fd),0);
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                for(int32_t m_i = 0;m_i < g_hbmem_num;m_i++){
                    EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf[m_i]), 0);
                    pthread_create(&m_getInfo[m_i], NULL, do_get_buf_size_and_start_virt_addr_thread_with_vaddr, (void *)&m_graph_buf[m_i]);
                }
                for(int32_t m_i = 0;m_i < g_hbmem_num;m_i++){
                    pthread_join(m_getInfo[m_i],NULL);
                }
                for(int32_t m_i = 0;m_i < g_hbmem_num;m_i++){
                    EXPECT_EQ(hb_mem_free_buf(m_graph_buf[m_i].fd[1]),0);
                }
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

		//thread: Multi threaded allocation mem
        static void *do_alloc_mem(void *arg){
            hb_mem_common_buf_t m_com_buf;
            hb_mem_graphic_buf_t m_graph_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            for(int32_t m_i = 0;m_i < g_hbmem_num;m_i++){
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
                    EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                    EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf), 0);
                    EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[2]),0);
                }
            }
            EXPECT_EQ(hb_mem_module_close(),0);
            test_info(TAG,"debug with do_alloc_mem_thread ended");
            return NULL;
        }

        //Multi threaded allocation mem
        TEST_F(ClassHbmemAllocInitial,multi_threaded_alloc_mem){
            pthread_t m_pthread_alloc_mem[P_OR_T_NUM];
            for(int32_t m_i = 0;m_i < P_OR_T_NUM;m_i++){
                pthread_create(&m_pthread_alloc_mem[m_i], NULL, do_alloc_mem, NULL);
            }
            for(int32_t m_i = 0;m_i < P_OR_T_NUM;m_i++){
                pthread_join(m_pthread_alloc_mem[m_i],NULL);
            }
        }

        //Multi process get buf info with fd
        TEST_F(ClassHbmemAllocInitial,multi_process_get_buf_info){
            hb_mem_common_buf_t m_com_buf;
            hb_mem_common_buf_t m_get_com_buf;
            hb_mem_graphic_buf_t m_graph_buf;
            hb_mem_graphic_buf_t m_get_graph_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
                if (g_hbmem_get_way == 0){
                    EXPECT_EQ(hb_mem_get_com_buf(m_com_buf.fd,&m_get_com_buf),0);
                }
                else {
                    EXPECT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)m_com_buf.virt_addr,&m_get_com_buf),0);
                }
                compare_get_common_buf(&m_com_buf,&m_get_com_buf);
                EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf), 0);
                for(int32_t m_j = 0;m_j < m_graph_buf.plane_cnt;m_j++){
                    if (g_hbmem_get_way == 0){
                        EXPECT_EQ(hb_mem_get_graph_buf(m_graph_buf.fd[m_j],&m_get_graph_buf),0);
                    }
                    else {
                        EXPECT_EQ(hb_mem_get_graph_buf_with_vaddr((uint64_t)m_graph_buf.virt_addr[m_j],&m_get_graph_buf),0);
                    }
                }
                compare_get_graphic_buf(&m_graph_buf,&m_get_graph_buf,m_graph_buf.plane_cnt);
                EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[2]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verifying the use of vaddr multithreading to get buf information
        TEST_F(ClassHbmemAllocInitial,verify_get_buf_size_and_start_virt_addr_with_vaddr_process){
            hb_mem_common_buf_t m_com_buf;
            hb_mem_graphic_buf_t m_graph_buf;
            uint64_t m_start,m_size;
            int64_t m_flags;
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
                EXPECT_EQ(hb_mem_get_buf_info((uint64_t)m_com_buf.virt_addr,&m_start,&m_size,&m_flags),0);
                EXPECT_EQ((uint64_t)m_com_buf.virt_addr,m_start);
                EXPECT_EQ(m_com_buf.size,m_size);
                EXPECT_EQ(m_com_buf.flags,m_flags);
                EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf), 0);
                for(int32_t m_j = 0;m_j < m_graph_buf.plane_cnt;m_j++){
                    EXPECT_EQ(hb_mem_get_buf_info((uint64_t)m_graph_buf.virt_addr[m_j],&m_start,&m_size,&m_flags),0);
                    EXPECT_EQ((uint64_t)m_graph_buf.virt_addr[m_j],m_start);
                    EXPECT_EQ(m_graph_buf.size[m_j],m_size);
                    EXPECT_EQ(m_graph_buf.flags,m_flags);
                }
                EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //Multi threaded allocation mem
        TEST_F(ClassHbmemAllocInitial,multi_process_alloc_mem){
            uint64_t m_size = 1024 * 1024 * 20;
            hb_mem_common_buf_t m_com_buf[g_hbmem_num];
            hb_mem_graphic_buf_t m_graph_buf[g_hbmem_num];
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                for(int32_t m_i = 0;m_i < g_hbmem_num;m_i++){
                    EXPECT_EQ(hb_mem_module_open(),0);
                    EXPECT_EQ(hb_mem_alloc_com_buf(m_size,g_flags,&m_com_buf[m_i]),0);
                    EXPECT_EQ(hb_mem_free_buf(m_com_buf[m_i].fd),0);
                    EXPECT_EQ(hb_mem_module_close(),0);
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                for(int32_t m_i = 0;m_i < g_hbmem_num;m_i++){
                    EXPECT_EQ(hb_mem_module_open(),0);
                    EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,MEM_PIX_FMT_YUV420P ,g_flags,0,0,&m_graph_buf[m_i]), 0);
                    EXPECT_EQ(hb_mem_free_buf(m_graph_buf[m_i].fd[1]),0);
                    EXPECT_EQ(hb_mem_module_close(),0);
                }
            }
        }

		//thread: Multi threaded allocation mem using different heap
        static void *do_alloc_mem_and_heap(void *arg){
            hb_mem_common_buf_t m_com_buf;
            int32_t m_local_date = *(int32_t *)arg;
            EXPECT_EQ(hb_mem_module_open(),0);
            if (g_hbmem_num < 10){
                switch (m_local_date){
                    case 0:
                        EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_DMA,&m_com_buf),0);
                        EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_DMA),0);
                        break;
                    case 1:
                        EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD,&m_com_buf),0);
                        EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_RESERVERD),0);
                        break;
                    case 2:
                        EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVED,&m_com_buf),0);
                        EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_RESERVED),0);
                        break;
                    case 3:
                        EXPECT_EQ(hb_mem_alloc_com_buf(1024 * 1024,g_flags | HB_MEM_USAGE_PRIV_HEAP_SRAM,&m_com_buf),0);
                        EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_SRAM),0);
                        break;
                    case 4:
                        EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD,&m_com_buf),0);
                        EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD),0);
                        break;
                    case 5:
                        EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED,&m_com_buf),0);
                        EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_2_RESERVED),0);
                        break;
                    default:
                        EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED,&m_com_buf),0);
                        EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_2_RESERVED),0);
                        break;
                }
            }
            else{
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED,&m_com_buf),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_2_RESERVED),0);
            }
            memset(m_com_buf.virt_addr,g_vaddr_date,m_com_buf.size);
            EXPECT_EQ(m_com_buf.virt_addr[0],g_vaddr_date);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
            return NULL;
        }

        //Multi threaded allocation mem with heap
        TEST_F(ClassHbmemAllocInitial,multi_threaded_alloc_mem_with_heap){
            pthread_t m_pthread_alloc_mem[g_hbmem_num];
            int32_t m_date[g_hbmem_num];
            for(int32_t m_i = 0;m_i < g_hbmem_num;m_i++){
                m_date[m_i] = m_i;
                pthread_create(&m_pthread_alloc_mem[m_i], NULL, do_alloc_mem_and_heap, (void *)&m_date[m_i]);
            }
            for(int32_t m_i = 0;m_i < g_hbmem_num;m_i++){
                pthread_join(m_pthread_alloc_mem[m_i],NULL);
            }
        }

        //Multi process allocation mem with heap
        TEST_F(ClassHbmemAllocInitial,multi_process_alloc_mem_with_heap){
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            if (g_hbmem_num < 10){
                switch (g_hbmem_pid){
                    case 0:
                        EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_DMA,&m_com_buf),0);
                        EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_DMA),0);
                        break;
                    case 1:
                        EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD,&m_com_buf),0);
                        EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_RESERVERD),0);
                        break;
                    case 2:
                        EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVED,&m_com_buf),0);
                        EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_RESERVED),0);
                        break;
                    case 3:
                        EXPECT_EQ(hb_mem_alloc_com_buf(1024 * 1024,g_flags | HB_MEM_USAGE_PRIV_HEAP_SRAM,&m_com_buf),0);
                        EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_SRAM),0);
                        break;
                    case 4:
                        EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD,&m_com_buf),0);
                        EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD),0);
                        break;
                    case 5:
                        EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED,&m_com_buf),0);
                        EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_2_RESERVED),0);
                        break;
                    default:
                        EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED,&m_com_buf),0);
                        EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_2_RESERVED),0);
                        break;
                }
            }
            else{
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED,&m_com_buf),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_2_RESERVED),0);
            }
            memset(m_com_buf.virt_addr,g_vaddr_date,m_com_buf.size);
            EXPECT_EQ(m_com_buf.virt_addr[0],g_vaddr_date);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify_alloc_large_mem_abnormal_exit
        TEST_F(ClassHbmemAllocInitial,verify_alloc_large_mem_abnormal_exit){
            uint64_t m_size = 1024 * 1024 * 1000;
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(m_size,g_flags,&m_com_buf),0);
            sleep(3);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

		//thread: alloc whole process
        static void *do_alloc_whole_process(void *arg){
            uint32_t m_major, m_minor, m_patch;
            uint64_t m_phys_addr,m_start,m_size;
            int64_t m_flags;
            int32_t m_valid;
            hb_mem_common_buf_t m_com_buf;
            hb_mem_common_buf_t m_get_com_buf;
            hb_mem_graphic_buf_t m_graph_buf;
            hb_mem_graphic_buf_t m_get_graph_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_get_version(&m_major,&m_minor,&m_patch),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
                EXPECT_EQ(hb_mem_get_com_buf(m_com_buf.fd,&m_get_com_buf),0);
                compare_get_common_buf(&m_com_buf,&m_get_com_buf);
                memset(m_com_buf.virt_addr,g_vaddr_date,m_com_buf.size);
                EXPECT_EQ(hb_mem_flush_buf(m_com_buf.fd,m_com_buf.offset,m_com_buf.size),0);
                test_info(TAG,"debug with m_com_buf.virt_addr=%d ",m_com_buf.virt_addr[0]);
                EXPECT_EQ(hb_mem_invalidate_buf(m_com_buf.fd,m_com_buf.offset,m_com_buf.size),0);
                test_info(TAG,"debug with m_com_buf.virt_addr=%d ",m_com_buf.virt_addr[0]);
                EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)m_com_buf.virt_addr,m_com_buf.size,&m_valid),0);
                EXPECT_EQ(m_valid,1);
                EXPECT_EQ(hb_mem_get_phys_addr((uint64_t)m_com_buf.virt_addr,&m_phys_addr),0);
                EXPECT_EQ(hb_mem_get_buf_info((uint64_t)m_com_buf.virt_addr,&m_start,&m_size,&m_flags),0);
                EXPECT_EQ((uint64_t)m_com_buf.virt_addr,m_start);
                EXPECT_EQ(m_com_buf.size,m_size);
                EXPECT_EQ(m_com_buf.flags,m_flags);
                EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf), 0);
                for (int32_t m_i = 0; m_i < m_graph_buf.plane_cnt; m_i++){
                    EXPECT_EQ(hb_mem_get_graph_buf(m_graph_buf.fd[m_i],&m_get_graph_buf),0);
                    compare_get_graphic_buf(&m_graph_buf,&m_get_graph_buf,m_graph_buf.plane_cnt);
                    memset(m_graph_buf.virt_addr[m_i],g_vaddr_date,m_graph_buf.size[m_i]);
                    EXPECT_EQ(hb_mem_flush_buf(m_graph_buf.fd[m_i],m_graph_buf.offset[m_i],m_graph_buf.size[m_i]),0);
                    test_info(TAG,"debug with m_graph_buf.virt_addr[%d]=%d ",m_i,m_graph_buf.virt_addr[m_i][0]);
                    EXPECT_EQ(hb_mem_invalidate_buf(m_graph_buf.fd[m_i],m_graph_buf.offset[m_i],m_graph_buf.size[m_i]),0);
                    test_info(TAG,"debug with m_graph_buf.virt_addr[%d]=%d ",m_i,m_graph_buf.virt_addr[m_i][0]);
                    EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)m_graph_buf.virt_addr[m_i],m_graph_buf.size[m_i],&m_valid),0);
                    EXPECT_EQ(m_valid,1);
                    EXPECT_EQ(hb_mem_get_phys_addr((uint64_t)m_graph_buf.virt_addr[m_i],&m_phys_addr),0);
                    EXPECT_EQ(hb_mem_get_buf_info((uint64_t)m_graph_buf.virt_addr[m_i],&m_start,&m_size,&m_flags),0);
                    EXPECT_EQ((uint64_t)m_graph_buf.virt_addr[m_i],m_start);
                    EXPECT_EQ(m_graph_buf.size[m_i],m_size);
                    EXPECT_EQ(m_graph_buf.flags,m_flags);
                }
                EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[1]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
            return NULL;
        }
        //whole process
        TEST_F(ClassHbmemAllocInitial,alloc_whole_process){
            pthread_t m_whole_process;
            pthread_create(&m_whole_process, NULL, do_alloc_whole_process, NULL);
            pthread_join(m_whole_process,NULL);
        }

        //compatibility
        TEST_F(ClassHbmemAllocInitial,verify_compatibility_interfaces){
            uint32_t major, minor, patch;
                uint32_t size = 1024 * 8, i, out_size, size2; // 8k
                uint64_t flags = BACKEND_ION_CMA;
                const char * lable = NULL;
                hbmem_addr_t dst_vaddr, src_vaddr, start, vaddr, vaddr2;
                uint64_t paddr = 0;
                uint8_t *tmp_vaddr;
                uint8_t *tmp_dst_vaddr;
                uint8_t value = 55;
                int32_t share_id = 1;
                hb_mem_common_buf_t com_buf = {0, };
                flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
                EXPECT_EQ(hb_mem_module_open(),0);
                EXPECT_EQ(hbmem_version(&major, &minor, &patch),0);
                vaddr = hbmem_alloc(size, flags, lable);
                EXPECT_EQ(hbmem_info(vaddr, &start, &out_size),0);
                paddr = hbmem_phyaddr(vaddr);
                hbmem_virtaddr(vaddr);
                EXPECT_GT(hbmem_is_cacheable(vaddr),0);
                EXPECT_EQ(hb_mem_get_com_buf_with_vaddr(vaddr, &com_buf),0);
                paddr = com_buf.phys_addr;
                size2 = com_buf.size;
                share_id = com_buf.share_id;
                vaddr2 = hbmem_mmap_with_share_id(paddr, size2, flags, share_id);
                share_id = 0;
                EXPECT_EQ(hbmem_get_share_id(vaddr2, &share_id),0);
                hbmem_munmap(vaddr2);
                vaddr2 = hbmem_mmap(paddr, size, flags);
                hbmem_munmap(vaddr2);
                hbmem_free(vaddr);
                dst_vaddr = hbmem_alloc(size, flags, lable);
                src_vaddr = hbmem_alloc(size, flags, lable);
                tmp_vaddr = (uint8_t *)src_vaddr;
                for (i = 0; i < size; i++) {
                    tmp_vaddr[i] = value;
                }
                hbmem_cache_clean(src_vaddr, size);
                EXPECT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr, size),0);
                tmp_dst_vaddr = (uint8_t *)dst_vaddr;
                for (i = 0; i < size; i++) {
                    EXPECT_EQ(tmp_vaddr[i],tmp_dst_vaddr[i]);
                }
                hbmem_cache_invalid(dst_vaddr, size);
                hbmem_free(src_vaddr);
                hbmem_free(dst_vaddr);
                EXPECT_EQ(hb_mem_module_close(),0);
        }

        //multi_process_circulate_alloc_free
        TEST_F(ClassHbmemAllocInitial,multi_process_circulate_alloc_free){
            uint64_t m_size = 1024 * 1024 * 100;
            struct timeval m_tv1;
            struct timeval m_tv2;
            gettimeofday(&m_tv1, NULL);
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
                while(1){
                    EXPECT_EQ(hb_mem_alloc_com_buf(m_size,g_flags,&m_com_buf),0);
                    memset(m_com_buf.virt_addr,g_vaddr_date,m_com_buf.size);
                    EXPECT_EQ(m_com_buf.virt_addr[0],g_vaddr_date);
                    EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
                    usleep(10);
                    gettimeofday(&m_tv2, NULL);
                    if ((m_tv2.tv_sec - m_tv1.tv_sec) > 20){
                        break;
                    }
                }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        // J6PE
        //while all heap write_and_read
        TEST_F(ClassHbmemAllocInitial,while_all_heap_write_and_read){
            uint64_t m_size = 1024 * 1024 * 4;
            struct timeval m_tv1;
            struct timeval m_tv2;
            gettimeofday(&m_tv1, NULL);
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            hb_mem_common_buf_t m_com_buf_2;
            hb_mem_common_buf_t m_com_buf_3;
            hb_mem_common_buf_t m_com_buf_4;
            hb_mem_common_buf_t m_com_buf_5;
            hb_mem_common_buf_t m_com_buf_6;
            EXPECT_EQ(hb_mem_module_open(),0);
                while(1){
                    EXPECT_EQ(hb_mem_alloc_com_buf(m_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_DMA,&m_com_buf_0),0);
                    EXPECT_EQ(hb_mem_alloc_com_buf(m_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD,&m_com_buf_1),0);
                    EXPECT_EQ(hb_mem_alloc_com_buf(m_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVED,&m_com_buf_2),0);
                    EXPECT_EQ(hb_mem_alloc_com_buf(m_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_SRAM,&m_com_buf_3),0);
                    EXPECT_EQ(hb_mem_alloc_com_buf(m_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD,&m_com_buf_4),0);
                    EXPECT_EQ(hb_mem_alloc_com_buf(m_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED,&m_com_buf_5),0);
                    EXPECT_EQ(hb_mem_alloc_com_buf(m_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT,&m_com_buf_6),0);
                    memset(m_com_buf_0.virt_addr,g_vaddr_date,m_com_buf_0.size);
                    memset(m_com_buf_1.virt_addr,g_vaddr_date,m_com_buf_1.size);
                    memset(m_com_buf_2.virt_addr,g_vaddr_date,m_com_buf_2.size);
                    memset(m_com_buf_3.virt_addr,g_vaddr_date,m_com_buf_3.size);
                    memset(m_com_buf_4.virt_addr,g_vaddr_date,m_com_buf_4.size);
                    memset(m_com_buf_5.virt_addr,g_vaddr_date,m_com_buf_5.size);
                    memset(m_com_buf_6.virt_addr,g_vaddr_date,m_com_buf_6.size);
                    EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
                    EXPECT_EQ(hb_mem_free_buf(m_com_buf_1.fd),0);
                    EXPECT_EQ(hb_mem_free_buf(m_com_buf_2.fd),0);
                    EXPECT_EQ(hb_mem_free_buf(m_com_buf_3.fd),0);
                    EXPECT_EQ(hb_mem_free_buf(m_com_buf_4.fd),0);
                    EXPECT_EQ(hb_mem_free_buf(m_com_buf_5.fd),0);
                    EXPECT_EQ(hb_mem_free_buf(m_com_buf_6.fd),0);
                    usleep(10);
                    gettimeofday(&m_tv2, NULL);
                    if ((m_tv2.tv_sec - m_tv1.tv_sec) > 20){
                        break;
                    }
                }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //get_buf_type_single_process
        TEST_F(ClassHbmemAllocInitial,get_buf_type_single_process){
            hb_mem_common_buf_t m_com_buf;
            hb_mem_graphic_buf_t m_graph_buf;
            hb_mem_graphic_buf_group_t m_graph_group;
            hb_mem_share_pool_t m_share_pool;
            hb_mem_buffer_type_t m_type;
            hb_mem_common_buf_t m_get_com_buf;
            hb_mem_graphic_buf_t m_get_graph_buf;
            hb_mem_graphic_buf_group_t m_get_graph_group;
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
                EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)m_com_buf.virt_addr,&m_type,&m_get_com_buf,&m_get_graph_buf,&m_get_graph_group),0);
                EXPECT_EQ(m_type,HB_MEM_BUFFER_TYPE_COMMON);
                EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf), 0);
                for (int32_t m_i = 0; m_i < m_graph_buf.plane_cnt; m_i++){
                    EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)m_graph_buf.virt_addr[m_i],&m_type,&m_get_com_buf,&m_get_graph_buf,&m_get_graph_group),0);
                    EXPECT_EQ(m_type,HB_MEM_BUFFER_TYPE_GRAPHIC);
                }
                EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &m_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_share_pool.fd,&m_com_buf),0);
                EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)m_com_buf.virt_addr,&m_type,&m_get_com_buf,&m_get_graph_buf,&m_get_graph_group),0);
                EXPECT_EQ(m_type,HB_MEM_BUFFER_TYPE_COMMON);
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(m_share_pool.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
                for (int m_i = 0; m_i < HB_MEM_MAXIMUM_GRAPH_BUF; m_i++) {
                    if (m_graph_group.bit_map & (1U << m_i)) {
                        for (int32_t m_j = 0; m_j < m_graph_group.graph_group[m_i].plane_cnt; m_j++){
                            EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)(m_graph_group.graph_group[m_i].virt_addr[m_j]),&m_type,&m_get_com_buf,&m_get_graph_buf,&m_get_graph_group),0);
                            EXPECT_EQ(m_type,HB_MEM_BUFFER_TYPE_GRAPHIC_GROUP);
                        }
                    }
                }
                EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //get_buf_type_thread
        static void *get_buf_type_thread(void *arg){
            hb_mem_buffer_type_t m_type;
            hb_mem_common_buf_t m_get_com_buf;
            hb_mem_graphic_buf_t m_get_graph_buf;
            hb_mem_graphic_buf_group_t m_get_graph_group;
            if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
                hb_mem_common_buf_t *m_local_com_buf = (hb_mem_common_buf_t *)arg;
                EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)m_local_com_buf->virt_addr,&m_type,&m_get_com_buf,&m_get_graph_buf,&m_get_graph_group),0);
                EXPECT_EQ(m_type,HB_MEM_BUFFER_TYPE_COMMON);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                hb_mem_graphic_buf_t *m_local_graph_buf = (hb_mem_graphic_buf_t *)arg;
                for (int32_t m_i = 0; m_i < m_local_graph_buf->plane_cnt; m_i++){
                    EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)(m_local_graph_buf->virt_addr[m_i]),&m_type,&m_get_com_buf,&m_get_graph_buf,&m_get_graph_group),0);
                    EXPECT_EQ(m_type,HB_MEM_BUFFER_TYPE_GRAPHIC);
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
                hb_mem_graphic_buf_group_t *m_local_graph_group = (hb_mem_graphic_buf_group_t *)arg;
                for (int m_i = 0; m_i < HB_MEM_MAXIMUM_GRAPH_BUF; m_i++) {
                    if (m_local_graph_group->bit_map & (1U << m_i)) {
                        for (int32_t m_j = 0; m_j < m_local_graph_group->graph_group[m_i].plane_cnt; m_j++){
                            EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)(m_local_graph_group->graph_group[m_i].virt_addr[m_j]),&m_type,&m_get_com_buf,&m_get_graph_buf,&m_get_graph_group),0);
                            EXPECT_EQ(m_type,HB_MEM_BUFFER_TYPE_GRAPHIC_GROUP);
                        }
                    }
                }
            }
            return NULL;
        }

        //get_buf_type_multi_thread
        TEST_F(ClassHbmemAllocInitial,get_buf_type_multi_thread){
            hb_mem_common_buf_t m_com_buf;
            hb_mem_graphic_buf_t m_graph_buf;
            hb_mem_graphic_buf_group_t m_graph_group;
            hb_mem_share_pool_t m_share_pool;
            pthread_t m_pth[g_hbmem_num];
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
                for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                    pthread_create(&m_pth[m_i], NULL, get_buf_type_thread, (void *)&m_com_buf);
                }
                for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                    pthread_join(m_pth[m_i],NULL);
                }
                EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf), 0);
                for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                    pthread_create(&m_pth[m_i], NULL, get_buf_type_thread, (void *)&m_graph_buf);
                }
                for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                    pthread_join(m_pth[m_i],NULL);
                }
                EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &m_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_share_pool.fd,&m_com_buf),0);
                for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                    pthread_create(&m_pth[m_i], NULL, get_buf_type_thread, (void *)&m_com_buf);
                }
                for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                    pthread_join(m_pth[m_i],NULL);
                }
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(m_share_pool.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
                for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                    pthread_create(&m_pth[m_i], NULL, get_buf_type_thread, (void *)&m_graph_group);
                }
                for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                    pthread_join(m_pth[m_i],NULL);
                }
                EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //buf_type_convert_single_process
        TEST_F(ClassHbmemAllocInitial,buf_type_convert_single_process){
            hb_mem_common_buf_t m_com_buf;
            hb_mem_graphic_buf_t m_graph_buf;
            hb_mem_share_pool_t m_share_pool;
            hb_mem_buffer_type_t m_type;
            hb_mem_common_buf_t m_get_com_buf;
            hb_mem_graphic_buf_t m_get_graph_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
                for (uint64_t m_i = 0; m_i < m_com_buf.size; m_i++){
                    m_com_buf.virt_addr[m_i] = g_vaddr_date;
                }
                EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)m_com_buf.virt_addr,&m_type,&m_get_com_buf,&m_get_graph_buf),0);
                EXPECT_EQ(m_type,HB_MEM_BUFFER_TYPE_COMMON);
                EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)m_get_graph_buf.virt_addr[0],&m_type),0);
                EXPECT_EQ(m_type,HB_MEM_BUFFER_TYPE_COMMON);
                for (uint64_t m_i = 0; m_i < *m_get_graph_buf.size; m_i++){
                    EXPECT_EQ(m_get_graph_buf.virt_addr[0][m_i],g_vaddr_date);
                }
                EXPECT_EQ(hb_mem_free_buf(m_get_graph_buf.fd[0]),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF,0,0,&m_graph_buf), 0);
                for (int32_t m_i = 0; m_i < m_graph_buf.plane_cnt; m_i++){
                    for (uint64_t m_j = 0; m_j < m_graph_buf.size[m_i]; m_j++){
                        m_graph_buf.virt_addr[m_i][m_j] = g_vaddr_date;
                    }
                }
                for (int32_t m_i = 0; m_i < m_graph_buf.plane_cnt; m_i++){
                    EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)m_graph_buf.virt_addr[m_i],&m_type,&m_get_com_buf,&m_get_graph_buf),0);
                    EXPECT_EQ(m_type,HB_MEM_BUFFER_TYPE_GRAPHIC);
                    EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)m_get_com_buf.virt_addr,&m_type),0);
                    EXPECT_EQ(m_type,HB_MEM_BUFFER_TYPE_GRAPHIC);
                    for (uint64_t m_i = 0; m_i < m_get_com_buf.size; m_i++){
                        EXPECT_EQ(m_get_com_buf.virt_addr[m_i],g_vaddr_date);
                    }
                }
                EXPECT_EQ(hb_mem_free_buf(m_get_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &m_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_share_pool.fd,&m_com_buf),0);
                for (uint64_t m_i = 0; m_i < m_com_buf.size; m_i++){
                    m_com_buf.virt_addr[m_i] = g_vaddr_date;
                }
                EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)m_com_buf.virt_addr,&m_type,&m_get_com_buf,&m_get_graph_buf),0);
                EXPECT_EQ(m_type,HB_MEM_BUFFER_TYPE_COMMON);
                EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)m_get_graph_buf.virt_addr[0],&m_type),0);
                EXPECT_EQ(m_type,HB_MEM_BUFFER_TYPE_COMMON);
                for (uint64_t m_i = 0; m_i < *m_get_graph_buf.size; m_i++){
                    EXPECT_EQ(m_get_graph_buf.virt_addr[0][m_i],g_vaddr_date);
                }
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(m_share_pool.fd),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //buf_type_convert_thread
        static void *buf_type_convert_thread(void *arg){
            hb_mem_buffer_type_t m_type;
            hb_mem_common_buf_t m_get_com_buf;
            hb_mem_graphic_buf_t m_get_graph_buf;
            if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
                hb_mem_common_buf_t *m_local_com_buf = (hb_mem_common_buf_t *)arg;
                EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)m_local_com_buf->virt_addr,&m_type,&m_get_com_buf,&m_get_graph_buf),0);
                EXPECT_EQ(m_type,HB_MEM_BUFFER_TYPE_COMMON);
                EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)m_get_graph_buf.virt_addr[0],&m_type),0);
                EXPECT_EQ(m_type,HB_MEM_BUFFER_TYPE_COMMON);
                for (uint64_t m_i = 0; m_i < *m_get_graph_buf.size; m_i++){
                    EXPECT_EQ(m_get_graph_buf.virt_addr[0][m_i],g_vaddr_date);
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                hb_mem_graphic_buf_t *m_local_graph_buf = (hb_mem_graphic_buf_t *)arg;
                for (int32_t m_i = 0; m_i < m_local_graph_buf->plane_cnt; m_i++){
                    EXPECT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)m_local_graph_buf->virt_addr[m_i],&m_type,&m_get_com_buf,&m_get_graph_buf),0);
                    EXPECT_EQ(m_type,HB_MEM_BUFFER_TYPE_GRAPHIC);
                    EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)m_get_com_buf.virt_addr,&m_type),0);
                    EXPECT_EQ(m_type,HB_MEM_BUFFER_TYPE_GRAPHIC);
                    for (uint64_t m_i = 0; m_i < m_get_com_buf.size; m_i++){
                        m_get_com_buf.virt_addr[m_i] = g_vaddr_date;
                    }
                }
            }
            return NULL;
        }

        //buf_type_convert_multi_thread
        TEST_F(ClassHbmemAllocInitial,buf_type_convert_multi_thread){
            hb_mem_common_buf_t m_com_buf;
            hb_mem_graphic_buf_t m_graph_buf;
            hb_mem_share_pool_t m_share_pool;
            pthread_t m_pth[g_hbmem_num];
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
                for (uint64_t m_i = 0; m_i < m_com_buf.size; m_i++){
                    m_com_buf.virt_addr[m_i] = g_vaddr_date;
                }
                for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                    pthread_create(&m_pth[m_i], NULL, buf_type_convert_thread, (void *)&m_com_buf);
                }
                for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                    pthread_join(m_pth[m_i],NULL);
                }
                EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF,0,0,&m_graph_buf), 0);
                for (int32_t m_i = 0; m_i < m_graph_buf.plane_cnt; m_i++){
                    for (uint64_t m_j = 0; m_j < m_graph_buf.size[m_i]; m_j++){
                        m_graph_buf.virt_addr[m_i][m_j] = g_vaddr_date;
                    }
                }
                for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                    pthread_create(&m_pth[m_i], NULL, buf_type_convert_thread, (void *)&m_graph_buf);
                }
                for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                    pthread_join(m_pth[m_i],NULL);
                }
                EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &m_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_share_pool.fd,&m_com_buf),0);
                for (uint64_t m_i = 0; m_i < m_com_buf.size; m_i++){
                    m_com_buf.virt_addr[m_i] = g_vaddr_date;
                }
                for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                    pthread_create(&m_pth[m_i], NULL, buf_type_convert_thread, (void *)&m_com_buf);
                }
                for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                    pthread_join(m_pth[m_i],NULL);
                }
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(m_share_pool.fd),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify_graph_buf_group_format
        TEST_F(ClassHbmemAllocInitial,verify_graph_buf_group_format){
            hb_mem_graphic_buf_group_t m_graph_group;
            EXPECT_EQ(hb_mem_module_open(),0);
            g_format = MEM_PIX_FMT_RGB565;
            graphic_buf_group_format_change(g_format,g_group_format,1);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, 1),0);
            verify_graphic_buf_group_cnt(&m_graph_group,1);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            g_format = MEM_PIX_FMT_RGB24;
            graphic_buf_group_format_change(g_format,g_group_format,3);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, 3),0);
            verify_graphic_buf_group_cnt(&m_graph_group,1);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            g_format = MEM_PIX_FMT_BGR24;
            graphic_buf_group_format_change(g_format,g_group_format,7);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, 7),0);
            verify_graphic_buf_group_cnt(&m_graph_group,1);
            EXPECT_EQ( write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            g_format = MEM_PIX_FMT_RGBA;
            graphic_buf_group_format_change(g_format,g_group_format,15);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, 15),0);
            verify_graphic_buf_group_cnt(&m_graph_group,1);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            g_format = MEM_PIX_FMT_ABGR;
            graphic_buf_group_format_change(g_format,g_group_format,31);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, 31),0);
            verify_graphic_buf_group_cnt(&m_graph_group,1);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            g_format = MEM_PIX_FMT_BGRA;
            graphic_buf_group_format_change(g_format,g_group_format,63);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, 63),0);
            verify_graphic_buf_group_cnt(&m_graph_group,1);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            g_format = MEM_PIX_FMT_YUV420P;
            graphic_buf_group_format_change(g_format,g_group_format,127);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, 127),0);
            verify_graphic_buf_group_cnt(&m_graph_group,3);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            g_format = MEM_PIX_FMT_NV12;
            graphic_buf_group_format_change(g_format,g_group_format,255);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, 255),0);
            verify_graphic_buf_group_cnt(&m_graph_group,2);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            g_format = MEM_PIX_FMT_NV21;
            graphic_buf_group_format_change(g_format,g_group_format,127);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, 127),0);
            verify_graphic_buf_group_cnt(&m_graph_group,2);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            g_format = MEM_PIX_FMT_YUV422P;
            graphic_buf_group_format_change(g_format,g_group_format,63);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, 63),0);
            verify_graphic_buf_group_cnt(&m_graph_group,3);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            g_format = MEM_PIX_FMT_NV16;
            graphic_buf_group_format_change(g_format,g_group_format,31);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, 31),0);
            verify_graphic_buf_group_cnt(&m_graph_group,2);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            g_format = MEM_PIX_FMT_NV61;
            graphic_buf_group_format_change(g_format,g_group_format,15);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, 15),0);
            verify_graphic_buf_group_cnt(&m_graph_group,2);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            g_format = MEM_PIX_FMT_YVYU422;
            graphic_buf_group_format_change(g_format,g_group_format,7);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, 7),0);
            verify_graphic_buf_group_cnt(&m_graph_group,1);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            g_format = MEM_PIX_FMT_UYVY422;
            graphic_buf_group_format_change(g_format,g_group_format,3);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, 3),0);
            verify_graphic_buf_group_cnt(&m_graph_group,1);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            g_format = MEM_PIX_FMT_VYUY422;
            graphic_buf_group_format_change(g_format,g_group_format,7);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, 7),0);
            verify_graphic_buf_group_cnt(&m_graph_group,1);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            g_format = MEM_PIX_FMT_YUV444;
            graphic_buf_group_format_change(g_format,g_group_format,15);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, 15),0);
            verify_graphic_buf_group_cnt(&m_graph_group,1);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            g_format = MEM_PIX_FMT_NV24;
            graphic_buf_group_format_change(g_format,g_group_format,31);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, 31),0);
            verify_graphic_buf_group_cnt(&m_graph_group,2);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            g_format = MEM_PIX_FMT_NV42;
            graphic_buf_group_format_change(g_format,g_group_format,63);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, 63),0);
            verify_graphic_buf_group_cnt(&m_graph_group,2);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            g_format = MEM_PIX_FMT_YUV440P;
            graphic_buf_group_format_change(g_format,g_group_format,127);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, 127),0);
            verify_graphic_buf_group_cnt(&m_graph_group,3);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            g_format = MEM_PIX_FMT_YUV400;
            graphic_buf_group_format_change(g_format,g_group_format,255);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, 255),0);
            verify_graphic_buf_group_cnt(&m_graph_group,1);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            g_format = MEM_PIX_FMT_RAW8;
            graphic_buf_group_format_change(g_format,g_group_format,127);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, 127),0);
            verify_graphic_buf_group_cnt(&m_graph_group,1);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            g_format = MEM_PIX_FMT_RAW10;
            graphic_buf_group_format_change(g_format,g_group_format,63);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, 63),0);
            verify_graphic_buf_group_cnt(&m_graph_group,1);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            g_format = MEM_PIX_FMT_RAW12;
            graphic_buf_group_format_change(g_format,g_group_format,31);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, 31),0);
            verify_graphic_buf_group_cnt(&m_graph_group,1);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            g_format = MEM_PIX_FMT_RAW14;
            graphic_buf_group_format_change(g_format,g_group_format,15);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, 15),0);
            verify_graphic_buf_group_cnt(&m_graph_group,1);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            g_format = MEM_PIX_FMT_RAW16;
            graphic_buf_group_format_change(g_format,g_group_format,7);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, 7),0);
            verify_graphic_buf_group_cnt(&m_graph_group,1);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            g_format = MEM_PIX_FMT_RAW20;
            graphic_buf_group_format_change(g_format,g_group_format,3);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, 3),0);
            verify_graphic_buf_group_cnt(&m_graph_group,1);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            g_format = MEM_PIX_FMT_RAW24;
            graphic_buf_group_format_change(g_format,g_group_format,255);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, 255),0);
            verify_graphic_buf_group_cnt(&m_graph_group,1);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify_graph_buf_group_format_all_the_same
        TEST_F(ClassHbmemAllocInitial,verify_graph_buf_group_format_different){
            hb_mem_graphic_buf_group_t m_graph_group;
            EXPECT_EQ(hb_mem_module_open(),0);
            g_group_format[0] = MEM_PIX_FMT_RAW24;
            g_group_format[1] = MEM_PIX_FMT_RAW16;
            g_group_format[2] = MEM_PIX_FMT_RAW8;
            g_group_format[3] = MEM_PIX_FMT_YUV440P;
            g_group_format[4] = MEM_PIX_FMT_YVYU422;
            g_group_format[5] = MEM_PIX_FMT_NV16;
            g_group_format[6] = MEM_PIX_FMT_YUV420P;
            g_group_format[7] = MEM_PIX_FMT_RGB565;
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride, &m_graph_group, g_bitmap),0);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify_graph_buf_group_format_all_the_same
        TEST_F(ClassHbmemAllocInitial,verify_graph_buf_group_format_all_the_same){
            hb_mem_graphic_buf_group_t m_graph_group;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify_graph_buf_group_flag_readonly
        TEST_F(ClassHbmemAllocInitial,verify_graph_buf_group_flag_readonly){
            hb_mem_graphic_buf_group_t m_graph_group;
            g_flags = HB_MEM_USAGE_CPU_READ_OFTEN;
            EXPECT_EQ(hb_mem_module_open(),0);
            graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
            test_info(TAG,"debug with m_graph_group.graph_group[0]].virt_addr[0]=%d ",m_graph_group.graph_group[0].virt_addr[0][0]);
            memset(m_graph_group.graph_group[0].virt_addr[0],g_vaddr_date,m_graph_group.graph_group[0].size[0]);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify_graph_buf_group_flag_writeonly
        TEST_F(ClassHbmemAllocInitial,verify_graph_buf_group_flag_writeonly){
            hb_mem_graphic_buf_group_t m_graph_group;
            g_flags = HB_MEM_USAGE_CPU_WRITE_OFTEN;
            EXPECT_EQ(hb_mem_module_open(),0);
            graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
            memset(m_graph_group.graph_group[0].virt_addr[0],g_vaddr_date,m_graph_group.graph_group[0].size[0]);
            test_info(TAG,"debug with m_graph_group.graph_group[0].virt_addr[0]=%d ",m_graph_group.graph_group[0].virt_addr[0][0]);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify_graph_buf_group_flag_write_and_read
        TEST_F(ClassHbmemAllocInitial,verify_graph_buf_group_flag_write_and_read){
            hb_mem_graphic_buf_group_t m_graph_group;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify_graph_buf_group_flag_initalized
        TEST_F(ClassHbmemAllocInitial,verify_graph_buf_group_flag_initalized){
            hb_mem_graphic_buf_group_t m_graph_group;
            g_flags = g_flags | HB_MEM_USAGE_MAP_INITIALIZED;
            EXPECT_EQ(hb_mem_module_open(),0);
            graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
            for (int m_i = 0; m_i < HB_MEM_MAXIMUM_GRAPH_BUF; m_i++) {
                if (m_graph_group.bit_map & (1U << m_i)) {
                    for (int32_t m_j = 0; m_j < m_graph_group.graph_group[m_i].plane_cnt; m_j++){
                        for (uint64_t m_z = 0; m_z < m_graph_group.graph_group[m_i].size[m_j]; m_z++){
                            EXPECT_EQ(m_graph_group.graph_group[m_i].virt_addr[m_j][m_z],0);
                        }
                    }
                }
            }
            g_flags = g_flags | HB_MEM_USAGE_MAP_UNINITIALIZED;
            graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify_graph_buf_group_flag_cache
        TEST_F(ClassHbmemAllocInitial,verify_graph_buf_group_flag_cache){
            hb_mem_graphic_buf_group_t m_graph_group;
            g_flags = g_flags | HB_MEM_USAGE_CACHED;
            EXPECT_EQ(hb_mem_module_open(),0);
            graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
            for (int m_i = 0; m_i < HB_MEM_MAXIMUM_GRAPH_BUF; m_i++) {
                if (m_graph_group.bit_map & (1U << m_i)) {
                    for (int32_t m_j = 0; m_j < m_graph_group.graph_group[m_i].plane_cnt; m_j++){
                        EXPECT_EQ(hb_mem_invalidate_buf(m_graph_group.graph_group[m_i].fd[m_j],m_graph_group.graph_group[m_i].offset[m_j],m_graph_group.graph_group[m_i].size[m_j]),0);
                        for (int32_t m_j = 0; m_j < m_graph_group.graph_group[m_i].plane_cnt; m_j++){
                            for (uint64_t m_z = 0; m_z < m_graph_group.graph_group[m_i].size[m_j]; m_z++){
                                m_graph_group.graph_group[m_i].virt_addr[m_j][m_z] = g_vaddr_date;
                            }
                        }
                        EXPECT_EQ(hb_mem_flush_buf(m_graph_group.graph_group[m_i].fd[m_j],m_graph_group.graph_group[m_i].offset[m_j],m_graph_group.graph_group[m_i].size[m_j]),0);
                        for (int32_t m_j = 0; m_j < m_graph_group.graph_group[m_i].plane_cnt; m_j++){
                            for (uint64_t m_z = 0; m_z < m_graph_group.graph_group[m_i].size[m_j]; m_z++){
                                EXPECT_EQ(m_graph_group.graph_group[m_i].virt_addr[m_j][m_z],g_vaddr_date);
                            }
                        }
                    }
                }
            }
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify_graph_buf_group_flag_HB_MEM_USAGE_HW_CIM
        TEST_F(ClassHbmemAllocInitial,verify_graph_buf_group_flag_HB_MEM_USAGE_HW_CIM){
            hb_mem_graphic_buf_group_t m_graph_group;
            g_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_CIM;
            EXPECT_EQ(hb_mem_module_open(),0);
            graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            char *m_tt = (char *)"cimdma";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify_graph_buf_group_flag_HB_MEM_USAGE_HW_PYRAMID
        TEST_F(ClassHbmemAllocInitial,verify_graph_buf_group_flag_HB_MEM_USAGE_HW_PYRAMID){
            hb_mem_graphic_buf_group_t m_graph_group;
            g_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_PYRAMID;
            EXPECT_EQ(hb_mem_module_open(),0);
            graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            char *m_tt = (char *)"pymdata";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify_graph_buf_group_flag_HB_MEM_USAGE_HW_GDC
        TEST_F(ClassHbmemAllocInitial,verify_graph_buf_group_flag_HB_MEM_USAGE_HW_GDC){
            hb_mem_graphic_buf_group_t m_graph_group;
            g_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_GDC;
            EXPECT_EQ(hb_mem_module_open(),0);
            graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            char *m_tt = (char *)"gdcfb";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify_graph_buf_group_flag_HB_MEM_USAGE_HW_STITCH
        TEST_F(ClassHbmemAllocInitial,verify_graph_buf_group_flag_HB_MEM_USAGE_HW_STITCH){
            hb_mem_graphic_buf_group_t m_graph_group;
            g_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_STITCH;
            EXPECT_EQ(hb_mem_module_open(),0);
            graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            char *m_tt = (char *)"stitch";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[4].fd[2]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify_graph_buf_group_flag_HB_MEM_USAGE_HW_OPTICAL_FLOW
        TEST_F(ClassHbmemAllocInitial,verify_graph_buf_group_flag_HB_MEM_USAGE_HW_OPTICAL_FLOW){
            hb_mem_graphic_buf_group_t m_graph_group;
            g_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_OPTICAL_FLOW;
            EXPECT_EQ(hb_mem_module_open(),0);
            graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            char *m_tt = (char *)"lkof";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[7].fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify_graph_buf_group_flag_HB_MEM_USAGE_HW_BPU
        TEST_F(ClassHbmemAllocInitial,verify_graph_buf_group_flag_HB_MEM_USAGE_HW_BPU){
            hb_mem_graphic_buf_group_t m_graph_group;
            g_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_BPU;
            EXPECT_EQ(hb_mem_module_open(),0);
            graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            char *m_tt = (char *)"bpu";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[7].fd[2]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify_graph_buf_group_flag_HB_MEM_USAGE_HW_ISP
        TEST_F(ClassHbmemAllocInitial,verify_graph_buf_group_flag_HB_MEM_USAGE_HW_ISP){
            hb_mem_graphic_buf_group_t m_graph_group;
            g_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_ISP;
            EXPECT_EQ(hb_mem_module_open(),0);
            graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            char *m_tt = (char *)"ispyuv";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[6].fd[1]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify_graph_buf_group_flag_HB_MEM_USAGE_HW_DISPLAY
        TEST_F(ClassHbmemAllocInitial,verify_graph_buf_group_flag_HB_MEM_USAGE_HW_DISPLAY){
            hb_mem_graphic_buf_group_t m_graph_group;
            g_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_DISPLAY;
            EXPECT_EQ(hb_mem_module_open(),0);
            graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            char *m_tt = (char *)"idu";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[5].fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify_graph_buf_group_flag_HB_MEM_USAGE_HW_VIDEO_CODEC
        TEST_F(ClassHbmemAllocInitial,verify_graph_buf_group_flag_HB_MEM_USAGE_HW_VIDEO_CODEC){
            hb_mem_graphic_buf_group_t m_graph_group;
            g_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_VIDEO_CODEC;
            EXPECT_EQ(hb_mem_module_open(),0);
            graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            char *m_tt = (char *)"vpu";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[2]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify_graph_buf_group_flag_HB_MEM_USAGE_HW_JPEG_CODEC
        TEST_F(ClassHbmemAllocInitial,verify_graph_buf_group_flag_HB_MEM_USAGE_HW_JPEG_CODEC){
            hb_mem_graphic_buf_group_t m_graph_group;
            g_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_JPEG_CODEC;
            EXPECT_EQ(hb_mem_module_open(),0);
            graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            char *m_tt = (char *)"jpu";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[4].fd[1]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify_graph_buf_group_flag_HB_MEM_USAGE_HW_VDSP
        TEST_F(ClassHbmemAllocInitial,verify_graph_buf_group_flag_HB_MEM_USAGE_HW_VDSP){
            hb_mem_graphic_buf_group_t m_graph_group;
            g_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_VDSP;
            EXPECT_EQ(hb_mem_module_open(),0);
            graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            char *m_tt = (char *)"vdsp";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[3].fd[1]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify_graph_buf_group_flag_HB_MEM_USAGE_HW_GDC_OUT
        TEST_F(ClassHbmemAllocInitial,verify_graph_buf_group_flag_HB_MEM_USAGE_HW_GDC_OUT){
            hb_mem_graphic_buf_group_t m_graph_group;
            g_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_GDC_OUT;
            EXPECT_EQ(hb_mem_module_open(),0);
            graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            char *m_tt = (char *)"gdc";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[2].fd[1]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify_graph_buf_group_flag_HB_MEM_USAGE_HW_IPC
        TEST_F(ClassHbmemAllocInitial,verify_graph_buf_group_flag_HB_MEM_USAGE_HW_IPC){
            hb_mem_graphic_buf_group_t m_graph_group;
            g_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_IPC;
            EXPECT_EQ(hb_mem_module_open(),0);
            graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            char *m_tt = (char *)"ipc";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[2].fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify_graph_buf_group_flag_HB_MEM_USAGE_HW_PCIE
        TEST_F(ClassHbmemAllocInitial,verify_graph_buf_group_flag_HB_MEM_USAGE_HW_PCIE){
            hb_mem_graphic_buf_group_t m_graph_group;
            g_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_PCIE;
            EXPECT_EQ(hb_mem_module_open(),0);
            graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            char *m_tt = (char *)"pcie";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[1].fd[2]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify_graph_buf_group_flag_HB_MEM_USAGE_HW_YNR
        TEST_F(ClassHbmemAllocInitial,verify_graph_buf_group_flag_HB_MEM_USAGE_HW_YNR){
            hb_mem_graphic_buf_group_t m_graph_group;
            g_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_YNR;
            EXPECT_EQ(hb_mem_module_open(),0);
            graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            char *m_tt = (char *)"ynr";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[1]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify_graph_buf_group_multi_process_RAW
        TEST_F(ClassHbmemAllocInitial,verify_graph_buf_group_multi_process_RAW){
            hb_mem_graphic_buf_group_t m_graph_group;
            g_format = MEM_PIX_FMT_RAW24;
            EXPECT_EQ(hb_mem_module_open(),0);
            graphic_buf_group_format_change(g_format,g_group_format,g_bitmap);
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
                EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
                EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify_graph_buf_group_multi_process_YUV
        TEST_F(ClassHbmemAllocInitial,verify_graph_buf_group_multi_process_YUV){
            hb_mem_graphic_buf_group_t m_graph_group;
            g_format = MEM_PIX_FMT_YUV444P;
            EXPECT_EQ(hb_mem_module_open(),0);
            graphic_buf_group_format_change(g_format,g_group_format,g_bitmap);
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
                EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
                EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //graph_buf_group_alloc_thread_format
        static void *graph_buf_group_alloc_thread_format(void *arg){
            hb_mem_graphic_buf_group_t m_graph_group;
            g_format = MEM_PIX_FMT_YUV444P;
            graphic_buf_group_format_change(g_format,g_group_format,g_bitmap);
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
                EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
                EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            }
            return NULL;
        }

        //graph_buf_group_alloc_thread_format
        TEST_F(ClassHbmemAllocInitial,graph_buf_group_alloc_thread_format){
            pthread_t m_pth[g_hbmem_num];
            EXPECT_EQ(hb_mem_module_open(),0);
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                pthread_create(&m_pth[m_i], NULL, graph_buf_group_alloc_thread_format, NULL);
            }
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                pthread_join(m_pth[m_i],NULL);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //graph_buf_group_alloc_thread_different_heap
        static void *graph_buf_group_alloc_thread_different_heap(void *arg){
            int32_t m_date = *(int32_t *)arg;
            hb_mem_graphic_buf_group_t m_graph_group;
            int64_t m_flags = 0;
            int64_t m_group_flags[8] = {0,};
            int32_t m_format = MEM_PIX_FMT_YUV400;
            int32_t m_group_format[8] = {0,};
            if (m_date == 0){
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_DMA;
                graphic_buf_group_flags_change(m_flags,m_group_flags,g_bitmap);
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,m_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_DMA),0);
            }
            else if (m_date == 1){
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD;
                graphic_buf_group_flags_change(m_flags,m_group_flags,g_bitmap);
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,m_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_RESERVERD),0);
            }
            else if (m_date == 2){
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVED;
                graphic_buf_group_flags_change(m_flags,m_group_flags,g_bitmap);
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,m_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_RESERVED),0);
            }
            else if (m_date == 3){
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_SRAM;
                graphic_buf_group_flags_change(m_flags,m_group_flags,1);
                graphic_buf_group_format_change(m_format,m_group_format,1);
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,m_group_format,m_group_flags,g_group_stride,g_group_vstride,&m_graph_group,1),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_SRAM),0);
            }
            else if (m_date == 4){
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD;
                graphic_buf_group_flags_change(m_flags,m_group_flags,g_bitmap);
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,m_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD),0);
            }
            else{
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
                graphic_buf_group_flags_change(m_flags,m_group_flags,g_bitmap);
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,m_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_2_RESERVED),0);
            }
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            return NULL;
        }

        //buf_type_convert_multi_thread
        TEST_F(ClassHbmemAllocInitial,graph_buf_group_alloc_thread_different_heap){
            pthread_t m_pth[P_OR_T_NUM];
            int32_t m_date[P_OR_T_NUM];
            EXPECT_EQ(hb_mem_module_open(),0);
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                m_date[m_i] = m_i;
                pthread_create(&m_pth[m_i], NULL, graph_buf_group_alloc_thread_different_heap, (void *)&m_date[m_i]);
            }
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                pthread_join(m_pth[m_i],NULL);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //graph_buf_group_alloc_thread_all_the_same_heap
        static void *graph_buf_group_alloc_thread_all_the_same_heap(void *arg){
            hb_mem_graphic_buf_group_t m_graph_group;
            g_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_DMA;
            graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
            EXPECT_EQ(write_read_graphic_buf_group(&m_graph_group),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            return NULL;
        }

        //buf_type_convert_multi_thread
        TEST_F(ClassHbmemAllocInitial,graph_buf_group_multi_thread_all_the_same_heap){
            pthread_t m_pth[g_hbmem_num];
            EXPECT_EQ(hb_mem_module_open(),0);
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                pthread_create(&m_pth[m_i], NULL, graph_buf_group_alloc_thread_all_the_same_heap, NULL);
            }
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                pthread_join(m_pth[m_i],NULL);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //graph_buf_group_get_group
        static void *graph_buf_group_multi_thread_get_group(void *arg){
            hb_mem_graphic_buf_group_t m_graph_group;
            hb_mem_graphic_buf_group_t m_get_graph_group;
            g_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_DMA;
            graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
            if (g_hbmem_get_way == 0){
                for (int m_i = 0; m_i < HB_MEM_MAXIMUM_GRAPH_BUF; m_i++) {
                    if (m_graph_group.bit_map & (1U << m_i)) {
                        for (int32_t m_j = 0; m_j < m_graph_group.graph_group[m_i].plane_cnt; m_j++){
                            EXPECT_EQ(hb_mem_get_graph_buf_group(m_graph_group.graph_group[m_i].fd[m_j],&m_get_graph_group),0);
                            compare_get_graphic_group(&m_graph_group,&m_get_graph_group);
                        }
                    }
                }
            }
            else {
                for (int m_i = 0; m_i < HB_MEM_MAXIMUM_GRAPH_BUF; m_i++) {
                    if (m_graph_group.bit_map & (1U << m_i)) {
                        for (int32_t m_j = 0; m_j < m_graph_group.graph_group[m_i].plane_cnt; m_j++){
                            EXPECT_EQ(hb_mem_get_graph_buf_group_with_vaddr((uint64_t)m_graph_group.graph_group[m_i].virt_addr[m_j],&m_get_graph_group),0);
                            compare_get_graphic_group(&m_graph_group,&m_get_graph_group);
                        }
                    }
                }
            }
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            return NULL;
        }

        //graph_buf_group_multi_thread_get_group
        TEST_F(ClassHbmemAllocInitial,graph_buf_group_multi_thread_get_group){
            pthread_t m_pth[g_hbmem_num];
            EXPECT_EQ(hb_mem_module_open(),0);
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                pthread_create(&m_pth[m_i], NULL, graph_buf_group_multi_thread_get_group, NULL);
            }
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                pthread_join(m_pth[m_i],NULL);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //multi_process_alloc_graph_buf_group_different_flag
        TEST_F(ClassHbmemAllocInitial,multi_process_alloc_graph_buf_group_different_flag){
            hb_mem_graphic_buf_group_t m_graph_group;
            EXPECT_EQ(hb_mem_module_open(),0);
            if (g_hbmem_pid == 0){
                g_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_DMA;
                graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_DMA),0);
            }
            else if (g_hbmem_pid == 1){
                g_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD;
                graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_RESERVERD),0);
            }
            else if (g_hbmem_pid == 2){
                g_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVED;
                graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_RESERVED),0);
            }
            else if (g_hbmem_pid == 3){
                g_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_SRAM;
                graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);;
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_SRAM),0);
            }
            else if (g_hbmem_pid == 4){
                g_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD;
                graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD),0);
            }
            else {
                g_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
                graphic_buf_group_flags_change(g_flags,g_group_flags,g_bitmap);
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_2_RESERVED),0);
            }
            int32_t m_result = write_read_graphic_buf_group(&m_graph_group);
            EXPECT_EQ(m_result,0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //multi_process_graph_buf_group_get
        TEST_F(ClassHbmemAllocInitial,multi_process_graph_buf_group_get){
            hb_mem_graphic_buf_group_t m_graph_group;
            hb_mem_graphic_buf_group_t m_get_graph_group;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),0);
            if (g_hbmem_get_way == 0){
                for (int m_i = 0; m_i < HB_MEM_MAXIMUM_GRAPH_BUF; m_i++) {
                    if (m_graph_group.bit_map & (1U << m_i)) {
                        for (int32_t m_j = 0; m_j < m_graph_group.graph_group[m_i].plane_cnt; m_j++){
                            EXPECT_EQ(hb_mem_get_graph_buf_group(m_graph_group.graph_group[m_i].fd[m_j],&m_get_graph_group),0);
                            compare_get_graphic_group(&m_graph_group,&m_get_graph_group);
                        }
                    }
                }
            }
            else {
                for (int m_i = 0; m_i < HB_MEM_MAXIMUM_GRAPH_BUF; m_i++) {
                    if (m_graph_group.bit_map & (1U << m_i)) {
                        for (int32_t m_j = 0; m_j < m_graph_group.graph_group[m_i].plane_cnt; m_j++){
                            EXPECT_EQ(hb_mem_get_graph_buf_group_with_vaddr((uint64_t)(m_graph_group.graph_group[m_i].virt_addr[m_j]),&m_get_graph_group),0);
                            compare_get_graphic_group(&m_graph_group,&m_get_graph_group);
                        }
                    }
                }
            }
            EXPECT_EQ(hb_mem_free_buf(m_graph_group.graph_group[0].fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //abnormal_alloc_graph_buf_group
        TEST_F(ClassHbmemAllocInitial,abnormal_alloc_graph_buf_group){
            hb_mem_graphic_buf_t m_graph_buf[1000];
            int32_t m_i = 0;
            hb_mem_graphic_buf_group_t m_graph_group;
            hb_mem_graphic_buf_group_t m_get_graph_group;
            EXPECT_EQ(hb_mem_module_open(),0);
            int64_t m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD;
            graphic_buf_group_flags_change(m_flags,g_group_flags,g_bitmap);
            while (1){
                int m_ret = hb_mem_alloc_graph_buf(g_width,g_height,g_format,m_flags,0,0,&m_graph_buf[m_i]);
                m_i++;
                if (m_ret != 0){
                    test_info(TAG,"debug , alloc graph buf exit ,m_i = %d",m_i);
                    break;
                }
			}
            for (int m_i = 0; m_i < 4; m_i++){
                EXPECT_EQ(hb_mem_free_buf(m_graph_buf[m_i].fd[0]),0);
            }
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group,g_bitmap),HB_MEM_ERR_INSUFFICIENT_MEM);
            EXPECT_EQ(hb_mem_get_graph_buf_group_with_vaddr((uint64_t)(m_graph_group.graph_group[0].virt_addr[0]),&m_get_graph_group),HB_MEM_ERR_INVALID_PARAMS);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //single_process_verify_dma_copy
        TEST_F(ClassHbmemAllocInitial,single_process_verify_dma_copy){
            hb_mem_common_buf_t m_com_buf;
            hb_mem_common_buf_t m_copy_com_buf;
            hb_mem_graphic_buf_t m_graph_buf;
            hb_mem_graphic_buf_t m_copy_graph_buf;
            hb_mem_share_pool_t m_share_pool;
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_copy_com_buf),0);
                memset(m_com_buf.virt_addr,g_vaddr_date,m_com_buf.size);
                EXPECT_EQ(hb_mem_dma_copy((uint64_t)m_copy_com_buf.virt_addr,(uint64_t)m_com_buf.virt_addr,m_com_buf.size),0);
                EXPECT_EQ(m_com_buf.virt_addr[0],m_copy_com_buf.virt_addr[0]);
                EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
                EXPECT_EQ(hb_mem_free_buf(m_copy_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf), 0);
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_copy_graph_buf), 0);
                for (int32_t m_i = 0; m_i < m_graph_buf.plane_cnt; m_i++){
                    memset(m_graph_buf.virt_addr[m_i],g_vaddr_date,m_graph_buf.size[m_i]);
                    EXPECT_EQ(hb_mem_dma_copy((uint64_t)(m_copy_graph_buf.virt_addr[m_i]),(uint64_t)(m_graph_buf.virt_addr[m_i]),m_graph_buf.size[m_i]),0);
                    EXPECT_EQ(m_graph_buf.virt_addr[m_i][0],m_copy_graph_buf.virt_addr[m_i][0]);
                }
                EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
                EXPECT_EQ(hb_mem_free_buf(m_copy_graph_buf.fd[0]),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &m_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_share_pool.fd,&m_com_buf),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_share_pool.fd,&m_copy_com_buf),0);
                memset(m_com_buf.virt_addr,g_vaddr_date,m_com_buf.size);
                EXPECT_EQ(hb_mem_dma_copy((uint64_t)m_copy_com_buf.virt_addr,(uint64_t)m_com_buf.virt_addr,m_com_buf.size),0);
                EXPECT_EQ(m_com_buf.virt_addr[0],m_copy_com_buf.virt_addr[0]);
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_copy_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(m_share_pool.fd),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //multi_thread_verify_dma_copy
        static void *multi_thread_verify_dma_copy(void *arg){
            hb_mem_common_buf_t m_com_buf;
            hb_mem_common_buf_t m_copy_com_buf;
            hb_mem_graphic_buf_t m_graph_buf;
            hb_mem_graphic_buf_t m_copy_graph_buf;
            hb_mem_share_pool_t m_share_pool;
            EXPECT_EQ(hb_mem_module_open(),0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf),0);
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_copy_com_buf),0);
                memset(m_com_buf.virt_addr,g_vaddr_date,m_com_buf.size);
                EXPECT_EQ(hb_mem_dma_copy((uint64_t)m_copy_com_buf.virt_addr,(uint64_t)m_com_buf.virt_addr,m_com_buf.size),0);
                EXPECT_EQ(m_com_buf.virt_addr[0],m_copy_com_buf.virt_addr[0]);
                EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
                EXPECT_EQ(hb_mem_free_buf(m_copy_com_buf.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_buf), 0);
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_copy_graph_buf), 0);
                for (int32_t m_i = 0; m_i < m_graph_buf.plane_cnt; m_i++){
                    memset(m_graph_buf.virt_addr[m_i],g_vaddr_date,m_graph_buf.size[m_i]);
                    EXPECT_EQ(hb_mem_dma_copy((uint64_t)m_copy_graph_buf.virt_addr[m_i],(uint64_t)m_graph_buf.virt_addr[m_i],m_graph_buf.size[m_i]),0);
                    EXPECT_EQ(m_graph_buf.virt_addr[m_i][0],m_copy_graph_buf.virt_addr[m_i][0]);
                }
                EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
                EXPECT_EQ(hb_mem_free_buf(m_copy_graph_buf.fd[0]),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &m_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_share_pool.fd,&m_com_buf),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_share_pool.fd,&m_copy_com_buf),0);
                memset(m_com_buf.virt_addr,g_vaddr_date,m_com_buf.size);
                EXPECT_EQ(hb_mem_dma_copy((uint64_t)m_copy_com_buf.virt_addr,(uint64_t)m_com_buf.virt_addr,m_com_buf.size),0);
                EXPECT_EQ(m_com_buf.virt_addr[0],m_copy_com_buf.virt_addr[0]);
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_copy_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(m_share_pool.fd),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
            return NULL;
        }

        //multi_thread_verify_dma_copy
        TEST_F(ClassHbmemAllocInitial,multi_thread_verify_dma_copy){
            pthread_t m_pth[g_hbmem_num];
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                pthread_create(&m_pth[m_i], NULL, multi_thread_verify_dma_copy, NULL);
            }
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                pthread_join(m_pth[m_i],NULL);
            }
        }

        //single_process_verify_dma_copy_abnormal_flag
        TEST_F(ClassHbmemAllocInitial,single_process_verify_dma_copy_abnormal_flag){
            hb_mem_common_buf_t m_com_buf;
            hb_mem_common_buf_t m_copy_com_buf;
            int64_t m_flags = HB_MEM_USAGE_CPU_READ_NEVER | HB_MEM_USAGE_CPU_WRITE_NEVER;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,m_flags,&m_com_buf),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_copy_com_buf),0);
            EXPECT_EQ(hb_mem_dma_copy((uint64_t)m_copy_com_buf.virt_addr,(uint64_t)m_com_buf.virt_addr,m_com_buf.size),0);
            test_info(TAG,"debug with m_copy_com_buf.virt_addr=%d ",m_copy_com_buf.virt_addr[0]);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_free_buf(m_copy_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //import_com_buf_paddr_flag_readonly
        TEST_F(ClassHbmemAllocInitial,import_com_buf_paddr_flag_readonly){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            int64_t m_flags = HB_MEM_USAGE_CPU_READ_OFTEN;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf_0),0);
            EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,g_size,m_flags,&m_com_buf_1),0);
            memset(m_com_buf_1.virt_addr,g_vaddr_date,m_com_buf_1.size);
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr), 0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //import_com_buf_paddr_flag_writeonly
        TEST_F(ClassHbmemAllocInitial,import_com_buf_paddr_flag_writeonly){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            int64_t m_flags = HB_MEM_USAGE_CPU_WRITE_OFTEN;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,m_flags,&m_com_buf_0),0);
            EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,g_size,m_flags,&m_com_buf_1),0);
            test_info(TAG,"debug with m_com_buf_1.virt_addr=%d ",m_com_buf_1.virt_addr[0]);
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr), 0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //import_com_buf_paddr_flag_write_and_read
        TEST_F(ClassHbmemAllocInitial,import_com_buf_paddr_flag_write_and_read){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            int64_t m_flags = HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf_0),0);
            EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,g_size,m_flags,&m_com_buf_1),0);
            EXPECT_EQ(m_com_buf_0.phys_addr,m_com_buf_1.phys_addr);
            for (uint64_t m_i = 0; m_i < m_com_buf_1.size; m_i++) {
                m_com_buf_1.virt_addr[m_i] = g_vaddr_date;
                EXPECT_EQ(m_com_buf_1.virt_addr[m_i],g_vaddr_date);
            }
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr), 0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //import_com_buf_paddr_flag_initialized
        TEST_F(ClassHbmemAllocInitial,import_com_buf_paddr_flag_initialized){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            int64_t m_flags = g_flags | HB_MEM_USAGE_MAP_INITIALIZED;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,m_flags,&m_com_buf_0),0);
            EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,g_size,m_flags,&m_com_buf_1),0);
            EXPECT_EQ(m_com_buf_0.phys_addr,m_com_buf_1.phys_addr);
            for (uint64_t m_i = 0; m_i < m_com_buf_1.size; m_i++) {
                EXPECT_EQ(m_com_buf_1.virt_addr[m_i],0);
            }
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr), 0);
            m_flags = g_flags | HB_MEM_USAGE_MAP_UNINITIALIZED;
            EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,g_size,m_flags,&m_com_buf_1),0);
            for (uint64_t m_i = 0; m_i < m_com_buf_1.size; m_i++) {
                m_com_buf_1.virt_addr[m_i] = g_vaddr_date;
                EXPECT_EQ(m_com_buf_1.virt_addr[m_i],g_vaddr_date);
            }
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr), 0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //import_com_buf_paddr_flag_HB_MEM_USAGE_HW_CIM
        TEST_F(ClassHbmemAllocInitial,import_com_buf_paddr_flag_HB_MEM_USAGE_HW_CIM){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_CIM,&m_com_buf_0),0);
            EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,g_size,g_flags,&m_com_buf_1),0);
            for (uint64_t m_i = 0; m_i < m_com_buf_1.size; m_i++) {
                m_com_buf_1.virt_addr[m_i] = g_vaddr_date;
                EXPECT_EQ(m_com_buf_1.virt_addr[m_i],g_vaddr_date);
            }
            char *m_tt = (char *)"cimdma";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr), 0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //import_com_buf_paddr_flag_HB_MEM_USAGE_HW_PYRAMID
        TEST_F(ClassHbmemAllocInitial,import_com_buf_paddr_flag_HB_MEM_USAGE_HW_PYRAMID){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_PYRAMID,&m_com_buf_0),0);
            EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,g_size,g_flags,&m_com_buf_1),0);
            for (uint64_t m_i = 0; m_i < m_com_buf_1.size; m_i++) {
                m_com_buf_1.virt_addr[m_i] = g_vaddr_date;
                EXPECT_EQ(m_com_buf_1.virt_addr[m_i],g_vaddr_date);
            }
            char *m_tt = (char *)"pymdata";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr), 0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //import_com_buf_paddr_flag_HB_MEM_USAGE_HW_GDC
        TEST_F(ClassHbmemAllocInitial,import_com_buf_paddr_flag_HB_MEM_USAGE_HW_GDC){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_GDC,&m_com_buf_0),0);
            EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,g_size,g_flags,&m_com_buf_1),0);
            for (uint64_t m_i = 0; m_i < m_com_buf_1.size; m_i++) {
                m_com_buf_1.virt_addr[m_i] = g_vaddr_date;
                EXPECT_EQ(m_com_buf_1.virt_addr[m_i],g_vaddr_date);
            }
            char *m_tt = (char *)"gdcfb";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr), 0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //import_com_buf_paddr_flag_HB_MEM_USAGE_HW_STITCH
        TEST_F(ClassHbmemAllocInitial,import_com_buf_paddr_flag_HB_MEM_USAGE_HW_STITCH){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_STITCH,&m_com_buf_0),0);
            EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,g_size,g_flags,&m_com_buf_1),0);
            for (uint64_t m_i = 0; m_i < m_com_buf_1.size; m_i++) {
                m_com_buf_1.virt_addr[m_i] = g_vaddr_date;
                EXPECT_EQ(m_com_buf_1.virt_addr[m_i],g_vaddr_date);
            }
            char *m_tt = (char *)"stitch";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr), 0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //import_com_buf_paddr_flag_HB_MEM_USAGE_HW_OPTICAL_FLOW
        TEST_F(ClassHbmemAllocInitial,import_com_buf_paddr_flag_HB_MEM_USAGE_HW_OPTICAL_FLOW){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_OPTICAL_FLOW,&m_com_buf_0),0);
            EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,g_size,g_flags,&m_com_buf_1),0);
            for (uint64_t m_i = 0; m_i < m_com_buf_1.size; m_i++) {
                m_com_buf_1.virt_addr[m_i] = g_vaddr_date;
                EXPECT_EQ(m_com_buf_1.virt_addr[m_i],g_vaddr_date);
            }
            char *m_tt = (char *)"lkof";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr), 0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //import_com_buf_paddr_flag_HB_MEM_USAGE_HW_BPU
        TEST_F(ClassHbmemAllocInitial,import_com_buf_paddr_flag_HB_MEM_USAGE_HW_BPU){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_BPU,&m_com_buf_0),0);
            EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,g_size,g_flags,&m_com_buf_1),0);
            for (uint64_t m_i = 0; m_i < m_com_buf_1.size; m_i++) {
                m_com_buf_1.virt_addr[m_i] = g_vaddr_date;
                EXPECT_EQ(m_com_buf_1.virt_addr[m_i],g_vaddr_date);
            }
            char *m_tt = (char *)"bpu";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr), 0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //import_com_buf_paddr_flag_HB_MEM_USAGE_HW_ISP
        TEST_F(ClassHbmemAllocInitial,import_com_buf_paddr_flag_HB_MEM_USAGE_HW_ISP){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_ISP,&m_com_buf_0),0);
            EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,g_size,g_flags,&m_com_buf_1),0);
            for (uint64_t m_i = 0; m_i < m_com_buf_1.size; m_i++) {
                m_com_buf_1.virt_addr[m_i] = g_vaddr_date;
                EXPECT_EQ(m_com_buf_1.virt_addr[m_i],g_vaddr_date);
            }
            char *m_tt = (char *)"ispyuv";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr), 0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //import_com_buf_paddr_flag_HB_MEM_USAGE_HW_DISPLAY
        TEST_F(ClassHbmemAllocInitial,import_com_buf_paddr_flag_HB_MEM_USAGE_HW_DISPLAY){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_DISPLAY,&m_com_buf_0),0);
            EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,g_size,g_flags,&m_com_buf_1),0);
            for (uint64_t m_i = 0; m_i < m_com_buf_1.size; m_i++) {
                m_com_buf_1.virt_addr[m_i] = g_vaddr_date;
                EXPECT_EQ(m_com_buf_1.virt_addr[m_i],g_vaddr_date);
            }
            char *m_tt = (char *)"idu";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr), 0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //import_com_buf_paddr_flag_HB_MEM_USAGE_HW_VIDEO_CODEC
        TEST_F(ClassHbmemAllocInitial,import_com_buf_paddr_flag_HB_MEM_USAGE_HW_VIDEO_CODEC){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_VIDEO_CODEC,&m_com_buf_0),0);
            EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,g_size,g_flags,&m_com_buf_1),0);
            for (uint64_t m_i = 0; m_i < m_com_buf_1.size; m_i++) {
                m_com_buf_1.virt_addr[m_i] = g_vaddr_date;
                EXPECT_EQ(m_com_buf_1.virt_addr[m_i],g_vaddr_date);
            }
            char *m_tt = (char *)"vpu";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr), 0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //import_com_buf_paddr_flag_HB_MEM_USAGE_HW_JPEG_CODEC
        TEST_F(ClassHbmemAllocInitial,import_com_buf_paddr_flag_HB_MEM_USAGE_HW_JPEG_CODEC){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_JPEG_CODEC,&m_com_buf_0),0);
            EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,g_size,g_flags,&m_com_buf_1),0);
            for (uint64_t m_i = 0; m_i < m_com_buf_1.size; m_i++) {
                m_com_buf_1.virt_addr[m_i] = g_vaddr_date;
                EXPECT_EQ(m_com_buf_1.virt_addr[m_i],g_vaddr_date);
            }
            char *m_tt = (char *)"jpu";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr), 0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //import_com_buf_paddr_flag_HB_MEM_USAGE_HW_VDSP
        TEST_F(ClassHbmemAllocInitial,import_com_buf_paddr_flag_HB_MEM_USAGE_HW_VDSP){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_VDSP,&m_com_buf_0),0);
            EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,g_size,g_flags,&m_com_buf_1),0);
            for (uint64_t m_i = 0; m_i < m_com_buf_1.size; m_i++) {
                m_com_buf_1.virt_addr[m_i] = g_vaddr_date;
                EXPECT_EQ(m_com_buf_1.virt_addr[m_i],g_vaddr_date);
            }
            char *m_tt = (char *)"vdsp";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr), 0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //import_com_buf_paddr_flag_HB_MEM_USAGE_HW_GDC_OUT
        TEST_F(ClassHbmemAllocInitial,import_com_buf_paddr_flag_HB_MEM_USAGE_HW_GDC_OUT){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_GDC_OUT,&m_com_buf_0),0);
            EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,g_size,g_flags,&m_com_buf_1),0);
            for (uint64_t m_i = 0; m_i < m_com_buf_1.size; m_i++) {
                m_com_buf_1.virt_addr[m_i] = g_vaddr_date;
                EXPECT_EQ(m_com_buf_1.virt_addr[m_i],g_vaddr_date);
            }
            char *m_tt = (char *)"gdc";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr), 0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //import_com_buf_paddr_flag_HB_MEM_USAGE_HW_IPC
        TEST_F(ClassHbmemAllocInitial,import_com_buf_paddr_flag_HB_MEM_USAGE_HW_IPC){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_IPC,&m_com_buf_0),0);
            EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,g_size,g_flags,&m_com_buf_1),0);
            for (uint64_t m_i = 0; m_i < m_com_buf_1.size; m_i++) {
                m_com_buf_1.virt_addr[m_i] = g_vaddr_date;
                EXPECT_EQ(m_com_buf_1.virt_addr[m_i],g_vaddr_date);
            }
            char *m_tt = (char *)"ipc";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr), 0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //import_com_buf_paddr_flag_HB_MEM_USAGE_HW_PCIE
        TEST_F(ClassHbmemAllocInitial,import_com_buf_paddr_flag_HB_MEM_USAGE_HW_PCIE){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_PCIE,&m_com_buf_0),0);
            EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,g_size,g_flags,&m_com_buf_1),0);
            for (uint64_t m_i = 0; m_i < m_com_buf_1.size; m_i++) {
                m_com_buf_1.virt_addr[m_i] = g_vaddr_date;
                EXPECT_EQ(m_com_buf_1.virt_addr[m_i],g_vaddr_date);
            }
            char *m_tt = (char *)"pcie";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr), 0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //import_com_buf_paddr_flag_HB_MEM_USAGE_HW_YNR
        TEST_F(ClassHbmemAllocInitial,import_com_buf_paddr_flag_HB_MEM_USAGE_HW_YNR){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD | HB_MEM_USAGE_HW_YNR,&m_com_buf_0),0);
            EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,g_size,g_flags,&m_com_buf_1),0);
            for (uint64_t m_i = 0; m_i < m_com_buf_1.size; m_i++) {
                m_com_buf_1.virt_addr[m_i] = g_vaddr_date;
                EXPECT_EQ(m_com_buf_1.virt_addr[m_i],g_vaddr_date);
            }
            char *m_tt = (char *)"ynr";
            EXPECT_EQ(module_flag_check(m_tt),0);
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr), 0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //import_com_buf_paddr_multi_alloc_4K
        TEST_F(ClassHbmemAllocInitial,import_com_buf_paddr_multi_alloc_4K){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            uint64_t m_size = 1024 * 4;
            EXPECT_EQ(hb_mem_module_open(),0);
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                EXPECT_EQ(hb_mem_alloc_com_buf(m_size,g_flags,&m_com_buf_0),0);
                EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,m_size,g_flags,&m_com_buf_1),0);
                for (uint64_t m_i = 0; m_i < m_com_buf_1.size; m_i++) {
                    m_com_buf_1.virt_addr[m_i] = g_vaddr_date;
                    EXPECT_EQ(m_com_buf_1.virt_addr[m_i],g_vaddr_date);
                }
                EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr), 0);
                EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //import_com_buf_paddr_multi_alloc_100M
        TEST_F(ClassHbmemAllocInitial,import_com_buf_paddr_multi_alloc_100M){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            uint64_t m_size = 1024 * 1024 * 50;
            EXPECT_EQ(hb_mem_module_open(),0);
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                EXPECT_EQ(hb_mem_alloc_com_buf(m_size,g_flags,&m_com_buf_0),0);
                EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,m_size,g_flags,&m_com_buf_1),0);
                for (uint64_t m_i = 0; m_i < m_com_buf_1.size; m_i++) {
                    m_com_buf_1.virt_addr[m_i] = g_vaddr_date;
                    EXPECT_EQ(m_com_buf_1.virt_addr[m_i],g_vaddr_date);
                }
                EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr), 0);
                EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //import_com_buf_paddr_multi_thread_100M
        static void *import_com_buf_paddr_multi_thread_100M(void *arg){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            uint64_t m_size = 1024 * 1024 * 50;
            EXPECT_EQ(hb_mem_module_open(),0);
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                EXPECT_EQ(hb_mem_alloc_com_buf(m_size,g_flags,&m_com_buf_0),0);
                EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,m_size,g_flags,&m_com_buf_1),0);
                for (uint64_t m_i = 0; m_i < m_com_buf_1.size; m_i++) {
                    m_com_buf_1.virt_addr[m_i] = g_vaddr_date;
                    EXPECT_EQ(m_com_buf_1.virt_addr[m_i],g_vaddr_date);
                }
                EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr), 0);
                EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
            return NULL;
        }

        //import_com_buf_paddr_multi_thread_100M
        TEST_F(ClassHbmemAllocInitial,import_com_buf_paddr_multi_thread_100M){
            pthread_t m_pth[g_hbmem_num];
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                pthread_create(&m_pth[m_i], NULL, import_com_buf_paddr_multi_thread_100M, NULL);
            }
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                pthread_join(m_pth[m_i],NULL);
            }
        }

        //import_com_buf_paddr_multi_thread_different_heap
        static void *import_com_buf_paddr_multi_thread_different_heap(void *arg){
            int32_t m_date = *(int32_t *)arg;
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            uint64_t m_size = 1024 * 1024 * 50;
            int64_t m_flags;
            EXPECT_EQ(hb_mem_module_open(),0);
            if(m_date == 0){
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_DMA;
                EXPECT_EQ(hb_mem_alloc_com_buf(m_size,m_flags,&m_com_buf_0),0);
                EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,m_size,m_flags,&m_com_buf_1),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_DMA),0);
            }
            else if(m_date == 1){
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD;
                EXPECT_EQ(hb_mem_alloc_com_buf(m_size,m_flags,&m_com_buf_0),0);
                EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,m_size,m_flags,&m_com_buf_1),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_RESERVERD),0);
            }
            else if(m_date == 2){
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVED;
                EXPECT_EQ(hb_mem_alloc_com_buf(m_size,m_flags,&m_com_buf_0),0);
                EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,m_size,m_flags,&m_com_buf_1),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_RESERVED),0);
            }
            else if(m_date == 3){
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_SRAM;
                m_size = m_size / 25;
                EXPECT_EQ(hb_mem_alloc_com_buf(m_size,m_flags,&m_com_buf_0),0);
                EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,m_size,m_flags,&m_com_buf_1),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_SRAM),0);
            }
            else if(m_date == 4){
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD;
                EXPECT_EQ(hb_mem_alloc_com_buf(m_size,m_flags,&m_com_buf_0),0);
                EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,m_size,m_flags,&m_com_buf_1),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD),0);
            }
            else{
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
                EXPECT_EQ(hb_mem_alloc_com_buf(m_size,m_flags,&m_com_buf_0),0);
                EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,m_size,m_flags,&m_com_buf_1),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_2_RESERVED),0);
            }
            for (uint64_t m_i = 0; m_i < m_com_buf_1.size; m_i++) {
                m_com_buf_1.virt_addr[m_i] = g_vaddr_date;
                EXPECT_EQ(m_com_buf_1.virt_addr[m_i],g_vaddr_date);
            }
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr), 0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
            return NULL;
        }

        //import_com_buf_paddr_multi_thread_different_heap
        TEST_F(ClassHbmemAllocInitial,import_com_buf_paddr_multi_thread_different_heap){
            pthread_t m_pth[g_hbmem_num];
            int32_t m_date[g_hbmem_num];
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                m_date[m_i] = m_i;
                pthread_create(&m_pth[m_i], NULL, import_com_buf_paddr_multi_thread_different_heap, (void *)&m_date[m_i]);
            }
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                pthread_join(m_pth[m_i],NULL);
            }
        }

        //import_com_buf_paddr_multi_process_different_heap
        TEST_F(ClassHbmemAllocInitial,import_com_buf_paddr_multi_process_different_heap){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            uint64_t m_size = 1024 * 1024 * 10;
            int64_t m_flags;
            EXPECT_EQ(hb_mem_module_open(),0);
            if(g_hbmem_pid == 0){
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_DMA;
                EXPECT_EQ(hb_mem_alloc_com_buf(m_size,m_flags,&m_com_buf_0),0);
                EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,m_size,m_flags,&m_com_buf_1),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_DMA),0);
            }
            else if(g_hbmem_pid == 1){
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVERD;
                EXPECT_EQ(hb_mem_alloc_com_buf(m_size,m_flags,&m_com_buf_0),0);
                EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,m_size,m_flags,&m_com_buf_1),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_RESERVERD),0);
            }
            else if(g_hbmem_pid == 2){
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_RESERVED;
                EXPECT_EQ(hb_mem_alloc_com_buf(m_size,m_flags,&m_com_buf_0),0);
                EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,m_size,m_flags,&m_com_buf_1),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_RESERVED),0);
            }
            else if(g_hbmem_pid == 3){
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_SRAM;
                m_size = m_size / 25;
                EXPECT_EQ(hb_mem_alloc_com_buf(m_size,m_flags,&m_com_buf_0),0);
                EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,m_size,m_flags,&m_com_buf_1),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_SRAM),0);
            }
            else if(g_hbmem_pid == 4){
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD;
                EXPECT_EQ(hb_mem_alloc_com_buf(m_size,m_flags,&m_com_buf_0),0);
                EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,m_size,m_flags,&m_com_buf_1),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD),0);
            }
            else{
                m_flags = g_flags | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
                EXPECT_EQ(hb_mem_alloc_com_buf(m_size,m_flags,&m_com_buf_0),0);
                EXPECT_EQ(hb_mem_import_com_buf_with_paddr(m_com_buf_0.phys_addr,m_size,m_flags,&m_com_buf_1),0);
                EXPECT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_HEAP_2_RESERVED),0);
            }
            for (uint64_t m_i = 0; m_i < m_com_buf_1.size; m_i++) {
                m_com_buf_1.virt_addr[m_i] = g_vaddr_date;
                EXPECT_EQ(m_com_buf_1.virt_addr[m_i],g_vaddr_date);
            }
            EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)m_com_buf_1.virt_addr), 0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_0.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //sigle_process_alloc_graph_buf_group_interval
        TEST_F(ClassHbmemAllocInitial,multi_process_alloc_graph_buf_group_interval){
            hb_mem_graphic_buf_group_t m_graph_group_0;
            hb_mem_graphic_buf_group_t m_graph_group_1;
            hb_mem_graphic_buf_group_t m_graph_group_2;
            int32_t m_result = 1;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group_0,85),0);
            m_result = write_read_graphic_buf_group(&m_graph_group_0);
            EXPECT_EQ(m_result,0);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group_1,170),0);
            m_result = write_read_graphic_buf_group(&m_graph_group_1);
            EXPECT_EQ(m_result,0);
            EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group_2,238),0);
            m_result = write_read_graphic_buf_group(&m_graph_group_2);
            EXPECT_EQ(m_result,0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group_0.graph_group[0].fd[1]),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group_1.graph_group[1].fd[2]),0);
            EXPECT_EQ(hb_mem_free_buf(m_graph_group_2.graph_group[3].fd[0]),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //64k alignment
        TEST_F(ClassHbmemAllocInitial,verify_64k_alignment){
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(),0);
            EXPECT_EQ(hb_mem_alloc_com_buf(1024*60,g_flags,&m_com_buf),0);
            for(int32_t m_i = 0;m_i < 65300;m_i++){
                m_com_buf.virt_addr[m_i] = 1;
                EXPECT_EQ(m_com_buf.virt_addr[m_i],1);
            }
            EXPECT_EQ(hb_mem_free_buf(m_com_buf.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }
    }
}
