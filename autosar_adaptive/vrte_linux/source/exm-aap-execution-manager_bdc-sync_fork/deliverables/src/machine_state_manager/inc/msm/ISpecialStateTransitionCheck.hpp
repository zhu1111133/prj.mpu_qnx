//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file   ISpecialStateTransitionCheck.hpp
/// @brief  FGCTRL triggers machine shutdown via this interface
//=============================================================================

#ifndef _MSM_ISPECIALSTATETRANSITIONCHECK_HPP_
#define _MSM_ISPECIALSTATETRANSITIONCHECK_HPP_

#include "utils/StdReturnType.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"

namespace exm {
namespace msm {

/// @brief response to shutdown trigger
enum class SpecialAction: uint8_t {
   IGNORE_REQUEST = 0,      ///< Shutdown/Restart MachineState called, any further calls to CheckTransition() will return this value
   NOTHING_SPECIAL          ///< No Shutdown/Restart MachineState called
};

/// @brief interface to initiate machine shutdown
class ISpecialStateTransitionCheck {
public:
    virtual ~ISpecialStateTransitionCheck() {}

    // rule of five
    ISpecialStateTransitionCheck() = default;
    ISpecialStateTransitionCheck(const ISpecialStateTransitionCheck&) = delete;
    ISpecialStateTransitionCheck(ISpecialStateTransitionCheck&&) = delete;
    ISpecialStateTransitionCheck& operator=(const ISpecialStateTransitionCheck&) = delete;
    ISpecialStateTransitionCheck& operator=(ISpecialStateTransitionCheck&&) = delete;
    virtual SpecialAction CheckTransition( const FuncGroupId& fgid, const FuncGroupStateId& fgsid ) = 0;
};

} /* namespace */
} /* namespace */

#endif /* header include protection */
