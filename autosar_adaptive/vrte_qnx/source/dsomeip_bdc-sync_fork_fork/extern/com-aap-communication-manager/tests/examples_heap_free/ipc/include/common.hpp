/// @copyright : 2024 ETAS GmbH & DENSO Corporation. All rights reserved.

#ifndef VRTE_COM_EXAMPLES_IPC_COMMON_HPP
#define VRTE_COM_EXAMPLES_IPC_COMMON_HPP

#include "ara/com/types.h"
#include "ara/core/initialization.h"

/**
 * @brief The InstanceIdentifier used for the IpcExample service.
 *
 * COM does not have a specific configuration for IPC instances.
 * You can use any string as InstanceIdentifier.
 */
static ara::com::InstanceIdentifier IpcExampleInstance("1");

#endif // VRTE_COM_EXAMPLES_IPC_COMMON_HPP
