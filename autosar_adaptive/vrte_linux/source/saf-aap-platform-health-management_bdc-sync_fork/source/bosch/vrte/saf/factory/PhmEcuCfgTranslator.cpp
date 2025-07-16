//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include "bosch/vrte/saf/factory/PhmEcuCfgTranslator.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace factory
{

/* RULECHECKER_comment(0, 10, check_plain_char_usage, "Dollar character could not be used hence equivalent ASCII\
 value is provided here", true_no_defect) */
/* RULECHECKER_comment(0, 10, check_max_control_nesting_depth, "Currently a control depth of 6 is found which is\
 is needed for proper input validation", true_no_defect) */

bool PhmEcuCfgTranslator::toComInstanceSpecifier(const char* const f_iRefContextKey_p,
                                                 ara::core::String& f_returnInstanceSpecifierString_r)
{
    constexpr char pathSeparator = 36;
    ara::core::String tempResult;
    if (f_iRefContextKey_p != nullptr)
    {
        size_t length;
        tempResult = f_iRefContextKey_p;
        length = tempResult.length();

        if (length >= 2U)
        {
            if ((tempResult.at(0U) == pathSeparator) && (tempResult.at(length - 1U) == pathSeparator))
            {
                // First and last character of input is a "dollar"
                f_returnInstanceSpecifierString_r.reserve(length - 2U);

                // Iterate of characters between first and last character of input
                for (unsigned int index = 1U; index < (length - 1U); index++)
                {
                    const char tempCharacter = tempResult.at(static_cast<size_t>(index));
                    if (tempCharacter != pathSeparator)
                    {
                        f_returnInstanceSpecifierString_r.push_back(tempCharacter);
                    }
                    else
                    {
                        f_returnInstanceSpecifierString_r.push_back('/');
                    }
                }
            }
        }
    }

    return (!f_returnInstanceSpecifierString_r.empty());
}

}  // namespace factory
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
