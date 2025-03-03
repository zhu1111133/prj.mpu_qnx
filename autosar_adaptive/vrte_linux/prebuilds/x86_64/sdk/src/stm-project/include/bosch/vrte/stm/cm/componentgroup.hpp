//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      include/bosch/vrte/stm/cm/componentgroup.hpp
/// @brief     A group of components expected to do things together.
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_CM_COMPONENTGROUP_HPP_INCLUDED
#define BOSCH_VRTE_STM_CM_COMPONENTGROUP_HPP_INCLUDED

#include "bosch/vrte/stm/cm/componentmanager.hpp"

#include <vector>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace cm
{

/// @brief Group components in order to detect common registered and reached states.
///
/// This class is used in order to send events once all components belonging
/// to this group have registered or reached their first requested state.
class CComponentGroup
{
public:
    /// @brief Constructor
    ///
    /// @param[in] f_name                                   Group name (only for traces).
    /// @param[in] f_components                             List of component names.
    /// @param[in] f_allComponentsRegisteredEvent           Event to be sent when all components have registered.
    /// @param[in] f_allComponentsReachedFirstStateEvent    Event to be sent when all components
    ///                                                     have reached the first state.
    CComponentGroup(const std::string&              f_name,
                    const std::vector<std::string>& f_components,
                    uint64_t                        f_allComponentsRegisteredEvent,
                    uint64_t                        f_allComponentsReachedFirstStateEvent);

    /// @brief A component registered.
    ///
    /// @param[in] f_component      Component name.
    /// @return                     true if all components have registered
    ///                             and the corresponding event should be sent.
    bool onComponentRegistered(const std::string& f_name);

    /// @brief A component reached a new state.
    ///
    /// @param[in] f_component      Component name.
    /// @return                     true if all components have reached first state
    ///                             and the corresponding event should be sent.
    bool onComponentChangedState(const std::string& f_name);

    /// @brief Get the event associated with all components registered.
    ///
    /// @return                     event
    uint64_t getAllComponentsRegisteredEvent() const
    {
        return m_registeredEvent;
    }

    /// @brief Get the event associated with all components reached
    ///        first state.
    ///
    /// @return                     event
    uint64_t getAllComponentsReachedFirstStateEvent() const
    {
        return m_reachedFirstStateEvent;
    }

private:
    std::string              m_name;
    std::vector<std::string> m_notRegistered;
    std::vector<std::string> m_notReachedFirstState;
    uint64_t                 m_registeredEvent;
    uint64_t                 m_reachedFirstStateEvent;
};

}  // namespace cm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_CM_COMPONENTGROUP_HPP_INCLUDED
