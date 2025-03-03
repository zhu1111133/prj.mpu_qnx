#include <gtest/gtest.h>
#include <getopt.h>
#include <stdint.h>
#include <iostream>
// #include <gmock/gmock.h>
#include "common_log.h"

using namespace ::testing;

int32_t hb_instance = 0;
int32_t hb_chanId = 0;
uint32_t hb_size = 0;
int32_t hb_cfg_timeout = 0;
int32_t hb_trans_flags = 0;
int32_t hb_mbox_id = 0;
uint64_t hb_data_local_addr = 0;
uint64_t hb_data_remote_addr = 0;

void print_usage(const char *prog){
    printf("Usage: %s \n", prog);
    puts(
      "-t --hb_cfg_timeout\n"
      "-f --hb_trans_flags\n"
      "-m --hb_mbox_id\n"
      "-l --hb_data_local_addr\n"
      "-r --hb_data_remote_addr\n"
      "-i --hb_instance\n"
      "-c --hb_chanId\n"
      );

}
void parse_opts(int argc, char *argv[]){
     while (1) {
       static const char short_options[] = "t:f:m:l:r:i:c:";
       static const struct option long_options[] = {
            {"hb_cfg_timeout",1,0,'t'},
            {"hb_trans_flags",1,0,'f'},
            {"hb_mbox_id",1,0,'m'},
            {"hb_data_local_addr",1,0,'l'},
            {"hb_data_remote_addr",1,0,'r'},
            {"hb_instance",1,0,'i'},
            {"hb_chanId",1,0,'c'},
            {NULL,0,0,0},
       };
       int cmd_ret;
       cmd_ret = getopt_long(argc, argv, short_options, long_options, NULL);

       if (cmd_ret == -1){
            break;
        }
        switch (cmd_ret) {
            case 't': hb_cfg_timeout = atoi(optarg);break;
            case 'f': hb_trans_flags = strtol(optarg,NULL,16);;break;
            case 'm': hb_mbox_id = atoi(optarg);break;
            case 'l': hb_data_local_addr = strtol(optarg,NULL,16);break;
            case 'r': hb_data_remote_addr = strtol(optarg,NULL,16);break;
            case 'i': hb_instance = atoi(optarg);break;
            case 'c': hb_chanId = atoi(optarg);break;
            default: print_usage(argv[0]);break;
        }
    }
}

int main(int argc, char* argv[]){
    testing::GTEST_FLAG(catch_exceptions) = 1;
    parse_opts(argc, argv);
    testing::GTEST_FLAG(output) = "xml:";
        ::testing::InitGoogleTest(&argc, argv);
        return RUN_ALL_TESTS();
}
