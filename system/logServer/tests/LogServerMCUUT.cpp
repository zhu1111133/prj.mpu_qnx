
#include "gtest/gtest.h"
#define protected public
#define private public

#include <memory>
#include <arpa/inet.h>
#include <netinet/in.h>
// #include <sys/types.h>
#include <sys/socket.h>
#include <unistd.h>
#include "LogServerMCU.h"
#include "stub.h"


int proxy_mock_MethodSendIncDataSync_not_success_flag = 0;
int mock_m_fd_flag = 3;
using namespace wave3::log;

class LogServerMCU_UT :public ::testing::Test
{
protected:
    void SetUp()
    {
    }
    void TearDown()
    {

    }
};

TEST_F(LogServerMCU_UT, start){

    LogServerMCU::getInstance().start();
    /*异常情况*/
    proxy_mock_flag = 2;
    LogServerMCU::getInstance().findAndSubscribeToEinc();
    proxy_mock_flag = 0;

    proxy_mock_incData_flag = 1;
    LogServerMCU::getInstance().receiveMsg();
    proxy_mock_incData_flag = 0;

    proxy_mock_incStatus_flag = 1;
    LogServerMCU::getInstance().receiveStatus();
    proxy_mock_incStatus_flag = 0;
}


TEST_F(LogServerMCU_UT, processIncMsg_handshake){
    IncData data;
    data.msg_status = 0;
    data.msg_id = 0xaa;
    data.msg_data.push_back(0x55);
    data.msg_data.push_back(0x55);
    data.msg_data.push_back(0x55);
    LogServerMCU::getInstance().processIncMsg(data);

}

TEST_F(LogServerMCU_UT, processIncMsg_EincExeption){
    IncData data;
    data.msg_status = -1;
    data.msg_id = 4;
    data.msg_data.push_back('D');
    data.msg_data.push_back('L');
    data.msg_data.push_back('S');
    data.msg_data.push_back(0x01);
    data.msg_data.insert(data.msg_data.end(), 100, 0);
    LogServerMCU::getInstance().processIncMsg(data);
    
    data.msg_status = -2;
    LogServerMCU::getInstance().processIncMsg(data);
}

TEST_F(LogServerMCU_UT, processIncMsg){
    IncData data;
    data.msg_status = 0;
    data.msg_id = 4;
    data.msg_data.push_back('D');
    data.msg_data.push_back('L');
    data.msg_data.push_back('S');
    data.msg_data.push_back(0x01);
    LogServerMCU::getInstance().processIncMsg(data);

    data.msg_data.insert(data.msg_data.end(), 100, 0);
    LogServerMCU::getInstance().processIncMsg(data);

    IncData data1;
    data1.msg_status = 0;
    data1.msg_id = 4;
    data1.origin = 0x02;
    data1.msg_data.push_back('D');
    data1.msg_data.push_back('L');
    data1.msg_data.push_back('S');
    data1.msg_data.push_back(0x01);
    data1.msg_data.insert(data1.msg_data.end(), 100, 0);
    data1.msg_data[3 + 32 - 1] = 0xff;  // if(i+3+MSG_HEAD_SIZE+payload_len > data.msg_data.size())
    data1.msg_data[3 + 32 - 1 + 1] = 1;
    LogServerMCU::getInstance().processIncMsg(data1);
    data1.origin = 0x04;
    LogServerMCU::getInstance().processIncMsg(data1);
    
    IncData data2;
    data2.msg_status = 0;
    data2.msg_data.push_back('D');
    data2.msg_data.push_back('L');
    data2.msg_data.push_back('S');
    data2.msg_data.push_back(0x01);
    for(int i=4;i<40;i++)
    {
        data2.msg_data.push_back('a');
    }
    data2.msg_data[3 + 32 - 1] = 50;  
    data2.msg_data[3 + 32 - 1 + 1] = 0;//set payload size=50
    LogServerMCU::getInstance().processIncMsg_master(data2);
    LogServerMCU::getInstance().processIncMsg_slave(data2);

    // success data
    IncData data3;
    data3.msg_status = 0;
    data3.msg_data.push_back('D');
    data3.msg_data.push_back('L');
    data3.msg_data.push_back('S');
    data3.msg_data.push_back(0x01);
    for(int i=4;i<100;i++)
    {
        data3.msg_data.push_back('a');
    }
    data3.msg_data[3 + 32 - 1] = 10;  
    data3.msg_data[3 + 32 - 1 + 1] = 0;//set payload size=10
    LogServerMCU::getInstance().processIncMsg_master(data3);
    LogServerMCU::getInstance().processIncMsg_slave(data3);
    data3.msg_data[0+8+1] = 0;
    LogServerMCU::getInstance().processIncMsg_master(data3);
    LogServerMCU::getInstance().processIncMsg_slave(data3);
    data3.msg_data[0+8+1] = 't';
    data3.msg_data[0+22+1] = 0;
    LogServerMCU::getInstance().processIncMsg_master(data3);
    LogServerMCU::getInstance().processIncMsg_slave(data3);
    data3.msg_data[0+22+1] = 't';
    data3.msg_data[0+26+1] = 0;
    LogServerMCU::getInstance().processIncMsg_master(data3);
    LogServerMCU::getInstance().processIncMsg_slave(data3);

    // erro data
    IncData data4;
    data4.msg_status = 0;
    data4.msg_data.push_back('D');
    data4.msg_data.push_back('L');
    data4.msg_data.push_back('S');
    data4.msg_data.push_back(0x01);
    LogServerMCU::getInstance().processIncMsg_master(data4);
    LogServerMCU::getInstance().processIncMsg_slave(data4);
}

