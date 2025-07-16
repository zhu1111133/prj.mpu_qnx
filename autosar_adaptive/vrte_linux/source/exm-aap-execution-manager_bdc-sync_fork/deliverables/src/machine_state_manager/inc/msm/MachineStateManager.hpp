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
/// @file   MachineStateManager.hpp
/// @brief  Definition of class MachineStateManager
//=============================================================================

#ifndef _MSM_MACHINESTATEMANAGER_HPP_
#define _MSM_MACHINESTATEMANAGER_HPP_

#include "ISpecialStateTransitionCheck.hpp"

namespace exm
{
namespace msm
{

/// @brief This class handles machine shutdown and restart requests
class MachineStateManager : public ISpecialStateTransitionCheck
{
public:
    ~MachineStateManager() override; ///< destructor
    MachineStateManager(); ///< constructor

    /// @brief No copy constructor needed.
    MachineStateManager(const MachineStateManager&) = delete;

    /// @brief No copy assignment operator needed.
    MachineStateManager& operator=(const MachineStateManager&) = delete;

    // rule of five
    MachineStateManager(MachineStateManager&&) = delete;
    MachineStateManager& operator=(MachineStateManager&&) = delete;

    /// @brief request for machine shutdown or restart
    /// @param[in] fgid = typically MachineState
    /// @param[in] fgsid = typically SHUTDOWN or RESTART
    /// @retval NOTHING_SPECIAL = Shutdown Manager is disabled or some other non-significant error
    /// @retval IGNORE_REQUEST = Shutdown initiated, ignore further requests
    SpecialAction CheckTransition(const FuncGroupId&, const FuncGroupStateId&) override;
};

} /* namespace */
} /* namespace */

#endif /* header include protection */
