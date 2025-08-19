//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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
        /** @brief Equal operator (used mainly for testing). */
        inline bool operator==(const Header& other) const
        {
            return ((dstPort == other.dstPort) && (srcPort == other.srcPort));
        }

        Port dstPort;
        Port srcPort;
    };

    struct DataHeader
    {
        /** @brief Equal operator (used mainly for testing). */
        inline bool operator==(const DataHeader& other) const
        {
            return (dstPort == other.dstPort);
        }

        Port dstPort;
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
    /** @brief Equal operator. */
    inline bool operator==(const UserMsg& other) const
    {
        bool result = true;
        result &= value == other.value;
        result &= some[0] == other.some[0];
        result &= some[1] == other.some[1];
        result &= some[2] == other.some[2];
        return (value == other.value);
    }

    uint16_t some[3];
    uint8_t value;
};
class UserLayer : public protocol::DefaultLayer
{
public:
    struct Header
    {
        /** @brief Equal operator (used mainly for testing). */
        inline bool operator==(const Header& other) const
        {
            return (sessionId == other.sessionId);
        }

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
