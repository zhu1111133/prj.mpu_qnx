#include "gtest/gtest.h"

#ifndef DOIP_TCP_PORT_DATA
#define DOIP_TCP_PORT_DATA 13400U
#endif

#include "tcprequest.hpp"

using namespace bosch::bsw::swupdate::doip;

TEST(TcpRequestTest, ConnectReturnsSuccess)
{
    TcpRequest req("127.0.0.1", 8080);
    auto result = req.connect();
    EXPECT_EQ(result, static_cast<int>(TcpRequestResult::TCP_REQUEST_HANDLE_SUCCESS));
}

TEST(TcpRequestTest, SendAndReceiveReturnLength)
{
    TcpRequest req("127.0.0.1", 8080);
    std::ignore = req.connect();

    char sendBuf[] = "hello";
    auto sent = req.sendData(sendBuf, 5);
    EXPECT_EQ(sent, 5);

    char recvBuf[16] = {};
    auto received = req.receiveData(recvBuf, 16);
    EXPECT_EQ(received, 16);

    req.disConnect();
}
