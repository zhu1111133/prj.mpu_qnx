//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023-2024, ETAS GmbH and DENSO CORPORATION
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_SOMEIP_WORKERTHREADMSGS_HPP
#define COM_SOMEIP_WORKERTHREADMSGS_HPP

#include "ara/core/variant.h"
#include "config/Common.hpp"
#include "pipc/network/Socket.hpp"

namespace com
{
namespace someip
{
namespace msgs
{
/**
 * @brief Pipc socket offline message.
 */
struct PipcSocketOffline
{
    pipc::network::Socket* socket{};
};

/**
 * @brief Someip availability changed message.
 */
struct SomeipAvailabilityChanged
{
    com::config::VersionedServiceId versionedServiceId{};
    com::config::VersionedInstanceId versionedInstanceId{};
    bool available{};
};

/**
 * @brief Exit message.
 */
struct Exit
{
};

} // namespace msgs

/**
 * @brief Index of the message in the variant.
 */
// coverity[autosar_cpp14_m3_4_1_violation] Defined here for better readability and maintainability, used in someip Gateway.cpp
enum class ThreadMsg : uint8_t
{
    kPipcSocketOffline,
    kSomeipAvailabilityChanged,
    kExit
};

using ThreadMsgVariant = ara::core::Variant<msgs::PipcSocketOffline, msgs::SomeipAvailabilityChanged, msgs::Exit>;

} // namespace someip
} // namespace com

#endif
