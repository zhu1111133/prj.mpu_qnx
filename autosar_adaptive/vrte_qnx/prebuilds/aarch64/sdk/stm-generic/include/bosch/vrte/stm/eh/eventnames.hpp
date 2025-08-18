//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================
//
/// @file      libs/eh/include/bosch/vrte/stm/eh/eventnames.hpp
/// @brief     Header of the event names class
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_EH_EVENTNAMES_HPP_INCLUDED
#define BOSCH_VRTE_STM_EH_EVENTNAMES_HPP_INCLUDED

#include "bosch/vrte/stm/eh/ieventnames.hpp"

#include <cstdint>
#include <map>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

class CEventNames : public CIEventNames
{
public:
    /// @brief Constructor of CEventNames
    /// @param[in] f_eventNameMap   Event map <numerical event ID, event name>
    CEventNames(const std::map<uint64_t, const std::string>& f_eventNameMap);

    /// @brief Destructor of CEventNames
    ~CEventNames() override = default;

    /// @brief Method to insert event to event map
    /// @param[in] f_event  Numerical event ID
    /// @param[in] f_name   Event Name
    /// @return bool / true = success\n
    ///         false = Event name already exists with inputted name
    bool add(uint64_t f_event, const String& f_name) override;

    /// @brief Method to get event name based on event ID
    /// @param[in] f_event Numerical event ID
    /// @param[out] f_name Event Name
    /// @return bool / true  = Event name found (returned in f_name)\n
    ///         false = Event name NOT found (decoded event mask pattern returned in f_name)
    bool get(uint64_t f_event, String& f_name) const override;

private:
    Map<uint64_t, const String> m_eventNameMap{};
    String                      m_nameUnknown{};
};  // class CEventNames

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
#endif  // BOSCH_VRTE_STM_EH_EVENTNAMES_HPP_INCLUDED
