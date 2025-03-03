/**
 * @file test_hbmem_queue.cpp
 * @author kun.xu (kun.xu@horizon.cc)
 * @brief hbmem queue function verify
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
    namespace hbmem_queue_test{
        class ClassHbmemQueueOs: public :: testing::Test{
            protected:
                ClassHbmemQueueOs(){
                }
                ~ClassHbmemQueueOs(){
                }
        };

        static int32_t g_slot = 0;
        static uint64_t g_unique_id;
        static uint64_t g_startTime, g_endTime;
        static int g_flags_t = 0;
        hb_mem_common_buf_t g_com_buf;
        hb_mem_common_buf_t g_com_in_buf;
        hb_mem_common_buf_t g_com_out_buf;
        hb_mem_graphic_buf_t g_graph_buf;
        hb_mem_graphic_buf_t g_graph_in_buf;
        hb_mem_graphic_buf_t g_graph_out_buf;

        //inter_thread_sharing_dequeue
        void* thread_queue_1_0(void *arg){
            MemList *m_att_list = (MemList*)arg;
            while(1){
                if(g_flags_t == 0){
                    if(strcmp(g_hbmem_buf_flag,"com") == 0){
                        for (int i = 0; i < QUEUE_BUF_CNT; i++){
                            EXPECT_EQ(hb_mem_dequeue_buf(&m_att_list->queue, &m_att_list->slot_array[i], &g_com_out_buf, m_att_list->timeout), 0);
                        }
                    }
                    else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                        for (int i = 0; i < QUEUE_BUF_CNT; i++){
                            EXPECT_EQ(hb_mem_dequeue_buf(&m_att_list->queue, &m_att_list->slot_array[i], &g_graph_out_buf, m_att_list->timeout), 0);
                        }
                    }
                    break;
                }
            }
            test_info(TAG,"info: This is the dequeue in %s_buf",g_hbmem_buf_flag);
            g_flags_t++;
            return NULL;
        }

        //inter_thread_sharing_queue
        void* thread_queue_1_1(void *arg){
            MemList *m_att_list = (MemList*)arg;
            while(1){
                if(g_flags_t == 1){
                    if(strcmp(g_hbmem_buf_flag,"com") == 0){
                        for (int i = 0; i < QUEUE_BUF_CNT; ++i){
                            EXPECT_EQ(hb_mem_queue_buf(&m_att_list->queue, m_att_list->slot_array[i], &g_com_in_buf), 0);
                        }
                    }
                    else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                        for (int i = 0; i < QUEUE_BUF_CNT; ++i){
                            EXPECT_EQ(hb_mem_queue_buf(&m_att_list->queue, m_att_list->slot_array[i], &g_graph_in_buf), 0);
                        }
                    }
                    break;
                }
            }
            test_info(TAG,"info: This is the queue in %s_buf",g_hbmem_buf_flag);
            g_flags_t++;
            return NULL;
        }

        //inter_thread_sharing_request
        void* thread_queue_1_2(void *arg){
            MemList *m_att_list = (MemList*)arg;
            while(1){
                if(g_flags_t == 2){
                    if(strcmp(g_hbmem_buf_flag,"com") == 0){
                        for (int i = 0; i < QUEUE_BUF_CNT; ++i){
                            EXPECT_EQ(hb_mem_request_buf(&m_att_list->queue, &m_att_list->slot_array[i], &g_com_out_buf, m_att_list->timeout), 0);
                        }
                    }
                    else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                        for (int i = 0; i < QUEUE_BUF_CNT; ++i){
                            EXPECT_EQ(hb_mem_request_buf(&m_att_list->queue, &m_att_list->slot_array[i], &g_graph_out_buf, m_att_list->timeout), 0);
                        }
                    }
                    break;
                }
            }
            test_info(TAG,"info: This is the request in %s_buf",g_hbmem_buf_flag);
            g_flags_t++;
            return NULL;
        }

        //inter_thread_sharing_release
        void* thread_queue_1_3(void *arg){
            MemList *m_att_list = (MemList*)arg;
            while(1){
                if(g_flags_t == 3){
                    for (int i = 0; i < QUEUE_BUF_CNT; ++i){
                        EXPECT_EQ(hb_mem_release_buf(&m_att_list->queue, m_att_list->slot_array[i]), 0);
                    }
                    break;
                }
            }
            test_info(TAG,"info: This is the release in %s_buf",g_hbmem_buf_flag);
            return NULL;
        }

         //verify multi thread operate one interface separately
        TEST_F(ClassHbmemQueueOs,hbmem_os_queue_1){
            MemList m_att_list;
            m_att_list.queue.count = QUEUE_BUF_CNT;
            m_att_list.queue.unique_id = g_unique_id;
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                m_att_list.queue.item_size = sizeof(g_com_in_buf);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                m_att_list.queue.item_size = sizeof(g_graph_in_buf);
            }
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_create_buf_queue(&m_att_list.queue), 0);
            pthread_t thread_id[4];
            test_info(TAG,"info: This is the main");
            pthread_create(&thread_id[0], NULL, thread_queue_1_0, (void*)&m_att_list);
            pthread_create(&thread_id[1], NULL, thread_queue_1_1, (void*)&m_att_list);
            pthread_create(&thread_id[2], NULL, thread_queue_1_2, (void*)&m_att_list);
            pthread_create(&thread_id[3], NULL, thread_queue_1_3, (void*)&m_att_list);
            for (int i = 0; i < 4; i++){
                pthread_join(thread_id[i], NULL);
            }
            EXPECT_EQ(hb_mem_destroy_buf_queue(&m_att_list.queue), 0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //TestMemQueue1
        static void *thread_queue_dequeue(void *arg){
            hb_mem_buf_queue_t *m_queue = (hb_mem_buf_queue_t*)arg;
            int64_t m_timeout = -1;
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                for (uint32_t i = 0; i < m_queue->count + 1; i++){
                    EXPECT_EQ(hb_mem_dequeue_buf(m_queue, &g_slot, &g_com_out_buf, m_timeout), 0);
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                for (uint32_t i = 0; i < m_queue->count + 1; i++){
                    EXPECT_EQ(hb_mem_dequeue_buf(m_queue, &g_slot, &g_graph_out_buf, m_timeout), 0);
                }
            }
            test_info(TAG,"info: This is the dequeue in %s_buf",g_hbmem_buf_flag);
            return NULL;
        }

        //TestMemQueue2
        static void* thread_queue_cancel(void *arg){
            hb_mem_buf_queue_t *m_queue = (hb_mem_buf_queue_t*)arg;
            sleep(10);
            EXPECT_EQ(hb_mem_cancel_buf(m_queue, g_slot), 0);
            test_info(TAG,"info: This is the cancel in %s_buf",g_hbmem_buf_flag);
            return NULL;
        }

        //TestMemQueue3
        static void* thread_queue_request(void *arg){
            MemList *m_att_list = (MemList *)arg;
            m_att_list->timeout = -1;
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                for (int i = 0; i < 11; i++){
                    test_info(TAG,"info: request queue.unique_id:%lu,timeout:%ld",m_att_list->queue.unique_id, m_att_list->timeout);
                    EXPECT_EQ(hb_mem_request_buf(&m_att_list->queue, &m_att_list->slot_array[i], &g_com_out_buf, m_att_list->timeout), 0);
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                for (int i = 0; i < 11; i++){
                    test_info(TAG,"info: request queue.unique_id:%lu,timeout:%ld",m_att_list->queue.unique_id, m_att_list->timeout);
                    EXPECT_EQ(hb_mem_request_buf(&m_att_list->queue, &m_att_list->slot_array[i], &g_graph_out_buf, m_att_list->timeout), 0);
                }
            }
            return NULL;
        }

        static void* thread_queue_loop1(void *arg){
            MemList1 *m_att_list = (MemList1*)arg;
            int m_ret = m_att_list->queue.count;
            m_ret = m_ret / THREAD_ID_CONS;
            hb_mem_common_buf_t m_com_out_buf[m_ret];
            hb_mem_graphic_buf_t m_graph_out_buf[m_ret];
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                for (int i = 0; i < m_ret; i++){
                    EXPECT_EQ(hb_mem_request_buf(&m_att_list->queue, &m_att_list->slot_array[i], &m_com_out_buf[i], m_att_list->timeout), 0);
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                for (int i = 0; i < m_ret; i++){
                    EXPECT_EQ(hb_mem_request_buf(&m_att_list->queue, &m_att_list->slot_array[i], &m_graph_out_buf[i], m_att_list->timeout), 0);
                }
            }
            return NULL;
        }

        static void* thread_queue_loop2(void *arg){
            MemList1 *m_att_list = (MemList1*)arg;
            int m_ret = m_att_list->queue.count;
            m_ret = m_ret / THREAD_ID_PROD;
            hb_mem_common_buf_t m_com_out_buf[m_ret];
            hb_mem_common_buf_t m_com_in_buf[m_ret];
            hb_mem_graphic_buf_t m_graph_out_buf[m_ret];
            hb_mem_graphic_buf_t m_graph_in_buf[m_ret];
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                for (int i = 0; i < m_ret; i++){
                    EXPECT_EQ(hb_mem_dequeue_buf(&m_att_list->queue, &m_att_list->slot_array[i], &m_com_out_buf[i], m_att_list->timeout), 0);
                }
                for (int i = 0; i < m_ret; i++){
                    EXPECT_EQ(hb_mem_queue_buf(&m_att_list->queue, m_att_list->slot_array[i], &m_com_in_buf[i]), 0);
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                for (int i = 0; i < m_ret; i++){
                    EXPECT_EQ(hb_mem_dequeue_buf(&m_att_list->queue, &m_att_list->slot_array[i], &m_graph_out_buf[i], m_att_list->timeout), 0);
                }
                for (int i = 0; i < m_ret; i++){
                    EXPECT_EQ(hb_mem_queue_buf(&m_att_list->queue, m_att_list->slot_array[i], &m_graph_in_buf[i]), 0);
                }
            }
            return NULL;
        }



        //verify multi thread dequeue and queue
        TEST_F(ClassHbmemQueueOs, hbmem_os_queue_2){
            MemList1 m_att_list;
            int m_ret = THREAD_ID_PROD + THREAD_ID_CONS;
            MemList1 m_att_list2[m_ret];
            m_att_list.queue.count = QUEUE_SLOT_CNT;
            m_att_list.queue.unique_id = g_unique_id;
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                m_att_list.queue.item_size = sizeof(g_com_in_buf);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                m_att_list.queue.item_size = sizeof(g_graph_in_buf);
            }
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_create_buf_queue(&m_att_list.queue), 0);
            test_info(TAG,"info: queue.count:%d",m_att_list.queue.count);
            for (int i = 0; i < m_ret; i++){
                m_att_list2[i]=m_att_list;
            }
            pthread_t thread_id[m_ret];
            for (int i = 0; i < THREAD_ID_PROD; i++){
                pthread_create(&thread_id[i], NULL, thread_queue_loop2, (void*)&m_att_list2[i]);
                test_info(TAG,"info: start producer thread: %ld",thread_id[i]);
            }
            for (int i = 0; i < THREAD_ID_PROD; i++){
                pthread_join(thread_id[i], NULL);
                test_info(TAG,"info: producer thread: %ld, ended",thread_id[i]);
            }
            for (int i = THREAD_ID_PROD; i < m_ret; i++){
                pthread_create(&thread_id[i], NULL, thread_queue_loop1, (void*)&m_att_list2[i]);
                test_info(TAG,"info: start consumer thread: %ld",thread_id[i]);
            }
            for (int i = THREAD_ID_PROD; i < m_ret; i++){
                pthread_join(thread_id[i], NULL);
                test_info(TAG,"info: consumer thread: %ld, ended",thread_id[i]);
            }
            EXPECT_EQ(hb_mem_destroy_buf_queue(&m_att_list.queue), 0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //verify dequeue buf and timeout lt 0
        TEST_F(ClassHbmemQueueOs, hbmem_os_queue_3){
            hb_mem_buf_queue_t m_queue;
            m_queue.count = QUEUE_BUF_CNT;
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                m_queue.item_size = sizeof(g_com_in_buf);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                m_queue.item_size = sizeof(g_graph_in_buf);
            }
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_create_buf_queue(&m_queue), 0);
            pthread_t thread_id[2];
            pthread_create(&thread_id[0], NULL, thread_queue_dequeue, (void*)&m_queue);
            pthread_create(&thread_id[1], NULL, thread_queue_cancel, (void*)&m_queue);
            pthread_join(thread_id[0], NULL);
            pthread_join(thread_id[1], NULL);
            EXPECT_EQ(hb_mem_destroy_buf_queue(&m_queue), 0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //verify dequeue buf and timeout eq 0
        TEST_F(ClassHbmemQueueOs, hbmem_os_queue_4){
            hb_mem_buf_queue_t m_queue;
            m_queue.count = QUEUE_BUF_CNT;
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                m_queue.item_size = sizeof(g_com_in_buf);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                m_queue.item_size = sizeof(g_graph_in_buf);
            }
            int64_t m_timeout = 0;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_create_buf_queue(&m_queue), 0);
            for (int i = 0; i < QUEUE_BUF_CNT + 2; i++){
                if (i < QUEUE_BUF_CNT){
                    if(strcmp(g_hbmem_buf_flag,"com") == 0){
                        g_startTime = get_time_us();
                        EXPECT_EQ(hb_mem_dequeue_buf(&m_queue, &g_slot, &g_com_out_buf, m_timeout),0);
                        g_endTime = get_time_us();
                    }
                    else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                        g_startTime = get_time_us();
                        EXPECT_EQ(hb_mem_dequeue_buf(&m_queue, &g_slot, &g_graph_out_buf, m_timeout),0);
                        g_endTime = get_time_us();
                    }
                    int m_ret = g_endTime - g_startTime;
                    if (m_ret > 10000){
                        test_err(TAG,"test %d time hbmem_os_queue_4 FAILED;",i);
                    }
                }
                else{
                    if(strcmp(g_hbmem_buf_flag,"com") == 0){
                        EXPECT_EQ(hb_mem_dequeue_buf(&m_queue, &g_slot, &g_com_out_buf, m_timeout),HB_MEM_ERR_QUEUE_NO_AVAILABLE_SLOT);
                    }
                    else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                        EXPECT_EQ(hb_mem_dequeue_buf(&m_queue, &g_slot, &g_graph_out_buf, m_timeout),HB_MEM_ERR_QUEUE_NO_AVAILABLE_SLOT);
                    }
                }
            }
            EXPECT_EQ(hb_mem_destroy_buf_queue(&m_queue), 0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //verify dequeue buf and timeout gt 0
        TEST_F(ClassHbmemQueueOs, hbmem_os_queue_5){
            hb_mem_buf_queue_t m_queue;
            EXPECT_EQ(hb_mem_module_open(), 0);
            m_queue.count = QUEUE_BUF_CNT;
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                m_queue.item_size = sizeof(g_com_in_buf);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                m_queue.item_size = sizeof(g_graph_in_buf);
            }
            int64_t m_timeout = 100;
            EXPECT_EQ(hb_mem_create_buf_queue(&m_queue), 0);
            for (int i = 0; i < QUEUE_BUF_CNT + 2; i++){
                if (i < QUEUE_BUF_CNT){
                    if(strcmp(g_hbmem_buf_flag,"com") == 0){
                        g_startTime = get_time_us();
                        EXPECT_EQ(hb_mem_dequeue_buf(&m_queue, &g_slot, &g_com_out_buf, m_timeout),0);
                        g_endTime = get_time_us();
                    }
                    else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                        g_startTime = get_time_us();
                        EXPECT_EQ(hb_mem_dequeue_buf(&m_queue, &g_slot, &g_graph_out_buf, m_timeout),0);
                        g_endTime = get_time_us();
                    }
                }
                else{
                    if(strcmp(g_hbmem_buf_flag,"com") == 0){
                        EXPECT_EQ(hb_mem_dequeue_buf(&m_queue, &g_slot, &g_com_out_buf, m_timeout),HB_MEM_ERR_TIMEOUT);
                    }
                    else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                        EXPECT_EQ(hb_mem_dequeue_buf(&m_queue, &g_slot, &g_graph_out_buf, m_timeout),HB_MEM_ERR_TIMEOUT);
                    }
                }
                int m_ret = g_endTime - g_startTime;
                if (i <100){
                    if (m_ret > 100000){
                        test_err(TAG,"test %d time hbmem_os_queue_5 FAILED;",i);
                    }
                }
                else{
                    test_info(TAG,"info: test %d times hbmem_os_queue_5 time:%d;",i, m_ret);
                    if (m_ret < 100000){
                        test_err(TAG,"test %d time hbmem_os_queue_5 FAILED;",i);
                    }
                }
            }
            EXPECT_EQ(hb_mem_destroy_buf_queue(&m_queue), 0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //verify request buf and timeout lt 0
        TEST_F(ClassHbmemQueueOs, hbmem_os_queue_6){
            MemList m_att_list;
            m_att_list.queue.count = QUEUE_BUF_CNT;
            m_att_list.queue.unique_id = g_unique_id;
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                m_att_list.queue.item_size = sizeof(g_com_in_buf);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                m_att_list.queue.item_size = sizeof(g_graph_in_buf);
            }
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_create_buf_queue(&m_att_list.queue), 0);
            test_info(TAG,"info: create queue.unique_id:%lu",m_att_list.queue.unique_id);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                for (int i = 0; i < QUEUE_BUF_CNT; i++){
                    EXPECT_EQ(hb_mem_dequeue_buf(&m_att_list.queue, &m_att_list.slot_array[i], &g_com_out_buf, m_att_list.timeout), 0);
                }
                for (int i = 0; i < 10; i++){
                    EXPECT_EQ(hb_mem_queue_buf(&m_att_list.queue, m_att_list.slot_array[i], &g_com_in_buf), 0);
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                for (int i = 0; i < QUEUE_BUF_CNT; i++){
                    EXPECT_EQ(hb_mem_dequeue_buf(&m_att_list.queue, &m_att_list.slot_array[i], &g_graph_out_buf, m_att_list.timeout), 0);
                }
                for (int i = 0; i < 10; i++){
                    EXPECT_EQ(hb_mem_queue_buf(&m_att_list.queue, m_att_list.slot_array[i], &g_graph_in_buf), 0);
                }
            }
            pthread_t thread_id[2];
            pthread_create(&thread_id[0], NULL, thread_queue_request, (void*)&m_att_list);
            pthread_create(&thread_id[1], NULL, thread_queue_cancel, (void*)&m_att_list);
            pthread_join(thread_id[0], NULL);
            pthread_join(thread_id[1], NULL);
            EXPECT_EQ(hb_mem_destroy_buf_queue(&m_att_list.queue), 0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //verify request buf and timeout eq 0
        TEST_F(ClassHbmemQueueOs, hbmem_os_queue_7){
            hb_mem_buf_queue_t m_queue;
            int64_t m_timeout = 0;
            int32_t m_slot_array[QUEUE_BUF_CNT];
            m_queue.count = QUEUE_BUF_CNT;
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                m_queue.item_size = sizeof(g_com_in_buf);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                m_queue.item_size = sizeof(g_graph_in_buf);
            }
            m_queue.unique_id = g_unique_id;
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_create_buf_queue(&m_queue), 0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                for (uint32_t i = 0; i < m_queue.count; i++){
                    EXPECT_EQ(hb_mem_dequeue_buf(&m_queue, &m_slot_array[i], &g_com_out_buf, m_timeout), 0);
                }
                for (uint32_t i = 0; i < m_queue.count; i++){
                    EXPECT_EQ(hb_mem_queue_buf(&m_queue, m_slot_array[i], &g_com_in_buf), 0);
                }
                for (uint32_t i = 0; i < m_queue.count + 2; i++){
                    if (i < m_queue.count){
                        g_startTime = get_time_us();
                        EXPECT_EQ(hb_mem_request_buf(&m_queue, &m_slot_array[i], &g_com_out_buf, m_timeout),0);
                        g_endTime = get_time_us();
                        int ret = g_endTime - g_startTime;
                        if (ret > 10000){
                            test_err(TAG,"test %d time hbmem_os_queue_7 FAILED", i);
                        }
                    }
                    else{
                        EXPECT_EQ(hb_mem_request_buf(&m_queue, &m_slot_array[i], &g_com_out_buf, m_timeout),HB_MEM_ERR_QUEUE_NO_AVAILABLE_SLOT);
                    }
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                for (uint32_t i = 0; i < m_queue.count; i++){
                    EXPECT_EQ(hb_mem_dequeue_buf(&m_queue, &m_slot_array[i], &g_graph_out_buf, m_timeout), 0);
                }
                for (uint32_t i = 0; i < m_queue.count; i++){
                    EXPECT_EQ(hb_mem_queue_buf(&m_queue, m_slot_array[i], &g_graph_in_buf), 0);
                }
                for (uint32_t i = 0; i < m_queue.count + 2; i++){
                    if (i < m_queue.count){
                        g_startTime = get_time_us();
                        EXPECT_EQ(hb_mem_request_buf(&m_queue, &m_slot_array[i], &g_graph_out_buf, m_timeout),0);
                        g_endTime = get_time_us();
                        int ret = g_endTime - g_startTime;
                        if (ret > 10000){
                            test_err(TAG,"test %d time hbmem_os_queue_7 FAILED", i);
                        }
                    }
                    else{
                        EXPECT_EQ(hb_mem_request_buf(&m_queue, &m_slot_array[i], &g_graph_out_buf, m_timeout),HB_MEM_ERR_QUEUE_NO_AVAILABLE_SLOT);
                    }
                }
            }
            EXPECT_EQ(hb_mem_destroy_buf_queue(&m_queue), 0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //verify request buf and timeout gt 0
        TEST_F(ClassHbmemQueueOs, hbmem_os_queue_8){
            hb_mem_buf_queue_t m_queue;
            int64_t m_timeout = 100;
            EXPECT_EQ(hb_mem_module_open(), 0);
            m_queue.count = QUEUE_BUF_CNT;
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                m_queue.item_size = sizeof(g_com_in_buf);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                m_queue.item_size = sizeof(g_graph_in_buf);
            }
            m_queue.unique_id = g_unique_id;
            int32_t slot_array[QUEUE_BUF_CNT];
            EXPECT_EQ(hb_mem_create_buf_queue(&m_queue), 0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                for (uint32_t i = 0; i < m_queue.count; i++){
                    EXPECT_EQ(hb_mem_dequeue_buf(&m_queue, &slot_array[i], &g_com_out_buf, m_timeout), 0);
                }
                for (uint32_t i = 0; i < m_queue.count; i++){
                    EXPECT_EQ(hb_mem_queue_buf(&m_queue, slot_array[i], &g_com_in_buf), 0);
                }
                for (uint32_t i = 0; i < m_queue.count + 2; i++){
                    if (i < m_queue.count){
                        g_startTime = get_time_us();
                        EXPECT_EQ(hb_mem_request_buf(&m_queue, &slot_array[i], &g_com_out_buf, m_timeout),0);
                        g_endTime = get_time_us();
                        int m_ret = g_endTime - g_startTime;
                        if (i <100){
                            if (m_ret > 100000){
                                test_err(TAG,"test %d times hbmem_os_queue_8 FAILED", i);
                            }
                        }
                        else{
                            test_info(TAG,"info: test %d times hbmem_os_queue_8 time:%d", i, m_ret);
                            if (m_ret < 100000){
                                test_err(TAG,"test %d times hbmem_os_queue_8 FAILED", i);
                            }
                        }
                    }
                    else{
                        EXPECT_EQ(hb_mem_request_buf(&m_queue, &slot_array[i], &g_com_out_buf, m_timeout),HB_MEM_ERR_TIMEOUT);
                    }
                }
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                for (uint32_t i = 0; i < m_queue.count; i++){
                    EXPECT_EQ(hb_mem_dequeue_buf(&m_queue, &slot_array[i], &g_graph_out_buf, m_timeout), 0);
                }
                for (uint32_t i = 0; i < m_queue.count; i++){
                    EXPECT_EQ(hb_mem_queue_buf(&m_queue, slot_array[i], &g_graph_in_buf), 0);
                }
                for (uint32_t i = 0; i < m_queue.count + 2; i++){
                    if (i < m_queue.count){
                        g_startTime = get_time_us();
                        EXPECT_EQ(hb_mem_request_buf(&m_queue, &slot_array[i], &g_graph_out_buf, m_timeout),0);
                        g_endTime = get_time_us();
                        int m_ret = g_endTime - g_startTime;
                        if (i <100){
                            if (m_ret > 100000){
                                test_err(TAG,"test %d times hbmem_os_queue_8 FAILED", i);
                            }
                        }
                        else{
                            test_info(TAG,"info: test %d times hbmem_os_queue_8 time:%d", i, m_ret);
                            if (m_ret < 100000){
                                test_err(TAG,"test %d times hbmem_os_queue_8 FAILED", i);
                            }
                        }
                    }
                    else{
                        EXPECT_EQ(hb_mem_request_buf(&m_queue, &slot_array[i], &g_graph_out_buf, m_timeout),HB_MEM_ERR_TIMEOUT);
                    }
                }
            }
            EXPECT_EQ(hb_mem_destroy_buf_queue(&m_queue), 0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //abnormal: request after queue the same slot
        TEST_F(ClassHbmemQueueOs, hbmem_os_queue_9){
            hb_mem_buf_queue_t m_queue;
            int64_t m_timeout = 0;
            m_queue.count = QUEUE_BUF_CNT;
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                m_queue.item_size = sizeof(g_com_in_buf);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                m_queue.item_size = sizeof(g_graph_in_buf);
            }
            m_queue.unique_id = g_unique_id;
            int32_t slot_array[QUEUE_BUF_CNT + 1];
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_create_buf_queue(&m_queue), 0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                for (uint32_t i = 0; i < m_queue.count; i++){
                    EXPECT_EQ(hb_mem_dequeue_buf(&m_queue, &slot_array[i], &g_com_out_buf, m_timeout), 0);
                }
                for (uint32_t i = 0; i < m_queue.count; i++){
                    EXPECT_EQ(hb_mem_queue_buf(&m_queue, slot_array[i], &g_com_in_buf), 0);
                }
                EXPECT_EQ(hb_mem_request_buf(&m_queue, &slot_array[QUEUE_BUF_CNT], &g_com_out_buf, m_timeout),0);
                EXPECT_EQ(hb_mem_queue_buf(&m_queue, slot_array[QUEUE_BUF_CNT], &g_com_out_buf), HB_MEM_ERR_QUEUE_WRONG_SLOT);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                for (uint32_t i = 0; i < m_queue.count; i++){
                    EXPECT_EQ(hb_mem_dequeue_buf(&m_queue, &slot_array[i], &g_graph_out_buf, m_timeout), 0);
                }
                for (uint32_t i = 0; i < m_queue.count; i++){
                    EXPECT_EQ(hb_mem_queue_buf(&m_queue, slot_array[i], &g_graph_in_buf), 0);
                }
                EXPECT_EQ(hb_mem_request_buf(&m_queue, &slot_array[QUEUE_BUF_CNT], &g_graph_out_buf, m_timeout),0);
                EXPECT_EQ(hb_mem_queue_buf(&m_queue, slot_array[QUEUE_BUF_CNT], &g_graph_out_buf), HB_MEM_ERR_QUEUE_WRONG_SLOT);
            }
            EXPECT_EQ(hb_mem_destroy_buf_queue(&m_queue), 0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }

        //abnormal: release after queue the same slot
        TEST_F(ClassHbmemQueueOs, hbmem_os_queue_10){
            hb_mem_buf_queue_t m_queue;
            int64_t m_timeout = 0;
            m_queue.count = QUEUE_BUF_CNT;
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                m_queue.item_size = sizeof(g_com_in_buf);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                m_queue.item_size = sizeof(g_graph_in_buf);
            }
            m_queue.unique_id = g_unique_id;
            int32_t slot_array[QUEUE_BUF_CNT + 1];
            EXPECT_EQ(hb_mem_module_open(), 0);
            EXPECT_EQ(hb_mem_create_buf_queue(&m_queue), 0);
            if(strcmp(g_hbmem_buf_flag,"com") == 0){
                for (uint32_t i = 0; i < m_queue.count; i++){
                    EXPECT_EQ(hb_mem_dequeue_buf(&m_queue, &slot_array[i], &g_com_out_buf, m_timeout), 0);
                }
                for (uint32_t i = 0; i < m_queue.count; i++){
                    EXPECT_EQ(hb_mem_queue_buf(&m_queue, slot_array[i], &g_com_in_buf), 0);
                }
                EXPECT_EQ(hb_mem_request_buf(&m_queue, &slot_array[QUEUE_BUF_CNT], &g_com_out_buf, m_timeout),0);
                EXPECT_EQ(hb_mem_release_buf(&m_queue, slot_array[QUEUE_BUF_CNT]), 0);
                EXPECT_EQ(hb_mem_queue_buf(&m_queue, slot_array[QUEUE_BUF_CNT], &g_com_out_buf), HB_MEM_ERR_QUEUE_WRONG_SLOT);
            }
            else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
                for (uint32_t i = 0; i < m_queue.count; i++){
                    EXPECT_EQ(hb_mem_dequeue_buf(&m_queue, &slot_array[i], &g_graph_out_buf, m_timeout), 0);
                }
                for (uint32_t i = 0; i < m_queue.count; i++){
                    EXPECT_EQ(hb_mem_queue_buf(&m_queue, slot_array[i], &g_graph_in_buf), 0);
                }
                EXPECT_EQ(hb_mem_request_buf(&m_queue, &slot_array[QUEUE_BUF_CNT], &g_graph_out_buf, m_timeout),0);
                EXPECT_EQ(hb_mem_release_buf(&m_queue, slot_array[QUEUE_BUF_CNT]), 0);
                EXPECT_EQ(hb_mem_queue_buf(&m_queue, slot_array[QUEUE_BUF_CNT], &g_graph_out_buf), HB_MEM_ERR_QUEUE_WRONG_SLOT);
            }
            EXPECT_EQ(hb_mem_destroy_buf_queue(&m_queue), 0);
            EXPECT_EQ(hb_mem_module_close(), 0);
        }
    }
}
