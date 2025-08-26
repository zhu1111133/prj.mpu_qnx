//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2023-2024, ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef MOCKS_HELPER_STRING_CONVERSION_HPP
#define MOCKS_HELPER_STRING_CONVERSION_HPP

#include "xaap/vrte/saf/recovery/supervision/recoveryaction_common.h"

namespace bosch
{
namespace vrte
{
namespace saf
{

// Taking the size from the ara::com type to not duplicate the value
constexpr std::size_t kMaxFGStringLength =
    decltype(xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo::failedfunctionGroupMetaModelIdentifier){}
        .size();

/// @brief Convert an ara::core::String to an ara::core::Array
/// @param[in] str The string to convert
/// @return The ara::core::Array, filled with the given string
inline ara::core::Array<std::uint8_t, kMaxFGStringLength> toArray(const ara::core::String& f_str_r)
{
    ara::core::Array<std::uint8_t, kMaxFGStringLength> arr;
    arr.fill(0);
    for (std::size_t i = 0; i < f_str_r.size(); i++)
    {
        arr[i] = f_str_r[i];
    }
    return arr;
}

}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif