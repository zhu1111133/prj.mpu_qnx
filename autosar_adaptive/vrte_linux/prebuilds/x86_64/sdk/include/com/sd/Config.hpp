/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SD_CONFIG_HPP
#define COM_SD_CONFIG_HPP

#include "pipc/transport/Port.hpp"
#include "pipc/rte/ProviderId.hpp"

namespace com
{
namespace sd
{
/**
 * @brief The port used for ARA Service Discovery with IPC deployments.
 */
static constexpr pipc::transport::Port SdPortIpc = 1U;

/**
 * @brief The port used for ARA Service Discovery with Some/Ip deployments.
 */
static constexpr pipc::transport::Port SdPortSomeIp = 2U;

/**
 * @brief The providerId used for ARA Service Discovery with IPC deployments.
 *
 * @remark
 * This id is not actually used, but needs to be available to return a provider id
 * through the RTE's IApp interface.
 */
static pipc::rte::CustomProviderId<pipc::rte::ProviderIdFormat, 0U> ProviderIdIpc{0U, 0U, static_cast<uint16_t>(0U)};

/**
 * @brief The providerId used for ARA Service Discovery with Some/Ip deployments.
 */
static pipc::rte::CustomProviderId<pipc::rte::ProviderIdFormat, 0U> ProviderIdSomeIp{1U, 0U, static_cast<uint16_t>(0U)};

} // namespace sd
} // namespace com

#endif // COM_SD_CONFIG_HPP
