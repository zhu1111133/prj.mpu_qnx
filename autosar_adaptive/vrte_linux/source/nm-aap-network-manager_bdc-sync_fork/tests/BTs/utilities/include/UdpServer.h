#ifndef UDPSERVER_H
#define UDPSERVER_H

#include <UdpInterface.h>
#include <mutex>
#include <vector>
#include <atomic>
#include <chrono>
// constexpr uint32_t UDPNM_PDU_LENGTH_MAX = 18U;

namespace nm
{
enum eForward
{
    eNoForward        = 0,
    eForwardAll       = 1,
    eForwardSelective = 2
};
/// @brief: UDP listener
class UdpServer : public UdpInterface
{
public:
    // If you set the address to config.nmNetworkAddress and nmRemoteAddress, it works as multicast.
    UdpServer(const NmChannelConfig& config, eForward forward = eNoForward);
    ~UdpServer();
    static void ReceivingThread(nm::UdpServer* pMe);
    void stopReceivingThread();
    bool getBuffer(uint8_t* Buffer, size_t size);
    void clearBuffer();
    void startCheckSendNmMsgCount(const double& period_msec);
    uint32_t stopCheckSendNmMsgCount(void);
    uint32_t getCheckSendNmMsgCount(void) const { return m_SendNmMsgCount; }
    std::vector<uint8_t> getLastSendNmMsg(void) const { return m_SendNmMsgBuffer; }
    void getLastSendNmMsg(uint8_t* buffer, size_t len) const {
        if(buffer){
            size_t i = 0;
            for(const auto& buf:m_SendNmMsgBuffer){
                if(i < len){
                    buffer[i] = buf;
                }
                ++i;
            }
        }
    }

protected:
    bool bRecv;
    std::vector<uint8_t> buffer;
    std::mutex m_mutex;
    bool bContinue;
    eForward eforward;
    NmChannelConfig nmConfig;

    //    uint32_t nmMessageLength;
    //    time_t nmServerTimeout;
    //    std::string nmChannelInstanceID;

private:
    struct sockaddr_in localIpAddress;
    std::atomic<uint32_t> m_SendNmMsgCount;
    std::vector<uint8_t> m_SendNmMsgBuffer;
    std::atomic<double> m_PeriodMSec;
    std::atomic<double> m_StartTime;
    void init();
};
} // namespace nm

#endif // UDPSERVER_H
