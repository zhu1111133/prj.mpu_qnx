/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <getopt.h>
#include <stdint.h>
#include <iostream>
#include <gtest/gtest.h>
#include "include/common.h"

using namespace ::testing;

int32_t g_hbmem_num = 10;   //Number of cycles
char *g_hbmem_buf_flag = NULL;  //com_buf / graph_buf / share_pool_buf / graph_buf_group
int32_t g_hbmem_pid = 0;  //pid
int32_t g_hbmem_get_way = 0; //fd or vaddr

void print_usage(const char *prog){
    printf("Usage: %s \n", prog);
    puts(
        "-a --g_hbmem_num\n"
        "-b --g_hbmem_buf_flag\n"
        "-c --g_hbmem_pid\n"
        "-d --g_hbmem_get_way\n"
        );
}

void parse_opts(int argc, char *argv[]){
    while (1) {
        static const char short_options[] = "a:b:c:d:e:";
        static const struct option long_options[] = {
            {"g_hbmem_num",1,0,'a'},
            {"g_hbmem_buf_flag",1,0,'b'},
            {"g_hbmem_pid",1,0,'c'},
            {"g_hbmem_get_way",1,0,'d'},
            {NULL,0,0,0},
        };
        int cmd_ret;
        cmd_ret = getopt_long(argc, argv, short_options, long_options, NULL);
        if (cmd_ret == -1)
            break;
        switch (cmd_ret) {
            case 'a': g_hbmem_num = atoi(optarg);break;
            case 'b': g_hbmem_buf_flag = optarg;break;
            case 'c': g_hbmem_pid = atoi(optarg);break;
            case 'd': g_hbmem_get_way = atoi(optarg);break;
            default: print_usage(argv[0]);break;
        }
    }
}

int main(int argc, char* argv[]){
    parse_opts(argc, argv);
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

