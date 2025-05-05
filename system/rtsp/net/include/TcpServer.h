#pragma once
#include <map>

#include "Acceptor.h"
#include "UsageEnvironment.h"
#include "InetAddress.h"
#include "TcpConnection.h"

class TcpServer
{
public:
    virtual ~TcpServer();

    void start();

protected:
    TcpServer(UsageEnvironment* env, const Ipv4Address& addr);
    virtual void handleNewConnection(int connfd) = 0;

private:
    static void newConnectionCallback(void* arg, int connfd);

protected:
    UsageEnvironment* mEnv;
    Acceptor*         mAcceptor;
    Ipv4Address       mAddr;
};
