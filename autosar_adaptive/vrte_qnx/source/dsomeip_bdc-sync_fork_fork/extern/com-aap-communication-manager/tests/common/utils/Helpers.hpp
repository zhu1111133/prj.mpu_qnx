//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_COMMON_UTILS_HELPERS_HPP
#define COM_COMMON_UTILS_HELPERS_HPP

#include "pipc/transport/Message.hpp"
#include "sd/ServerMsg.hpp"

namespace com
{
namespace utils
{
namespace helpers
{
template<typename TServerMsg>
TServerMsg& getServerMsgPayload(const void* msg)
{
    auto& datagram = *reinterpret_cast<pipc::transport::Datagram<com::sd::ServerMsg>*>(const_cast<void*>(msg));
    return datagram.payload().get<TServerMsg>();
}
} // namespace helpers
} // namespace utils
} // namespace com

#endif // COM_COMMON_UTILS_HELPERS_HPP
