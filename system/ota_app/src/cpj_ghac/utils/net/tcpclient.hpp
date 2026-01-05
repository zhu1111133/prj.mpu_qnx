

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/net/tcpclient.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef TCPCLIENT_HPP
#define TCPCLIENT_HPP
#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace net
{
class TcpClient
{
public:
    using Ptr = std::unique_ptr<TcpClient>;

    /// Explicit parameterized constructor
    explicit TcpClient() noexcept = default;

    /// Copy Semantics
    TcpClient(const TcpClient&) = delete;
    /// Move Semantics
    TcpClient(TcpClient&& that) noexcept = delete;
    /// Copy Semantics
    TcpClient& operator=(const TcpClient& that) = delete;
    /// Move Semantics
    TcpClient& operator=(TcpClient&&) = delete;

    /// Virtual destructor
    virtual ~TcpClient() = default;

    virtual void startConnect(const String& url, UInt16 port, FLoat timeout_sec = 5.0, UInt16 local_port = 0); /*PRQA S 3012 EOF*/
};

}  // namespace net
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //TCPCLIENT_HPP
