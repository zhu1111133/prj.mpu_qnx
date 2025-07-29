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

#include "sd/Config.hpp"

namespace com
{
namespace sd
{
pipc::session::ProviderId Config::ProviderIdImplicitIpc{
    pipc::session::ProviderId{static_cast<uint64_t>(0U), static_cast<uint64_t>(0U), static_cast<uint8_t>(0U)}};

pipc::session::ProviderId Config::ProviderIdExplicitIpc{
    pipc::session::ProviderId{static_cast<uint64_t>(1U), static_cast<uint64_t>(0U), static_cast<uint8_t>(0U)}};

pipc::session::ProviderId Config::ProviderIdSomeIp{
    pipc::session::ProviderId{static_cast<uint64_t>(2U), static_cast<uint64_t>(0U), static_cast<uint8_t>(0U)}};
} // namespace sd
} // namespace com
