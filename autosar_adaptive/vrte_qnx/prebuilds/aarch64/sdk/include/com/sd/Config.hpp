//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_SD_CONFIG_HPP
#define COM_SD_CONFIG_HPP

#include "pipc/rte/ProviderId.hpp"
#include "pipc/transport/Port.hpp"

namespace com
{
namespace sd
{
/**
 * @brief The port used for ARA Service Discovery with Implicit IPC deployments.
 */
// clang-format off
// coverity[autosar_cpp14_m3_4_1_violation] This is a config variable, should be kept here for better readability and maintenance.
static constexpr pipc::transport::Port SdPortImplicitIpc{1U};
// clang-format on

/**
 * @brief The port used for ARA Service Discovery with Explicit IPC deployments.
 */
// clang-format off
// coverity[autosar_cpp14_m3_4_1_violation] This is a config variable, should be kept here for better readability and maintenance.
static constexpr pipc::transport::Port SdPortExplicitIpc{2U};
// clang-format on

/**
 * @brief The port used for ARA Service Discovery with Some/Ip deployments.
 */
// clang-format off
// coverity[autosar_cpp14_m3_4_1_violation] This is a config variable, should be kept here for better readability and maintenance.
static constexpr pipc::transport::Port SdPortSomeIp{3U};
// clang-format on
class Config
{
public:
    /**
     * @brief The providerId used for ARA Service Discovery with Implicit IPC deployments.
     *
     * @remark
     * This id is not actually used, but needs to be available to return a provider id
     * through the RTE's IApp interface.
     */
    static pipc::session::ProviderId ProviderIdImplicitIpc;

    /**
     * @brief The providerId used for ARA Service Discovery with Explicit IPC deployments.
     *
     * @remark
     * This id is not actually used, but needs to be available to return a provider id
     * through the RTE's IApp interface.
     */
    static pipc::session::ProviderId ProviderIdExplicitIpc;

    /**
     * @brief The providerId used for ARA Service Discovery with Some/Ip deployments.
     */
    static pipc::session::ProviderId ProviderIdSomeIp;
};

} // namespace sd
} // namespace com

#endif // COM_SD_CONFIG_HPP
