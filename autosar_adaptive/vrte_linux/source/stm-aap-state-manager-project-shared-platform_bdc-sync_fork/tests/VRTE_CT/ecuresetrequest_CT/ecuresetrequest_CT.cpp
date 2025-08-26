//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_CT/ecuresetrequest_CT/ecuresetrequest_CT.cpp
/// @brief     Test file for ecuresetrequest CTs
/// @copyright DENSO Corporation 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include <gtest/gtest.h>

#define private public
#include "external_interfaces/ecureset_request/ecuresetrequestimpl.hpp"
#undef private

#include "bosch/vrte/stm/ecucfg/configmanagerproject.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginmanager.hpp"

#include "bosch/vrte/stm/eh/eventhandlerproject.hpp"
#include "bosch/vrte/stm/eh/eventnames.hpp"
#include "bosch/vrte/stm/eventnamesgenerated.hpp"
#include "bosch/vrte/stm/osm/operationalstatemanagerproject.hpp"
#include "osm/fsmmanagerosm/fsmmanagerosmimpl.hpp"
#include "osm/fsmmanagerosm/fsmmanagerosmplugin.hpp"

#include "ara/diag/mock_ecureset.h"
#include "bosch/vrte/stm/processconfig.hpp"
#include "helper/eh_client_receiver.hpp"
#include "mockcommonextif.hpp"
#include "mocks/bosch/vrte/stm/persistency/mock_ipersistencyhandler.h"
// #include "ara/per/key_value_storage.h"
// #include "ara/per/mock_persistency.h"

#include "eh/seh_ecuresetrequest/sehecurstreqplugin.hpp"
#include "mocks/bosch/vrte/stm/ecucfg/mock_configmanager.h"
#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"

using namespace ara::diag;
using namespace bosch::vrte::stm;
using namespace bosch::vrte::stm::eh;

using ::testing::_;
using ::testing::AtLeast;
using ::testing::DoAll;
using ::testing::InvokeWithoutArgs;
using ::testing::Return;
using ::testing::SetArgReferee;

/// @brief NetworkStateProxyImpl test class
class CEcuResetRequestImpl_CT : public ::testing::Test
{
public:
    CEcuResetRequestImpl_CT()
        : m_eventNames(g_eventNameMap)
    {
    }

    void SetUp() override
    {
        m_ecucfg.reloadEcuCfg();
        m_plugins.loadPluginStatic(std::make_shared<osm::CFsmManagerOsmPlugin>());
        m_plugins.loadPluginStatic(std::make_shared<CSehEcuRstReqPlugin>());

        const char* envPluginsPath = ::getenv("LOAD_STM_PLUGINS_PATH");
        EXPECT_TRUE(envPluginsPath);
        if (envPluginsPath)
        {
            m_pluginsDir = envPluginsPath;
            m_plugins.load(m_pluginsDir);
        }

        m_commonExtIf = std::make_shared<MockCommonExternalInterface>();
        m_plugins.loadPluginStatic(m_commonExtIf);

        m_eh = std::make_shared<eh::CEventHandlerProject>(m_plugins, m_ecucfg, m_eventNames, m_persistency);
        m_commonExtIf->registerAtEH(m_eh, "COMMON_EXT_IF", false);
        m_osm = std::make_shared<osm::COperationalStateManagerProject>(*m_eh, m_plugins, m_ecucfg, "OSM");
        m_eh->registerClient(m_osm.get(), "OSM", false);
        m_ehListener = std::make_shared<EHEcuResetHelper>(*m_eh);
        m_eh->run();
        m_eh->runExternalInterfaces();
        m_osm->run();
    }

    void SetExpectationOnStartFindService()
    {
        EXPECT_CALL(m_diagMock, Offer).Times(1);
    }

    void TearDown() override
    {
        m_eh->stop();
        m_osm.reset();
        m_commonExtIf.reset();
    }

protected:
    std::shared_ptr<MockCommonExternalInterface>          m_commonExtIf;
    std::string                                           m_pluginsDir;
    ara::core::Optional<std::uint8_t>                     m_id;
    std::shared_ptr<osm::COperationalStateManagerProject> m_osm;
    ara::diag::MockCAraDiagEcuReset                       m_diagMock;
    ara::diag::MetaInfo                                   m_metaInfoDummy{};
    std::shared_ptr<eh::CEventHandlerProject>             m_eh;
    std::shared_ptr<CEcuResetRequestImpl>                 m_ecureset;
    ecucfg::CConfigManagerProject                         m_ecucfg;
    std::shared_ptr<EHEcuResetHelper>                     m_ehListener;
    ara::diag::CancellationHandler                        m_cancelHandlerDummy;
    pluginmanager::CPluginManager                         m_plugins;
    eh::CEventNames                                       m_eventNames;
    const std::string                                     m_dummyPort{"Dummy"};
    persistency::testing::CMockIPersistencyHandler        m_persistency;
};

