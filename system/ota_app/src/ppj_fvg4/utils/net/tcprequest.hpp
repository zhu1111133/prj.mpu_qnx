

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/doip/tcprequest.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       HHI2SGH
/// @version
/// @remarks

#ifndef LIB_DOIP_TCP_REQUEST_HPP__
#define LIB_DOIP_TCP_REQUEST_HPP__

#include <iostream>
#include <exception>
#include "poco/poco_net_includes.hpp"

#include "logcontextcapturer.hpp"
#include "typesdefine.hpp"
// #include "doiptype.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace doip
{
using TcpRequestResult = enum class TcpRequestResultDef : Int32 {
    TCP_REQUEST_HANDLE_SUCCESS = 0,
    TCP_REQUEST_CONNECT_ERROR = -1,
    TCP_REQUEST_SEND_ERROR = -2,
    TCP_REQUEST_RECV_ERROR = -3,
};

class TcpRequest
{
public:
    TcpRequest(String hostAddress, UInt16 portNumber)
        : hostAddress_{hostAddress}, portNumber_{portNumber}
    {
    }

    virtual ~TcpRequest() = default;

    Int32 connect()
    {
        Int32 ret{Int32(TcpRequestResult::TCP_REQUEST_HANDLE_SUCCESS)};
        //std::cout << "TcpRequest: dst ip: " << hostAddress_ << ", connect(), begin" << std::endl;
        Poco::Net::SocketAddress sa(hostAddress_.c_str(), portNumber_);
        try {
            streamSocket_ = Poco::Net::StreamSocket(sa);
        }
        catch (Poco::Exception& ex) {
            std::cout << "TcpRequest: connect: " << hostAddress_ << ", " << ex.displayText() << std::endl;
            ret = Int32(TcpRequestResult::TCP_REQUEST_CONNECT_ERROR);
        }
        //std::cout << "TcpRequest: dst ip: " << hostAddress_ << ", connect(), end" << std::endl;
        return ret;
    }

    Int32 sendData(const void* buffer, Int32 length)
    {
        Int32 ret{Int32(TcpRequestResult::TCP_REQUEST_HANDLE_SUCCESS)};
        try {
            ret = streamSocket_.sendBytes(buffer, length);
        }
        catch (Poco::Exception& ex) {
            std::cout << "TcpRequest: sendData: " << hostAddress_ << ", " << ex.displayText() << std::endl;
            ret = Int32(TcpRequestResult::TCP_REQUEST_SEND_ERROR);
        }
        return ret;
    }

    Int32 receiveData(void* buffer, Int32 length)
    {
        Int32 ret{Int32(TcpRequestResult::TCP_REQUEST_HANDLE_SUCCESS)};
        try {
            ret = streamSocket_.receiveBytes(buffer, length);
        }
        catch (Poco::Exception& ex) {
            std::cout << "TcpRequest: receiveData: " << hostAddress_ << ", " << ex.displayText() << std::endl;
            ret = Int32(TcpRequestResult::TCP_REQUEST_RECV_ERROR);
        }
        return ret;
    }

    void disConnect()
    {
        try {
            streamSocket_.shutdown();
            std::cout << "TcpRequest: disConnect: " << hostAddress_ << std::endl;
        }
        catch (Poco::Exception& ex) {
            std::cout << "TcpRequest: disConnect: " << hostAddress_ << ", " << ex.displayText() << std::endl;
        }
    }

private:
    String hostAddress_{};
    UInt16 portNumber_{DOIP_TCP_PORT_DATA};
    Poco::Net::StreamSocket streamSocket_{};
};

}  // namespace doip
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  // LIB_DOIP_TCP_REQUEST_HPP__
