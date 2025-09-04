/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SD_SERVICE_HPP
#define COM_SD_SERVICE_HPP

#include "com/Types.hpp"
#include "config/Common.hpp"
#include "config/someip/Service.hpp"

namespace com
{
namespace sd
{
/**
 * @brief Take over the config namespace.
 *
 * Both namespaces are closely related, because we handle config-related data in sd.
 */
using namespace com::config;

using RequiredVersionedInstanceIdContainer   = ara::core::Vector<config::RequiredVersionedInstanceId>;
using VersionedInstanceIdContainer           = ara::core::Vector<config::VersionedInstanceId>;
using SomeIpRequiredServiceInstanceContainer = Vector<config::someip::RequiredServiceInstance>;

} // namespace sd
} // namespace com

#endif // COM_SD_SERVICE_HPP
