#include <gtest/gtest.h>
#include <getopt.h>
#include <stdint.h>
#include <iostream>
#include "common_log.h"
#include "../common/ipc_func.h"
const char* hb_chan_name="";
int16_t hb_ipcf_size=0;
int16_t hb_count=1;
int16_t hb_instance_id=0;
uint8_t hb_lightCRC=0;
extern uint8_t hb_performance;
extern uint32_t hb_sendDelay;
extern uint32_t hb_chan_count;
void print_usage(const char *prog){
    printf("Usage: %s \n", prog);
    puts(
      "-a --hb_chan_name\n"
      "-b --hb_ipcf_size\n"
      "-c --hb_count\n"
      "-d --hb_instance_id\n"
      "-e --hb_chan_count\n"
      "-f --hb_sendDelay\n"
      "-l --hb_lightCRC\n"
      "-p --hb_performance\n"

      );
}
void parse_opts(int argc, char *argv[]){
     while (1) {
       static const char short_options[] = "a:b:c:d:e:f:l:p:";
       static const struct option long_options[] = {
            {"hb_chan_name",1,0,'a'},
            {"hb_ipcf_size",1,0,'b'},
            {"hb_count",1,0,'c'},
            {"hb_instance_id",1,0,'d'},
            {"hb_chan_count",1,0,'e'},
            {"hb_sendDelay",1,0,'f'},
            {"hb_lightCRC",1,0,'l'},
            {"hb_performance",1,0,'l'},
            {NULL,0,0,0},
       };
       int cmd_ret;
       cmd_ret = getopt_long(argc, argv, short_options, long_options, NULL);
       if (cmd_ret == -1){
            break;
        }
        switch (cmd_ret) {
            case 'a': hb_chan_name = optarg;break;
            case 'b': hb_ipcf_size = atoi(optarg);break;
            case 'c': hb_count = atoi(optarg);break;
            case 'd': hb_instance_id = atoi(optarg);break;
            case 'e': hb_chan_count = atoi(optarg);break;
            case 'f': hb_sendDelay = atoi(optarg);break;
            case 'l': hb_lightCRC = atoi(optarg);break;
            case 'p': hb_performance = atoi(optarg);break;
            default: print_usage(argv[0]);break;
        }
    }
}
int main(int argc, char* argv[]){

    parse_opts(argc, argv);
    testing::GTEST_FLAG(output) = "xml:";
        ::testing::InitGoogleTest(&argc, argv);
        return RUN_ALL_TESTS();
}