TEST_F(LogServerMCU_UT, sendIncMsg){
    std::vector<uint8_t> v{1,2,3};
    LogServerMCU::getInstance().sendIncMsg(false, 1, 1, v, wave3::einc::CHAN_NAME_MCU_LOG);
    proxy_mock_MethodSendIncDataSync_not_success_flag = 1;
    LogServerMCU::getInstance().sendIncMsg(true, 1, 1, v, wave3::einc::CHAN_NAME_MCU_LOG);
    proxy_mock_MethodSendIncDataSync_not_success_flag = 0;
    
    proxy_mock_MethodSendIncDataSync_not_success_flag = 1;
    LogServerMCU::getInstance().sendIncMsg(false, 1, 1, v, wave3::einc::CHAN_NAME_MCU_LOG);
}

TEST_F(LogServerMCU_UT, sendIncMsg_nullptr){
    LogServerMCU::getInstance().m_Einc_Proxy = nullptr;
    std::vector<uint8_t> v{1,2,3};
    LogServerMCU::getInstance().sendIncMsg(false, 1, 1, v, wave3::einc::CHAN_NAME_MCU_LOG);
}

TEST_F(LogServerMCU_UT, findAndSubscribeToEinc_Exist){
    com::bosch::wave3::einc::proxy::EincInterfaceProxy::HandleType t;
    LogServerMCU::getInstance().m_Einc_Proxy = std::make_unique<com::bosch::wave3::einc::proxy::EincInterfaceProxy>(t);
    LogServerMCU::getInstance().findAndSubscribeToEinc();
}

TEST_F(LogServerMCU_UT, findAndSubscribeToEinc){
    LogServerMCU::getInstance().m_Einc_Proxy = nullptr;
    proxy_mock_flag = 0;
    LogServerMCU::getInstance().findAndSubscribeToEinc();
    proxy_mock_flag = 0;
}

TEST_F(LogServerMCU_UT, stop){
    proxy_mock_flag = 1;
    LogServerMCU::getInstance().findAndSubscribeToEinc();
    LogServerMCU::getInstance().stop();
    proxy_mock_flag = 0;
}

TEST_F(LogServerMCU_UT, stop_null){
    LogServerMCU::getInstance().m_Einc_Proxy = nullptr;
    LogServerMCU::getInstance().stop();
}

