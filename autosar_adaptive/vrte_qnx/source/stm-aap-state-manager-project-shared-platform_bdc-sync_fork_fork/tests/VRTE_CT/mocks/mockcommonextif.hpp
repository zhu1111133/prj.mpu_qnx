//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_CT/mocks/mockcommonextif.hpp
/// @brief     Mock for the external interface plugin.
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCKCOMMONEXTIF_HPP_INCLUDED
#define MOCKCOMMONEXTIF_HPP_INCLUDED

#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/pluginmanager/plugin.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginexternalinterface.hpp"

#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <functional>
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

class MockCommonExternalInterface : public pluginmanager::CIPluginExternalInterfaceBase,
                                    public pluginmanager::CPlugin,
                                    public eh::CIExternalInterface
{
public:
    MockCommonExternalInterface();
    ~MockCommonExternalInterface();

    void createExternalInterfaces(eh::CIEventHandler&                f_eh,
                                  ecucfg::CIConfigManager&           f_ecucfg,
                                  persistency::CIPersistencyHandler& f_persistency) override;

    void destroyExternalInterfaces() override;

    void registerAtEH(std::shared_ptr<eh::CIEventHandler> f_eh, const String& f_name, bool f_isSupervised);

    /// @brief function(s) passed via f_trigger are executed first. Then via condition_variable the answer
    ///         is waited or the f_timeout expires. The answer has to be present in the expected events.
    ///         (see setExpectedEvent()). Otherwise the condition will fail.
    /// @param f_trigger  functions to be processed before start waiting for the expected event(s)
    /// @param f_timeout  timeout for waiting to the expected event(s)
    /// @return true if the expected event was added before the timeout expires
    bool waitForResponse(std::function<void()>     f_trigger,
                         std::chrono::milliseconds f_timeout = std::chrono::seconds(15));

    void setExpectedEvent(const uint64_t f_event, const String& f_data = String(), bool f_inOrder = false);

private:
    void acceptEventFromEh(const uint64_t f_event, const String& f_data = String()) override;

    std::mutex                               m_mutex;
    std::condition_variable                  m_condition;
    bool                                     m_responseReceived = false;
    eh::CIEventHandler*                      m_eh               = nullptr;
    std::queue<std::pair<uint64_t, String>>  m_expectedEventsInOrder;
    std::vector<std::pair<uint64_t, String>> m_expectedEvents;
};

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCKCOMMONEXTIF_HPP_INCLUDED
