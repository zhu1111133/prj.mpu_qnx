#include <gtest/gtest.h>
#include <getopt.h>
#include <iostream>

#include "hb_vpm_data_info.h"
#include "hb_vin_data_info.h"
#include "hb_vio_interface.h"
#include "hb_mem_mgr.h"

#include "vio_log.h"

char* vpm_cfg_file = NULL;
char* cam_cfg_file = NULL;
int pipe_mask = 0;
int test_loops = 1000;

static void test_parse_opts(int argc, char* argv[]) {
    int cmd_ret;
    while (1) {
        static const char short_opts[] = "v:c:m:l:";
        static const struct option long_opts[] = {
                {"vpm_cfg_file",            1, 0, 'v'},
                {"cam_cfg_file",            1, 0, 'c'},
                {"pipe_mask",               1, 0, 'm'},
                {"loops",                   1, 0, 'l'},
                {NULL,                      0, 0, 0},
        };
        cmd_ret = getopt_long(argc, argv, short_opts, long_opts, NULL);
        if (cmd_ret == -1) {
            break;
        }
        switch (cmd_ret) {
        case 'v':
            vpm_cfg_file = optarg;
            break;
        case 'c':
            cam_cfg_file = optarg;
            break;
        case 'm':
            pipe_mask = atoi(optarg);
            break;
        case 'l':
            test_loops = atoi(optarg);
            break;
        default:
            test_vio_info("%d", argc);
            break;
        }
    }
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    test_parse_opts(argc, argv);
    return RUN_ALL_TESTS();
}
