/// @copyright : 2024 ETAS GmbH & DENSO Corporation. All rights reserved.

#ifndef VRTE_COM_EXAMPLES_S2S_COMMON_HPP
#define VRTE_COM_EXAMPLES_S2S_COMMON_HPP

#include "ara/com/types.h"
#include "ara/core/initialization.h"

/**
 * @brief The InstanceIdentifier used for the S2SExample service.
 *
 * The values for instance id and service id should be the same as configured.
 */
static ara::com::InstanceIdentifier s2sExampleInstance("SOMEIP:1337:228");

#endif // VRTE_COM_EXAMPLES_S2S_COMMON_HPP
