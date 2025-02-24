#include <getopt.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <iostream>
#include <pthread.h>
#include <fcntl.h>
#include <getopt.h>
#include <sys/time.h>
// #include <hb_ipc_interface.h>
#include "gtest/gtest.h"
#include "common_log.h"
#include "diagnose_api_test.h"

#define TAG "[DiagnoseUerspaceTest]"
using namespace std;
#define TEST_CYCLE_NUM 3

static uint16_t module_id = ModuleId_AcoreDiag1;
static uint16_t event_id = 1;
static uint8_t event_level = 1;
static uint8_t event_status = 1;
static uint16_t fchm_id = 1;
static uint16_t fchm_err_code = 2;
// static uint8_t flags = 0;
static uint8_t payload[MAX_PAYLOAD_SIZE] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
static uint16_t timeout = 0;
static uint8_t core = 1;
// static int32_t instance=14;
// diag_event_level report_event_level = NCF_LEVEL;
// diag_event_status report_event_status = EventStaSuccess;

void msleep(unsigned int ms)
{
	struct timeval tval;
	tval.tv_sec = ms / 1000;
	tval.tv_usec = (ms * 1000) % 1000000;
	select(0, NULL, NULL, NULL, &tval);
}

void *os_diagnose_send_hardware_event_thread(void *thread_id)
{
  uint16_t id = *(uint16_t *)thread_id;
  test_verbose(TAG, "this is thread %d \n", id);
  int32_t ret=0;
  uint8_t event_status_thread = 2;
  struct fchm_err fchm_info;
  fchm_info.fchm_err_code = 2;
  test_verbose(TAG, "hb_send_hardware_event: send hardware event cycle");
  if(id>2)
  module_id = id + 1;
  if(id == 0)
    event_level = 2;
  else
    event_level = 1;
  
  for (int i = 1; i <= FchmId_Cpu_Mp2; i++){
    fchm_info.fchm_id = i;
    fchm_info.fchm_fault_sequence = 1;
    for (int j = 1; j < EventId_Max; j++){
      event_id = j;
      fchm_info.fchm_fault_sequence += 1;
      for (event_status_thread = 2; event_status_thread >0; event_status_thread--){
        ret = hb_send_hardware_event(module_id, event_id, event_level, event_status_thread, &fchm_info);
        EXPECT_EQ(ret,0);
        if(ret != 0)
          test_err(TAG, "send event hardware: module_id=%d, event_id=%d, event_level=%d, event_status_thread=%d, fchm_id=%d, fchm_err_code=%d, fchm_fault_sequence=%d\n", module_id,event_id,event_level,event_status_thread,fchm_info.fchm_id,fchm_info.fchm_err_code,fchm_info.fchm_fault_sequence);
        if(timeout != 0)
          msleep(timeout);
      }
    }
  }
  
  pthread_exit(NULL);
}

void *os_diagnose_send_hardware_event_payload_thread(void *thread_id)
{
  uint16_t id = *(uint16_t *)thread_id;
  test_verbose(TAG, "this is thread %d \n", id);
  int32_t ret=0;
  uint8_t event_status_thread = 2;
  struct fchm_err fchm_info;
  fchm_info.fchm_err_code = 2;
  test_verbose(TAG, "hb_send_hardware_event_payload: send hardware event cycle");
  module_id = id + 1;
  if(id == 0)
    event_level = 2;
  else
    event_level = 1;

  for (int i = 1; i <= FchmId_Cpu_Mp2; i++){
    fchm_info.fchm_id = i;
    fchm_info.fchm_fault_sequence = 1;
    for (int j = 1; j < EventId_Max; j++){
      event_id = j;
      fchm_info.fchm_fault_sequence += 1;
      for (event_status_thread = 2; event_status_thread >0; event_status_thread--){
        ret = hb_send_hardware_event_payload(module_id, event_id, event_level, event_status_thread, &fchm_info, payload);
        EXPECT_EQ(ret,0);
        if(ret != 0)
          test_err(TAG, "send event hardware: module_id=%d, event_id=%d, event_level=%d, event_status_thread=%d, fchm_id=%d, fchm_err_code=%d, fchm_fault_sequence=%d\n", module_id,event_id,event_level,event_status_thread,fchm_info.fchm_id,fchm_info.fchm_err_code,fchm_info.fchm_fault_sequence);
        if(timeout != 0)
          msleep(timeout);
      }
    }
  }
  
  pthread_exit(NULL);
}

void *os_diagnose_send_software_event_thread(void *thread_id)
{
  uint16_t id = *(uint16_t *)thread_id;
  test_verbose(TAG, "this is thread %d \n", id);
  int32_t ret=0;
  uint8_t event_status_thread = 2;
  test_verbose(TAG, "hb_send_software_event: send software event cycle");
  module_id = id + 1;
  if(id == 0)
    event_level = 2;
  else
    event_level = 1;

  for (int i = 0; i < TEST_CYCLE_NUM; i++){
    for (int j = 1; j < EventId_Max; j++){
      event_id = j;
      for (event_status_thread = 2; event_status_thread >0; event_status_thread--){
        ret = hb_send_software_event(module_id, event_id, event_level, event_status_thread);
        EXPECT_EQ(ret,0);
        if(ret != 0)
          test_err(TAG, "send software event: module_id=%d, event_id=%d, event_level=%d, event_status_thread=%d\n", module_id,event_id,event_level,event_status_thread);
        if(timeout != 0)
          msleep(timeout);
      }
    }
  }
  
  pthread_exit(NULL);
}

