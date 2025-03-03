#ifndef NMMESSAGE_H_INCLUDED
#define NMMESSAGE_H_INCLUDED
#include <NmChannelConfig.h>
#include <gmock/gmock.h>
#include <ara/core/vector.h>

namespace nm
{
using PduLengthType = uint16_t;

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
    class CNmMessageReceivedHandler
    {
    public:
        virtual ~CNmMessageReceivedHandler() = default;
        /// Notify that a NM message has been received
        virtual void onNotified(const CNmMessageData&) = 0;
    };

    class CNmMessageSentHandler
    {
    public:
        virtual ~CNmMessageSentHandler() = default;
        /// Notify that a NM message has been sent
        virtual void onNotified(const CNmMessageData&) = 0;
    };

    explicit CNmMessage(const CNmChannelConfig&)
    {
    }
};
} // namespace nm

#endif
