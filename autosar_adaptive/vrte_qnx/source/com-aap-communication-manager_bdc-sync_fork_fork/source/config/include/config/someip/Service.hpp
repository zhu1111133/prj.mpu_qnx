/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef COM_CONFIG_SOMEIP_SERVICE_HPP
#define COM_CONFIG_SOMEIP_SERVICE_HPP

#include "COMClientFlatBuffer/comclient_flatcfg_generated.h"
#include "ara/com/types.h"
#include "config/Common.hpp"

namespace com
{
namespace config
{
namespace someip
{
using Event  = COMCLIENTFlatBuffer::SomeipEvent;
using Method = COMCLIENTFlatBuffer::SomeipMethod;
using Field  = COMCLIENTFlatBuffer::SomeipField;

using ProvidedServiceInstance = COMCLIENTFlatBuffer::ProvidedSomeipInstance;
using RequiredServiceInstance = COMCLIENTFlatBuffer::RequiredSomeipInstance;

} // namespace someip
} // namespace config
} // namespace com

#endif // COM_CONFIG_SOMEIP_SERVICE_HPP