void *os_diagnose_send_software_event_payload_thread(void *thread_id)
{
  uint16_t id = *(uint16_t *)thread_id;
  test_verbose(TAG, "this is thread %d \n", id);
  int32_t ret=0;
  uint8_t event_status_thread = 2;
  test_verbose(TAG, "hb_send_hardware_event_payload: send software event cycle");
  module_id = id + 1;
  if(id == 0)
    event_level = 2;
  else
    event_level = 1;

  for (int i = 0; i < TEST_CYCLE_NUM; i++){
    for (int j = 1; j < EventId_Max; j++){
      event_id = j;
      for (event_status_thread = 2; event_status_thread >0; event_status_thread--){
        ret = hb_send_software_event_payload(module_id, event_id, event_level, event_status_thread, payload);
        EXPECT_EQ(ret,0);
        if(ret != 0)
          test_err(TAG, "send software event: module_id=%d, event_id=%d, event_level=%d, event_status_thread=%d\n", module_id,event_id,event_level,event_status_thread);
        if(timeout != 0)
          msleep(timeout);
      }
    }
  }

  pthread_exit(NULL);
}

void *os_diagnose_set_fchm_error_switch_thread(void *thread_id)
{
  uint16_t id = *(uint16_t *)thread_id;
  test_verbose(TAG, "this is thread %d \n", id);
  int32_t ret=0;
  enum fchm_turn_sta turn_state;
  fchm_err_code = id+1;
  test_verbose(TAG, "hb_set_fchm_error_switch: fchm_id cycle");

  for (int j = 0; j < TEST_CYCLE_NUM; j++){
    for (int i = 1; i <= FchmId_Cpu_Mp2; i++){
      fchm_id = i;
      turn_state = TURN_OFF_DETECTION;
      ret = hb_set_fchm_error_switch(fchm_id, fchm_err_code, turn_state);
      EXPECT_EQ(ret,0);
      if(ret != 0)
        test_err(TAG, "hb_set_fchm_error_switch: fchm_id=%d, fchm_err_code=%d, turn_state=%d\n", fchm_id, fchm_err_code, turn_state);

      turn_state = TURN_ON_DETECTION;
      ret = hb_set_fchm_error_switch(fchm_id, fchm_err_code, turn_state);
      EXPECT_EQ(ret,0);
      if(ret != 0)
        test_err(TAG, "hb_set_fchm_error_switch: fchm_id=%d, fchm_err_code=%d, turn_state=%d\n", fchm_id, fchm_err_code, turn_state);
    }
  }
  
  pthread_exit(NULL);
}

void *os_diagnose_set_fchm_answer_core_thread(void *thread_id)
{
  uint16_t id = *(uint16_t *)thread_id;
  test_verbose(TAG, "this is thread %d \n", id);
  int32_t ret=0;
  test_verbose(TAG, "hb_set_fchm_answer_core: cycle");
  enum fchm_answer_core answer_core;
  fchm_err_code = id+1;
  if(core == 1){
      answer_core = ACORE_ANS;
  }else if(core == 2){
    answer_core = RCORE_ANS;
  }else{
    test_err(TAG, "Input core error, the core must be 1 or 2");
    return NULL;
  }

  for (int i = 0; i < TEST_CYCLE_NUM; i++){
    for (int j = 1; j <= FchmId_Cpu_Mp2; j++){
      fchm_id = j;
      ret = hb_set_fchm_answer_core(fchm_id, fchm_err_code, answer_core);
      EXPECT_EQ(ret,0);
      if(ret != 0)
        test_err(TAG, "hb_set_fchm_answer_core: fchm_id=%d, fchm_err_code=%d, answer_core=%d\n", fchm_id, fchm_err_code, answer_core);
    }
    if(answer_core == ACORE_ANS){
      answer_core = RCORE_ANS;
    }else if(answer_core == RCORE_ANS){
      answer_core = ACORE_ANS;
    }
  }
  
  pthread_exit(NULL);
}

void *os_diagnose_send_event_thread(void *thread_id)
{
  uint16_t id = *(uint16_t *)thread_id;
  test_verbose(TAG, "this is thread %d \n", id);
  int32_t ret=0;
  uint8_t event_status_thread = 2;
  test_verbose(TAG, "hb_diag_send_event: send event cycle");
  module_id = id + 1;
  
  for (int i = 1; i <= TEST_CYCLE_NUM; i++)
  {
    for (int j = 1; j < EventId_Max; j++){
      event_id = j;
      for (event_status_thread = 2; event_status_thread >0; event_status_thread--){
        ret = hb_diag_send_event(module_id, event_id, event_status_thread);
        EXPECT_EQ(ret,0);
        if(ret != 0)
          test_err(TAG, "send event: module_id=%d, event_id=%d, event_status_thread=%d\n", module_id,event_id,event_status_thread);
        if(timeout != 0)
          msleep(timeout);
      }
    }
  }
  
  pthread_exit(NULL);
}

