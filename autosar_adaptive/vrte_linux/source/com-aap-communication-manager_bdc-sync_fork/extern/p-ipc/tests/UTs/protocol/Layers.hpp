#ifndef PROTOCOL_LAYERS
#define PROTOCOL_LAYERS

#include "pipc/protocol/DefaultLayer.hpp"

/** @brief Network layer without header info. */
using Socket = uint32_t;

using namespace pipc;

class NetworkLayer : public protocol::DefaultLayer
{
public:
    /** @brief Equal operator. */
    inline bool operator==(const NetworkLayer& other) const
    {
        return (socket_ == other.socket_);
    }

    template<typename T>
    constexpr ReturnCode send(const T&)
    {
        // TODO: Do something useful
        return ReturnCode::kOk;
    }

    Socket socket_;
};

/** @brief Transport layer with 2 ports. */
using Port = uint16_t;
class TransportLayer : public protocol::DefaultLayer
{
public:
    struct Header
    {
        Port dstPort;
        Port srcPort;
    };

    constexpr void prepare(Header&)
    {
    }

    /** @brief Equal operator. */
    inline bool operator==(const TransportLayer& other) const
    {
        return (dstPort_ == other.dstPort_) && (srcPort_ == other.srcPort_);
    }

    Port dstPort_;
    Port srcPort_;
};

/** @brief Session layer with with a SessionId. */
using SessionId = uint8_t;
struct UserMsg
{
    uint16_t some[3];
    uint8_t value;
};
class UserLayer : public protocol::DefaultLayer
{
public:
    struct Header
    {
        /** @brief Session ID (255 is reserved for session layer messages). */
        SessionId sessionId;
    };

    constexpr void prepare(Header&)
    {
    }

    /** @brief Equal operator. */
    inline bool operator==(const UserLayer& other) const
    {
        return (sessionId_ == other.sessionId_);
    }

    SessionId sessionId_;
};

#endif /* PROTOCOL_LAYERS */
