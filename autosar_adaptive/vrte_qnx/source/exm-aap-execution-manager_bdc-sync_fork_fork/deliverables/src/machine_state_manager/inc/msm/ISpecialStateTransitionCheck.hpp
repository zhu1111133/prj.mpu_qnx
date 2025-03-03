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
//
/// @file   ISpecialStateTransitionCheck.hpp
/// @brief  FGCTRL triggers machine shutdown via this interface
//====================================================================================

#ifndef _MSM_ISPECIALSTATETRANSITIONCHECK_HPP_
#define _MSM_ISPECIALSTATETRANSITIONCHECK_HPP_

#include "utils/StdReturnType.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"

namespace exm
{
namespace msm
{

/// @brief response to shutdown trigger
enum class SpecialAction : uint8_t
{
    IGNORE_REQUEST = 0, ///< Shutdown/Restart MachineState called, any further calls to CheckTransition() will return this value
    NOTHING_SPECIAL     ///< No Shutdown/Restart MachineState called
};

/// @brief interface to initiate machine shutdown
class ISpecialStateTransitionCheck
{
public:
    virtual ~ISpecialStateTransitionCheck() = default;

    // rule of five
    ISpecialStateTransitionCheck() = default;
    ISpecialStateTransitionCheck(const ISpecialStateTransitionCheck&) = delete;
    ISpecialStateTransitionCheck(ISpecialStateTransitionCheck&&) = delete;
    ISpecialStateTransitionCheck& operator=(const ISpecialStateTransitionCheck&) = delete;
    ISpecialStateTransitionCheck& operator=(ISpecialStateTransitionCheck&&) = delete;
    virtual SpecialAction CheckTransition(const FuncGroupId&, const FuncGroupStateId&) = 0;
};

} // namespace msm
} // namespace exm

#endif /* header include protection */