void *os_diagnose_send_event_payload_thread(void *thread_id)
{
  uint16_t id = *(uint16_t *)thread_id;
  test_verbose(TAG, "this is thread %d \n", id);
  int32_t ret=0;
  uint8_t event_status_thread = 2;
  test_verbose(TAG, "hb_diag_send_event_payload: send event cycle");
  module_id = id + 1;
  
  for (int i = 1; i <= TEST_CYCLE_NUM; i++)
  {
    for (int j = 1; j < EventId_Max; j++){
      event_id = j;
      for (event_status_thread = 2; event_status_thread >0; event_status_thread--){
        ret = hb_diag_send_event_payload(module_id, event_id, event_status_thread, payload);
        EXPECT_EQ(ret,0);
        if(ret != 0)
          test_err(TAG, "send event: module_id=%d, event_id=%d, event_status_thread=%d\n", module_id,event_id,event_status_thread);
        if(timeout != 0)
          msleep(timeout);
      }
    }
  }

  pthread_exit(NULL);
}

namespace diagnose{
  namespace{
    class test_diag_user_space_api: public :: testing::Test{
      protected:
        test_diag_user_space_api(){
            // You can do set-up work for each test here.
        }
        ~test_diag_user_space_api(){
            // You can do clean-up work that doesn't throw exceptions here.
        }

        void MySetUp(){
            
        }

        void MyTearDown(){

        }
    };
  } // namespace

    TEST_F(test_diag_user_space_api, hb_send_hardware_event_single){
      int32_t ret=0;
      struct fchm_err fchm_info;
      fchm_info.fchm_id = fchm_id;
      fchm_info.fchm_err_code = fchm_err_code;
      fchm_info.fchm_fault_sequence = 1;
      test_verbose(TAG, "hb_send_hardware_event: send hardware event");

      ret = hb_send_hardware_event(module_id, event_id, event_level, event_status, &fchm_info);
      EXPECT_EQ(ret,0);
      if(ret != 0)
        test_err(TAG, "send hardware event: module_id=%d, event_id=%d, event_level=%d, event_status=%d, fchm_id=%d, fchm_err_code=%d, fchm_fault_sequence=%d\n", module_id,event_id,event_level,event_status,fchm_info.fchm_id,fchm_info.fchm_err_code,fchm_info.fchm_fault_sequence);
    }

    TEST_F(test_diag_user_space_api, hb_send_hardware_event_cycle){
      int32_t ret=0;
      struct fchm_err fchm_info;
      fchm_info.fchm_err_code = 2;
      test_verbose(TAG, "hb_send_hardware_event: send hardware event cycle");
      
      for (int i = 1; i <= FchmId_Cpu_Mp2; i++){
        fchm_info.fchm_id = i;
        fchm_info.fchm_fault_sequence = 1;
        for (int j = 1; j < EventId_Max; j++){
          event_id = j;
          fchm_info.fchm_fault_sequence += 1;
          ret = hb_send_hardware_event(module_id, event_id, event_level, event_status, &fchm_info);
          EXPECT_EQ(ret,0);
          if(ret != 0)
            test_err(TAG, "send event hardware: module_id=%d, event_id=%d, event_level=%d, event_status=%d, fchm_id=%d, fchm_err_code=%d, fchm_fault_sequence=%d\n", module_id,event_id,event_level,event_status,fchm_info.fchm_id,fchm_info.fchm_err_code,fchm_info.fchm_fault_sequence);
          if(timeout != 0)
            msleep(timeout);
        }
      }
    }

    TEST_F(test_diag_user_space_api, hb_send_hardware_event_cycle_multithread){
      int32_t i,rc;
      pthread_t tids[8];
      int32_t data[8];
      test_verbose(TAG, "hb_send_hardware_event: send hardware event cycle multithread");
      
      for(i=0;i<8;i++){
          data[i] = i;
          rc =  pthread_create(&tids[i],NULL,os_diagnose_send_hardware_event_thread,(void *)(&data[i])); 
          if(rc){
            test_err(TAG, "error:failed creat pthread %d",i);
          }
      }

      for(i=0;i<8;i++){
        pthread_join(tids[i],NULL); 
      }
    }

    TEST_F(test_diag_user_space_api, hb_send_hardware_event_payload_single){
      int32_t ret=0;
      struct fchm_err fchm_info;
      fchm_info.fchm_id = fchm_id;
      fchm_info.fchm_err_code = fchm_err_code;
      fchm_info.fchm_fault_sequence = 1;
      test_verbose(TAG, "hb_send_hardware_event_payload: send hardware event + payload");

      ret = hb_send_hardware_event_payload(module_id, event_id, event_level, event_status, &fchm_info, payload);
      EXPECT_EQ(ret,0);
      if(ret != 0)
        test_err(TAG, "send hardware event: module_id=%d, event_id=%d, event_level=%d, event_status=%d, fchm_id=%d, fchm_err_code=%d, fchm_fault_sequence=%d\n", module_id,event_id,event_level,event_status,fchm_info.fchm_id,fchm_info.fchm_err_code,fchm_info.fchm_fault_sequence);
    }

