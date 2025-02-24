#include <gtest/gtest.h>
#include <getopt.h>
#include <iostream>
#include <cstdlib>
#include "../../../../../../common/include/common_log.h"
using namespace ::testing;
using namespace ::std;
int clock_num; //-c
int64_t offset_num;//-o
int pps_id;//-p
int loop_num=1000;//-l
double freq_value;//-f

void print_usage(const char *prog) {
  printf("Usage: %s \n", prog);
  puts(
    "-c --clock_num\n"
    "   0:CLOCK_SYS_ID\n"
    "   1:CLOCK_PHC0_ID\n"
    "   2:CLOCK_PHC1_ID\n"
    "   3:CLOCK_PCIE0_ID\n"
    "   4:CLOCK_PCIE1_ID\n"
    "   5:CLOCK_EXRTC_32000_ID\n"
    "   6:CLOCK_EXRTC_32768_ID\n"
    "   7:CLOCK_ID_RESERVED\n"
    "-p --pps_id\n"
    "   0:/dev/pps0\n"
    "   1:/dev/pps1\n"
    "   2:/dev/pps2\n"
    "   3:/dev/pps3\n"
    "   4:/dev/pps4\n"
    "-s --pps_source\n"
    "   0:SNAPSHOT_SOURCE_RTC\n"
    "   1:SNAPSHOT_SOURCE_GPS_PPS\n"
    "   2:SNAPSHOT_SOURCE_LIDAR\n"
    "   3:SNAPSHOT_SOURCE_AP\n"
    "   4:SNAPSHOT_SOURCE_RESERVED\n"
    "-r --rtc_source\n"
    "   0:GIVEN_SOURCE_SOFTWARE\n"
    "   1:GIVEN_SOURCE_GPS_PPS\n"
    "   2:GIVEN_SOURCE_LIDAR\n"
    "   3:GIVEN_SOURCE_AP_SYNC\n"
    "   4:GIVEN_SOURCE_ETH\n"
    "   5:GIVEN_SOURCE_RESERVED\n"
    "-f --freq_value\n"
    "-o --offset_num\n"
    "-l --loop_num\n"
    "-h --help\n"
  );
  //exit(0);
}
void parse_opts(int argc, char* argv[]) {
  while(1) {
    static const char short_options[] = "c:o:p:l:f:h";
    static const option long_options[] = {
        {"clock_num",1,0,'c'},
        {"offset_num",1,0,'o'},
        {"pps_id",1,0,'p'},
        {"loop_num",1,0,'l'},
        {"freq_value",1,0,'f'},
        {"help",0,0,'h'},
        {NULL, 0, NULL, 0}
    };
    int cmd_ret;
    cmd_ret = getopt_long(argc, argv, short_options, long_options, NULL);
    if (-1 == cmd_ret) break;
    switch (cmd_ret)
    {
      case 'c':
        clock_num = atoi(optarg);
        cout << "clock_num=" << clock_num << endl;
        break;
      case 'o':
        offset_num = atoi(optarg);
        cout << "offset=" << offset_num << endl;
        break;
      case 'p':
        pps_id = atoi(optarg);
        cout << "pps_id=" << pps_id << endl;
        break;
      case 'l':
        loop_num = atoi(optarg);
        cout << "loop_num=" << loop_num << endl;
        break;
      case 'f':
        freq_value = atof(optarg);
        cout << "freq_value=" << freq_value << endl;
        break;
      case 'h':
      default:
        print_usage(argv[0]);
        exit(0);
      }
  }
}
int main(int argc, char* argv[]) {
  ::testing::InitGoogleTest(&argc, argv);
  parse_opts(argc, argv);
  return RUN_ALL_TESTS();
}
