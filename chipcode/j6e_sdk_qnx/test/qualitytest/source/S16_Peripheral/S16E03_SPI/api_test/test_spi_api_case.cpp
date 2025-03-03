#include <iostream>
#include <thread>
#include <mutex>
#include <gtest/gtest.h>
#include <gflags/gflags.h>
#include <pthread.h>
#include <hb_spi_hal.h>
#define TAG "SPI"

// Defining Command Line Parameters
DEFINE_string(json_file, "/system/etc/spi_service_config.json", "SPI json file name")
DEFINE_string(gname, "handshake", "group name in json file")
DEFINE_uint64(length, 10, "The length of data read and written");


using namespace ::testing;

class SpiTest :public testing::Test {

	public:
		static void SetUpTestCase()
		{
			std::cout << "Setup spi test case" << std::endl;
        }
		static void TearDownTestCase()
		{
			std::cout << "Tear down spi test case" << std::endl;
		}
};


/**
 * @brief generate uint8 data.
 * @param [in/out] uint8_t* test_data
 * @author zikang.xu
 * @return void
 */
void generateRandomData(uint8_t* test_data, int16_t length) {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    // Generate 1 byte random value
    for (int16_t i = 0; i < length; i++) {
        test_data[i] = static_cast<uint8_t>(std::rand() % 256);
    }
}

void spi_loop_back_send(uint8_t* test_data, int16_t m_data_length, SPIHAL_Group *group) {
    int16_t send_length;
    send_length = HorizonHal_Group_Send(test_data, m_data_length, group, 1);
    ASSERT_EQ(send_length, m_data_length);
}

void spi_loop_back_recv(uint8_t* recv_data, int16_t m_data_length, SPIHAL_Group *group, int16_t* recv_length) {
    int test_length = HorizonHal_Group_Recv(recv_data, m_data_length, 100, group, 1);
    *recv_length = (int16_t)test_length;
    ASSERT_EQ(*recv_length, m_data_length);
}

// Normal process: Repeatedly calling the interface multiple times to obtain JSON
TEST_F(SpiTest, test_group_repeat_call_getGroupbyJson){
    struct SPIHAL_Group *m_spi_group = NULL;
    const char *m_gname = FLAGS_gname.c_str();
    const char *m_json_file = FLAGS_json_file.c_str();
    ASSERT_GE(HorizonHal_Group_GetGroupbyJson(m_gname, m_spi_group, m_json_file), 0);
    ASSERT_GE(HorizonHal_Group_GetGroupbyJson(m_gname, m_spi_group, m_json_file), 0);
}

// Normal process: Initialize after parsing the configuration file
TEST_F(SpiTest, test_group_getjson_and_init){
    struct SPIHAL_Group *m_spi_group = NULL;
    const char *m_gname = FLAGS_gname.c_str();
    const char *m_json_file = FLAGS_json_file.c_str();
    ASSERT_GE(HorizonHal_Group_GetGroupbyJson(m_gname, m_spi_group, m_json_file), 0);
    ASSERT_EQ(HorizonHal_Group_Init(m_spi_group), 0);
    ASSERT_EQ(HorizonHal_Group_Deinit(m_spi_group), 0);
}

// Abnormal process: Repeated initialization after parsing the configuration file
TEST_F(SpiTest, test_group_repeat_call_init){
    struct SPIHAL_Group *m_spi_group = NULL;
    const char *m_gname = FLAGS_gname.c_str();
    const char *m_json_file = FLAGS_json_file.c_str();
    ASSERT_GE(HorizonHal_Group_GetGroupbyJson(m_gname, m_spi_group, m_json_file), 0);
    ASSERT_EQ(HorizonHal_Group_Init(m_spi_group), 0);
    ASSERT_NE(HorizonHal_Group_Init(m_spi_group), 0);
    ASSERT_EQ(HorizonHal_Group_Deinit(m_spi_group), 0);
}

// Abnormal process: Unresolved configuration file directly initialized
TEST_F(SpiTest, test_group_init_without_getjson){
    struct SPIHAL_Group *m_spi_group = NULL;
    ASSERT_NE(HorizonHal_Group_Init(m_spi_group), 0);
    ASSERT_NE(HorizonHal_Group_Deinit(m_spi_group), 0);
}

// Normal process: After parsing the configuration file, initialize and register the kernel
TEST_F(SpiTest, test_group_init_config){
    struct SPIHAL_Group *m_spi_group = NULL;
    const char *m_gname = FLAGS_gname.c_str();
    const char *m_json_file = FLAGS_json_file.c_str();
    ASSERT_GE(HorizonHal_Group_GetGroupbyJson(m_gname, m_spi_group, m_json_file), 0);
    ASSERT_EQ(HorizonHal_Group_Init(m_spi_group), 0);
    ASSERT_EQ(HorizonHal_Group_Config(m_spi_group), 0);
    ASSERT_EQ(HorizonHal_Group_Deinit(m_spi_group), 0);
}