    TEST_F(test_diag_user_space_api, hb_send_hardware_event_payload_cycle){
      int32_t ret=0;
      struct fchm_err fchm_info;
      fchm_info.fchm_err_code = 2;
      test_verbose(TAG, "hb_send_hardware_event_payload: send hardware event cycle");
      
      for (int i = 1; i <= FchmId_Cpu_Mp2; i++){
        fchm_info.fchm_id = i;
        fchm_info.fchm_fault_sequence = 1;
        for (int j = 1; j < EventId_Max; j++){
          event_id = j;
          fchm_info.fchm_fault_sequence += 1;
          ret = hb_send_hardware_event_payload(module_id, event_id, event_level, event_status, &fchm_info, payload);
          EXPECT_EQ(ret,0);
          if(ret != 0)
            test_err(TAG, "send event hardware: module_id=%d, event_id=%d, event_level=%d, event_status=%d, fchm_id=%d, fchm_err_code=%d, fchm_fault_sequence=%d\n", module_id,event_id,event_level,event_status,fchm_info.fchm_id,fchm_info.fchm_err_code,fchm_info.fchm_fault_sequence);
          if(timeout != 0)
            msleep(timeout);
        }
      }
    }

    TEST_F(test_diag_user_space_api, hb_send_hardware_event_payload_cycle_multithread){
      int32_t i,rc;
      pthread_t tids[8];
      int32_t data[8];
      test_verbose(TAG, "hb_send_hardware_event_payload: send hardware event cycle multithread");
      
      for(i=0;i<8;i++){
          data[i] = i;
          rc =  pthread_create(&tids[i],NULL,os_diagnose_send_hardware_event_payload_thread,(void *)(&data[i])); 
          if(rc){
            test_err(TAG, "error:failed creat pthread %d",i);
          }
      }

      for(i=0;i<8;i++){
        pthread_join(tids[i],NULL); 
      }
    }

    TEST_F(test_diag_user_space_api, hb_send_software_event_single){
      int32_t ret=0;
      test_verbose(TAG, "hb_send_software_event: send software event");

      ret = hb_send_software_event(module_id, event_id, event_level, event_status);
      EXPECT_EQ(ret,0);
      if(ret != 0)
        test_err(TAG, "send software event: module_id=%d, event_id=%d, event_level=%d, event_status=%d\n", module_id,event_id,event_level,event_status);
    }

    TEST_F(test_diag_user_space_api, hb_send_software_event_cycle){
      int32_t ret=0;
      test_verbose(TAG, "hb_send_software_event: send software event cycle");
      
      for (int i = 0; i < TEST_CYCLE_NUM; i++){
        for (int j = 1; j < EventId_Max; j++){
          event_id = j;
          ret = hb_send_software_event(module_id, event_id, event_level, event_status);
          EXPECT_EQ(ret,0);
          if(ret != 0)
            test_err(TAG, "send software event: module_id=%d, event_id=%d, event_level=%d, event_status=%d\n", module_id,event_id,event_level,event_status);
          if(timeout != 0)
            msleep(timeout);
        }
      }
    }

    TEST_F(test_diag_user_space_api, hb_send_software_event_cycle_multithread){
      int32_t i,rc;
      pthread_t tids[8];
      int32_t data[8];
      test_verbose(TAG, "hb_send_software_event: send software event cycle multithread");
      
      for(i=0;i<8;i++){
          data[i] = i;
          rc =  pthread_create(&tids[i],NULL,os_diagnose_send_software_event_thread,(void *)(&data[i])); 
          if(rc){
            test_err(TAG, "error:failed creat pthread %d",i);
          }
      }

      for(i=0;i<8;i++){
        pthread_join(tids[i],NULL); 
      }
    }

    TEST_F(test_diag_user_space_api, hb_send_software_event_payload_single){
      int32_t ret=0;
      test_verbose(TAG, "hb_send_software_event_payload: send software event + payload");

      ret = hb_send_software_event_payload(module_id, event_id, event_level, event_status, payload);
      EXPECT_EQ(ret,0);
      if(ret != 0)
        test_err(TAG, "send software event: module_id=%d, event_id=%d, event_level=%d, event_status=%d\n", module_id,event_id,event_level,event_status);
    }

    TEST_F(test_diag_user_space_api, hb_send_software_event_payload_cycle){
      int32_t ret=0;
      test_verbose(TAG, "hb_send_software_event_payload: send software event cycle");
      
      for (int i = 0; i < TEST_CYCLE_NUM; i++){
        for (int j = 1; j < EventId_Max; j++){
          event_id = j;
          ret = hb_send_software_event_payload(module_id, event_id, event_level, event_status, payload);
          EXPECT_EQ(ret,0);
          if(ret != 0)
            test_err(TAG, "send software event: module_id=%d, event_id=%d, event_level=%d, event_status=%d\n", module_id,event_id,event_level,event_status);
          if(timeout != 0)
            msleep(timeout);
        }
      }
    }

    TEST_F(test_diag_user_space_api, hb_send_software_event_payload_cycle_multithread){
      int32_t i,rc;
      pthread_t tids[8];
      int32_t data[8];
      test_verbose(TAG, "hb_send_software_event_payload: send software event cycle multithread");
      
      for(i=0;i<8;i++){
          data[i] = i;
          rc =  pthread_create(&tids[i],NULL,os_diagnose_send_software_event_payload_thread,(void *)(&data[i])); 
          if(rc){
            test_err(TAG, "error:failed creat pthread %d",i);
          }
      }

      for(i=0;i<8;i++){
        pthread_join(tids[i],NULL); 
      }
    }

