/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef COM_CONFIG_IPC_SERVICE_HPP
#define COM_CONFIG_IPC_SERVICE_HPP

#include "COMClientFlatBuffer/comclient_flatcfg_generated.h"
#include "ara/com/types.h"
#include "config/Common.hpp"

namespace com
{
namespace config
{
namespace ipc
{
using Event  = COMCLIENTFlatBuffer::IpcEvent;
using Method = COMCLIENTFlatBuffer::IpcMethod;
using Field  = COMCLIENTFlatBuffer::IpcField;

using ProvidedServiceInstance = COMCLIENTFlatBuffer::ProvidedIpcInstance;
using RequiredServiceInstance = COMCLIENTFlatBuffer::RequiredIpcInstance;

} // namespace ipc
} // namespace config
} // namespace com

#endif // COM_CONFIG_IPC_SERVICE_HPP
