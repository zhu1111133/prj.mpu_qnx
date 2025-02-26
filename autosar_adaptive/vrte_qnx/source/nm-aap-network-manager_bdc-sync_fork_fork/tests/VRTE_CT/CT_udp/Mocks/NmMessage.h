#ifndef NMMESSAGE_H_INCLUDED
#define NMMESSAGE_H_INCLUDED
#include <NmChannelConfig.h>
#include <LogManager.h>
#include <gmock/gmock.h>
#include <ara/core/vector.h>
#include <ara/core/array.h>

#define UDPNM_PDU_LENGTH_MAX 64U
namespace nm
{
struct CNmMessageData
{
    struct CBVInfo
    {
        bool m_pniBit;
    } m_cbvInfo;
    ara::core::Vector<uint32_t> m_requestedPncIdentifiers;
};

class CNmMessage
{
public:
    explicit CNmMessage()
    {
    }
    ~CNmMessage(){
    }
    MOCK_METHOD0(getBuffer, uint8_t*());
    MOCK_METHOD0(getLength, uint32_t());
    MOCK_METHOD0(onMessageSent, void());
    MOCK_METHOD1(registerNmMessageSendRequestHandler, void(const std::function<void(void)>&));
    MOCK_METHOD0(unregisterNmMessageSendRequestHandler, void());
    MOCK_METHOD2(onMessageReceived, void(const ara::core::Array<uint8_t, UDPNM_PDU_LENGTH_MAX>&, uint32_t));
};
} // namespace nm

#endif