    TEST_F(test_diag_user_space_api, hb_send_event_cycle_multithread){
      int32_t i,j,rc;
      pthread_t tids[12];
      int32_t data[12]={0,1,2,3,4,5,6,7,8,9,10,11};
      test_verbose(TAG, "hb_send_event: send event cycle multithread");

      for(i=0;i<12;i++){
        j = i/2;
        test_verbose(TAG, "i %d, j %d \n", i, j);
        switch(j){
          case 0:
            rc = pthread_create(&tids[i],NULL,os_diagnose_send_hardware_event_thread,(void *)(&data[i]));
            break;
          case 1:
            rc = pthread_create(&tids[i],NULL,os_diagnose_send_hardware_event_payload_thread,(void *)(&data[i])); 
            break;
          case 2:
            rc = pthread_create(&tids[i],NULL,os_diagnose_send_software_event_thread,(void *)(&data[i])); 
            break;
          case 3:
            rc = pthread_create(&tids[i],NULL,os_diagnose_send_software_event_payload_thread,(void *)(&data[i]));
            break;
          case 4:
            rc = pthread_create(&tids[i],NULL,os_diagnose_send_event_thread,(void *)(&data[i])); 
            break;
          case 5:
            rc = pthread_create(&tids[i],NULL,os_diagnose_send_event_payload_thread,(void *)(&data[i])); 
            break;
        }
        if(rc){
          test_err(TAG, "error:failed creat pthread %d",i);
        }
      }

      for(i=0;i<12;i++){
        pthread_join(tids[i],NULL); 
      }
    }

    TEST_F(test_diag_user_space_api, hb_set_fchm_error_switch_off_again){
      int32_t ret=0;
      enum fchm_turn_sta turn_state = TURN_OFF_DETECTION;
      test_verbose(TAG, "hb_set_fchm_error_switch: off again");

      ret = hb_set_fchm_error_switch(fchm_id, fchm_err_code, turn_state);
      EXPECT_EQ(ret,0);
      if(ret != 0)
        test_err(TAG, "off hb_set_fchm_error_switch: fchm_id=%d, fchm_err_code=%d, turn_state=%d\n", fchm_id, fchm_err_code, turn_state);
      
      ret = hb_set_fchm_error_switch(fchm_id, fchm_err_code, turn_state);
      EXPECT_EQ(ret,0);
      if(ret != 0)
        test_err(TAG, "off hb_set_fchm_error_switch: fchm_id=%d, fchm_err_code=%d, turn_state=%d\n", fchm_id, fchm_err_code, turn_state);
    }

    TEST_F(test_diag_user_space_api, hb_set_fchm_error_switch_on_again){
      int32_t ret=0;
      enum fchm_turn_sta turn_state = TURN_ON_DETECTION;
      test_verbose(TAG, "hb_set_fchm_error_switch: on again");
      
      ret = hb_set_fchm_error_switch(fchm_id, fchm_err_code, turn_state);
      EXPECT_EQ(ret,0);
      if(ret != 0)
        test_err(TAG, "on hb_set_fchm_error_switch: fchm_id=%d, fchm_err_code=%d, turn_state=%d\n", fchm_id, fchm_err_code, turn_state);
      
      ret = hb_set_fchm_error_switch(fchm_id, fchm_err_code, turn_state);
      EXPECT_EQ(ret,0);
      if(ret != 0)
        test_err(TAG, "on hb_set_fchm_error_switch: fchm_id=%d, fchm_err_code=%d, turn_state=%d\n", fchm_id, fchm_err_code, turn_state);
    }

    TEST_F(test_diag_user_space_api, hb_set_fchm_error_switch_on_off_cycle){
      int32_t ret=0;
      enum fchm_turn_sta turn_state;
      test_verbose(TAG, "hb_set_fchm_error_switch: on/off cycle");

      for (int i = 0; i < TEST_CYCLE_NUM*10; i++){
        turn_state = TURN_OFF_DETECTION;
        ret = hb_set_fchm_error_switch(fchm_id, fchm_err_code, turn_state);
        EXPECT_EQ(ret,0);
        if(ret != 0)
          test_err(TAG, "hb_set_fchm_error_switch: fchm_id=%d, fchm_err_code=%d, turn_state=%d\n", fchm_id, fchm_err_code, turn_state);

        turn_state = TURN_ON_DETECTION;
        ret = hb_set_fchm_error_switch(fchm_id, fchm_err_code, turn_state);
        EXPECT_EQ(ret,0);
        if(ret != 0)
          test_err(TAG, "hb_set_fchm_error_switch: fchm_id=%d, fchm_err_code=%d, turn_state=%d\n", fchm_id, fchm_err_code, turn_state);
      }
    }

    TEST_F(test_diag_user_space_api, hb_set_fchm_error_switch_fchm_id_cycle){
      int32_t ret=0;
      enum fchm_turn_sta turn_state;
      test_verbose(TAG, "hb_set_fchm_error_switch: fchm_id cycle");

      for (int j = 0; j < TEST_CYCLE_NUM; j++){
        for (int i = 1; i <= FchmId_Cpu_Mp2; i++){
          fchm_id = i;
          turn_state = TURN_OFF_DETECTION;
          ret = hb_set_fchm_error_switch(fchm_id, fchm_err_code, turn_state);
          EXPECT_EQ(ret,0);
          if(ret != 0)
            test_err(TAG, "hb_set_fchm_error_switch: fchm_id=%d, fchm_err_code=%d, turn_state=%d\n", fchm_id, fchm_err_code, turn_state);

          turn_state = TURN_ON_DETECTION;
          ret = hb_set_fchm_error_switch(fchm_id, fchm_err_code, turn_state);
          EXPECT_EQ(ret,0);
          if(ret != 0)
            test_err(TAG, "hb_set_fchm_error_switch: fchm_id=%d, fchm_err_code=%d, turn_state=%d\n", fchm_id, fchm_err_code, turn_state);
        }
      }
    }

