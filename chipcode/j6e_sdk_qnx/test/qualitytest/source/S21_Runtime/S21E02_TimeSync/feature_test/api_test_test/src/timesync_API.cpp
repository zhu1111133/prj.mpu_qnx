#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <stdint.h>
#include <iostream>
#include <gtest/gtest.h>
#include "../../../../../../common/include/common_log.h"
#include "hobot_clock_hal.h"

#define NS_PER_SEC_1 1000000000
#define MAX_PPS_PATH 32
#define TAG "TimesyncFatiguedTest"
#define TIMEOUT_S 600


extern int clock_num; //-c
extern int64_t offset_num;//-o
extern int pps_id;//-p
extern int loop_num;//-l
extern double freq_value;//-f

namespace timesync{
  namespace api_test{

    class TimesyncFatiguedTest: public :: testing::Test{
      protected:
        timesyncClock* hb_clock = nullptr;
        timesynClockID clock_id;
        struct timespec ts;
        double current_freq;
        timesyncPPS hb_pps;
        pps_info_t infobuf;
        struct timespec snapshot;

        TimesyncFatiguedTest(){
          // You can do set-up work for each test here.
          hb_clock = new timesyncClock;
          clock_id = static_cast<timesynClockID>(clock_num);
        }
        ~TimesyncFatiguedTest(){
          // You can do clean-up work that doesn't throw exceptions here.
          if (hb_clock != nullptr){
              delete(hb_clock);
              hb_clock = nullptr;
          }
        }
    };

        TEST_F(TimesyncFatiguedTest, get_current_time_loop){
          ASSERT_EQ(timesyncOpenClock(clock_id, hb_clock), 0);

          for(int i = 0; i < loop_num; i++){
              ASSERT_EQ(timesyncGetCurrentTime(hb_clock, &ts), 0);
              test_verbose(TAG,"Get time is second = %ld, nanosecond = %ld\n", ts.tv_sec, ts.tv_nsec);
          }
          ASSERT_EQ(timesyncCloseClock(hb_clock), 0);
        }

        TEST_F(TimesyncFatiguedTest, set_current_time_loop){
          struct timespec init_ts;
          struct timespec cur_ts;

          ASSERT_EQ(timesyncOpenClock(clock_id, hb_clock), 0);

          //get-set-get, tv_nsec - 100 each round
          for(int i = 0; i < loop_num; i++){
            ASSERT_EQ(timesyncGetCurrentTime(hb_clock, &init_ts), 0);
            test_verbose(TAG,"Get time is second = %ld, nanosecond = %ld\n", init_ts.tv_sec, init_ts.tv_nsec);

            init_ts.tv_sec  -= 10;
            init_ts.tv_nsec -= 100;

            ASSERT_EQ(timesyncSetCurrentTime(hb_clock, &init_ts), 0);
            test_verbose(TAG,"Set time is second = %ld, nanosecond = %ld\n", init_ts.tv_sec, init_ts.tv_nsec);

            ASSERT_EQ(timesyncGetCurrentTime(hb_clock, &cur_ts), 0);
            test_verbose(TAG,"Get time is second = %ld, nanosecond = %ld after set\n", cur_ts.tv_sec, cur_ts.tv_nsec);

            ASSERT_EQ(init_ts.tv_sec, cur_ts.tv_sec);
          }

          ASSERT_EQ(timesyncCloseClock(hb_clock), 0);
        }

        TEST_F(TimesyncFatiguedTest, set_clock_freq_loop){
          // Initial frequency from external parameter
          const double initialFreq = freq_value;
          ASSERT_EQ(timesyncOpenClock(clock_id, hb_clock), 0);

          for (int i = 0; i < loop_num; ++i) {
            // Set the frequency
            int32_t SetFreqResult = timesyncSetClockFreq(hb_clock, initialFreq - i * 100);
            ASSERT_EQ(SetFreqResult, 0);
            test_verbose(TAG,"Set frequency: %f\n", initialFreq - i * 100);

            // Get the frequency
            int32_t GetFreqResult = timesyncGetClockFreq(hb_clock, &current_freq);
            ASSERT_EQ(GetFreqResult, 0);
            test_verbose(TAG,"Get frequency: %f\n", current_freq);
            double tolerance = 0.02; // Define an acceptable tolerance
		        ASSERT_NEAR(current_freq, initialFreq - i * 100, tolerance);
          }

            ASSERT_EQ(timesyncCloseClock(hb_clock), 0);
        }

