#ifndef UDPCLIENT_H_INCLUDED
#define UDPCLIENT_H_INCLUDED

#include <NmMessage.h>

#include "gmock/gmock.h"
#include <chrono>

#define CHECK_SENDING_MSG_FLAG_PERIOD 20

namespace nm
{
class CUdpClient
{
public:
    CUdpClient(const CNmChannelConfig&, CNmMessage&) : m_isRunning(false) {}
    ~CUdpClient(){}

    bool initialize(const CNmChannelConfig&) { return initFlg; };
    void startSendingThread() { m_isRunning = true; };
    void stopSendingThread() { m_isRunning = false; };
public:
    bool m_isRunning;
    static bool initFlg;
};
} // namespace nm

#endif // UDPCLIENT_H