/// <dt>Description</dt><dd>Disable Rapid Shutdown</dd>
/// <dt>Expected result</dt><dd>Expect Rapid Shutdown flag to be set on false and
/// EV_OSM_ECUERS_ACCEPTED to be broadcasted to ecureset_request</dd>
TEST_F(CEcuResetRequestImpl_CT, DisableRapidShutdownBroadcastingEvent)
{
    SetExpectationOnStartFindService();
    auto& metaInfo = m_metaInfoDummy;
    m_ehListener->registerToEh();

    EXPECT_CALL(m_persistency, flush()).Times(1);
    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, _))
        .Times(2)
        .WillOnce(DoAll(SetArgReferee<1>("false"), Return(true)))
        .WillOnce(DoAll(SetArgReferee<1>("false"), Return(true)));

    EXPECT_CALL(m_persistency, writeToFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, _)).Times(1).WillOnce(Return(true));

    m_ecureset = std::make_shared<CEcuResetRequestImpl>(*m_eh, m_ecucfg, m_dummyPort, m_persistency);
    m_ecureset->EnableRapidShutdown(false, std::ref(metaInfo), std::ref(m_cancelHandlerDummy));

    EXPECT_TRUE(m_ehListener->waitForCondition(std::chrono::milliseconds(300), false));

    // Check that proxy helper has successfuly registered to EH
    EXPECT_TRUE(m_ehListener->m_ehRegistration);
    EXPECT_EQ(m_ehListener->m_requested_event, EV_OSM_ECUERS_ACCEPTED);
    EXPECT_EQ(m_ehListener->m_event_data, "0");
    EXPECT_TRUE(m_ehListener->waitForCondition(std::chrono::milliseconds(1000), false));
    EXPECT_FALSE(m_ecureset->m_persistency.isRapidShutdownEnabled());
}

/// <dt>Description</dt><dd>Enable Rapid Shutdown</dd>
/// <dt>Expected result</dt><dd>Expect Rapid Shutdown flag to be set on true and
/// EV_OSM_ECUERS_ACCEPTED to be broadcasted to ecureset_request</dd>
TEST_F(CEcuResetRequestImpl_CT, EnableRapidShutdownBroadcastingEvent)
{
    SetExpectationOnStartFindService();

    auto& metaInfo = m_metaInfoDummy;
    m_ehListener->registerToEh();

    EXPECT_CALL(m_persistency, flush()).Times(1);
    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, _))
        .Times(2)
        .WillOnce(DoAll(SetArgReferee<1>("false"), Return(true)))
        .WillOnce(DoAll(SetArgReferee<1>("true"), Return(true)));

    EXPECT_CALL(m_persistency, writeToFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, _)).Times(1).WillOnce(Return(true));

    m_ecureset = std::make_shared<CEcuResetRequestImpl>(*m_eh, m_ecucfg, m_dummyPort, m_persistency);
    EXPECT_TRUE(m_ehListener->m_ehRegistration);
    EXPECT_TRUE(m_ehListener->waitForCondition(std::chrono::milliseconds(1000), false));
    m_ecureset->EnableRapidShutdown(true, std::ref(metaInfo), std::ref(m_cancelHandlerDummy));
    EXPECT_TRUE(m_ehListener->waitForCondition(std::chrono::milliseconds(300), true));
    // Check that proxy helper has successfuly registered to EH
    EXPECT_EQ(m_ehListener->m_requested_event, EV_OSM_ECUERS_ACCEPTED);
    EXPECT_EQ(m_ehListener->m_event_data, "1");
    EXPECT_TRUE(m_ehListener->waitForCondition(std::chrono::milliseconds(1000), true));
    EXPECT_TRUE(m_ecureset->m_persistency.isRapidShutdownEnabled());
}

