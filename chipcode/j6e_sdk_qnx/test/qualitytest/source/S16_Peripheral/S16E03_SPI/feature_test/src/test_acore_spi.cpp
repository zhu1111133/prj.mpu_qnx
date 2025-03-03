#include <iostream>
#include <thread>
#include <mutex>
#include <gflags/gflags.h>
#include <pthread.h>
#include <hb_spi_hal.h>
#include <common_log.h>
#define TAG "SPI"

// Defining Command Line Parameters
DEFINE_string(json_file, "/system/etc/spi_service_config.json", "SPI json file name")
DEFINE_string(gname, "handshake", "group name in json file")
DEFINE_int32(action, 0, "0: send, 1: receive, 2: loopback")
DEFINE_uint64(length, 10, "The length of data read and written");

typedef struct Spi_HAL {
  struct SPIHAL_Group *group;
  const char *gname;
  const char *json_file;
  uint8_t *send_data;
  uint8_t *recv_data;
  int16_t data_length;
  int flags;
}Spi_param;

uint8_t* generate_random_data(int16_t length) {
    uint8_t* data = (uint8_t*)malloc(length * sizeof(uint8_t));
    if (data == NULL) {
      test_err(TAG, "SPI Memory allocation failed!");
      return NULL;
    }

    srand(time(NULL));
    for (int16_t i = 0; i < length; i++) {
        data[i] = rand() % 256;
    }

    return data;
}

void *test_spi_loop_back_send(void *arg) {
  Spi_param *test_send_param = (Spi_param*)arg;
  int send_length = HorizonHal_Group_Send(test_send_param->send_data, test_send_param->data_length, test_send_param->group, test_send_param->flags);
  if (send_length != test_send_param->data_length) {
    test_err(TAG, "SPI send data error, currently send %d bytes", send_length);
  }
  return NULL;
}

void *test_spi_loop_back_recv(void *arg) {
  Spi_param *test_send_param = (Spi_param*)arg;
  int32_t timeout = 100;
  int recv_length = HorizonHal_Group_Recv(test_send_param->recv_data, test_send_param->data_length, timeout, test_send_param->group);
  if (recv_length != test_send_param->data_length) {
    test_err(TAG, "SPI recv data error, currently recv %d bytes", recv_length);
  }
  return NULL;
}


int main(int argc, char** argv) {
  // Initialize gflags.
  google::ParseCommandLineFlags(&argc, &argv, true);

  Spi_param *spi_test_param;
  spi_test_param->gname = FLAGS_gname.c_str();
  spi_test_param->json_file = FLAGS_json_file.c_str();
  spi_test_param->data_length = FLAGS_length;
  spi_test_param->send_data = NULL;
  spi_test_param->recv_data = NULL;
  spi_test_param->group = NULL;
  spi_test_param->flags = 0;

  int result = HorizonHal_Group_GetGroupbyJson(spi_test_param->gname, spi_test_param->group, spi_test_param->json_file);
  if (result < 0) {
    test_err(TAG, "SPI get group by json error with result %d ", result);
    return -1;
  }
  result = HorizonHal_Group_Init(spi_test_param->group);
  if (result != 0) {
    test_err(TAG, "SPI init error with result %d ", result);
    return -1;
  }
  result = HorizonHal_Group_Config(spi_test_param->group);
  if (result != 0) {
    test_err(TAG, "SPI config kernel error with result %d ", result);
    return -1;
  }

  if (FLAGS_action == 0) {
    pthread_t spi_send_tid;
    spi_test_param->send_data = generate_random_data(FLAGS_length);
    if (spi_test_param->send_data == NULL) {
      return -1;
    }
    pthread_create(&spi_send_tid, NULL, test_spi_loop_back_send, spi_test_param);
    pthread_join(spi_send_tid, NULL);
    result = HorizonHal_Group_Deinit(spi_test_param->group);
    if (result != 0) {
      test_err(TAG, "SPI deinit fail with result %d ", result);
      return -1;
    }
  } else if (FLAGS_action == 1) {
    pthread_t spi_recv_tid;
    pthread_create(&spi_recv_tid, NULL, test_spi_loop_back_recv, spi_test_param);
    pthread_join(spi_recv_tid, NULL);
    result = HorizonHal_Group_Deinit(spi_test_param->group);
    if (result != 0) {
      test_err(TAG, "SPI deinit fail with result %d ", result);
      return -1;
    }
  } else if (FLAGS_action == 2) {
    pthread_t spi_send_tid, spi_recv_tid;
    spi_test_param->flags = 1;

    spi_test_param->send_data = generate_random_data(FLAGS_length);
    pthread_create(&spi_send_tid, NULL, test_spi_loop_back_send, spi_test_param);
    pthread_create(&spi_recv_tid, NULL, test_spi_loop_back_recv, spi_test_param);

    if (spi_test_param->send_data != spi_test_param->recv_data) {
      test_err(TAG,"SPI loopback test error with result %d ", result);
      return -1;
    }

    pthread_join(spi_send_tid, NULL);
    pthread_join(spi_recv_tid, NULL);

    result = HorizonHal_Group_Deinit(spi_test_param->group);
    if (result != 0) {
      test_err(TAG, "SPI deinit fail with result %d ", result);
      return -1;
    }
  } else {
    test_warn(TAG,"Command Line Parameters input error, Please check!");
    return -1;
  }

  return 0;
}