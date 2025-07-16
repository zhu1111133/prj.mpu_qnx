//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      FuncGroupTransition.hpp
/// @brief     Declaration/Definition of FuncGroupTransition
/// @author    baetz
//====================================================================================
#ifndef _FUNCGROUPTRANSITION_HPP_INCLUDED
#define _FUNCGROUPTRANSITION_HPP_INCLUDED

namespace bosch
{
namespace vrte
{
namespace exm
{
/// @brief Helper class to handle pair of (FuncGroup, FuncGroupState) strings.
/// @warning Strings are not copied, but only referenced, so they need to remain valid.
class FuncGroupTransition final
{
public:
    /// @brief Empty ctor for default initialization.
    FuncGroupTransition() : funcGroupName(nullptr), funcGroupStateName(nullptr) {}

    /// @brief Initializing ctor passing pointers to fgName and fgStateName.
    /// @param[in] funcGroupName_       Null-terminated C string identifying a function group.
    /// @param[in] funcGroupStateName_  Null-terminated C string identifying a function group state.
    FuncGroupTransition(const char* funcGroupName_, const char* funcGroupStateName_)
            : funcGroupName(funcGroupName_), funcGroupStateName(funcGroupStateName_)
    {
    }
    const char* funcGroupName;      ///< Null-terminated C string identifying a function group.
    const char* funcGroupStateName; ///< Null-terminated C string identifying a function group state.
};

} // namespace exm
} // namespace vrte
} // namespace bosch

#endif // _FUNCGROUPTRANSITION_HPP_INCLUDED