        TEST_F(TimesyncFatiguedTest, fetch_time_loop){
          char pps_path[MAX_PPS_PATH] = {0};
          // /dev/pps
          snprintf(pps_path, MAX_PPS_PATH, "/dev/pps%d", pps_id);
          test_verbose(TAG,"open pps_path=%s\n", pps_path);

          ASSERT_EQ(timesyncOpenClock(clock_id, hb_clock), 0);
          ASSERT_EQ(timesyncOpenPPS(pps_path, &hb_pps), 0);

          for(int i = 0; i < loop_num; i++){
            ASSERT_EQ(timesyncFetchPPS(&hb_pps, &infobuf), 0);
            ASSERT_EQ(timesyncGetClockSnapshotTime(hb_clock, &snapshot), 0);
            test_verbose(TAG,"Snapshot time is second = %ld, nanosecond = %ld\n", snapshot.tv_sec, snapshot.tv_nsec);
          }

          ASSERT_EQ(timesyncClosePPS(&hb_pps), 0);
          ASSERT_EQ(timesyncCloseClock(hb_clock), 0);
        }

        TEST_F(TimesyncFatiguedTest, Complete_Process_loop){
          struct timespec local_time, remote_time, start_time, current_time;
          timesyncClock phc0_clock, rtc_clock;
          timesyncPPS rtc_pps;
          int64_t offset;
          double phc0_freq;
          //int elapsed_time;
          time_t elapsed_time;
          char pps_path[MAX_PPS_PATH] = {0};
          // /dev/pps
          snprintf(pps_path, MAX_PPS_PATH, "/dev/pps%d", pps_id);
          test_verbose(TAG,"open pps_path=%s\n", pps_path);

          for (int i = 0; i < loop_num; i++) {
            test_verbose(TAG,"====================test loop %d====================\n",i);
            ASSERT_EQ(timesyncOpenClock(CLOCK_PHC0_ID, &phc0_clock), 0);
            ASSERT_EQ(timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock), 0);
            ASSERT_EQ(timesyncOpenPPS(pps_path, &rtc_pps), 0);
            ASSERT_EQ(timesyncSetClockSnapshotSource(&phc0_clock, SNAPSHOT_SOURCE_RTC), 0);
            ASSERT_EQ(timesyncClockGeneratePPS(&phc0_clock, 1), 0);
            ASSERT_EQ(timesyncGetClockFreq(&phc0_clock, &phc0_freq), 0);
            ASSERT_EQ(timesyncSetClockFreq(&phc0_clock, phc0_freq), 0);

            if (loop_num == 1) {
            // If loop time is 1, execute the while(1) loop, manual stop
              clock_gettime(CLOCK_REALTIME, &start_time);

              while (1) {
                ASSERT_EQ(timesyncFetchPPS(&rtc_pps, &infobuf), 0);
                ASSERT_EQ(timesyncGetClockSnapshotTime(&rtc_clock, &remote_time), 0);
                ASSERT_EQ(timesyncGetClockSnapshotTime(&phc0_clock, &local_time), 0);

                offset = (remote_time.tv_sec - local_time.tv_sec) * NS_PER_SEC_1 + remote_time.tv_nsec - local_time.tv_nsec;
                ASSERT_EQ(timesyncAdjClockTime(&phc0_clock, offset), 0);

                clock_gettime(CLOCK_REALTIME, &current_time);
                elapsed_time = current_time.tv_sec - start_time.tv_sec;
                if (elapsed_time >= TIMEOUT_S) {
                  break;
                }
              }
            }
            else {
              // If the loop time is not 1, execute the for loop
              ASSERT_EQ(timesyncFetchPPS(&rtc_pps, &infobuf), 0);
              ASSERT_EQ(timesyncGetClockSnapshotTime(&rtc_clock, &remote_time), 0);
              ASSERT_EQ(timesyncGetClockSnapshotTime(&phc0_clock, &local_time), 0);

              offset = (remote_time.tv_sec - local_time.tv_sec) * NS_PER_SEC_1 + remote_time.tv_nsec - local_time.tv_nsec;
              ASSERT_EQ(timesyncAdjClockTime(&phc0_clock, offset), 0);
            }

            ASSERT_EQ(timesyncClosePPS(&rtc_pps), 0);
            ASSERT_EQ(timesyncCloseClock(&phc0_clock), 0);
            ASSERT_EQ(timesyncCloseClock(&rtc_clock), 0);
          }
        }

    } //namespace
} //namespace