// Abnormal process: Uninitialized direct call
TEST_F(SpiTest, test_group_config_group_without_init){
    struct SPIHAL_Group *m_spi_group = NULL;
    const char *m_gname = FLAGS_gname.c_str();
    const char *m_json_file = FLAGS_json_file.c_str();
    ASSERT_GE(HorizonHal_Group_GetGroupbyJson(m_gname, m_spi_group, m_json_file), 0);
    ASSERT_NE(HorizonHal_Group_Config(m_spi_group), 0);
}

// Normal process: After parsing the configuration file, initialize, 
// configure the kernel, and start sending data
TEST_F(SpiTest, test_group_init_config_send){
    struct SPIHAL_Group *m_spi_group = NULL;
    const char *m_gname = FLAGS_gname.c_str();
    const char *m_json_file = FLAGS_json_file.c_str();
    int m_flags = 1;
    int16_t m_data_length = FLAGS_length;
    uint8_t* test_data = NULL;
    generateRandomData(test_data, m_data_length);
    ASSERT_GE(HorizonHal_Group_GetGroupbyJson(m_gname, m_spi_group, m_json_file), 0);
    ASSERT_EQ(HorizonHal_Group_Init(m_spi_group), 0);
    ASSERT_EQ(HorizonHal_Group_Config(m_spi_group), 0);
    ASSERT_EQ(HorizonHal_Group_Send(test_data, m_data_length, m_spi_group, m_flags), m_data_length);
    ASSERT_EQ(HorizonHal_Group_Deinit(m_spi_group), 0);
}

// Normal process: Repeat sending after sending ends
TEST_F(SpiTest, test_group_init_config_repeat_send){
    struct SPIHAL_Group *m_spi_group = NULL;
    const char *m_gname = FLAGS_gname.c_str();
    const char *m_json_file = FLAGS_json_file.c_str();
    int m_flags = 1;
    int16_t m_data_length = FLAGS_length;
    uint8_t* test_data = NULL;
    generateRandomData(test_data, m_data_length);
    ASSERT_GE(HorizonHal_Group_GetGroupbyJson(m_gname, m_spi_group, m_json_file), 0);
    ASSERT_EQ(HorizonHal_Group_Init(m_spi_group), 0);
    ASSERT_EQ(HorizonHal_Group_Config(m_spi_group), 0);
    ASSERT_EQ(HorizonHal_Group_Send(test_data, m_data_length, m_spi_group, m_flags), m_data_length);
    generateRandomData(test_data, m_data_length);
    ASSERT_EQ(HorizonHal_Group_Send(test_data, m_data_length, m_spi_group, m_flags), m_data_length);
    ASSERT_EQ(HorizonHal_Group_Deinit(m_spi_group), 0);
}

// Abnormal process: Uninitialized call to send interface
TEST_F(SpiTest, test_group_send_without_init){
    struct SPIHAL_Group *m_spi_group = NULL;
    const char *m_gname = FLAGS_gname.c_str();
    const char *m_json_file = FLAGS_json_file.c_str();
    int m_flags = 1;
    int16_t m_data_length = FLAGS_length;
    uint8_t* test_data = NULL;
    generateRandomData(test_data, m_data_length);
    ASSERT_GE(HorizonHal_Group_GetGroupbyJson(m_gname, m_spi_group, m_json_file), 0);
    ASSERT_EQ(HorizonHal_Group_Config(m_spi_group), 0);
    ASSERT_NE(HorizonHal_Group_Send(test_data, m_data_length, m_spi_group, m_flags), m_data_length);
    ASSERT_EQ(HorizonHal_Group_Deinit(m_spi_group), 0);
}

// Abnormal process: Virtual channel not registered with kernel, calling send interface
TEST_F(SpiTest, test_group_send_without_config){
    struct SPIHAL_Group *m_spi_group = NULL;
    const char *m_gname = FLAGS_gname.c_str();
    const char *m_json_file = FLAGS_json_file.c_str();
    int m_flags = 1;
    int16_t m_data_length = FLAGS_length;
    uint8_t* test_data = NULL;
    generateRandomData(test_data, m_data_length);
    ASSERT_GE(HorizonHal_Group_GetGroupbyJson(m_gname, m_spi_group, m_json_file), 0);
    ASSERT_EQ(HorizonHal_Group_Init(m_spi_group), 0);
    ASSERT_NE(HorizonHal_Group_Send(test_data, m_data_length, m_spi_group, m_flags), m_data_length);
    ASSERT_EQ(HorizonHal_Group_Deinit(m_spi_group), 0);
}

