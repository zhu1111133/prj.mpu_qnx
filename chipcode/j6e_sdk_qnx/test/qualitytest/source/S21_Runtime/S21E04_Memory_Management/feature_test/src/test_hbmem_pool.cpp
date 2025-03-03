#include "gtest/gtest.h"
#include "hb_mem_mgr.h"
#include "hb_mem_err.h"
#include <pthread.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/syscall.h>
#include "include/common.h"
#include <stdio.h>
#include <string>
#include <time.h>

namespace hbmem{
    namespace hbmem_pool_os{
        class ClassHbmemPoolOs: public :: testing::Test{
            protected:
                ClassHbmemPoolOs(){
                }
                ~ClassHbmemPoolOs(){
                }
        };

        static uint64_t g_size = 1024 * 1024 * 10;
        static int64_t g_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
        static hb_mem_pool_t g_pool;
        static uint8_t g_thread_addr = 22;
        static hb_mem_share_pool_t g_share_pool;
        static int g_thread_flag_num = 0;
        hb_mem_common_buf_t g_com_buf;
        hb_mem_common_buf_t g_thread_com_buf_1[P_OR_T_NUM];
        hb_mem_common_buf_t g_thread_com_buf_2[P_OR_T_NUM];

        //verify non proportional pool independence
        TEST_F(ClassHbmemPoolOs,pool_verify_non_proportional_pool_independence_no_free){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_pool_create(g_size,g_flags,&g_pool),0);
            EXPECT_EQ(hb_mem_pool_alloc_buf(g_pool.fd,g_size,&m_com_buf_0),0);
            EXPECT_EQ(hb_mem_pool_alloc_buf(g_pool.fd,g_size,&m_com_buf_1),HB_MEM_ERR_INSUFFICIENT_MEM);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf_1), 0);
            EXPECT_EQ(hb_mem_pool_free_buf((uint64_t)m_com_buf_0.virt_addr),0);
            EXPECT_EQ(hb_mem_pool_destroy(g_pool.fd),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_1.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify non proportional pool independence
        TEST_F(ClassHbmemPoolOs,pool_verify_non_proportional_pool_independence_free){
            hb_mem_common_buf_t m_com_buf_0;
            hb_mem_common_buf_t m_com_buf_1;
            hb_mem_common_buf_t m_com_buf_2;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_pool_create(g_size * 2,g_flags,&g_pool),0);
            EXPECT_EQ(hb_mem_pool_alloc_buf(g_pool.fd,g_size,&m_com_buf_0),0);
            EXPECT_EQ(hb_mem_pool_alloc_buf(g_pool.fd,g_size,&m_com_buf_1),0);
            EXPECT_EQ(hb_mem_pool_alloc_buf(g_pool.fd,g_size,&m_com_buf_2),HB_MEM_ERR_INSUFFICIENT_MEM);
            EXPECT_EQ(hb_mem_pool_free_buf((uint64_t)m_com_buf_0.virt_addr),0);
            EXPECT_EQ(hb_mem_pool_alloc_buf(g_pool.fd,g_size,&m_com_buf_2),0);
            EXPECT_EQ(hb_mem_pool_free_buf((uint64_t)m_com_buf_1.virt_addr),0);
            EXPECT_EQ(hb_mem_pool_free_buf((uint64_t)m_com_buf_2.virt_addr),0);
            EXPECT_EQ(hb_mem_pool_destroy(g_pool.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //thread: get pool info and check
        static void *multi_thread_get_pool_info(void *arg){
            hb_mem_pool_t m_local_pool;
            EXPECT_EQ(hb_mem_pool_get_info(g_pool.fd,&m_local_pool),0);
            check_pool_get(&g_pool,&m_local_pool);
            test_info(TAG,"info: thread get pool info and check ended");
            return NULL;
        }

        //Multi threaded get
        TEST_F(ClassHbmemPoolOs,pool_multi_thread_get_pool_info){
            hb_mem_common_buf_t m_com_buf_0;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_pool_create(g_size,g_flags,&g_pool),0);
            EXPECT_EQ(hb_mem_pool_alloc_buf(g_pool.fd,g_size,&m_com_buf_0),0);
            pthread_t m_multi_thread_get[g_hbmem_num];
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                pthread_create(&m_multi_thread_get[m_i], NULL, multi_thread_get_pool_info, NULL);
            }
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                pthread_join(m_multi_thread_get[m_i],NULL);
            }
            EXPECT_EQ(hb_mem_pool_free_buf((uint64_t)m_com_buf_0.virt_addr),0);
            EXPECT_EQ(hb_mem_pool_destroy(g_pool.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //thread: alloc pool_buf , memory read and write
        static void *multi_thread_alloc_whole_process(void *arg){
            hb_mem_pool_t m_pool;
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_pool_create(g_size,g_flags,&m_pool),0);
            EXPECT_EQ(hb_mem_pool_alloc_buf(m_pool.fd,g_size,&m_com_buf),0);
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                m_com_buf.virt_addr[m_i] = g_thread_addr;
                EXPECT_EQ(m_com_buf.virt_addr[m_i],g_thread_addr);
            }
            EXPECT_EQ(hb_mem_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
            EXPECT_EQ(hb_mem_pool_destroy(m_pool.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
            test_info(TAG,"info: thread alloc pool_buf , memory read and write ended");
            return NULL;
        }

        //Multi threaded alloc
        TEST_F(ClassHbmemPoolOs,pool_multi_thread_alloc_whole_process){
            pthread_t m_multi_thread_alloc[g_hbmem_num];
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                pthread_create(&m_multi_thread_alloc[m_i], NULL, multi_thread_alloc_whole_process, NULL);
            }
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                pthread_join(m_multi_thread_alloc[m_i],NULL);
            }
        }

        //thread: Multi threaded create alloc free destroy
        static void *multi_thread_alloc_single_process(void *arg){
            int m_break = 0;
            int m_local_date = *(int *)arg;
            while(1){
                if (m_local_date == 0 && g_thread_flag_num == 0){
                    EXPECT_EQ(hb_mem_module_open(), 0);
                    EXPECT_EQ(hb_mem_pool_create(g_size,g_flags,&g_pool),0);
                    g_thread_flag_num = 1;
                    break;
                }
                else if (m_local_date == 1 && g_thread_flag_num == 1){
                    EXPECT_EQ(hb_mem_pool_alloc_buf(g_pool.fd,g_size,&g_com_buf),0);
                    for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                        g_com_buf.virt_addr[m_i] = g_thread_addr;
                        EXPECT_EQ(g_com_buf.virt_addr[m_i],g_thread_addr);
                    }
                    g_thread_flag_num = 2;
                    break;
                }
                else if (m_local_date == 2 && g_thread_flag_num == 2){
                    EXPECT_EQ(hb_mem_pool_free_buf((uint64_t)g_com_buf.virt_addr),0);
                    g_thread_flag_num = 3;
                    break;
                }
                else if (m_local_date == 3 && g_thread_flag_num == 3){
                    EXPECT_EQ(hb_mem_pool_destroy(g_pool.fd),0);
                    EXPECT_EQ(hb_mem_module_close(),0);
                    break;
                }
                else {
                    if(m_break > 100000){
                        test_err(TAG,"timeout, please check code");
                        break;
                    }
                    usleep(10);
                    m_break++;
                }
            }
            test_info(TAG,"info: Multi thread[%d] ended",m_local_date);
            return NULL;
        }

        //Multi threaded create alloc free destroy
        TEST_F(ClassHbmemPoolOs,pool_multi_thread_alloc_single_process){
            pthread_t m_multi_thread_alloc[g_hbmem_num];
            int m_date[g_hbmem_num];
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                m_date[m_i] = m_i;
                pthread_create(&m_multi_thread_alloc[m_i], NULL, multi_thread_alloc_single_process, (void *)&m_date[m_i]);
            }
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                pthread_join(m_multi_thread_alloc[m_i],NULL);
            }
        }

        //thread: import com_buf and check
        static void *multi_thread_import(void *arg){
            hb_mem_common_buf_t *m_local_com_buf = (hb_mem_common_buf_t *)arg;
            hb_mem_common_buf_t m_import_com_buf;
            EXPECT_EQ(hb_mem_import_com_buf(m_local_com_buf,&m_import_com_buf),0);
            compare_import_common_buf(m_local_com_buf,&m_import_com_buf);
            EXPECT_EQ(hb_mem_free_buf(m_import_com_buf.fd),0);
            return NULL;
        }

        //Single threaded import
        TEST_F(ClassHbmemPoolOs,pool_single_thread_import){
            pthread_t m_multi_thread_import;
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_pool_create(g_size,g_flags,&g_pool),0);
            EXPECT_EQ(hb_mem_pool_alloc_buf(g_pool.fd,g_size,&m_com_buf),0);
            pthread_create(&m_multi_thread_import, NULL, multi_thread_import, (void *)&m_com_buf);
            pthread_join(m_multi_thread_import,NULL);
            EXPECT_EQ(hb_mem_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
            EXPECT_EQ(hb_mem_pool_destroy(g_pool.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //Multi process get_info
        TEST_F(ClassHbmemPoolOs,pool_multi_process_get_pool_info){
            hb_mem_common_buf_t m_com_buf;
            hb_mem_pool_t m_pool;
            hb_mem_pool_t m_get_pool;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_pool_create(g_size,g_flags,&m_pool),0);
            EXPECT_EQ(hb_mem_pool_alloc_buf(m_pool.fd,g_size,&m_com_buf),0);
            EXPECT_EQ(hb_mem_pool_get_info(m_pool.fd,&m_get_pool),0);
            check_pool_get(&m_pool,&m_get_pool);
            EXPECT_EQ(hb_mem_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
            EXPECT_EQ(hb_mem_pool_destroy(m_pool.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //Multi process alloc
        TEST_F(ClassHbmemPoolOs,pool_multi_process_alloc){
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_pool_create(g_size,g_flags,&g_pool),0);
            EXPECT_EQ(hb_mem_pool_alloc_buf(g_pool.fd,g_size,&m_com_buf),0);
            memset(m_com_buf.virt_addr,g_thread_addr,m_com_buf.size);
            EXPECT_EQ(g_thread_addr,m_com_buf.virt_addr[0]);
            EXPECT_EQ(hb_mem_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
            EXPECT_EQ(hb_mem_pool_destroy(g_pool.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //The main process exited abnormally
        TEST_F(ClassHbmemPoolOs,pool_main_process_exited_abnormally){
            int32_t m_break = 0;
            hb_mem_common_buf_t m_local_com_buf;
            mult_proc_data_t_common m_date_com;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_pool_create(g_size,g_flags,&g_pool),0);
            EXPECT_EQ(hb_mem_pool_alloc_buf(g_pool.fd,g_size,&m_date_com.buf),0);
            if (g_hbmem_pid == 0){
                creat_fifo(0,1);
                op_fifo_common(0,1,0,&m_date_com);
                while(1){
                    usleep(1000);
                    if (m_break > 1000000){
                        test_err(TAG,"while timeout, please check code");
                        break;
                    }
                    m_break++;
                };
            }
            else{
                op_fifo_common(0,1,1,&m_date_com);
                EXPECT_EQ(hb_mem_import_com_buf(&m_date_com.buf,&m_local_com_buf),0);
                compare_import_common_buf(&m_date_com.buf,&m_local_com_buf);
                EXPECT_EQ(abnormal_process_exit(),0);
                EXPECT_EQ(hb_mem_free_buf(m_local_com_buf.fd),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //The child process exited abnormally
        TEST_F(ClassHbmemPoolOs,pool_child_process_exited_abnormally){
            int32_t m_break = 0;
            hb_mem_common_buf_t m_local_com_buf;
            mult_proc_data_t_common m_date_com;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_pool_create(g_size,g_flags,&g_pool),0);
            EXPECT_EQ(hb_mem_pool_alloc_buf(g_pool.fd,g_size,&m_date_com.buf),0);
            if (g_hbmem_pid == 0){
                creat_fifo(0,1);
                op_fifo_common(0,1,0,&m_date_com);//write 0-i
                EXPECT_EQ(abnormal_process_exit(),0);
                EXPECT_EQ(hb_mem_pool_free_buf((uint64_t)m_date_com.buf.virt_addr),0);
                EXPECT_EQ(hb_mem_pool_destroy(g_pool.fd),0);
            }
            else{
                op_fifo_common(0,g_hbmem_pid,1,&m_date_com);//read 0-pid
                EXPECT_EQ(hb_mem_import_com_buf(&m_date_com.buf,&m_local_com_buf),0);
                compare_import_common_buf(&m_date_com.buf,&m_local_com_buf);
                while(1){
                    usleep(1000);
                    if (m_break > 1000000){
                        test_err(TAG,"while timeout, please check code");
                        break;
                    }
                    m_break++;
                };
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify whole process
        TEST_F(ClassHbmemPoolOs,pool_verify_whole_process){
            hb_mem_common_buf_t m_com_buf;
            hb_mem_pool_t m_pool;
            hb_mem_pool_t m_get_pool;
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                EXPECT_EQ(hb_mem_module_open(), 0);
                EXPECT_EQ(hb_mem_pool_create(g_size,g_flags,&m_pool),0);
                EXPECT_EQ(hb_mem_pool_get_info(m_pool.fd,&m_get_pool),0);
                check_pool_get(&m_pool,&m_get_pool);
                EXPECT_EQ(hb_mem_pool_alloc_buf(m_pool.fd,g_size,&m_com_buf),0);
                memset(m_com_buf.virt_addr,g_thread_addr,m_com_buf.size);
                EXPECT_EQ(m_com_buf.virt_addr[0],g_thread_addr);
                EXPECT_EQ(hb_mem_pool_get_info(m_pool.fd,&m_get_pool),0);
                check_pool_get(&m_pool,&m_get_pool);
                EXPECT_EQ(hb_mem_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
                EXPECT_EQ(hb_mem_pool_get_info(m_pool.fd,&m_get_pool),0);
                check_pool_get(&m_pool,&m_get_pool);
                EXPECT_EQ(hb_mem_pool_destroy(m_pool.fd),0);
                EXPECT_EQ(hb_mem_module_close(),0);
            }
        }

        //verify non proportional share_pool independence
        TEST_F(ClassHbmemPoolOs,share_pool_verify_non_proportional_share_pool_independence_no_free){
            hb_mem_common_buf_t m_com_buf_0[g_hbmem_num];
            hb_mem_common_buf_t m_com_buf_1;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_share_pool_create(g_hbmem_num,g_size,g_flags,&g_share_pool),0);
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_buf_0[m_i]),0);
            }
            EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_buf_1),HB_MEM_ERR_INSUFFICIENT_MEM);
            EXPECT_EQ(hb_mem_alloc_com_buf(g_size,g_flags,&m_com_buf_1), 0);
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf_0[m_i].virt_addr),0);
            }
            EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            EXPECT_EQ(hb_mem_free_buf(m_com_buf_1.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify non proportional pool independence
        TEST_F(ClassHbmemPoolOs,share_pool_verify_non_proportional_share_pool_independence_free){
            hb_mem_common_buf_t m_com_buf_0[g_hbmem_num];
            hb_mem_common_buf_t m_com_buf_1;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_share_pool_create(g_hbmem_num,g_size,g_flags,&g_share_pool),0);
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_buf_0[m_i]),0);
            }
            EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_buf_1),HB_MEM_ERR_INSUFFICIENT_MEM);
            EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf_0[g_hbmem_num - 1].virt_addr),0);
            EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_buf_1),0);
            for (int32_t m_i = 0; m_i < g_hbmem_num - 1; m_i++){
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf_0[m_i].virt_addr),0);
            }
            EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf_1.virt_addr),0);
            EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify non proportional pool independence
        TEST_F(ClassHbmemPoolOs,share_pool_verify_equality_alloc_free_alloc){
            hb_mem_common_buf_t m_com_buf[g_hbmem_num];
            uint64_t m_free_vaddr;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_share_pool_create(g_hbmem_num,g_size,g_flags,&g_share_pool),0);
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_buf[m_i]),0);
            }
            m_free_vaddr = (uint64_t)m_com_buf[g_hbmem_num - 1].virt_addr;
            for (int32_t m_i = 0; m_i < 3; m_i++){
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf[g_hbmem_num - 1].virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_buf[g_hbmem_num-1]),0);
                EXPECT_EQ((uint64_t)m_free_vaddr,(uint64_t)m_com_buf[g_hbmem_num - 1].virt_addr);
                test_info(TAG,"info: m_com_buf[%d].virt_addr = %lx ; m_free_vaddr = %lx",g_hbmem_num - 1,(uint64_t)m_com_buf[g_hbmem_num - 1].virt_addr,(uint64_t)m_free_vaddr);
            }
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf[m_i].virt_addr),0);
            }
            EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify share pool characteristic
        TEST_F(ClassHbmemPoolOs,share_pool_verify_share_pool_characteristic){
            hb_mem_common_buf_t m_com_buf[g_hbmem_num];
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_share_pool_create(g_hbmem_num,g_size,g_flags,&g_share_pool),0);
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_buf[m_i]),0);
            }
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                if(m_i == g_hbmem_num - 1){
                    EXPECT_NE(m_com_buf[m_i].share_id,m_com_buf[0].share_id);
                    EXPECT_EQ(m_com_buf[m_i].size,m_com_buf[0].size);
                }
                else{
                    EXPECT_NE(m_com_buf[m_i].share_id,m_com_buf[m_i + 1].share_id);
                    EXPECT_EQ(m_com_buf[m_i].size,m_com_buf[m_i + 1].size);
                }
            }
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf[m_i].virt_addr),0);
            }
            EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        static void *normal_destruction_of_share_pool(void *arg){
            hb_mem_common_buf_t *m_thread_com_buf = (hb_mem_common_buf_t *)arg;
            hb_mem_common_buf_t m_local_thread_com_buf;
            EXPECT_EQ(hb_mem_import_com_buf(m_thread_com_buf,&m_local_thread_com_buf),0);
            compare_import_common_buf(m_thread_com_buf,&m_local_thread_com_buf);
            memset(m_thread_com_buf->virt_addr,g_thread_addr,m_thread_com_buf->size);
            EXPECT_EQ(m_thread_com_buf->virt_addr[0],g_thread_addr);
            EXPECT_EQ(hb_mem_free_buf(m_local_thread_com_buf.fd),0);
            return NULL;
        }

        //normal_destruction_of_share_pool
        TEST_F(ClassHbmemPoolOs,share_pool_verify_normal_destruction_of_share_pool){
            hb_mem_common_buf_t m_com_buf[g_hbmem_num];
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_share_pool_create(g_hbmem_num,g_size,g_flags,&g_share_pool),0);
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_buf[m_i]),0);
            }
            pthread_t m_pthread;
            pthread_create(&m_pthread, NULL, normal_destruction_of_share_pool, (void *)&m_com_buf[0]);
            pthread_join(m_pthread,NULL);
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf[m_i].virt_addr),0);
            }
            EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //main thread: create share pool and alloc buf
        static void *abnormal_destruction_of_share_pool_0(void *arg){
            int32_t m_break = 0;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_share_pool_create(g_hbmem_num,g_size,g_flags,&g_share_pool),0);
            EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&g_com_buf),0);
            g_thread_flag_num = 1;
            while(1){
                if(g_thread_flag_num == 2){
                    EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)g_com_buf.virt_addr),0);
                    break;
                }
                usleep(1000);
                if (m_break > 1000000){
                    test_err(TAG,"while timeout, please check code");
                    break;
                }
                m_break++;
            }
            EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),HB_MEM_ERR_POOL_BUSY);
            g_thread_flag_num = 3;
            while(1){
                if(g_thread_flag_num == 4){
                    EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
                    break;
                }
                usleep(1000);
                if (m_break > 1000000){
                    test_err(TAG,"while timeout, please check code");
                    break;
                }
                m_break++;
            }
            EXPECT_EQ(hb_mem_module_close(),0);
            return NULL;
        }

        //child thread: import buf
        static void *abnormal_destruction_of_share_pool_1(void *arg){
            int32_t m_break = 0;
            hb_mem_common_buf_t m_local_thread_com_buf;
            while(1){
                if(g_thread_flag_num == 1){
                    EXPECT_EQ(hb_mem_import_com_buf(&g_com_buf,&m_local_thread_com_buf),0);
                    compare_import_common_buf(&g_com_buf,&m_local_thread_com_buf);
                    memset(g_com_buf.virt_addr,g_thread_addr,g_com_buf.size);
                    EXPECT_EQ(g_com_buf.virt_addr[0],g_thread_addr);
                    g_thread_flag_num = 2;
                    break;
                }
                usleep(1000);
                if (m_break > 1000000){
                    test_err(TAG,"while timeout, please check code");
                    break;
                }
                m_break++;
            }
            while(1){
                if(g_thread_flag_num == 3){
                    EXPECT_EQ(hb_mem_free_buf(m_local_thread_com_buf.fd),0);
                    g_thread_flag_num = 4;
                    break;
                }
                usleep(1000);
                if (m_break > 1000000){
                    test_err(TAG,"while timeout, please check code");
                    break;
                }
                m_break++;
            }
            return NULL;
        }

        //abnormal_destruction_of_share_pool
        TEST_F(ClassHbmemPoolOs,share_pool_verify_abnormal_destruction_of_share_pool){
            pthread_t m_pthread_0;
            pthread_t m_pthread_1;
            pthread_create(&m_pthread_0, NULL, abnormal_destruction_of_share_pool_0, NULL);
            pthread_create(&m_pthread_1, NULL, abnormal_destruction_of_share_pool_1, NULL);
            pthread_join(m_pthread_0,NULL);
            pthread_join(m_pthread_1,NULL);
        }

        //main thread: create share pool and alloc buf
        static void *abnormal_destruction_of_share_pool_3(void *arg){
            int32_t m_break = 0;
            hb_mem_common_buf_t m_local_thread_com_buf;
            uint64_t m_vaddr;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_share_pool_create(g_hbmem_num,g_size,g_flags,&g_share_pool),0);
            for (int32_t m_i = 0; m_i < g_hbmem_num - 1; m_i++){
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&g_thread_com_buf_1[m_i]),0);
            }
            m_vaddr = (uint64_t)g_thread_com_buf_1[0].virt_addr;
            g_thread_flag_num = 1;
            while(1){
                if(g_thread_flag_num == 2){
                    EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&g_thread_com_buf_1[g_hbmem_num - 1]),0);
                    EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)g_thread_com_buf_1[0].virt_addr),0);
                    g_thread_flag_num = 3;
                    break;
                }
                usleep(1000);
                if (m_break > 1000000){
                    test_err(TAG,"while timeout, please check code");
                    break;
                }
                m_break++;
            }
            while(1){
                if(g_thread_flag_num == 4){
                    EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_local_thread_com_buf),0);
                    EXPECT_EQ((uint64_t)m_vaddr,(uint64_t)m_local_thread_com_buf.virt_addr);
                    EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_local_thread_com_buf.virt_addr),0);
                    break;
                }
                usleep(1000);
                if (m_break > 1000000){
                    test_err(TAG,"while timeout, please check code");
                    break;
                }
                m_break++;
            }
            sleep(1);
            for (int32_t m_i = 1; m_i < g_hbmem_num; m_i++){
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)g_thread_com_buf_1[m_i].virt_addr),0);
            }
            EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
            return NULL;
        }

        //child thread: import buf
        static void *abnormal_destruction_of_share_pool_4(void *arg){
            int32_t m_break = 0;
            hb_mem_common_buf_t m_local_thread_com_buf[g_hbmem_num];
            while(1){
                if(g_thread_flag_num == 1){
                    for (int32_t m_i = 0; m_i < g_hbmem_num - 1; m_i++){
                        EXPECT_EQ(hb_mem_import_com_buf(&g_thread_com_buf_1[m_i],&m_local_thread_com_buf[m_i]),0);
                        compare_import_common_buf(&g_thread_com_buf_1[m_i],&m_local_thread_com_buf[m_i]);
                    }
                    g_thread_flag_num = 2;
                    break;
                }
                usleep(1000);
                if (m_break > 1000000){
                    test_err(TAG,"while timeout, please check code");
                    break;
                }
                m_break++;
            }
            while(1){
                if(g_thread_flag_num == 3){
                    EXPECT_EQ(hb_mem_free_buf(m_local_thread_com_buf[0].fd),0);
                    g_thread_flag_num = 4;
                    break;
                }
                usleep(1000);
                if (m_break > 1000000){
                    test_err(TAG,"while timeout, please check code");
                    break;
                }
                m_break++;
            }
            for (int32_t m_i = 1; m_i < g_hbmem_num - 1; m_i++){
                EXPECT_EQ(hb_mem_free_buf(m_local_thread_com_buf[m_i].fd),0);
            }
            return NULL;
        }

        //verify share_pool buf vaddr independence
        TEST_F(ClassHbmemPoolOs,share_pool_verify_vaddr_independence){
            pthread_t m_pthread_0;
            pthread_t m_pthread_1;
            pthread_create(&m_pthread_0, NULL, abnormal_destruction_of_share_pool_3, NULL);
            pthread_create(&m_pthread_1, NULL, abnormal_destruction_of_share_pool_4, NULL);
            pthread_join(m_pthread_0,NULL);
            pthread_join(m_pthread_1,NULL);
        }

        //thread: multi thread get share pool info
        static void *multi_thread_get_share_pool_info(void *arg){
            hb_mem_share_pool_t m_local_pool;
            EXPECT_EQ(hb_mem_share_pool_get_info(g_share_pool.fd,&m_local_pool),0);
            check_share_pool_get(&g_share_pool,&m_local_pool);
            return NULL;
        }

        //Multi threaded get
        TEST_F(ClassHbmemPoolOs,share_pool_multi_thread_get_info){
            hb_mem_common_buf_t m_com_buf;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_share_pool_create(g_hbmem_num,g_size,g_flags,&g_share_pool),0);
            EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_buf),0);
            pthread_t m_multi_thread_get[g_hbmem_num];
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                pthread_create(&m_multi_thread_get[m_i], NULL, multi_thread_get_share_pool_info, NULL);
            }
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                pthread_join(m_multi_thread_get[m_i],NULL);
            }
            EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
            EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //thread: multi thread alloc
        static void *multi_thread_share_pool_alloc(void *arg){
            hb_mem_common_buf_t m_com_buf;
            hb_mem_share_pool_t m_share_pool;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_share_pool_create(g_hbmem_num,g_size,g_flags,&m_share_pool),0);
            EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_share_pool.fd,&m_com_buf),0);
            memset(m_com_buf.virt_addr,g_thread_addr,m_com_buf.size);
            EXPECT_EQ(m_com_buf.virt_addr[0],g_thread_addr);
            EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf.virt_addr),0);
            EXPECT_EQ(hb_mem_share_pool_destroy(m_share_pool.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
            return NULL;
        }

        //Multi threaded alloc
        TEST_F(ClassHbmemPoolOs,share_pool_multi_thread_alloc){
            pthread_t m_multi_thread_alloc[g_hbmem_num];
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                pthread_create(&m_multi_thread_alloc[m_i], NULL, multi_thread_share_pool_alloc, NULL);
            }
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                pthread_join(m_multi_thread_alloc[m_i],NULL);
            }
        }

        //thread: multi thread create alloc free destroy close
        static void *multi_thread_share_pool_whole_process(void *arg){
            int m_break = 0;
            int m_local_date = *(int *)arg;
            while(1){
                if (m_local_date == 0 && g_thread_flag_num == 0){
                    EXPECT_EQ(hb_mem_module_open(), 0);
                    EXPECT_EQ(hb_mem_share_pool_create(g_hbmem_num,g_size,g_flags,&g_share_pool),0);
                    g_thread_flag_num = 1;
                    break;
                }
                else if (m_local_date == 1 && g_thread_flag_num == 1){
                    EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&g_com_buf),0);
                    memset(g_com_buf.virt_addr,g_thread_addr,g_com_buf.size);
                    test_info(TAG,"info: g_com_buf.virt_addr = %d",g_com_buf.virt_addr[0]);
                    g_thread_flag_num = 2;
                    break;
                }
                else if (m_local_date == 2 && g_thread_flag_num == 2){
                    EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)g_com_buf.virt_addr),0);
                    g_thread_flag_num = 3;
                    break;
                }
                else if (m_local_date == 3 && g_thread_flag_num == 3){
                    EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
                    EXPECT_EQ(hb_mem_module_close(),0);
                    break;
                }
                else {
                    if(m_break > 100000){
                        test_err(TAG,"timeout, please check code");
                        break;
                    }
                    usleep(10);
                    m_break++;
                }
            }
            test_info(TAG,"info: Multi thread[%d] ended",m_local_date);
            return NULL;
        }

        //Multi threaded alloc
        TEST_F(ClassHbmemPoolOs,share_pool_multi_thread_whole_process){
            pthread_t m_multi_thread_whole_process[g_hbmem_num];
            int m_date[g_hbmem_num];
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                m_date[m_i] = m_i;
                pthread_create(&m_multi_thread_whole_process[m_i], NULL, multi_thread_share_pool_whole_process, (void *)&m_date[m_i]);
            }
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                pthread_join(m_multi_thread_whole_process[m_i],NULL);
            }
        }

        //thread: multi thread serial parallel import buf
        static void *multi_thread_share_pool_serial_parallel_import(void *arg){
            int32_t m_break = 0;
            int m_local_date = *(int *)arg;
            if (g_hbmem_get_way == 0){
                while(1){
                    if (m_local_date == g_thread_flag_num){
                        if (m_local_date == 0){
                            EXPECT_EQ(hb_mem_import_com_buf(&g_com_buf,&g_thread_com_buf_1[m_local_date]),0);
                            compare_import_common_buf(&g_com_buf,&g_thread_com_buf_1[m_local_date]);
                            common_set_buf_thread(&g_thread_com_buf_1[m_local_date],g_thread_addr + (uint64_t)m_local_date);
                        }
                        else{
                            EXPECT_EQ(hb_mem_import_com_buf(&g_thread_com_buf_1[m_local_date - 1],&g_thread_com_buf_1[m_local_date]),0);
                            compare_import_common_buf(&g_thread_com_buf_1[m_local_date - 1],&g_thread_com_buf_1[m_local_date]);
                            common_set_buf_thread(&g_thread_com_buf_1[m_local_date],g_thread_addr + (uint64_t)m_local_date);
                        }
                        g_thread_flag_num += 1;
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
            else{
                while(1){
                    if (m_local_date == g_thread_flag_num){
                        EXPECT_EQ(hb_mem_import_com_buf(&g_com_buf,&g_thread_com_buf_1[m_local_date]),0);
                        compare_import_common_buf(&g_com_buf,&g_thread_com_buf_1[m_local_date]);
                        common_set_buf_thread(&g_thread_com_buf_1[m_local_date],g_thread_addr + (uint64_t)m_local_date);
                        g_thread_flag_num += 1;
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
            test_info(TAG,"info: Multi thread[%d] ended",m_local_date);
            return NULL;
        }

        //Multi thread serial parallel import
        TEST_F(ClassHbmemPoolOs,share_pool_multi_thread_serial_parallel_import){
            pthread_t m_multi_thread_whole_process[P_OR_T_NUM];
            int m_date[P_OR_T_NUM];
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM,g_size,g_flags,&g_share_pool),0);
            EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&g_com_buf),0);
            for (int32_t m_i = 0; m_i < P_OR_T_NUM; m_i++){
                m_date[m_i] = m_i;
                pthread_create(&m_multi_thread_whole_process[m_i], NULL, multi_thread_share_pool_serial_parallel_import, (void *)&m_date[m_i]);
            }
            for (int32_t m_i = 0; m_i < P_OR_T_NUM; m_i++){
                pthread_join(m_multi_thread_whole_process[m_i],NULL);
            }
            EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)g_com_buf.virt_addr),0);
            for (int32_t m_i = 0; m_i < P_OR_T_NUM; m_i++){
                EXPECT_EQ(hb_mem_free_buf(g_thread_com_buf_1[m_i].fd),0);
            }
            EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //main process secure destroy pool
        TEST_F(ClassHbmemPoolOs,share_pool_main_process_secure_destroy_pool){
            hb_mem_common_buf_t m_local_com_buf;
            mult_proc_data_t_common m_send_com;
            mult_proc_data_t_common m_rcv_com;
            EXPECT_EQ(hb_mem_module_open(), 0);
            if (g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM,g_size,g_flags,&g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_send_com.buf),0);
                creat_fifo(0,1);
                op_fifo_common(0,1,0,&m_send_com);
                op_fifo_common(0,1,1,&m_rcv_com);
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)(m_send_com.buf.virt_addr)),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);

            }
            else{
                op_fifo_common(0,1,1,&m_rcv_com);
                EXPECT_EQ(hb_mem_import_com_buf(&m_rcv_com.buf,&m_local_com_buf),0);
                compare_import_common_buf(&m_rcv_com.buf,&m_local_com_buf);
                EXPECT_EQ(hb_mem_free_buf(m_local_com_buf.fd),0);
                op_fifo_common(0,1,0,&m_rcv_com);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //main process abnormal destroy pool
        TEST_F(ClassHbmemPoolOs,share_pool_main_process_abnormal_destroy_pool){
            hb_mem_common_buf_t m_local_com_buf;
            mult_proc_data_t_common m_date_com;
            mult_proc_data_t_common m_read_date_com;
            EXPECT_EQ(hb_mem_module_open(), 0);
            if (g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM,g_size,g_flags,&g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_date_com.buf),0);
                creat_fifo(0,1);
                op_fifo_common(0,1,0,&m_date_com);//write 0-1
                op_fifo_common(0,1,1,&m_read_date_com);//read 0-1
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_date_com.buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),HB_MEM_ERR_POOL_BUSY);
                op_fifo_common(0,1,0,&m_read_date_com);//write 0-1
                op_fifo_common(0,1,1,&m_read_date_com);//read 0-1
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            }
            else{
                op_fifo_common(0,1,1,&m_read_date_com);//read 0-1
                EXPECT_EQ(hb_mem_import_com_buf(&m_read_date_com.buf,&m_local_com_buf),0);
                compare_import_common_buf(&m_read_date_com.buf,&m_local_com_buf);
                op_fifo_common(0,1,0,&m_read_date_com);//write 0-1
                op_fifo_common(0,1,1,&m_read_date_com);//read 0-1
                EXPECT_EQ(hb_mem_free_buf(m_local_com_buf.fd),0);
                op_fifo_common(0,1,0,&m_read_date_com);//write 0-1
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //multi process verify equality alloc free alloc
        TEST_F(ClassHbmemPoolOs,share_pool_multi_process_verify_equality_alloc_free_alloc){
            hb_mem_common_buf_t m_local_com_buf;
            mult_proc_data_t_common m_date_com_0;
            mult_proc_data_t_common m_date_com_1;
            mult_proc_data_t_common m_read_date_com;
            uint64_t m_vaddr;
            EXPECT_EQ(hb_mem_module_open(), 0);
            if (g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_share_pool_create(2,g_size,g_flags,&g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_date_com_0.buf),0);
                creat_fifo(0,1);
                op_fifo_common(0,1,0,&m_date_com_0);//write 0-1
                op_fifo_common(0,1,1,&m_read_date_com);//read 0-1
                m_vaddr = (uint64_t)m_date_com_0.buf.virt_addr;
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_date_com_0.buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_date_com_1.buf),0);
                EXPECT_NE(m_vaddr,(uint64_t)m_date_com_1.buf.virt_addr);
                op_fifo_common(0,1,0,&m_read_date_com);//write 0-1
                op_fifo_common(0,1,1,&m_read_date_com);//read 0-1
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_date_com_0.buf),0);
                EXPECT_EQ(m_vaddr,(uint64_t)m_date_com_0.buf.virt_addr);
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_date_com_0.buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_date_com_1.buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            }
            else{
                op_fifo_common(0,1,1,&m_read_date_com);//read 0-1
                EXPECT_EQ(hb_mem_import_com_buf(&m_read_date_com.buf,&m_local_com_buf),0);
                compare_import_common_buf(&m_read_date_com.buf,&m_local_com_buf);
                op_fifo_common(0,1,0,&m_read_date_com);//write 0-1
                op_fifo_common(0,1,1,&m_read_date_com);//read 0-1
                EXPECT_EQ(hb_mem_free_buf(m_local_com_buf.fd),0);
                op_fifo_common(0,1,0,&m_read_date_com);//write 0-1
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify multi process alloc and get
        TEST_F(ClassHbmemPoolOs,share_pool_verify_multi_process_alloc_and_get){
            hb_mem_common_buf_t m_com_buf[g_hbmem_num];
            hb_mem_share_pool_t m_local_share_pool;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_share_pool_create(g_hbmem_num,g_size,g_flags,&g_share_pool),0);
            EXPECT_EQ(hb_mem_share_pool_get_info(g_share_pool.fd,&m_local_share_pool),0);
            check_share_pool_get(&g_share_pool,&m_local_share_pool);
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_buf[m_i]),0);
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf[m_i].virt_addr),0);
            }
            EXPECT_EQ(hb_mem_share_pool_get_info(g_share_pool.fd,&m_local_share_pool),0);
            check_share_pool_get(&g_share_pool,&m_local_share_pool);
            EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //verify multi process alloc and wr
        TEST_F(ClassHbmemPoolOs,share_pool_verify_multi_process_alloc_and_wr){
            hb_mem_common_buf_t m_com_buf[g_hbmem_num];
            hb_mem_share_pool_t m_local_share_pool;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_share_pool_create(g_hbmem_num,g_size,g_flags,&g_share_pool),0);
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_buf[m_i]),0);
                memset(m_com_buf[m_i].virt_addr,g_thread_addr,m_com_buf[m_i].size);
                test_info(TAG,"info: g_com_buf.virt_addr = %d",m_com_buf[m_i].virt_addr[0]);
            }
            for (int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf[m_i].virt_addr),0);
            }
            EXPECT_EQ(hb_mem_share_pool_get_info(g_share_pool.fd,&m_local_share_pool),0);
            check_share_pool_get(&g_share_pool,&m_local_share_pool);
            EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            EXPECT_EQ(hb_mem_module_close(),0);
        }


        //multi process Serial parallel share buf
        TEST_F(ClassHbmemPoolOs,ten_process_secure_serial_parallel){
            EXPECT_EQ(hb_mem_module_open(),0);
            mult_proc_data_t_common m_src_mem;
            mult_proc_data_t_common m_local_mem;
            if (g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_src_mem.buf),0);
                random_data_common(&m_src_mem);
                //2: main creat fifos
                for(uint32_t m_i = 0; m_i < P_OR_T_NUM; m_i++){
                    creat_fifo(0,m_i);
                    creat_fifo(m_i,0);
                    if(m_i > 0){
                        creat_fifo(m_i-1,m_i);
                        creat_fifo(m_i,m_i-1);
                    }
                }
                if (g_hbmem_get_way == 0){
                    for(uint32_t m_i = 1; m_i < P_OR_T_NUM; m_i++){
                        op_fifo_common(0,m_i,0,&m_src_mem);//write 0 -1
                        op_fifo_common(0,m_i,1,&m_local_mem);//read 1 -0
                        m_src_mem.base = m_local_mem.base;
                        EXPECT_EQ(compare_data_common(&m_src_mem),0);
                    }
                }
                else{
                    op_fifo_common(0,1,0,&m_src_mem);//write 0 -1
                    op_fifo_common(P_OR_T_NUM-1,0,1,&m_local_mem);//read 1 -0
                    m_src_mem.base = m_local_mem.base;
                    EXPECT_EQ(compare_data_common(&m_src_mem),0);
                }
                for(uint32_t m_i = 1; m_i < P_OR_T_NUM; m_i++){
                    op_fifo_common(0,m_i,0,&m_src_mem);//write 0 -1
                }
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_src_mem.buf.virt_addr),0);
                // usleep(1000);
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            }
            else{
                //case_switch == 0
                if (g_hbmem_get_way == 0){
                    //fifo
                    op_fifo_common(0,g_hbmem_pid,1,&m_src_mem);//read 0 -1
                    test_info(TAG,"info: g_hbmem_pid[%d] read fifo ok",g_hbmem_pid);
                    hb_mem_import_com_buf(&m_src_mem.buf,&m_local_mem.buf);
                    m_local_mem.base = m_src_mem.base;
                    EXPECT_EQ(compare_data_common(&m_local_mem),0);
                    //SET BUF
                    random_data_common(&m_local_mem);
                    //SET FIFO
                    op_fifo_common(0,g_hbmem_pid,0,&m_local_mem);//write 0 -1
                }
                else //case_switch == 1
                {
                    op_fifo_common(g_hbmem_pid-1, g_hbmem_pid,1,&m_src_mem);
                    hb_mem_import_com_buf(&m_src_mem.buf,&m_local_mem.buf);
                    m_local_mem.base = m_src_mem.base;
                    EXPECT_EQ(compare_data_common(&m_local_mem),0);
                    //SET BUF
                    random_data_common(&m_local_mem);
                    op_fifo_common(g_hbmem_pid,(g_hbmem_pid == P_OR_T_NUM-1)? 0 : g_hbmem_pid+1,0,&m_local_mem);//write 0 -1
                }
                EXPECT_EQ(hb_mem_free_buf(m_local_mem.buf.fd),0);
                op_fifo_common(0,g_hbmem_pid,1,&m_src_mem);//read 0 -1 =====end flag
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //main process abnormal exit
        TEST_F(ClassHbmemPoolOs,share_pool_main_process_abnormal_exit){
            int32_t m_break = 0;
            hb_mem_common_buf_t m_local_com_buf;
            mult_proc_data_t_common m_date_com;
            EXPECT_EQ(hb_mem_module_open(),0);
            if (g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_date_com.buf),0);
                creat_fifo(0,1);
                op_fifo_common(0,1,0,&m_date_com);
                while(1){
                    usleep(1000);
                    if (m_break > 1000000){
                        test_err(TAG,"while timeout, please check code");
                        break;
                    }
                    m_break++;
                }
            }
            else{
                op_fifo_common(0,1,1,&m_date_com);
                hb_mem_import_com_buf(&m_date_com.buf,&m_local_com_buf);
                compare_import_common_buf(&m_date_com.buf,&m_local_com_buf);
                EXPECT_EQ(abnormal_process_exit(),0);
                EXPECT_EQ(hb_mem_free_buf(m_local_com_buf.fd),0);
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //child process abnormal exit
        TEST_F(ClassHbmemPoolOs,share_pool_child_process_abnormal_exit){
            int32_t m_break = 0;
            hb_mem_common_buf_t m_local_com_buf;
            mult_proc_data_t_common m_date_com;
            EXPECT_EQ(hb_mem_module_open(),0);
            if (g_hbmem_pid == 0){
                EXPECT_EQ(hb_mem_share_pool_create(P_OR_T_NUM, g_size, g_flags, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_date_com.buf),0);
                creat_fifo(0,1);
                op_fifo_common(0,1,0,&m_date_com);
                EXPECT_EQ(abnormal_process_exit(),0);
                EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_date_com.buf.virt_addr),0);
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
            }
            else{
                op_fifo_common(0,1,1,&m_date_com);
                hb_mem_import_com_buf(&m_date_com.buf,&m_local_com_buf);
                compare_import_common_buf(&m_date_com.buf,&m_local_com_buf);
                while(1){
                    usleep(1000);
                    if (m_break > 1000000){
                        test_err(TAG,"while timeout, please check code");
                        break;
                    }
                    m_break++;
                }
            }
            EXPECT_EQ(hb_mem_module_close(),0);
        }

        //whole process
        TEST_F(ClassHbmemPoolOs,single_process_all_workflow){
            for(int32_t m_i = 0; m_i < g_hbmem_num; m_i++){
                hb_mem_share_pool_t m_get_local_pool;
                hb_mem_common_buf_t m_com_buf[g_hbmem_num];
                EXPECT_EQ(hb_mem_module_open(),0);
                EXPECT_EQ(hb_mem_share_pool_create(g_hbmem_num, g_size, g_flags, &g_share_pool),0);
                EXPECT_EQ(hb_mem_share_pool_get_info(g_share_pool.fd,&m_get_local_pool),0);
                check_share_pool_get(&g_share_pool,&m_get_local_pool);
                for(int32_t m_j = 0; m_j < g_hbmem_num; m_j++){
                    EXPECT_EQ(hb_mem_share_pool_alloc_buf(g_share_pool.fd,&m_com_buf[m_j]),0);
                    memset(m_com_buf[m_j].virt_addr,g_thread_addr,m_com_buf[m_j].size);
                    EXPECT_EQ(m_com_buf[m_j].virt_addr[0],g_thread_addr);
                }
                EXPECT_EQ(hb_mem_share_pool_get_info(g_share_pool.fd,&m_get_local_pool),0);
                check_share_pool_get(&g_share_pool,&m_get_local_pool);
                for(int32_t m_j = 0; m_j < g_hbmem_num; m_j++){
                    EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf[m_j].virt_addr),0);
                }
                EXPECT_EQ(hb_mem_share_pool_get_info(g_share_pool.fd,&m_get_local_pool),0);
                check_share_pool_get(&g_share_pool,&m_get_local_pool);
                EXPECT_EQ(hb_mem_share_pool_destroy(g_share_pool.fd),0);
                EXPECT_EQ(hb_mem_module_close(),0);
            }
        }
    }
}
