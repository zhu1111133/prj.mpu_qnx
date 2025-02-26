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
/// @file      extras/plugins/cm/lookupdefault/lookupdefaultimpl.hpp
/// @brief     State Management subcomponent ComponentManager
///            This class represents the implementation of the lookup table
///            for all components which do not have a state machine / lookup table.
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef LOOKUPDEFAULTIMPL_HPP_INCLUDED
#define LOOKUPDEFAULTIMPL_HPP_INCLUDED

#include "bosch/vrte/stm/cm/componentpluginbase.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"

#include <map>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace cm
{

/// @brief LookupDefault Plugin
///
/// This class represents the implementation of the lookup table
/// for all components which do not have a state machine / lookup table.
class CLookUpDefaultImpl : public CComponentPluginBase
{
public:
    /// @brief Constructor
    CLookUpDefaultImpl();

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CLookUpDefaultImpl);

    /// @brief implemented interface from CIComponentPlugin.
    void acceptEvent(const uint64_t f_event, const std::string& f_data) override;

private:
    // Mapping of incoming events to then requested component states.
    std::map<uint64_t, std::string> m_events2states;
};

}  // namespace cm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // LOOKUPDEFAULTIMPL_HPP_INCLUDED