TEST_F(LogServerMCU_UT, thread_tcpserver){
    LogServerMCU::getInstance().m_Einc_Proxy = nullptr;
    LogServerMCU::getInstance().stop();
}


ssize_t mock_send(int socket, const void* buffer, size_t len, int flags)
{
    return 0;
}

TEST_F(LogServerMCU_UT, processIncMsg_master_m_fd_test){
    
    IncData data3;
    LogServerMCU::getInstance().m_fd = 1;
    LogServerMCU::getInstance().processIncMsg_master(data3);
    LogServerMCU::getInstance().m_fd = 0;

    Stub stub;
    stub.set(send, mock_send);
    LogServerMCU::getInstance().m_fd = 1;
    LogServerMCU::getInstance().processIncMsg_master(data3);
    LogServerMCU::getInstance().m_fd = 0;
}

TEST_F(LogServerMCU_UT, processIncMsg_master_payload_len_test){
    
    IncData data2;
    data2.msg_status = 0;
    data2.msg_data.push_back('D');
    data2.msg_data.push_back('L');
    data2.msg_data.push_back('S');
    data2.msg_data.push_back(0x01);
    for(int i=4;i<40;i++)
    {
        data2.msg_data.push_back('a');
    }
    data2.msg_data[3 + 32 - 1] = 50;  
    data2.msg_data[3 + 32 - 1 + 1] = 0;
    LogServerMCU::getInstance().processIncMsg_master(data2);
}


TEST_F(LogServerMCU_UT, processIncMsg_slave_payload_len_test){
    
    IncData data2;
    data2.msg_status = 0;
    data2.msg_data.push_back('D');
    data2.msg_data.push_back('L');
    data2.msg_data.push_back('S');
    data2.msg_data.push_back(0x01);
    for(int i=4;i<40;i++)
    {
        data2.msg_data.push_back('a');
    }
    data2.msg_data[3 + 32 - 1] = 50;  
    data2.msg_data[3 + 32 - 1 + 1] = 0;
    LogServerMCU::getInstance().processIncMsg_slave(data2);
}


TEST_F(LogServerMCU_UT, sendIncMsg_test){
    
    std::vector<uint8_t> v{1,2,3};
    // com::bosch::wave3::einc::proxy::EincInterfaceProxy proxy;
    com::bosch::wave3::einc::proxy::com::ServiceHandle  a;
    LogServerMCU::getInstance().m_Einc_Proxy = std::make_unique<com::bosch::wave3::einc::proxy::EincInterfaceProxy>(a);
    LogServerMCU::getInstance().sendIncMsg(false, 1, 1, v, wave3::einc::CHAN_NAME_MCU_LOG);
    LogServerMCU::getInstance().sendIncMsg(true, 1, 1, v, wave3::einc::CHAN_NAME_MCU_LOG);

    proxy_mock_MethodSendIncDataSync_not_success_flag = 0;
    LogServerMCU::getInstance().sendIncMsg(false, 1, 1, v, wave3::einc::CHAN_NAME_MCU_LOG);


   
}



int mock_socket_false(int domain, int type, int protocol)
{
    return -1;
}

int mock_socket_true(int domain, int type, int protocol)
{
    return 1;
}

int mock_setsockopt_false(int fd, int level, int type, const void * buf, socklen_t size)
{
    std::cout << "________________________"<< __FUNCTION__ << "___"<< __LINE__ <<"___________________" <<std::endl;
    return -2;
}

int mock_setsockopt_true(int fd, int level, int type, const void * buf, socklen_t size)
{
    std::cout << "________________________"<< __FUNCTION__ << "___"<< __LINE__ <<"___________________" <<std::endl;
    return 0;
}

int mock_close(int fd)
{
    std::cout << "________________________"<< __FUNCTION__ << "___"<< __LINE__ <<"___________________" <<std::endl;
    return 0;
}


int mock_bind_false(int fd, const struct sockaddr * addr, socklen_t len)
{
    std::cout << "________________________"<< __FUNCTION__ << "___"<< __LINE__ <<"___________________" <<std::endl;
    return -1;
}

