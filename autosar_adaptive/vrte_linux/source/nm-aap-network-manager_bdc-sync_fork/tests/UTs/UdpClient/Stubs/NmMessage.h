#ifndef NMMESSAGE_H_INCLUDED
#define NMMESSAGE_H_INCLUDED
#include <NmChannelConfig.h>
#include <ara/core/array.h>
#include <atomic>
#include <gmock/gmock.h>

#define DEFAULT_BYTE 0x00U           // Default byte for unsigned int
#define UDPNM_PDU_LENGTH_MAX 18U     // UdpNm max PDU length
#define UDPNM_PDU_OFF 0xFFFFFFFF     // UdpNm Off value to be used by cbvPosition and nidPosition
#define MAX_POS_SETTING 5            // Maximum number of combination for pos setting
#define DEFAULT_BUFFER_ADDR_OFFSET 2 // Default value for userBufferAddressOffset

namespace nm
{
const ara::core::Array<std::pair<uint32_t, uint32_t>, MAX_POS_SETTING> k_udpNmPduValidPosSettings
    = {std::make_pair(UDPNM_PDU_OFF, UDPNM_PDU_OFF),
       std::make_pair(0, 1),
       std::make_pair(1, 0),
       std::make_pair(UDPNM_PDU_OFF, 0),
       std::make_pair(0, UDPNM_PDU_OFF)};

using PduLengthType = uint16_t;

class CNmMessage
{
public:
    CNmMessage()
    {
    }
    CNmMessage(const CNmChannelConfig&)
    {
    }
    MOCK_METHOD0(getLength, uint32_t());
    MOCK_METHOD0(getUserBufferAddressOffset, uint32_t());
    MOCK_METHOD0(getBuffer, uint8_t*());
    MOCK_METHOD1(setControlBitVector, void(uint8_t));
    MOCK_METHOD0(onMessageSent, void());
    void registerNmMessageSendRequestHandler(const std::function<void(void)>& f_handler)
    {
        m_sendRequestHandler = f_handler;
    }

    void unregisterNmMessageSendRequestHandler()
    {
        m_sendRequestHandler = nullptr;
    }

    void requestSendNmMessage() const
    {
        if (m_sendRequestHandler)
        {
            m_sendRequestHandler();
        }
    }

private:
    std::function<void(void)> m_sendRequestHandler;
};
} // namespace nm

#endif
