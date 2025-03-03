//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_CT/cm_CT/mockcmextif.hpp
/// @brief     Mock for the external interface plugin.
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCKCMEXTIF_HPP_INCLUDED
#define MOCKCMEXTIF_HPP_INCLUDED

#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/pluginmanager/plugin.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginexternalinterface.hpp"

#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <map>
#include <mutex>
#include <queue>
#include <vector>

namespace bosch
{
namespace vrte
{
namespace stm
{

constexpr const char SEPARATOR = ';';

class MockCmExternalInterface : public pluginmanager::CIPluginExternalInterfaceBase,
                                public pluginmanager::CPlugin,
                                public eh::CIExternalInterface
{
public:
    MockCmExternalInterface();
    ~MockCmExternalInterface() = default;

    void createExternalInterfaces(eh::CIEventHandler&                f_eh,
                                  ecucfg::CIConfigManager&           f_ecucfg,
                                  persistency::CIPersistencyHandler& f_persistency) override;

    void destroyExternalInterfaces() override;

    void registerAtEH(std::shared_ptr<eh::CIEventHandler> f_eh, const std::string& f_name, bool f_isSupervised);

    bool waitForResponse(std::chrono::milliseconds f_timeout = std::chrono::seconds(15));

    void setExpectedEvent(const uint64_t f_event, const std::string& f_data = std::string(), bool f_inOrder = false);

private:
    void acceptEventFromEh(const uint64_t f_event, const std::string& f_data = std::string()) override;

    std::mutex                                   m_mutex;
    std::condition_variable                      m_condition;
    bool                                         m_responseReceived = false;
    eh::CIEventHandler*                          m_eh               = nullptr;
    std::queue<std::pair<uint64_t, std::string>> m_expectedEventsInOrder;
    std::map<uint64_t, std::string>              m_expectedEvents;
};

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCKCMEXTIF_HPP_INCLUDED
