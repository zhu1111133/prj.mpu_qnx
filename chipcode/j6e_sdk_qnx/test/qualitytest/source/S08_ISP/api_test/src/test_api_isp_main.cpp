#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <argp.h>
#include <unistd.h>
#include <pthread.h>
#include <iostream>

#include <gtest/gtest.h>

#include "test_api_isp_src.h"

vio_test_context_t vio_ctx = { 0 };
isp_pipeline_ctx_t isp_pipe_ctx = { 0 };

using namespace ::testing;

struct argp_option options[] = {
    { "vpm_cfg_file",     'v', "STR", 0, "vpm cfg file path" },
    { "cam_cfg_file",     'c', "STR", 0, "cam cfg file path" },
    { "cam_index",        'i', "NUM", 0, "index in cam cfg file" },
    { "vio_pipe_mask",    'm', "NUM", 0, "enabled vio pipe mask" },
    { "cam_port_mask",    'n', "NUM", 0, "enabled cam port mask" },
    { "need_dump",        'd', "NUM", 0, "store data to a file" },
    { "hbplayer_show",    'p', "NUM", 0, "the data is sent to hbplayer for display" },
    { "get_data_loops",   'g', "NUM", 0, "gets the number of data frames" },
    { "run_time",         't', "NUM", 0, "Get data run time" },
    { "thread_mask",      'T', "NUM", 0, "the number of threads to execute" },
    { 0 }
};

static int parse_opt(int key, char *arg, struct argp_state *state) {
    switch (key) {
        case 'v': {
            vio_ctx.vpm_cfg_file = arg;
            break;
        }
        case 'c': {
            vio_ctx.cam_cfg_file = arg;
            break;
        }
        case 'i': {
            vio_ctx.cam_index = atoi(arg);
            break;
        }
        case 'm': {
            vio_ctx.vio_pipe_mask = atoi(arg);
            break;
        }
        case 'n': {
            vio_ctx.cam_port_mask = atoi(arg);
            break;
        }
        case 'd': {
            vio_ctx.need_dump = atoi(arg);
            break;
        }
        case 'p': {
            vio_ctx.hbplayer_show = atoi(arg);
            break;
        }
        case 'g': {
            vio_ctx.get_data_loops = atoi(arg);
            break;
        }
        case 't': {
            vio_ctx.run_time = atoi(arg);
            break;
        }
        case 'T': {
            isp_pipe_ctx.thread_mask = atoi(arg);
            break;
        }
        default:
            break;
    }
    return 0;    //must have returned 0
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);

    struct argp argp = { options, parse_opt, 0, 0 };

    // Parse command line arguments
    argp_parse(&argp, argc, argv, 0, 0, 0);

    return RUN_ALL_TESTS();
}