    TEST_F(test_diag_user_space_api, hb_set_fchm_error_switch_fchm_id_cycle_multithread){
      int32_t i,rc;
      pthread_t tids[8];
      int32_t data[8];
      test_verbose(TAG, "hb_set_fchm_error_switch: fchm_id cycle multithread");
      
      for(i=0;i<8;i++){
          data[i] = i;
          rc =  pthread_create(&tids[i],NULL,os_diagnose_set_fchm_error_switch_thread,(void *)(&data[i])); 
          if(rc){
            test_err(TAG, "error:failed creat pthread %d",i);
          }
      }

      for(i=0;i<8;i++){
        pthread_join(tids[i],NULL); 
      }
    }

    TEST_F(test_diag_user_space_api, hb_set_fchm_answer_core_single){
      int32_t ret=0;
      test_verbose(TAG, "hb_set_fchm_answer_core: single");
      enum fchm_answer_core answer_core;
      if(core == 1){
        answer_core = ACORE_ANS;
      }else if(core == 2){
        answer_core = RCORE_ANS;
      }else{
        test_err(TAG, "Input core error, the core must be 1 or 2");
        return;
      }

      ret = hb_set_fchm_answer_core(fchm_id, fchm_err_code, answer_core);
      EXPECT_EQ(ret,0);
      if(ret != 0)
        test_err(TAG, "hb_set_fchm_answer_core: fchm_id=%d, fchm_err_code=%d, core=%d\n", fchm_id, fchm_err_code, core);
    }
    
    TEST_F(test_diag_user_space_api, hb_set_fchm_answer_core_cycle){
      int32_t ret=0;
      test_verbose(TAG, "hb_set_fchm_answer_core: cycle");
      enum fchm_answer_core answer_core;
      if(core == 1){
          answer_core = ACORE_ANS;
      }else if(core == 2){
        answer_core = RCORE_ANS;
      }else{
        test_err(TAG, "Input core error, the core must be 1 or 2");
        return;
      }

      for (int i = 0; i < TEST_CYCLE_NUM; i++){
        for (int j = 1; j <= FchmId_Cpu_Mp2; j++){
          fchm_id = j;
          ret = hb_set_fchm_answer_core(fchm_id, fchm_err_code, answer_core);
          EXPECT_EQ(ret,0);
          if(ret != 0)
            test_err(TAG, "hb_set_fchm_answer_core: fchm_id=%d, fchm_err_code=%d, answer_core=%d\n", fchm_id, fchm_err_code, answer_core);
        }
        if(answer_core == ACORE_ANS){
          answer_core = RCORE_ANS;
        }else if(answer_core == RCORE_ANS){
          answer_core = ACORE_ANS;
        }
      }
    }
    
    TEST_F(test_diag_user_space_api, hb_set_fchm_answer_core_cycle_multithread){
      int32_t i,rc;
      pthread_t tids[8];
      int32_t data[8];
      test_verbose(TAG, "hb_set_fchm_answer_core: cycle multithread");
      
      for(i=0;i<8;i++){
          data[i] = i;
          rc =  pthread_create(&tids[i],NULL,os_diagnose_set_fchm_answer_core_thread,(void *)(&data[i])); 
          if(rc){
            test_err(TAG, "error:failed creat pthread %d",i);
          }
      }

      for(i=0;i<8;i++){
        pthread_join(tids[i],NULL); 
      }
    }

    // TEST_F(test_diag_user_space_api, hb_diaglib_report_event_single){
    //   int32_t ret=0;
    //   uint16_t fchm_fault_sequence = 0;
    //   test_verbose(TAG, "hb_diaglib_report_event: report event event");
    //   if(event_level == 1)
    //     report_event_level = NCF_LEVEL;
    //   else if(event_level == 2)
    //     report_event_level = CF_LEVEL;

    //   if(event_status == 1)
    //     report_event_status = EventStaSuccess;
    //   else if(event_status == 2)
    //     report_event_status = EventStaFail;

    //   ret = hb_diaglib_report_event(module_id, event_id, report_event_level, report_event_status, fchm_id, fchm_err_code, fchm_fault_sequence, flags);
    //   EXPECT_EQ(ret,0);
    //   if(ret != 0)
    //     test_err(TAG, "report event: module_id=%d, event_id=%d, event_level=%d, event_status=%d, fchm_id=%d, fchm_err_code=%d, fchm_fault_sequence=%d\n", module_id,event_id,report_event_level,report_event_status,fchm_id,fchm_err_code,fchm_fault_sequence);
    // }

    // TEST_F(test_diag_user_space_api, hb_diaglib_report_event_cycle){
    //   int32_t ret=0;
    //   uint16_t fchm_fault_sequence = 0;
    //   test_verbose(TAG, "hb_diaglib_report_event: report event cycle");
    //   if(event_level == 1)
    //     report_event_level = NCF_LEVEL;
    //   else if(event_level == 2)
    //     report_event_level = CF_LEVEL;