// Normal process: Initialize after parsing the configuration file, register with the kernel, and start receiving data
// need to send data from mcu
TEST_F(SpiTest, test_group_getjson_init_config_receive){
    struct SPIHAL_Group *m_spi_group = NULL;
    const char *m_gname = FLAGS_gname.c_str();
    const char *m_json_file = FLAGS_json_file.c_str();
    int16_t m_data_length = FLAGS_length;
    uint8_t* send_data = NULL;
    uint8_t* recv_data;
    int16_t* recv_length;
    int result = 0;
    generateRandomData(send_data, m_data_length);
    ASSERT_GE(HorizonHal_Group_GetGroupbyJson(m_gname, m_spi_group, m_json_file), 0);
    ASSERT_EQ(HorizonHal_Group_Init(m_spi_group), 0);
    ASSERT_EQ(HorizonHal_Group_Config(m_spi_group), 0);
    std::thread test_thread1(spi_loop_back_send, send_data, m_data_length, m_spi_group);
    std::thread test_thread2(spi_loop_back_recv, recv_data, m_data_length, m_spi_group, recv_length);

    test_thread1.join();
    test_thread2.join();

    ASSERT_EQ(m_data_length, *recv_length);
    if (*send_data != *recv_data)
        result = 1;
    ASSERT_EQ(result, 0);
    ASSERT_EQ(HorizonHal_Group_Deinit(m_spi_group), 0);
}

// Normal process: Multiple calls to receive after receiving
// need to send data from mcu
TEST_F(SpiTest, test_group_getjson_init_config_repeat_receive){
    struct SPIHAL_Group *m_spi_group = NULL;
    const char *m_gname = FLAGS_gname.c_str();
    const char *m_json_file = FLAGS_json_file.c_str();
    int16_t m_data_length = FLAGS_length;
    uint8_t* send_data;
    uint8_t* recv_data;
    int16_t* recv_length;
    int result = 0;
    generateRandomData(send_data, m_data_length);
    ASSERT_GE(HorizonHal_Group_GetGroupbyJson(m_gname, m_spi_group, m_json_file), 0);
    ASSERT_EQ(HorizonHal_Group_Init(m_spi_group), 0);
    ASSERT_EQ(HorizonHal_Group_Config(m_spi_group), 0);
    std::thread test_thread1(spi_loop_back_send, send_data, m_data_length, m_spi_group);
    std::thread test_thread2(spi_loop_back_recv, recv_data, m_data_length, m_spi_group, recv_length);
    test_thread1.join();
    test_thread2.join();
    ASSERT_EQ(m_data_length, *recv_length);
    if (*send_data != *recv_data)
        result = 1;
    ASSERT_EQ(result, 0);

    generateRandomData(send_data, m_data_length * 2);
    std::thread test_thread3(spi_loop_back_send, send_data, m_data_length * 2, m_spi_group);
    std::thread test_thread4(spi_loop_back_recv, recv_data, m_data_length * 2, m_spi_group, recv_length);
    test_thread3.join();
    test_thread4.join();
    ASSERT_EQ(m_data_length * 2, *recv_length);
    if (*send_data != *recv_data)
        result = 1;
    ASSERT_EQ(result, 0);
    ASSERT_EQ(HorizonHal_Group_Deinit(m_spi_group), 0);
}

// Abnormal process: Uninitialized call receiving interface
// need to send data from mcu
TEST_F(SpiTest, test_group_receive_without_init){
    struct SPIHAL_Group *m_spi_group = NULL;
    const char *m_gname = FLAGS_gname.c_str();
    const char *m_json_file = FLAGS_json_file.c_str();
    int16_t m_data_length = FLAGS_length;
    uint8_t* send_data;
    uint8_t* recv_data;
    int16_t* recv_length;
    generateRandomData(send_data, m_data_length);
    ASSERT_GE(HorizonHal_Group_GetGroupbyJson(m_gname, m_spi_group, m_json_file), 0);
    ASSERT_EQ(HorizonHal_Group_Config(m_spi_group), 0);

    std::thread test_thread1(spi_loop_back_send, send_data, m_data_length, m_spi_group);
    std::thread test_thread2(spi_loop_back_recv, recv_data, m_data_length, m_spi_group, recv_length);

    test_thread1.join();
    test_thread2.join();

    ASSERT_LT(*recv_length, 0);
    ASSERT_EQ(HorizonHal_Group_Deinit(m_spi_group), 0);
}

