#include <algorithm>
#include <stdio.h>

#include "logger.h"
#include "RtspServer.h"

RtspServer* RtspServer::createNew(UsageEnvironment* env, Ipv4Address& addr)
{
    return new RtspServer(env, addr);
}

RtspServer::RtspServer(UsageEnvironment* env, const Ipv4Address& addr)
    : TcpServer(env, addr)
{
    mTriggerEvent = TriggerEvent::createNew(this);
    mTriggerEvent->setTriggerCallback(triggerCallback);
}

RtspServer::~RtspServer()
{
    delete mTriggerEvent;
}

void RtspServer::handleNewConnection(int fd)
{
    LOG(LOG_INFO,"RtspServer::handleNewConnection %d",fd);
    RtspConnection* connection = RtspConnection::createNew(this, fd);
    connection->setDisconnectionCallback(disconnectionCallback, this);
    mConnections.insert(std::make_pair(fd, connection));
}

void RtspServer::disconnectionCallback(void* arg, int sockfd)
{
    LOG(LOG_INFO,"RtspServer::disconnectionCallback %d",sockfd);
    RtspServer* rtspServer = (RtspServer*)arg;
    rtspServer->handleDisconnection(sockfd);
}

void RtspServer::handleDisconnection(int sockfd)
{
    std::lock_guard<std::mutex> lock(mMutex);
    mDisconnectionList.push_back(sockfd);
    mEnv->scheduler()->addTriggerEvent(mTriggerEvent);
}

bool RtspServer::addMediaSession(MediaSession* mediaSession)
{
    if (mMediaSessions.find(mediaSession->name()) != mMediaSessions.end())
        return false;

    mMediaSessions.insert(std::make_pair(mediaSession->name(), mediaSession));

    return true;
}

MediaSession* RtspServer::lookupMediaSession(std::string name)
{
    std::map<std::string, MediaSession*>::iterator it = mMediaSessions.find(name);
    if (it == mMediaSessions.end())
        return nullptr;

    return it->second;
}

std::string RtspServer::getUrl(MediaSession* session)
{
    char url[200];

    snprintf(
        url, sizeof(url), "rtsp://%s:%d/%s", sockets::getLocalIp().c_str(), mAddr.getPort(), session->name().c_str());

    return std::string(url);
}

void RtspServer::triggerCallback(void* arg)
{
    RtspServer* rtspServer = (RtspServer*)arg;
    rtspServer->handleDisconnectionList();
}

void RtspServer::handleDisconnectionList()
{
    std::lock_guard<std::mutex> lock(mMutex);

    for (auto it : mDisconnectionList)
    {
        int  sockfd = it;
        auto iter   = mConnections.find(sockfd);
        delete iter->second;
        mConnections.erase(sockfd);
    }

    mDisconnectionList.clear();
}