    //   if(event_status == 1)
    //     report_event_status = EventStaSuccess;
    //   else if(event_status == 2)
    //     report_event_status = EventStaFail;
      
    //   for (int i = 1; i <= FchmId_Cpu_Mp2; i++){
    //     fchm_id = i;
    //     for (int j = 1; j < EventId_Max; j++){
    //       event_id = j;
    //       fchm_fault_sequence += 1;
    //       ret = hb_diaglib_report_event(module_id, event_id, report_event_level, report_event_status, fchm_id, fchm_err_code, fchm_fault_sequence, flags);
    //       EXPECT_EQ(ret,0);
    //       if(ret != 0)
    //         test_err(TAG, "send event hardware: module_id=%d, event_id=%d, event_level=%d, event_status=%d, fchm_id=%d, fchm_err_code=%d, fchm_fault_sequence=%d\n", module_id,event_id,report_event_level,report_event_status,fchm_id,fchm_err_code,fchm_fault_sequence);
    //     }
    //   }
    // }

    // TEST_F(test_diag_user_space_api, hb_diaglib_report_event_with_payload_single){
    //   int32_t ret=0;
    //   uint16_t fchm_fault_sequence = 0;
    //   test_verbose(TAG, "hb_diaglib_report_event_with_payload: report event + payload");
    //   if(event_level == 1)
    //     report_event_level = NCF_LEVEL;
    //   else if(event_level == 2)
    //     report_event_level = CF_LEVEL;

    //   if(event_status == 1)
    //     report_event_status = EventStaSuccess;
    //   else if(event_status == 2)
    //     report_event_status = EventStaFail;

    //   ret = hb_diaglib_report_event_with_payload(module_id, event_id, report_event_level, report_event_status, fchm_id, fchm_err_code, fchm_fault_sequence, flags, payload);
    //   EXPECT_EQ(ret,0);
    //   if(ret != 0)
    //     test_err(TAG, "report event: module_id=%d, event_id=%d, event_level=%d, event_status=%d, fchm_id=%d, fchm_err_code=%d, fchm_fault_sequence=%d\n", module_id,event_id,report_event_level,report_event_status,fchm_id,fchm_err_code,fchm_fault_sequence);
    // }

    // TEST_F(test_diag_user_space_api, hb_diaglib_report_event_with_payload_cycle){
    //   int32_t ret=0;
    //   uint16_t fchm_fault_sequence = 0;
    //   test_verbose(TAG, "hb_diaglib_report_event_with_payload: report event cycle");
    //   if(event_level == 1)
    //     report_event_level = NCF_LEVEL;
    //   else if(event_level == 2)
    //     report_event_level = CF_LEVEL;

    //   if(event_status == 1)
    //     report_event_status = EventStaSuccess;
    //   else if(event_status == 2)
    //     report_event_status = EventStaFail;
      
    //   for (int i = 1; i <= FchmId_Cpu_Mp2; i++){
    //     fchm_id = i;
    //     for (int j = 1; j < EventId_Max; j++){
    //       event_id = j;
    //       fchm_fault_sequence += 1;
    //       ret = hb_diaglib_report_event_with_payload(module_id, event_id, report_event_level, report_event_status, fchm_id, fchm_err_code, fchm_fault_sequence, flags, payload);
    //       EXPECT_EQ(ret,0);
    //       if(ret != 0)
    //         test_err(TAG, "send event hardware: module_id=%d, event_id=%d, event_level=%d, event_status=%d, fchm_id=%d, fchm_err_code=%d, fchm_fault_sequence=%d\n", module_id,event_id,report_event_level,report_event_status,fchm_id,fchm_err_code,fchm_fault_sequence);
    //     }
    //   }
    // }

    TEST_F(test_diag_user_space_api, hb_diag_send_event_single){
      int32_t ret=0;
      test_verbose(TAG, "hb_diag_send_event: send event");

      ret = hb_diag_send_event(module_id, event_id, event_status);
      EXPECT_EQ(ret,0);
      if(ret != 0)
        test_err(TAG, "send event: module_id=%d, event_id=%d, event_status=%d\n", module_id,event_id,event_status);
    }

    TEST_F(test_diag_user_space_api, hb_diag_send_event_cycle){
      int32_t ret=0;
      test_verbose(TAG, "hb_diag_send_event: send event cycle");
      
      for (int i = 1; i <= TEST_CYCLE_NUM; i++){
        for (int j = 1; j < EventId_Max; j++){
          event_id = j;
          ret = hb_diag_send_event(module_id, event_id, event_status);
          EXPECT_EQ(ret,0);
          if(ret != 0)
            test_err(TAG, "send event: module_id=%d, event_id=%d, event_status=%d\n", module_id,event_id,event_status);
          if(timeout != 0)
            msleep(timeout);
        }
      }
    }

    TEST_F(test_diag_user_space_api, hb_diag_send_event_cycle_multithread){
      int32_t i,rc;
      pthread_t tids[8];
      int32_t data[8];
      test_verbose(TAG, "hb_diag_send_event: send event cycle multithread");
      
      for(i=0;i<8;i++){
          data[i] = i;
          rc =  pthread_create(&tids[i],NULL,os_diagnose_send_event_thread,(void *)(&data[i])); 
          if(rc){
            test_err(TAG, "error:failed creat pthread %d",i);
          }
      }

      for(i=0;i<8;i++){
        pthread_join(tids[i],NULL); 
      }
    }