/// <dt>Description</dt><dd>Send Reset Request Error</dd>
/// <dt>Expected result</dt><dd>Expect ecureset_request receive broadcast event EV_EH_ECURR_REJECTED
/// after send ResetRequest to OSM because OSM has not been in RUN state</dd>
TEST_F(CEcuResetRequestImpl_CT, SendResetRequestError)
{
    SetExpectationOnStartFindService();
    auto& metaInfo = m_metaInfoDummy;

    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, _)).Times(1);
    m_ecureset = std::make_shared<CEcuResetRequestImpl>(*m_eh, m_ecucfg, m_dummyPort, m_persistency);

    // Expect received 3 EV_EH_ECURR_REJECTED and 1 EV_EH_ECURR_REJECTED "CustomResetTypeNotSupported"
    m_commonExtIf->setExpectedEvent(EV_EH_ECURR_REJECTED, "", false);
    m_commonExtIf->setExpectedEvent(EV_EH_ECURR_REJECTED, "", false);
    m_commonExtIf->setExpectedEvent(EV_EH_ECURR_REJECTED, "", false);
    m_commonExtIf->setExpectedEvent(EV_EH_ECURR_REJECTED, "CustomResetTypeNotSupported", false);

    // Send softResetRequest, expect ResetRequest is rejected
    m_ecureset->RequestReset(ResetRequestType::kSoftReset, m_id, metaInfo, m_cancelHandlerDummy);
    // Send hardResetRequest, expect ResetRequest is rejected
    m_ecureset->RequestReset(ResetRequestType::kHardReset, m_id, metaInfo, m_cancelHandlerDummy);
    // Send keyOffOnResetRequest, expect ResetRequest is rejected
    m_ecureset->RequestReset(ResetRequestType::kKeyOffOnReset, m_id, metaInfo, m_cancelHandlerDummy);
    // Send customResetRequest, expect ResetRequest is rejected
    m_ecureset->RequestReset(ResetRequestType::kCustomReset, m_id, metaInfo, m_cancelHandlerDummy);

    EXPECT_TRUE(m_commonExtIf->waitForResponse());
}

/// <dt>Description</dt><dd>Send Reset Request Successfully</dd>
/// <dt>Expected result</dt><dd>Expect ecureset_request receive broadcast event EV_EH_ECURR_ACCEPTED
/// after send ResetRequest to OSM because OSM has already been in RUN state</dd>
TEST_F(CEcuResetRequestImpl_CT, SendResetRequestSuccess)
{
    SetExpectationOnStartFindService();
    auto& metaInfo = m_metaInfoDummy;

    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, _)).Times(1);
    m_ecureset = std::make_shared<CEcuResetRequestImpl>(*m_eh, m_ecucfg, m_dummyPort, m_persistency);

    // Set OSM State to RUN
    m_ehListener->m_eh.acceptEvent(EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS, "");

    // Expect received 3 EV_EH_ECURR_ACCEPTED and 1 EV_EH_ECURR_REJECTED "CustomResetTypeNotSupported"
    m_commonExtIf->setExpectedEvent(EV_EH_ECURR_ACCEPTED, "", false);
    m_commonExtIf->setExpectedEvent(EV_EH_ECURR_ACCEPTED, "", false);
    m_commonExtIf->setExpectedEvent(EV_EH_ECURR_ACCEPTED, "", false);
    m_commonExtIf->setExpectedEvent(EV_EH_ECURR_REJECTED, "CustomResetTypeNotSupported", false);

    // Send softResetRequest, expect ResetRequest is accepted
    m_ecureset->RequestReset(ResetRequestType::kSoftReset, m_id, metaInfo, m_cancelHandlerDummy);
    // Send hardResetRequest, expect ResetRequest is accepted
    m_ecureset->RequestReset(ResetRequestType::kHardReset, m_id, metaInfo, m_cancelHandlerDummy);
    // Send keyOffOnResetRequest, expect ResetRequest is accepted
    m_ecureset->RequestReset(ResetRequestType::kKeyOffOnReset, m_id, metaInfo, m_cancelHandlerDummy);
    // Send customResetRequest, expect ResetRequest is rejected even when OSM has been in RUN state
    m_ecureset->RequestReset(ResetRequestType::kCustomReset, m_id, metaInfo, m_cancelHandlerDummy);

    EXPECT_TRUE(m_commonExtIf->waitForResponse());
}
