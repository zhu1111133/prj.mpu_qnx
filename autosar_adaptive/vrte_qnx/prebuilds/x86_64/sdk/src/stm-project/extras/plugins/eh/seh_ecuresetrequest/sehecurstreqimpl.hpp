//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/eh/seh_ecuresetrequest/sehecurstreqimpl.hpp
/// @brief     SEH Ecu Reset Request header
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================
#ifndef SEHECURSTREQIMPL_HPP_INCLUDED
#define SEHECURSTREQIMPL_HPP_INCLUDED

#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/types.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"
#include "sehecurstreqplugin.hpp"

#include <chrono>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

class CIEventHandler;
class CSehEcuRstReqImpl : public CIExternalInterface
{
public:
    /// @brief CSehEcuRstReqImpl constructor
    /// @details Constructor of Special Event handler for the EcuResetRequest implementation
    /// @param[in] f_eh: Reference to Event Handler object
    /// @param[in] f_ecucfg : Reference to Config Manager object
    CSehEcuRstReqImpl(CIEventHandler& f_eh, const ecucfg::CIConfigManager& f_ecucfg);

    /// @brief CSehEcuRstReqImpl constructor
    ~CSehEcuRstReqImpl() override;
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CSehEcuRstReqImpl);

    /// @brief      Method to accept events from internal Stm components e.g cm, fgm, etc via EH
    /// @details    The event message is 64 bit variable which format can be found in src/inc/bosch/vrte/stm/event.hpp
    /// @param[in] f_event: Received 64-bit event
    /// @param[in] f_data : Event payload
    void acceptEventFromEh(const uint64_t f_event, const String& f_data) override;

    /// @brief     Function to process incoming stm events
    /// @param[in] f_event : Received stm event
    /// @param[in] f_data  : Event payload
    void handleEvent(const uint64_t f_event, const String& f_data);

    /// @brief updateFgList update all Function Group list
    void updateFgList();

private:
    /// @brief     Removed inputted function group from Function groups list
    /// @param[in] f_name : Function group name
    bool checkFgsToReset(const String& f_name);

    /// @brief     Handle ECU reset requests
    /// @param[in] f_data : Data payload to be handled
    void handleEcurrRequest(const String& f_data);

private:
    CIEventHandler& m_eh;

    CEventLoop m_events;

    // Reference to ecu ConfigManager
    const ecucfg::CIConfigManager& m_ecucfg;

    String m_resettype{};
    String m_fgUseToReset{"MachineFG"};
    String m_osmState{};
    bool   m_exeResetState{false};

    Vector<String> m_fgNames{};

protected:
    /// @brief Number of seconds to wait for the answer of a ECUReset request sent to STM
    std::chrono::milliseconds m_ResetRequestTimeout = std::chrono::milliseconds{10000};
};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
#endif  // SEHECURSTREQIMPL_HPP_INCLUDED
