/**
 * @file test_hbmem_share_import_test.cpp
 * @author kun.xu (kun.xu@horizon.cc)
 * @brief hbmem share os verify
 * @date 2023-11-03
 * @copyright Copyright (c) 2023
 */

#include "gtest/gtest.h"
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
    namespace hbmem_share_import_test{
        class ClassHbmemShareImportTest: public :: testing::Test{
        protected:
            ClassHbmemShareImportTest(){
            }
            ~ClassHbmemShareImportTest(){
            }
        };

        static uint64_t g_size = 1024 * 1024 * 10;
        static int32_t g_width = 1920;
        static int32_t g_height = 1080;
        static uint8_t g_vaddr_date = 22;
        static int64_t g_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
        static int32_t g_format = MEM_PIX_FMT_YUV420P;
        static int32_t g_group_width[HB_MEM_MAXIMUM_GRAPH_BUF] = {1920,1920,1920,1920,1920,1920,1920,1920};
		static int32_t g_group_height[HB_MEM_MAXIMUM_GRAPH_BUF] = {1080,1080,1080,1080,1080,1080,1080,1080};
		static int32_t g_group_format[HB_MEM_MAXIMUM_GRAPH_BUF] = {g_format,g_format,g_format,g_format,g_format,g_format,g_format,g_format};
		static int64_t g_group_flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {g_flags,g_flags,g_flags,g_flags,g_flags,g_flags,g_flags,g_flags};
		static int32_t g_group_stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0,0,0,0,0,0,0,0};
		static int32_t g_group_vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0,0,0,0,0,0,0,0};
        static uint32_t g_bitmap = 255;
        static hb_mem_share_pool_t g_share_pool;
        static hb_mem_common_buf_t g_com_buf;
        static hb_mem_common_buf_t g_come_out_buf[P_OR_T_NUM];
        static hb_mem_graphic_buf_t g_graph_buf;
        static hb_mem_graphic_buf_t g_graph_out_buf[P_OR_T_NUM];
        static hb_mem_graphic_buf_group_t g_graph_group;
        static hb_mem_graphic_buf_group_t g_graph_out_group[P_OR_T_NUM];
        static int g_thread_flag_1 = 0;

        static void *thread_share_buf_import_1(void *arg){
            int32_t m_break = 0;
            uint8_t m_thread_id = *(int *)arg;
            if(g_hbmem_get_way == 0){
                if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
                    EXPECT_EQ(hb_mem_import_com_buf(&g_com_buf,&g_come_out_buf[m_thread_id]),0);
                    compare_import_common_buf(&g_com_buf,&g_come_out_buf[m_thread_id]);
                    EXPECT_EQ(g_come_out_buf[m_thread_id].virt_addr[0],g_vaddr_date);
                    test_info(TAG,"info: this is thread %d, vaddr = %d",m_thread_id,g_come_out_buf[m_thread_id].virt_addr[0]);
                }
                else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                    EXPECT_EQ(hb_mem_import_graph_buf(&g_graph_buf,&g_graph_out_buf[m_thread_id]),0);
                    compare_import_graphic_buf(&g_graph_buf,&g_graph_out_buf[m_thread_id],g_graph_buf.plane_cnt);
                    for (int32_t m_i = 0; m_i < g_graph_buf.plane_cnt; m_i++){
                        EXPECT_EQ(g_graph_out_buf[m_thread_id].virt_addr[m_i][0],g_vaddr_date);
                        test_info(TAG,"info: this is thread %d, vaddr = %d",m_thread_id,g_graph_out_buf[m_thread_id].virt_addr[m_i][0]);
                    }
                }
                else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
                    EXPECT_EQ(hb_mem_import_graph_buf_group(&g_graph_group,&g_graph_out_group[m_thread_id]),0);
                    compare_import_graphic_buf_group(&g_graph_group,&g_graph_out_group[m_thread_id]);
                    for (int m_i = 0; m_i < HB_MEM_MAXIMUM_GRAPH_BUF; m_i++) {
                        if (g_graph_group.bit_map & (1U << m_i)) {
                            for (int32_t m_j = 0; m_j < g_graph_group.graph_group[m_i].plane_cnt; m_j++){
                                EXPECT_EQ(g_graph_group.graph_group[m_i].virt_addr[m_j][0],g_graph_out_group[m_thread_id].graph_group[m_i].virt_addr[m_j][0]);
                                test_info(TAG,"info: this is thread %d, vaddr = %d",m_thread_id,g_graph_out_group[m_thread_id].graph_group[m_i].virt_addr[m_j][0]);
                            }
                        }
                    }
                }
            }
            else{
                if (m_thread_id == 0){
                    if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
                        EXPECT_EQ(hb_mem_import_com_buf(&g_com_buf,&g_come_out_buf[m_thread_id]),0);
                        compare_import_common_buf(&g_com_buf,&g_come_out_buf[m_thread_id]);
                        EXPECT_EQ(g_come_out_buf[m_thread_id].virt_addr[0],g_vaddr_date);
                        test_info(TAG,"info: this is thread %d, vaddr = %d",m_thread_id,g_come_out_buf[m_thread_id].virt_addr[0]);
                        memset(g_come_out_buf[m_thread_id].virt_addr,g_vaddr_date + m_thread_id,g_com_buf.size);
                    }
                    else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                        EXPECT_EQ(hb_mem_import_graph_buf(&g_graph_buf,&g_graph_out_buf[m_thread_id]),0);
                        compare_import_graphic_buf(&g_graph_buf,&g_graph_out_buf[m_thread_id],g_graph_buf.plane_cnt);
                        for (int32_t m_i = 0; m_i < g_graph_buf.plane_cnt; m_i++){
                            EXPECT_EQ(g_graph_out_buf[m_thread_id].virt_addr[m_i][0],g_vaddr_date);
                            test_info(TAG,"info: this is thread %d, vaddr = %d",m_thread_id,g_graph_out_buf[m_thread_id].virt_addr[m_i][0]);
                            memset(g_graph_out_buf[m_thread_id].virt_addr[m_i],g_vaddr_date + m_thread_id,g_graph_out_buf[m_thread_id].size[m_i]);
                        }
                    }
                    else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
                        EXPECT_EQ(hb_mem_import_graph_buf_group(&g_graph_group,&g_graph_out_group[m_thread_id]),0);
                        compare_import_graphic_buf_group(&g_graph_group,&g_graph_out_group[m_thread_id]);
                        for (int m_i = 0; m_i < HB_MEM_MAXIMUM_GRAPH_BUF; m_i++) {
                            if (g_graph_group.bit_map & (1U << m_i)) {
                                for (int32_t m_j = 0; m_j < g_graph_group.graph_group[m_i].plane_cnt; m_j++){
                                    EXPECT_EQ(g_graph_out_group[m_thread_id].graph_group[m_i].virt_addr[m_j][0],g_vaddr_date);
                                    test_info(TAG,"info: this is thread %d, vaddr = %d",m_thread_id,g_graph_out_group[m_thread_id].graph_group[m_i].virt_addr[m_j][0]);
                                    memset(g_graph_out_group[m_thread_id].graph_group[m_i].virt_addr[m_j],g_vaddr_date + m_thread_id,g_graph_out_group[m_thread_id].graph_group[m_i].size[m_j]);
                                }
                            }
                        }
                    }
                    g_thread_flag_1 +=1;
                }
                else{
                    while (1){
                        if(g_thread_flag_1 == m_thread_id){
                            if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
                                EXPECT_EQ(hb_mem_import_com_buf(&g_come_out_buf[m_thread_id - 1],&g_come_out_buf[m_thread_id]),0);
                                compare_import_common_buf(&g_come_out_buf[m_thread_id - 1],&g_come_out_buf[m_thread_id]);
                                EXPECT_EQ(g_come_out_buf[m_thread_id].virt_addr[0],g_vaddr_date + m_thread_id - 1);
                                test_info(TAG,"info: this is thread %d, vaddr = %d",m_thread_id,g_come_out_buf[m_thread_id].virt_addr[0]);
                                memset(g_come_out_buf[m_thread_id].virt_addr,g_vaddr_date + m_thread_id,g_come_out_buf[m_thread_id].size);
                            }
                            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                                EXPECT_EQ(hb_mem_import_graph_buf(&g_graph_out_buf[m_thread_id - 1],&g_graph_out_buf[m_thread_id]),0);
                                compare_import_graphic_buf(&g_graph_out_buf[m_thread_id - 1],&g_graph_out_buf[m_thread_id],g_graph_out_buf[m_thread_id - 1].plane_cnt);
                                for (int32_t m_i = 0; m_i < g_graph_out_buf[m_thread_id - 1].plane_cnt; m_i++){
                                    EXPECT_EQ(g_graph_out_buf[m_thread_id].virt_addr[m_i][0],g_vaddr_date + m_thread_id -1);
                                    test_info(TAG,"info: this is thread %d, vaddr = %d",m_thread_id,g_graph_out_buf[m_thread_id].virt_addr[m_i][0]);
                                    memset(g_graph_out_buf[m_thread_id].virt_addr[m_i],g_vaddr_date + m_thread_id,g_graph_out_buf[m_thread_id].size[m_i]);
                                }
                            }
                            else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
                                EXPECT_EQ(hb_mem_import_graph_buf_group(&g_graph_out_group[m_thread_id - 1],&g_graph_out_group[m_thread_id]),0);
                                compare_import_graphic_buf_group(&g_graph_out_group[m_thread_id - 1],&g_graph_out_group[m_thread_id]);
                                for (int m_i = 0; m_i < HB_MEM_MAXIMUM_GRAPH_BUF; m_i++) {
                                    if (g_graph_out_group[m_thread_id].bit_map & (1U << m_i)) {
                                        for (int32_t m_j = 0; m_j < g_graph_out_group[m_thread_id].graph_group[m_i].plane_cnt; m_j++){
                                            EXPECT_EQ(g_graph_out_group[m_thread_id].graph_group[m_i].virt_addr[m_j][0],g_vaddr_date + m_thread_id -1);
                                            test_info(TAG,"info: this is thread %d, vaddr = %d",m_thread_id,g_graph_out_group[m_thread_id].graph_group[m_i].virt_addr[m_j][0]);
                                            memset(g_graph_out_group[m_thread_id].graph_group[m_i].virt_addr[m_j],g_vaddr_date + m_thread_id,g_graph_out_group[m_thread_id].graph_group[m_i].size[m_j]);
                                        }
                                    }
                                }
                            }
                            g_thread_flag_1 +=1;
                            break;
                        }
                        usleep(10);
                        if (m_break > 1000000){
                            test_err(TAG,"while timeout, please check code");
                            break;
                        }
                        m_break++;
                    }
                }
            }
            return NULL;
        }

        //verify serial parallel share buf
        TEST_F(ClassHbmemShareImportTest,hb_mem_share_os_thread_common){
            EXPECT_EQ(hb_mem_module_open(),0);
            int m_data[P_OR_T_NUM];
            pthread_t m_pth_1[P_OR_T_NUM];
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&g_com_buf),0);
                memset(g_com_buf.virt_addr,g_vaddr_date,g_com_buf.size);
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&g_com_buf),0);
                memset(g_com_buf.virt_addr,g_vaddr_date,g_com_buf.size);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&g_graph_buf), 0);
                for (int32_t m_i = 0; m_i < g_graph_buf.plane_cnt; m_i++){
                    memset(g_graph_buf.virt_addr[m_i],g_vaddr_date,g_graph_buf.size[m_i]);
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
                EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&g_graph_group,g_bitmap),0);
                for (int m_i = 0; m_i < HB_MEM_MAXIMUM_GRAPH_BUF; m_i++) {
                    if (g_graph_group.bit_map & (1U << m_i)) {
                        for (int32_t m_j = 0; m_j < g_graph_group.graph_group[m_i].plane_cnt; m_j++){
                            memset(g_graph_group.graph_group[m_i].virt_addr[m_j],g_vaddr_date,g_graph_group.graph_group[m_i].size[m_j]);
                        }
                    }
                }
            }
            for (int m_i = 0; m_i < P_OR_T_NUM; m_i++){
                m_data[m_i] = m_i;
                pthread_create(&m_pth_1[m_i], NULL, thread_share_buf_import_1, (void *)&m_data[m_i]);
            }
            for (int m_i = 0; m_i < P_OR_T_NUM; m_i++){
                pthread_join(m_pth_1[m_i],NULL);
            }
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                EXPECT_EQ(hb_mem_free_buf(g_com_buf.fd),0);
                for (int m_i = 0; m_i < P_OR_T_NUM; m_i++){
                    EXPECT_EQ(hb_mem_free_buf(g_come_out_buf[m_i].fd),0);
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)g_com_buf.virt_addr),0);
                for (int m_i = 0; m_i < P_OR_T_NUM; m_i++){
                    EXPECT_EQ(hb_mem_free_buf(g_come_out_buf[m_i].fd),0);
                }
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                EXPECT_EQ(hb_mem_free_buf(g_graph_buf.fd[0]),0);
                for (int m_i = 0; m_i < P_OR_T_NUM; m_i++){
                    EXPECT_EQ(hb_mem_free_buf(g_graph_out_buf[m_i].fd[0]),0);
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
                EXPECT_EQ(hb_mem_free_buf(g_graph_group.graph_group[0].fd[0]),0);
                for (int m_i = 0; m_i < P_OR_T_NUM; m_i++){
                    EXPECT_EQ(hb_mem_free_buf(g_graph_out_group[m_i].graph_group[0].fd[0]),0);
                }
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify serial parallel share buf
        TEST_F(ClassHbmemShareImportTest,hb_mem_share_os_process_common){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_local_mem;
            mult_proc_data_t_graphic m_graph_src_mem;
            mult_proc_data_t_graphic m_graph_local_mem;
            mult_proc_data_t_graphic_group m_graph_group_src_mem;
            mult_proc_data_t_graphic_group m_graph_group_local_mem;
            if(g_hbmem_pid == 0){
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_src_mem.buf),0);
                    random_data_common(&m_com_src_mem);
                }
                else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                    EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                    EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_src_mem.buf),0);
                    random_data_common(&m_com_src_mem);
                }
                else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                    EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_src_mem.buf), 0);
                    random_data_graphic(&m_graph_src_mem);
                }
                else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
                    EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group_src_mem.buf,g_bitmap),0);
                    random_data_graphic_group(&m_graph_group_src_mem);
                }
                for(int i=0;i<P_OR_T_NUM;i++){
                    creat_fifo(0,i);
                    creat_fifo(i,0);
                    if(i > 0){
                        creat_fifo(i-1,i);
                        creat_fifo(i,i-1);
                    }
                }
                if (g_hbmem_get_way == 0){
                    if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
                        for(int i = 1; i < P_OR_T_NUM ; i++){
                            op_fifo_common(0,i,0,&m_com_src_mem);//write 0 -1
                            op_fifo_common(i,0,1,(mult_proc_data_t_common *)&m_com_local_mem);//read 1 -0
                            m_com_src_mem.base = m_com_local_mem.base;
                            EXPECT_EQ(compare_data_common(&m_com_src_mem),0);
                        }
                    }
                    else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                        for(int i = 1; i < P_OR_T_NUM ; i++){
                            op_fifo_common(0,i,0,&m_graph_src_mem);//write 0 -1
                            op_fifo_common(i,0,1,&m_graph_local_mem);//read 1 -0
                            m_graph_src_mem.base = m_graph_local_mem.base;
                            EXPECT_EQ(compare_data_graphic(&m_graph_src_mem),0);
                        }
                    }
                    else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
                        for(int i = 1; i < P_OR_T_NUM ; i++){
                            op_fifo_common(0,i,0,&m_graph_group_src_mem);//write 0 -1
                            op_fifo_common(i,0,1,&m_graph_group_local_mem);//read 1 -0
                            m_graph_group_src_mem.base = m_graph_group_local_mem.base;
                            EXPECT_EQ(compare_data_graphic_group(&m_graph_group_src_mem),0);
                        }
                    }
                }
                else{
                    if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
                        op_fifo_common(0,1,0,&m_com_src_mem);//write 0 -1
                        op_fifo_common(P_OR_T_NUM-1,0,1,&m_com_local_mem);//read 1 -0
                        m_com_src_mem.base = m_com_local_mem.base;
                        EXPECT_EQ(compare_data_common(&m_com_src_mem),0);
                    }
                    else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                        op_fifo_common(0,1,0,&m_graph_src_mem);//write 0 -1
                        op_fifo_common(P_OR_T_NUM-1,0,1,&m_graph_local_mem);//read 1 -0
                        m_graph_src_mem.base = m_graph_local_mem.base;
                        EXPECT_EQ(compare_data_graphic(&m_graph_src_mem),0);
                    }
                    else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
                        op_fifo_common(0,1,0,&m_graph_group_src_mem);//write 0 -1
                        op_fifo_common(P_OR_T_NUM-1,0,1,&m_graph_group_local_mem);//read 1 -0
                        m_graph_group_src_mem.base = m_graph_group_local_mem.base;
                        EXPECT_EQ(compare_data_graphic_group(&m_graph_group_src_mem),0);
                    }
                }
                //end flag
                if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
                    for(int i = 1; i < P_OR_T_NUM; i++){
                        op_fifo_common(0,i,0,&m_com_src_mem);//write 0 -1
                        op_fifo_common(i,0,0,&m_com_src_mem);//read 0 -1
                    }
                    if(strcmp(g_hbmem_buf_flag,"com") == 0){
                        EXPECT_EQ(hb_mem_free_buf(m_com_src_mem.buf.fd),0);
                    }
                    else if(strcmp(g_hbmem_buf_flag,"share_pool") == 0){
                        EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_src_mem.buf.virt_addr),0);
                        EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
                    }
                }
                else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                    for(int i = 1; i < P_OR_T_NUM; i++){
                        op_fifo_common(0,i,0,&m_graph_src_mem);//write 0 -1
                        op_fifo_common(i,0,0,&m_graph_src_mem);//read 0 -1
                    }
                    EXPECT_EQ(hb_mem_free_buf(m_graph_src_mem.buf.fd[0]),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
                    for(int i = 1; i < P_OR_T_NUM; i++){
                        op_fifo_common(0,i,0,&m_graph_group_src_mem);//write 0 -1
                        op_fifo_common(i,0,0,&m_graph_group_src_mem);//read 0 -1
                    }
                    EXPECT_EQ(hb_mem_free_buf(m_graph_group_src_mem.buf.graph_group[0].fd[0]),0);
                }
            }
            else{
                if (g_hbmem_get_way == 0){
                    if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
                        op_fifo_common(0,g_hbmem_pid,1,(mult_proc_data_t_common *)&m_com_src_mem);//read 0 -1
                        EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_mem.buf),0);
                        m_com_local_mem.base = m_com_src_mem.base;
                        EXPECT_EQ(compare_data_common(&m_com_local_mem),0);
                        random_data_common(&m_com_local_mem);
                        op_fifo_common(g_hbmem_pid,0,0,(mult_proc_data_t_common *)&m_com_local_mem);//write 0 -1
                        op_fifo_common(0,g_hbmem_pid,1,&m_com_src_mem);//read 0 -1 =====end flag
                        EXPECT_EQ(hb_mem_free_buf(m_com_local_mem.buf.fd),0);
                        op_fifo_common(g_hbmem_pid,0,1,&m_com_src_mem);//write 0 -1 =====end flag
                    }
                    else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                        op_fifo_common(0,g_hbmem_pid,1,(mult_proc_data_t_graphic *)&m_graph_src_mem);//read 0 -1
                        EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_src_mem.buf,&m_graph_local_mem.buf),0);
                        m_graph_local_mem.base = m_graph_src_mem.base;
                        EXPECT_EQ(compare_data_graphic(&m_graph_local_mem),0);
                        random_data_graphic(&m_graph_local_mem);
                        op_fifo_common(g_hbmem_pid,0,0,(mult_proc_data_t_graphic *)&m_graph_local_mem);//write 0 -1
                        op_fifo_common(0,g_hbmem_pid,1,&m_graph_src_mem);//read 0 -1 =====end flag
                        EXPECT_EQ(hb_mem_free_buf(m_graph_local_mem.buf.fd[0]),0);
                        op_fifo_common(g_hbmem_pid,0,1,&m_graph_src_mem);//write 0 -1 =====end flag
                    }
                    else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
                        op_fifo_common(0,g_hbmem_pid,1,(mult_proc_data_t_graphic_group *)&m_graph_group_src_mem);//read 0 -1
                        EXPECT_EQ(hb_mem_import_graph_buf_group(&m_graph_group_src_mem.buf,&m_graph_group_local_mem.buf),0);
                        m_graph_group_local_mem.base = m_graph_group_src_mem.base;
                        EXPECT_EQ(compare_data_graphic_group(&m_graph_group_local_mem),0);
                        random_data_graphic_group(&m_graph_group_local_mem);
                        op_fifo_common(g_hbmem_pid,0,0,(mult_proc_data_t_graphic_group *)&m_graph_group_local_mem);//write 0 -1
                        op_fifo_common(0,g_hbmem_pid,1,&m_graph_group_src_mem);//read 0 -1 =====end flag
                        EXPECT_EQ(hb_mem_free_buf(m_graph_group_local_mem.buf.graph_group[0].fd[0]),0);
                        op_fifo_common(g_hbmem_pid,0,1,&m_graph_group_src_mem);//write 0 -1 =====end flag
                    }
                }
                else{
                    if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
                        op_fifo_common(g_hbmem_pid-1, g_hbmem_pid,1,&m_com_src_mem);
                        EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_mem.buf),0);
                        m_com_local_mem.base = m_com_src_mem.base;
                        EXPECT_EQ(compare_data_common(&m_com_local_mem),0);
                        random_data_common(&m_com_local_mem);
                        op_fifo_common(g_hbmem_pid,(g_hbmem_pid == P_OR_T_NUM-1)? 0 : g_hbmem_pid+1,0,&m_com_local_mem);//write 0 -1
                        op_fifo_common(0,g_hbmem_pid,1,&m_com_src_mem);//read 0 -1 =====end flag
                        EXPECT_EQ(hb_mem_free_buf(m_com_local_mem.buf.fd),0);
                        op_fifo_common(g_hbmem_pid,0,1,&m_com_src_mem);//write 0 -1 =====end flag
                    }
                    else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                        op_fifo_common(g_hbmem_pid-1, g_hbmem_pid,1,&m_graph_src_mem);
                        EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_src_mem.buf,&m_graph_local_mem.buf),0);
                        m_graph_local_mem.base = m_graph_src_mem.base;
                        EXPECT_EQ(compare_data_graphic(&m_graph_local_mem),0);
                        random_data_graphic(&m_graph_local_mem);
                        op_fifo_common(g_hbmem_pid,(g_hbmem_pid == P_OR_T_NUM-1)? 0 : g_hbmem_pid+1,0,&m_graph_local_mem);//write 0 -1
                        op_fifo_common(0,g_hbmem_pid,1,&m_graph_src_mem);//read 0 -1 =====end flag
                        EXPECT_EQ(hb_mem_free_buf(m_graph_local_mem.buf.fd[0]),0);
                        op_fifo_common(g_hbmem_pid,0,1,&m_graph_src_mem);//write 0 -1 =====end flag
                    }
                    else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
                        op_fifo_common(g_hbmem_pid-1, g_hbmem_pid,1,&m_graph_group_src_mem);
                        EXPECT_EQ(hb_mem_import_graph_buf_group(&m_graph_group_src_mem.buf,&m_graph_group_local_mem.buf),0);
                        m_graph_group_local_mem.base = m_graph_group_src_mem.base;
                        EXPECT_EQ(compare_data_graphic_group(&m_graph_group_local_mem),0);
                        random_data_graphic_group(&m_graph_group_local_mem);
                        op_fifo_common(g_hbmem_pid,(g_hbmem_pid == P_OR_T_NUM-1)? 0 : g_hbmem_pid+1,0,&m_graph_group_local_mem);//write 0 -1
                        op_fifo_common(0,g_hbmem_pid,1,&m_graph_group_src_mem);//read 0 -1 =====end flag
                        EXPECT_EQ(hb_mem_free_buf(m_graph_group_local_mem.buf.graph_group[0].fd[0]),0);
                        op_fifo_common(g_hbmem_pid,0,1,&m_graph_group_src_mem);//write 0 -1 =====end flag
                    }
                }
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //whole process
        TEST_F(ClassHbmemShareImportTest,alloc_whole_process){
            uint32_t m_major, m_minor, m_patch;
            uint64_t m_phys_addr,m_start,m_size;
            int64_t m_flags;
            int32_t m_valid;
            hb_mem_common_buf_t m_com_buf;
            hb_mem_common_buf_t m_get_com_buf;
            hb_mem_graphic_buf_t m_graph_buf;
            hb_mem_graphic_buf_t m_get_graph_buf;
            int32_t m_share_client_cnt = 2;
            uint64_t m_timeout = 100;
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
                EXPECT_EQ(hb_mem_import_com_buf(&m_com_buf,&m_get_com_buf),0);
                compare_import_common_buf(&m_com_buf,&m_get_com_buf);
                EXPECT_EQ(hb_mem_wait_share_status(m_com_buf.fd,m_share_client_cnt,m_timeout),0);
                EXPECT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)m_com_buf.virt_addr,m_share_client_cnt,m_timeout),0);
                EXPECT_EQ(hb_mem_get_share_info(m_com_buf.fd,&m_share_client_cnt),0);
                EXPECT_EQ(m_share_client_cnt,2);
                EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)m_com_buf.virt_addr,&m_share_client_cnt),0);
                EXPECT_EQ(m_share_client_cnt,2);
                EXPECT_EQ(hb_mem_free_buf(m_get_com_buf.fd),0);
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
                EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_buf,&m_get_graph_buf),0);
                compare_import_graphic_buf(&m_graph_buf,&m_get_graph_buf,m_graph_buf.plane_cnt);
                EXPECT_EQ(hb_mem_wait_share_status(m_graph_buf.fd[0],m_share_client_cnt,m_timeout),0);
                EXPECT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)m_graph_buf.virt_addr[0],m_share_client_cnt,m_timeout),0);
                EXPECT_EQ(hb_mem_get_share_info(m_graph_buf.fd[0],&m_share_client_cnt),0);
                EXPECT_EQ(m_share_client_cnt,2);
                EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)m_graph_buf.virt_addr[0],&m_share_client_cnt),0);
                EXPECT_EQ(m_share_client_cnt,2);
                EXPECT_EQ(hb_mem_free_buf(m_get_graph_buf.fd[0]),0);
                EXPECT_EQ(hb_mem_free_buf(m_graph_buf.fd[0]),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //main process abnormal exit
        TEST_F(ClassHbmemShareImportTest,main_process_abnormal_exit){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_local_mem;
            mult_proc_data_t_graphic m_graph_src_mem;
            mult_proc_data_t_graphic m_graph_local_mem;
            mult_proc_data_t_graphic_group m_graph_group_src_mem;
            mult_proc_data_t_graphic_group m_graph_group_local_mem;
            if(g_hbmem_pid == 0){
                creat_fifo(0,1);
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_src_mem.buf),0);
                    random_data_common(&m_com_src_mem);
                    op_fifo_common(0,1,0,&m_com_src_mem);
                }
                else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                    EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_src_mem.buf), 0);
                    random_data_graphic(&m_graph_src_mem);
                    op_fifo_common(0,1,0,&m_graph_src_mem);
                }
                else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
                    EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group_src_mem.buf,g_bitmap),0);
                    random_data_graphic_group(&m_graph_group_src_mem);
                    op_fifo_common(0,1,0,&m_graph_group_src_mem);
                }
                while (1){
                    usleep(10);
                }
            }
            else{
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    op_fifo_common(0,1,1,(mult_proc_data_t_common *)&m_com_src_mem);//read 0 -1
                    EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_mem.buf),0);
                    m_com_local_mem.base = m_com_src_mem.base;
                    EXPECT_EQ(compare_data_common(&m_com_local_mem),0);
                    EXPECT_EQ(abnormal_process_exit(),0);
                    EXPECT_EQ(hb_mem_free_buf(m_com_local_mem.buf.fd),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                    op_fifo_common(0,1,1,(mult_proc_data_t_graphic *)&m_graph_src_mem);//read 0 -1
                    EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_src_mem.buf,&m_graph_local_mem.buf),0);
                    m_graph_local_mem.base = m_graph_src_mem.base;
                    EXPECT_EQ(compare_data_graphic(&m_graph_local_mem),0);
                    EXPECT_EQ(abnormal_process_exit(),0);
                    EXPECT_EQ(hb_mem_free_buf(m_graph_local_mem.buf.fd[0]),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
                    op_fifo_common(0,1,1,&m_graph_group_src_mem);
                    EXPECT_EQ(hb_mem_import_graph_buf_group(&m_graph_group_src_mem.buf,&m_graph_group_local_mem.buf),0);
                    m_graph_group_local_mem.base = m_graph_group_src_mem.base;
                    EXPECT_EQ(compare_data_graphic_group(&m_graph_group_local_mem),0);
                    EXPECT_EQ(abnormal_process_exit(),0);
                    EXPECT_EQ(hb_mem_free_buf(m_graph_group_local_mem.buf.graph_group[0].fd[0]),0);
                }
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //child process abnormal exit
        TEST_F(ClassHbmemShareImportTest,child_process_abnormal_exit){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_com_src_mem;
            mult_proc_data_t_common m_com_local_mem;
            mult_proc_data_t_graphic m_graph_src_mem;
            mult_proc_data_t_graphic m_graph_local_mem;
            mult_proc_data_t_graphic_group m_graph_group_src_mem;
            mult_proc_data_t_graphic_group m_graph_group_local_mem;
            if(g_hbmem_pid == 0){
                creat_fifo(0,1);
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_src_mem.buf),0);
                    random_data_common(&m_com_src_mem);
                    op_fifo_common(0,1,0,&m_com_src_mem);
                    EXPECT_EQ(abnormal_process_exit(),0);
                    EXPECT_EQ(hb_mem_free_buf(m_com_src_mem.buf.fd),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                    EXPECT_EQ(hb_mem_alloc_graph_buf(g_width,g_height,g_format,g_flags,0,0,&m_graph_src_mem.buf), 0);
                    random_data_graphic(&m_graph_src_mem);
                    op_fifo_common(0,1,0,&m_graph_src_mem);
                    EXPECT_EQ(abnormal_process_exit(),0);
                    EXPECT_EQ(hb_mem_free_buf(m_graph_src_mem.buf.fd[0]),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
                    EXPECT_EQ(hb_mem_alloc_graph_buf_group(g_group_width,g_group_height,g_group_format,g_group_flags,g_group_stride,g_group_vstride,&m_graph_group_src_mem.buf,g_bitmap),0);
                    random_data_graphic_group(&m_graph_group_src_mem);
                    op_fifo_common(0,1,0,&m_graph_group_src_mem);
                    EXPECT_EQ(abnormal_process_exit(),0);
                    EXPECT_EQ(hb_mem_free_buf(m_graph_group_src_mem.buf.graph_group[0].fd[0]),0);
                }
            }
            else{
                if(strcmp(g_hbmem_buf_flag,"com") == 0){
                    op_fifo_common(0,1,1,(mult_proc_data_t_common *)&m_com_src_mem);
                    EXPECT_EQ(hb_mem_import_com_buf(&m_com_src_mem.buf,&m_com_local_mem.buf),0);
                    m_com_local_mem.base = m_com_src_mem.base;
                    EXPECT_EQ(compare_data_common(&m_com_local_mem),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                    op_fifo_common(0,1,1,(mult_proc_data_t_graphic *)&m_graph_src_mem);
                    EXPECT_EQ(hb_mem_import_graph_buf(&m_graph_src_mem.buf,&m_graph_local_mem.buf),0);
                    m_graph_local_mem.base = m_graph_src_mem.base;
                    EXPECT_EQ(compare_data_graphic(&m_graph_local_mem),0);
                }
                else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
                    op_fifo_common(0,1,1,&m_graph_group_src_mem);
                    EXPECT_EQ(hb_mem_import_graph_buf_group(&m_graph_group_src_mem.buf,&m_graph_group_local_mem.buf),0);
                    m_graph_group_local_mem.base = m_graph_group_src_mem.base;
                    EXPECT_EQ(compare_data_graphic_group(&m_graph_group_local_mem),0);
                }
                while (1){
                    usleep(10);
                }
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }
    }
}
