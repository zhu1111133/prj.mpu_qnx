#include "Acceptor.h"
#include "SocketsOps.h"
#include <stdio.h>

Acceptor* Acceptor::createNew(UsageEnvironment* env, const Ipv4Address& addr)
{
    return new Acceptor(env, addr);
}

Acceptor::Acceptor(UsageEnvironment* env, const Ipv4Address& addr)
    : mEnv(env)
    , mAddr(addr)
    , mSocket(sockets::createTcpSock())
    , mNewConnectionCallback(nullptr)
{
    mSocket.setReuseAddr(1);
    mSocket.bind(mAddr);
    mAcceptIOEvent = IOEvent::createNew(mSocket.fd(), this);
    mAcceptIOEvent->setReadCallback(readCallback);
    mAcceptIOEvent->enableReadHandling();
}

Acceptor::~Acceptor()
{
    if (mListening)
    {
        mEnv->scheduler()->removeIOEvent(mAcceptIOEvent);
    }

    delete mAcceptIOEvent;
}

void Acceptor::listen()
{
    mListening = true;
    mSocket.listen(1024);
    mEnv->scheduler()->addIOEvent(mAcceptIOEvent);
}

void Acceptor::setNewConnectionCallback(NewConnectionCallback cb, void* arg)
{
    mNewConnectionCallback = cb;
    mArg                   = arg;
}

void Acceptor::readCallback(void* arg)
{
    Acceptor* acceptor = reinterpret_cast<Acceptor*>(arg);
    acceptor->handleRead();
}

void Acceptor::handleRead()
{
    int connfd = mSocket.accept();
    LOG_DEBUG("client connect: %d\n", connfd);
    if (mNewConnectionCallback)
    {
        mNewConnectionCallback(mArg, connfd);
    }
}
