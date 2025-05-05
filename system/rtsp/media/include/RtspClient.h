#pragma once
#include <map>
#include <vector>
#include <string>

#include "TcpServer.h"
#include "UsageEnvironment.h"
#include "RtspConnection.h"
#include "MediaSession.h"
#include "Event.h"
#include <mutex>

class RtspConnection;

class RtspClient;

using ResponseHandler = void (*)(RtspClient*, int, char*);

class Request
{
public:
    Request();
    std::string requestName()
    {
        return mRequestName;
    }

private:
    uint32_t         mCSeq;
    std::string      mRequestName;
    ResponseHandler* mHandler;
};
#define RESPONSE_BUFFER_SIZE (20480)

class RtspClient
{
public:
    static RtspClient* createNew(const char* url, UsageEnvironment* env);
    RtspClient(const char* url, UsageEnvironment* env);
    virtual ~RtspClient();
    UsageEnvironment* envir() const
    {
        return mEnv;
    }
    static void readCallback(void* arg);
    void        handleRead();
    bool        connectToServer(int socketNum, uint16_t portNum);
    bool        openConnection();
    bool        parseRtspUrl(const std::string& url);
    void        sendRequest(Request* req);
    void        sendOptionsRequest();
    void        sendDescribeRequest();
    void        sendSetupRequest();
    void        sendPlayRequest();
    void        sendTeardownRequest();
    void        setUserAgentString(char const* userAgentName);
    void        setRequestFields(Request* req, std::string& url);

private:
    IOEvent*          mIOEvent;
    UsageEnvironment* mEnv;
    int               mSocketFd;
    uint16_t          mServerPortNum;
    std::string       mUrl;
    std::string       mServerAddr;
    MediaSession*     mMediaSession;
    TriggerEvent*     mTriggerEvent;
    std::mutex        mMutex;
};
