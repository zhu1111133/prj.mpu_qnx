#include "gtest/gtest.h"
#define protected public
#define private public

#include <memory>
#include "LogServerLCM.h"
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include "stub.h"
using namespace wave3::log;
class LogServerLCM_UT :public ::testing::Test
{
protected:
    void SetUp()
    {
    }
    void TearDown()
    {

    }
};
void testthread()
{
    sleep(2);
}
TEST_F(LogServerLCM_UT, start){
    LogServerLCM::getInstance().m_thread = std::thread(testthread);
    LogServerLCM::getInstance().start();
    LogServerLCM::getInstance().stop();
    LogServerLCM::getInstance().mKeepRunning = 1;
    LogServerLCM::getInstance().start();
    sleep(5);
    /*异常分支*/
    LogServerLCM::getInstance().mKeepRunning = 0;
    LogServerLCM::getInstance().udpServer();
}

int mock_socket_false_LCM(int domain, int type, int protocol)
{
    return -1;
}

int mock_bind_false_LCM(int fd, const struct sockaddr * addr, socklen_t len)
{
    return -1;
}

int mock_bind_true_LCM(int fd, const struct sockaddr * addr, socklen_t len)
{
    return 0;
}
TEST_F(LogServerLCM_UT, udpServer_socket_false){
    Stub stub;
    stub.set(socket, mock_socket_false_LCM);
    LogServerLCM::getInstance().udpServer();
}

TEST_F(LogServerLCM_UT, udpServer_bind_false){
    Stub stub;
    stub.set(bind, mock_bind_false_LCM);
    LogServerLCM::getInstance().udpServer();
}
static int select_flag = 0;
int mock_select_false_LCM(int nfds, fd_set *readfds, fd_set *writefds,fd_set *exceptfds, struct timeval *timeout)
{
    return -1;
}
int mock_select_true_LCM(int nfds, fd_set *readfds, fd_set *writefds,fd_set *exceptfds, struct timeval *timeout)
{
    if(select_flag < 3)
    {
        select_flag++;
        return 1;
    }
    else
    {
        select_flag =0;
        return -1;
    }
}
int mock_select_zero_LCM(int nfds, fd_set *readfds, fd_set *writefds,fd_set *exceptfds, struct timeval *timeout)
{
    if(select_flag < 3)
    {
        select_flag++;
        return 0;
    }
    else
    {
        select_flag =0;
        return -1;
    }
}
ssize_t mock_recvfrom_true_LCM(int sockfd, void *buf, size_t len, int flags,struct sockaddr *src_addr, socklen_t *addrlen)
{
    return 0;
}

ssize_t mock_recvfrom_false_LCM(int sockfd, void *buf, size_t len, int flags,struct sockaddr *src_addr, socklen_t *addrlen)
{
    return -1;
}

TEST_F(LogServerLCM_UT, udpServer_select_false){
    Stub stub;
    stub.set(select, mock_select_false_LCM);
    stub.set(bind, mock_bind_true_LCM);
    stub.set(recvfrom, mock_recvfrom_false_LCM);
    LogServerLCM::getInstance().mKeepRunning = 1;
    LogServerLCM::getInstance().udpServer();
}

TEST_F(LogServerLCM_UT, udpServer_select_true){
    Stub stub;
    stub.set(select, mock_select_true_LCM);
    stub.set(bind, mock_bind_true_LCM);
    stub.set(recvfrom, mock_recvfrom_false_LCM);
    LogServerLCM::getInstance().mKeepRunning = 1;
    LogServerLCM::getInstance().udpServer();
}

TEST_F(LogServerLCM_UT, udpServer_select_true_recv_true){
    Stub stub;
    stub.set(select, mock_select_true_LCM);
    stub.set(bind, mock_bind_true_LCM);
    stub.set(recvfrom, mock_recvfrom_true_LCM);
    LogServerLCM::getInstance().mKeepRunning = 1;
    LogServerLCM::getInstance().udpServer();
}

TEST_F(LogServerLCM_UT, stop){
    LogServerLCM::getInstance().stop();
    LogServerLCM::getInstance().stop();
}