// Abnormal process: Unregistered virtual channel to kernel, calling receive interface
// need to send data from mcu
TEST_F(SpiTest, test_group_receive_without_config){
    struct SPIHAL_Group *m_spi_group = NULL;
    const char *m_gname = FLAGS_gname.c_str();
    const char *m_json_file = FLAGS_json_file.c_str();
    int16_t m_data_length = FLAGS_length;
    uint8_t* send_data;
    uint8_t* recv_data;
    int16_t* recv_length;
    generateRandomData(send_data, m_data_length);
    ASSERT_GE(HorizonHal_Group_GetGroupbyJson(m_gname, m_spi_group, m_json_file), 0);
    ASSERT_EQ(HorizonHal_Group_Init(m_spi_group), 0);
    std::thread test_thread1(spi_loop_back_send, send_data, m_data_length, m_spi_group);
    std::thread test_thread2(spi_loop_back_recv, recv_data, m_data_length, m_spi_group, recv_length);

    test_thread1.join();
    test_thread2.join();

    ASSERT_LT(*recv_length, 0);
    ASSERT_EQ(HorizonHal_Group_Deinit(m_spi_group), 0);
}

// Abnormal process: Sending side did not send data, starting to receive
TEST_F(SpiTest, test_group_receive_without_sending){
    struct SPIHAL_Group *m_spi_group = NULL;
    const char *m_gname = FLAGS_gname.c_str();
    const char *m_json_file = FLAGS_json_file.c_str();
    int16_t m_data_length = FLAGS_length;
    uint8_t* recv_data;
    int16_t* recv_length;
    ASSERT_GE(HorizonHal_Group_GetGroupbyJson(m_gname, m_spi_group, m_json_file), 0);
    ASSERT_EQ(HorizonHal_Group_Init(m_spi_group), 0);
    ASSERT_EQ(HorizonHal_Group_Config(m_spi_group), 0);
    std::thread test_thread1(spi_loop_back_recv, recv_data, m_data_length, m_spi_group, recv_length);
    test_thread1.join();
    ASSERT_NE(*recv_length, m_data_length);
    ASSERT_EQ(HorizonHal_Group_Deinit(m_spi_group), 0);
}

// Normal process: After parsing the configuration file, initialize and
// configure it to the kernel, and call deinitialization
TEST_F(SpiTest, test_group_init_config_deinit){
    struct SPIHAL_Group *m_spi_group = NULL;
    const char *m_gname = FLAGS_gname.c_str();
    const char *m_json_file = FLAGS_json_file.c_str();
    ASSERT_GE(HorizonHal_Group_GetGroupbyJson(m_gname, m_spi_group, m_json_file), 0);
    ASSERT_EQ(HorizonHal_Group_Init(m_spi_group), 0);
    ASSERT_EQ(HorizonHal_Group_Config(m_spi_group), 0);
    ASSERT_EQ(HorizonHal_Group_Deinit(m_spi_group), 0);
}

// Abnormal process: Repeated call deinitialization
TEST_F(SpiTest, test_group_repeat_deinit){
    struct SPIHAL_Group *m_spi_group = NULL;
    const char *m_gname = FLAGS_gname.c_str();
    const char *m_json_file = FLAGS_json_file.c_str();
    ASSERT_GE(HorizonHal_Group_GetGroupbyJson(m_gname, m_spi_group, m_json_file), 0);
    ASSERT_EQ(HorizonHal_Group_Init(m_spi_group), 0);
    ASSERT_EQ(HorizonHal_Group_Config(m_spi_group), 0);
    ASSERT_EQ(HorizonHal_Group_Deinit(m_spi_group), 0);
    ASSERT_NE(HorizonHal_Group_Deinit(m_spi_group), 0);
}

// Abnormal process: Calling uninitialization directly without initialization
TEST_F(SpiTest, test_group_deinit_without_init){
    struct SPIHAL_Group *m_spi_group = NULL;
    const char *m_gname = FLAGS_gname.c_str();
    const char *m_json_file = FLAGS_json_file.c_str();
    ASSERT_GE(HorizonHal_Group_GetGroupbyJson(m_gname, m_spi_group, m_json_file), 0);
    ASSERT_EQ(HorizonHal_Group_Config(m_spi_group), 0);
    ASSERT_NE(HorizonHal_Group_Deinit(m_spi_group), 0);
}

int main(int argc, char** argv){
		std::cout << "Running main() from gtest_main.cc\n";
		testing::InitGoogleTest(&argc, argv);
        google::ParseCommandLineFlags(&argc, &argv, true);
		int ret = RUN_ALL_TESTS();
		return ret;
}