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

uint64_t g_hbmem_size = 1024 * 1024 * 8;   //buf_size
int32_t g_hbmem_pid = 0;
char *g_hbmem_buf_flag = NULL;  //com_buf / share_pool_buf
int32_t g_hbmem_num = 10;

void print_usage(const char *prog){
    printf("Usage: %s \n", prog);
    puts(
        "-a --g_hbmem_size\n"
        "-b --g_hbmem_pid\n"
        );
}

void parse_opts(int argc, char *argv[]){
    while (1) {
        static const char short_options[] = "a:b:";
        static const struct option long_options[] = {
            {"g_hbmem_size",1,0,'a'},
            {"g_hbmem_pid",1,0,'b'},
            {NULL,0,0,0},
        };
        int cmd_ret;
        cmd_ret = getopt_long(argc, argv, short_options, long_options, NULL);
        if (cmd_ret == -1)
            break;
        switch (cmd_ret) {
            case 'a': g_hbmem_size = atoi(optarg);break;
            case 'b': g_hbmem_pid = atoi(optarg);break;
            default: print_usage(argv[0]);break;
        }
    }
}

int main(int argc, char* argv[]){
    parse_opts(argc, argv);
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