int mock_bind_true(int fd, const struct sockaddr * addr, socklen_t len)
{
    std::cout << "________________________"<< __FUNCTION__ << "___"<< __LINE__ <<"___________________" <<std::endl;
    return 0;
}

TEST_F(LogServerMCU_UT, thread_tcpserver_test){

    Stub stub;
    stub.set(socket, mock_socket_false);
    EXPECT_DEATH(LogServerMCU::getInstance().thread_tcpserver(), ".*");
   
}

TEST_F(LogServerMCU_UT, thread_tcpserver_test_1){
    Stub stub;
    stub.set(socket, mock_socket_true);
    stub.set(setsockopt, mock_setsockopt_false);
    EXPECT_DEATH(LogServerMCU::getInstance().thread_tcpserver();, ".*");
}

TEST_F(LogServerMCU_UT, thread_tcpserver_test_2){
    Stub stub;
    stub.set(socket, mock_socket_true);
    stub.set(setsockopt, mock_setsockopt_true);
    stub.set(bind, mock_bind_false);
    EXPECT_DEATH(LogServerMCU::getInstance().thread_tcpserver();, ".*");
}



int mock_listen_false (int __fd, int __n)
{
    return -1;
}

int mock_listen_true (int __fd, int __n)
{
    return 0;
}

TEST_F(LogServerMCU_UT, thread_tcpserver_test_3){
    Stub stub;
    stub.set(socket, mock_socket_true);
    stub.set(setsockopt, mock_setsockopt_true);
    stub.set(bind, mock_bind_true);
    stub.set(listen, mock_listen_false);
    EXPECT_DEATH(LogServerMCU::getInstance().thread_tcpserver();, ".*");
}


// mock_accept_true()
// {

// }
int mock_accept_true(int sockfd, struct sockaddr *addr, socklen_t *addrlen)
{   
    std::cout << "________________________"<< __FUNCTION__ << "___"<< __LINE__ <<"___________________" <<std::endl;

    return 1;
}

ssize_t mock_recv_true(int sockfd, void *buf, size_t len, int flags)
{
    std::cout << "________________________"<< __FUNCTION__ << "___"<< __LINE__ <<"___________________" <<std::endl;

    return 13;
}

ssize_t mock_recv_false(int sockfd, void *buf, size_t len, int flags)
{
    std::cout << "________________________"<< __FUNCTION__ << "___"<< __LINE__ <<"___________________" <<std::endl;
    return -1;
}

TEST_F(LogServerMCU_UT, thread_tcpserver_test_4){
    Stub stub;
    stub.set(socket, mock_socket_true);
    stub.set(setsockopt, mock_setsockopt_true);
    stub.set(bind, mock_bind_true);
    stub.set(listen, mock_listen_true);
    // stub.set(accept, mock_accept_true);
    // stub.set(recv, mock_recv_false);
    // stub.set(close, mock_close);

    EXPECT_DEATH(LogServerMCU::getInstance().thread_tcpserver(), ".*");
}



TEST_F(LogServerMCU_UT, thread_tcpserver_test_5){
    Stub stub;
    stub.set(socket, mock_socket_true);
    stub.set(setsockopt, mock_setsockopt_true);
    stub.set(bind, mock_bind_true);
    stub.set(listen, mock_listen_true);
    stub.set(accept, mock_accept_true);
    stub.set(recv, mock_recv_true);

    EXPECT_DEATH(LogServerMCU::getInstance().thread_tcpserver(), ".*");
}

TEST_F(LogServerMCU_UT, thread_tcpserver_test_6){
    Stub stub;
    stub.set(socket, mock_socket_true);
    stub.set(setsockopt, mock_setsockopt_true);
    stub.set(bind, mock_bind_true);
    stub.set(listen, mock_listen_true);
    stub.set(accept, mock_accept_true);
    stub.set(recv, mock_recv_false);

    EXPECT_DEATH(LogServerMCU::getInstance().thread_tcpserver(), ".*");
}
