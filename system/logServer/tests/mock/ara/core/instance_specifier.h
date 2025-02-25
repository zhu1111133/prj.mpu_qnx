//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

/// @file instance_specifier.h
/// @brief A class representing an AUTOSAR Instance Specifier, which is basically an AUTOSAR shortname-path wrapper.
//==================================================================================================================

#ifndef ARA_CORE_INSTANCE_SPECIFIER_H_
#define ARA_CORE_INSTANCE_SPECIFIER_H_

#include <algorithm>

#include "ara/core/result.h"

namespace ara {
namespace core {

/**
 * Class representing an AUTOSAR Instance Specifier, which is basically an
 * AUTOSAR shortname-path wrapper.
 *
 * @traceid{SWS_CORE_08001}
 */
class InstanceSpecifier {
public:
InstanceSpecifier(const std::string &str)
{
}
};

}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_INSTANCE_SPECIFIER_H_
