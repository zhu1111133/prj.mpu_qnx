#include "TcpConnection.h"
#include "SocketsOps.h"
#include <stdio.h>

#include <unistd.h>
#include <stdlib.h>

TcpConnection::TcpConnection(UsageEnvironment *env, int sockfd)
    : mEnv(env)
    , mSocket(sockfd)
    , mDisconnectionCallback(nullptr)
    , mArg(nullptr)
{
    mTcpConnIOEvent = IOEvent::createNew(sockfd, this);
    mTcpConnIOEvent->setReadCallback(readCallback);
    mTcpConnIOEvent->setWriteCallback(writeCallback);
    mTcpConnIOEvent->setErrorCallback(errorCallback);
    mTcpConnIOEvent->enableReadHandling(); // open read callback 
    mEnv->scheduler()->addIOEvent(mTcpConnIOEvent);
}

TcpConnection::~TcpConnection()
{
    mEnv->scheduler()->removeIOEvent(mTcpConnIOEvent);
    delete mTcpConnIOEvent;
}

void TcpConnection::setDisconnectionCallback(DisconnectionCallback cb, void *arg)
{
    mDisconnectionCallback = cb;
    mArg = arg;
}

void TcpConnection::enableReadHandling()
{
    if (mTcpConnIOEvent->isReadHandling())
        return;

    mTcpConnIOEvent->enableReadHandling();
    mEnv->scheduler()->updateIOEvent(mTcpConnIOEvent);
}

void TcpConnection::enableWriteHandling()
{
    if (mTcpConnIOEvent->isWriteHandling())
        return;

    mTcpConnIOEvent->enableWriteHandling();
    mEnv->scheduler()->updateIOEvent(mTcpConnIOEvent);
}

void TcpConnection::enableErrorHandling()
{
    if (mTcpConnIOEvent->isErrorHandling())
        return;

    mTcpConnIOEvent->enableErrorHandling();
    mEnv->scheduler()->updateIOEvent(mTcpConnIOEvent);
}

void TcpConnection::disableReadeHandling()
{
    if (!mTcpConnIOEvent->isReadHandling())
        return;

    mTcpConnIOEvent->disableReadeHandling();
    mEnv->scheduler()->updateIOEvent(mTcpConnIOEvent);
}

void TcpConnection::disableWriteHandling()
{
    if (!mTcpConnIOEvent->isWriteHandling())
        return;

    mTcpConnIOEvent->disableWriteHandling();
    mEnv->scheduler()->updateIOEvent(mTcpConnIOEvent);
}

void TcpConnection::disableErrorHandling()
{
    if (!mTcpConnIOEvent->isErrorHandling())
        return;

    mTcpConnIOEvent->disableErrorHandling();
    mEnv->scheduler()->updateIOEvent(mTcpConnIOEvent);
}

void TcpConnection::handleRead()
{
    int ret = mInputBuffer.read(mSocket.fd());

    if (ret == 0)
    {
        printf ("client disconnect\n");
        handleDisconnection();
        return;
    }
    else if (ret < 0)
    {
        printf ("read err\n");
        handleDisconnection();
        return;
    }

    /* 先取消读 */
    // this->disableReadeHandling();
    handleReadBytes();
}

void TcpConnection::handleReadBytes()
{
    printf ("default read handle\n");
    mInputBuffer.retrieveAll();
}

void TcpConnection::handleWrite()
{
    printf ("default wirte handle\n");
    mOutBuffer.retrieveAll();
}

void TcpConnection::handleError()
{
    printf ("default error handle\n");
}

void TcpConnection::readCallback(void *arg)
{
    TcpConnection *tcpConnection = (TcpConnection *)arg;
    tcpConnection->handleRead();
}

void TcpConnection::writeCallback(void *arg)
{
    TcpConnection *tcpConnection = (TcpConnection *)arg;
    tcpConnection->handleWrite();
}

void TcpConnection::errorCallback(void *arg)
{
    TcpConnection *tcpConnection = (TcpConnection *)arg;
    tcpConnection->handleError();
}

void TcpConnection::handleDisconnection()
{
    if (mDisconnectionCallback)
        mDisconnectionCallback(mArg, mSocket.fd());
}