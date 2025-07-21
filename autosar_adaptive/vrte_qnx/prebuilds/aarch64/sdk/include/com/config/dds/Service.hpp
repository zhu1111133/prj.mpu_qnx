/// @copyright : 2025 ETAS GmbH. All rights reserved.

#ifndef COM_CONFIG_DDS_SERVICE_HPP
#define COM_CONFIG_DDS_SERVICE_HPP

#include "COMClientFlatBuffer/comclient_flatcfg_generated.h"
#include "ara/com/types.h"
#include "config/Common.hpp"

namespace com
{
namespace config
{
namespace aradds
{
using Event  = COMCLIENTFlatBuffer::DdsEvent;
using Method = COMCLIENTFlatBuffer::DdsMethod;
using Field  = COMCLIENTFlatBuffer::DdsField;

using ProvidedServiceInstance = COMCLIENTFlatBuffer::ProvidedDdsInstance;
using RequiredServiceInstance = COMCLIENTFlatBuffer::RequiredDdsInstance;

} // namespace aradds
} // namespace config
} // namespace com

#endif // COM_CONFIG_DDS_SERVICE_HPP
