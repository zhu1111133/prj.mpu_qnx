#include <algorithm>
#include <assert.h>
#include <stdio.h>
#include <cstring>
#include <iostream>

#include "logger.h"
#include "RtspClient.h"


RtspClient* RtspClient::createNew(const char* rtspURL, UsageEnvironment* env)
{
    return new RtspClient(rtspURL, env);
}

RtspClient::RtspClient(const char* rtspURL, UsageEnvironment* env)
    : mUrl(rtspURL)
    , mEnv(env)
{
}

RtspClient::~RtspClient()
{
}

bool RtspClient::parseRtspUrl(const std::string& url)
{
    if (url.empty())
    {
        LOG_ERROR("URL is empty\n");
        return false;
    }

    const std::string rtspPrefix = "rtsp://";
    if (url.rfind(rtspPrefix, 0) != 0)
    {
        LOG_ERROR("Invalid RTSP URL: must start with 'rtsp://'\n");
        return false;
    }

    std::string urlWithoutPrefix = url.substr(rtspPrefix.size());

    auto colonPos = urlWithoutPrefix.find(':');
    auto slashPos = urlWithoutPrefix.find('/');

    if (colonPos != std::string::npos && (slashPos == std::string::npos || colonPos < slashPos))
    {
        mServerAddr = urlWithoutPrefix.substr(0, colonPos); // server ip

        std::string portStr = urlWithoutPrefix.substr(
            colonPos + 1, slashPos == std::string::npos ? std::string::npos : slashPos - colonPos - 1);

        auto isNumber = [](const std::string& str)
        { return !str.empty() && std::all_of(str.begin(), str.end(), ::isdigit); };
        if (!isNumber(portStr))
        {
            LOG_ERROR("Invalid port number:  %s\n", portStr.c_str());
            return false;
        }
        mServerPortNum = std::stoi(portStr);
    }
    else
    {
        mServerAddr    = urlWithoutPrefix.substr(0, slashPos); // server ip
        mServerPortNum = 554;                                  // rtsp default port
    }

    LOG_DEBUG("Parsed server address: %s", mServerAddr.c_str());
    LOG_DEBUG("Parsed server port: %d", mServerPortNum);
    return true;
}

void RtspClient::readCallback(void* arg)
{
    RtspClient* client = (RtspClient*)arg;
    client->handleRead();
}

void RtspClient::handleRead()
{
    LOG_DEBUG("handleRead ");
}

bool RtspClient::connectToServer(int socketNum, uint16_t portNum)
{
    struct sockaddr_in addr    = {0};
    socklen_t          addrlen = sizeof(addr);
    addr.sin_family            = AF_INET;
    addr.sin_port              = htons(portNum);
    addr.sin_addr.s_addr       = inet_addr(mServerAddr.c_str());
    if (::connect(socketNum, (struct sockaddr*)&addr, addrlen) != 0)
    {
        return false;
    }
    mIOEvent = IOEvent::createNew(socketNum, this);
    mIOEvent->setReadCallback(readCallback);
    mIOEvent->enableReadHandling();
    envir()->scheduler()->addIOEvent(mIOEvent);
    return true;
}

bool RtspClient::openConnection()
{
    while (true)
    {
        if (parseRtspUrl(mUrl.c_str()))
        {
            break;
        }
        mSocketFd   = sockets::createTcpSock();
        bool result = connectToServer(mSocketFd, mServerPortNum);
        if (!result)
        {
            break;
        }
        return result;
    }
    return false;
}

void RtspClient::sendRequest(Request* req)
{
    while (true)
    {
        if (mSocketFd < 0)
        {
            bool result = openConnection();
            if (!result)
                break;
        }
        const char* protocolStr = "RTSP/1.0";
        setRequestFields(req, mUrl);
    }
}

void RtspClient::setRequestFields(Request* req, std::string& url)
{
    if (req->requestName() == "DESCRIBE")
    {
        std::cout << "send DESCRIBE cmd\n";
    }
    else if (req->requestName() == "OPTIONS")
    {
        std::cout << "send OPTIONS cmd\n";
    }
    else if (req->requestName() == "ANNOUNCE")
    {
        std::cout << "send ANNOUNCE cmd\n";
    }
    else if (req->requestName() == "SETUP")
    {
        std::cout << "send SETUP cmd\n";
    }
    else if (req->requestName() == "PLAY")
    {
        std::cout << "send PLAY cmd\n";
    }
    else if (req->requestName() == "TEARDOWN")
    {
        std::cout << "send TEARDOWN cmd\n";
    }
}

void RtspClient::sendDescribeRequest()
{
    bool result = parseRtspUrl(mUrl.c_str());
}

void RtspClient::sendOptionsRequest()
{
}

void RtspClient::sendSetupRequest()
{
}
void RtspClient::sendPlayRequest()
{
}
void RtspClient::sendTeardownRequest()
{
}

void RtspClient::setUserAgentString(char const* userAgentName)
{
}
