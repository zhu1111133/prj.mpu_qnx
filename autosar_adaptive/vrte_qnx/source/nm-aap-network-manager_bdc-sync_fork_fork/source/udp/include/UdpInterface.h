//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
///@file UdpInterface.h
///@brief UDP interface
//=============================================================================

#ifndef UDPINTERFACE_H_INCLUDED
#define UDPINTERFACE_H_INCLUDED

#include <LogManager.h>
#include <NmChannelConfig.h>
#include <ara/core/string.h>
#include <arpa/inet.h>
#include <cstring> // used for memset()
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

namespace nm
{
/// @brief: UDP interface
class CUdpInterface
{
public:
    CUdpInterface(const CNmChannelConfig& f_config);
    virtual ~CUdpInterface();
    // rule of five
    CUdpInterface()                                = delete;
    CUdpInterface(const CUdpInterface&)            = delete;
    CUdpInterface(CUdpInterface&&)                 = delete;
    CUdpInterface& operator=(const CUdpInterface&) = delete;
    CUdpInterface& operator=(CUdpInterface&&)      = delete;

protected:
    /* RULECHECKER_comment(1, 2, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    int32_t m_socketId{0};
    int32_t m_socketStatus;
};
} // namespace nm

#endif
