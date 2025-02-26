//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include "bosch/vrte/saf/supervision/ISupervision.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace supervision
{

ISupervision::ISupervision(const char* const f_supervisionConfigName_p) : k_cfgName(f_supervisionConfigName_p)
{
    // Satisfy Misra for minimum number of instructions
    static_cast<void>(0);
}

const char* ISupervision::getConfigName(void) const
{
    return static_cast<const char*>(k_cfgName.c_str());
}

}  // namespace supervision
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
