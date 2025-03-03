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
/// @file      tests/VRTE_CT/sota_CT/mockupdaterequestinterface.hpp
/// @brief     Mock for the update request interface plugin.
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCKUPDATEREQUESTINTERFACE_HPP_INCLUDED
#define MOCKUPDATEREQUESTINTERFACE_HPP_INCLUDED

#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/pluginmanager/plugin.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginexternalinterface.hpp"

#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <mutex>
#include <vector>

namespace bosch
{
namespace vrte
{
namespace stm
{

class MockUpdateRequestInterface : public pluginmanager::CIPluginExternalInterfaceBase,
                                   public pluginmanager::CPlugin,
                                   public eh::CIExternalInterface
{
public:
    MockUpdateRequestInterface();
    ~MockUpdateRequestInterface();

    void createExternalInterfaces(eh::CIEventHandler&                f_eh,
                                  ecucfg::CIConfigManager&           f_ecucfg,
                                  persistency::CIPersistencyHandler& f_persistency) override;

    void destroyExternalInterfaces() override;

    void registerAtEH(std::shared_ptr<eh::CIEventHandler> f_eh, const std::string& f_name, bool f_isSupervised);

    bool StartUpdate(bool success = true, std::chrono::milliseconds f_timeout = std::chrono::seconds(1));
    bool PrepareUpdate(const std::vector<std::string>& f_functionGroups,
                       std::chrono::milliseconds       f_timeout = std::chrono::seconds(1));
    bool VerifyUpdate(const std::vector<std::string>& f_functionGroups,
                      std::chrono::milliseconds       f_timeout = std::chrono::seconds(1));
    bool PrepareRollback(const std::vector<std::string>& f_functionGroups,
                         std::chrono::milliseconds       f_timeout = std::chrono::seconds(1));
    bool StopUpdate(const std::vector<std::string>& f_functionGroups,
                    std::chrono::milliseconds       f_timeout = std::chrono::seconds(1));

    bool waitForEvent(uint64_t f_event, std::chrono::milliseconds f_timeout = std::chrono::seconds(1));
    bool updateStep(uint64_t                        f_event,
                    const std::vector<std::string>& f_fgs,
                    uint64_t                        f_response,
                    const std::string&              f_responseData,
                    std::chrono::milliseconds       f_timeout = std::chrono::seconds(1));

private:
    void acceptEventFromEh(const uint64_t f_event, const std::string& f_data = std::string()) override;

    std::mutex               m_mutex;
    std::condition_variable  m_condition;
    bool                     m_responseReceived = false;
    eh::CIEventHandler*      m_eh               = nullptr;
    uint64_t                 m_expectedResponse = EV_INVALID;
    std::string              m_expectedResponseData;
    std::vector<uint64_t>    m_receivedEvents;
    std::mutex               m_receivedEventsMutex;
    std::vector<std::string> m_rejectUpdateFGList = {"MachineFG", "PlatformFG"};
};

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCKUPDATEREQUESTINTERFACE_HPP_INCLUDED
