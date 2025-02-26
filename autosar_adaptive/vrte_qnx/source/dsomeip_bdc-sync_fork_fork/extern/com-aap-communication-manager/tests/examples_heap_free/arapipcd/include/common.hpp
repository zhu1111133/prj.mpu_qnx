// © 2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation

#ifndef VRTE_COM_EXAMPLES_ARAPIPCD_COMMON_HPP
#define VRTE_COM_EXAMPLES_ARAPIPCD_COMMON_HPP

#include "ara/com/types.h"
#include "ara/core/initialization.h"

/**
 * @brief The InstanceIdentifier used for the ArapipcdExample service.
 *
 * COM does not have a specific configuration for IPC instances.
 * You can use any string as InstanceIdentifier.
 */
static const ara::com::InstanceIdentifier arapipcdExampleInstance("1");

#endif // VRTE_COM_EXAMPLES_ARAPIPCD_COMMON_HPP