    TEST_F(test_diag_user_space_api, hb_diag_send_event_payload_single){
      int32_t ret=0;
      test_verbose(TAG, "hb_diag_send_event_payload: send event + payload");

      ret = hb_diag_send_event_payload(module_id, event_id, event_status, payload);
      EXPECT_EQ(ret,0);
      if(ret != 0)
        test_err(TAG, "send event: module_id=%d, event_id=%d, event_status=%d\n", module_id,event_id,event_status);
    }

    TEST_F(test_diag_user_space_api, hb_diag_send_event_payload_cycle){
      int32_t ret=0;
      test_verbose(TAG, "hb_diag_send_event_payload: send event cycle");
      
      for (int i = 1; i <= TEST_CYCLE_NUM; i++){
        for (int j = 1; j < EventId_Max; j++){
          event_id = j;
          ret = hb_diag_send_event_payload(module_id, event_id, event_status, payload);
          EXPECT_EQ(ret,0);
          if(ret != 0)
            test_err(TAG, "send event: module_id=%d, event_id=%d, event_status=%d\n", module_id,event_id,event_status);
          if(timeout != 0)
            msleep(timeout);
        }
      }
    }

    TEST_F(test_diag_user_space_api, hb_diag_send_event_payload_cycle_multithread){
      int32_t i,rc;
      pthread_t tids[8];
      int32_t data[8];
      test_verbose(TAG, "hb_diag_send_event_payload: send event cycle multithread");
      
      for(i=0;i<8;i++){
          data[i] = i;
          rc =  pthread_create(&tids[i],NULL,os_diagnose_send_event_payload_thread,(void *)(&data[i])); 
          if(rc){
            test_err(TAG, "error:failed creat pthread %d",i);
          }
      }

      for(i=0;i<8;i++){
        pthread_join(tids[i],NULL); 
      }
    }

    // TEST_F(test_diag_user_space_api, hb_ipc_close_instance){
    //   int32_t ret=0;
    //   test_verbose(TAG, "hb_ipc_close_instance: close instance %d", instance);

    //   ret = hb_ipc_close_instance(instance);
    //   EXPECT_EQ(ret,0);
    //   if(ret != 0)
    //     test_err(TAG, "close instance: instance_id=%d\n", instance);
    // }

} // namespace diagnose


void print_info(){
  test_info(TAG, "  -m module_id, range: 1-163, default value: 2");
  test_info(TAG, "  -e event_id, range: 1-54, default value: 1");
  test_info(TAG, "  -l event_level, range: 1: NCF_LEVEL/2: CF_LEVEL, default value: 1");
  test_info(TAG, "  -s event_status, range: 1: EventStaSuccess/2: EventStaFail, default value: 1");
  test_info(TAG, "  -f fchm_id, range: 1-25, default value: 1");
  test_info(TAG, "  -c fchm_err_code, range: 1...., default value: 2");
  test_info(TAG, "  -o core, range: 1: ACORE_ANS/2: RCORE_ANS, default value: 1");
  test_info(TAG, "  -t timeout(ms), default value: 0");
  // test_info(TAG, "  -i instance id, default value: 14");
}

void test_parse_opts(int argc, char *argv[]){
	int cmd_ret;
	while(1){
		static const char short_opts[] = "m:e:l:s:f:c:o:t:i:h";
		static const struct option long_opts[] = {
      {"module_id", 			1, 0, 'm'},
			{"event_id", 			1, 0, 'e'},
			{"event_level", 		1, 0, 'l'},
			{"event_status", 		1, 0, 's'},
			{"fchm_id", 			1, 0, 'f'},
			{"fchm_err_code", 		1, 0, 'c'},
      {"core", 				1, 0, 'o'},
      {"timeout", 				1, 0, 't'},
      // {"instance", 			1, 0, 'i'},
      {"help", 				0, 0, 'h'},
			{ NULL, 0, 0, 0 }
		};
		cmd_ret = getopt_long(argc, argv, short_opts, long_opts, NULL);
		if(cmd_ret == -1){
			break;
		}
		switch(cmd_ret){
			case 'm':
				module_id = atoi(optarg);
				break;
			case 'e':
				event_id = atoi(optarg);
				break;
			case 'l':
				event_level = atoi(optarg);
				break;
			case 's':
				event_status = atoi(optarg);
				break;
			case 'f':
				fchm_id = atoi(optarg);
				break;
      case 'c':
				fchm_err_code = atoi(optarg);
				break;
      case 'o':
				core = atoi(optarg);
				break;
      case 't':
				timeout = atoi(optarg);
				break;
      // case 'i':
			// 	instance = atoi(optarg);
			// 	break;
      case 'h':
				print_info();
				break;
		default:
			test_info(TAG, "%d", argc);
			break;
		}
	}
}

int main(int argc, char* argv[]){
    ::testing::InitGoogleTest(&argc, argv);

    if(argc<1){
      print_info();
      exit(1);
    }
    test_parse_opts(argc, argv);
    test_debug(TAG, "module_id=%d,event_id=%d,event_level=%d,event_status=%d,fchm_id=%d,fchm_err_code=%d,", module_id,event_id,event_level,event_status,fchm_id,fchm_err_code);

    return RUN_ALL_TESTS();
}
