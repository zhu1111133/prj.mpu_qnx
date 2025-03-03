//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_CT/ecuresetrequest_CT/ecuresetrequest_CT.cpp
/// @brief     Test file for ecuresetrequest CTs
/// @copyright DENSO Corporation 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

// mocks
#include "ara/diag/mock_ecureset.hpp"
#include "bosch/vrte/stm/ecucfg/mock_iconfigmanager.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/persistency/mock_ipersistencyhandler.hpp"
#include "bosch/vrte/stm/pluginmanager/mock_ipluginmanager.hpp"

// units under test
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/eh/eventhandlerproject.hpp"
#include "bosch/vrte/stm/eh/eventnames.hpp"
#include "bosch/vrte/stm/eventnamesgenerated.hpp"
#include "bosch/vrte/stm/osm/operationalstatemanagerproject.hpp"
#include "extras/plugins/eh/seh_ecuresetrequest/sehecurstreqplugin.hpp"
#include "extras/plugins/external_interfaces/ecureset_request/ecuresetrequestimpl.cpp"

// include plugins as public to access private impl member.
#define private public
#include "extras/plugins/external_interfaces/ecureset_request/ecuresetrequestplugin.hpp"
#include "extras/plugins/osm/fsmmanagerosm/fsmmanagerosmplugin.hpp"
#undef private

#include <memory>

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Return;

namespace bosch
{
namespace vrte
{
namespace stm
{

class ECUResetRequest_CT : public StateManagementTest
{
public:
    ECUResetRequest_CT()
        : m_eventNames(g_eventNameMap)
    {
    }

    void SetUp() override
    {
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
        EXPECT_CALL(*ecucfg::g_mockCIConfigManager, getDuration(String{ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME}, _))
            .WillRepeatedly(Return(ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE));

        // Create Event Handler
        m_eh = std::make_shared<eh::CEventHandlerProject>(m_plugins, m_config, m_eventNames, m_persistency);

        // Create plugins
        m_ecureset    = std::make_shared<eh::CEcuResetRequestPlugin>();
        m_sehEcureset = std::make_shared<eh::CSehEcuRstReqPlugin>();
        m_osmFsm      = std::make_shared<osm::CFsmManagerOsmPlugin>();

        // Create OSM
        EXPECT_CALL(*ecucfg::g_mockCIConfigManager,
                    getDuration(String{ecucfg::PREPARESHUTDOWN_TO_SHUTDOWN_TIMEOUT_DURATION_PARAMETER_NAME}, _))
            .WillOnce(Return(ecucfg::PREPARESHUTDOWN_TO_SHUTDOWN_TIMEOUT_DURATION_DEFAULT_VALUE));
        EXPECT_CALL(*ecucfg::g_mockCIConfigManager,
                    getDuration(String{ecucfg::SHUTDOWN_PREVENTION_TIMEOUT_PARAMETER_NAME}, _))
            .WillOnce(Return(ecucfg::SHUTDOWN_PREVENTION_TIMEOUT_DEFAULT_VALUE));
        EXPECT_CALL(*ecucfg::g_mockCIConfigManager, getDuration(String{ecucfg::AFTERRUN_TIMER_PARAMETER_NAME}, _))
            .WillOnce(Return(ecucfg::AFTERRUN_TIMEOUT_DEFAULT_VALUE));
        EXPECT_CALL(*pluginmanager::g_mockCIPluginManager,
                    getAll(pluginmanager::EServerPlugin::osm, pluginmanager::EPluginType::stateMachine))
            .WillOnce(Return(Vector<std::weak_ptr<pluginmanager::CIPlugin>>{m_osmFsm}));
        m_osm = std::make_shared<osm::COperationalStateManagerProject>(*m_eh, m_plugins, m_config, "OSM");
        m_eh->registerClient(m_osm.get(), "OSM", false);

        // Start the System
        m_eh->run();
        EXPECT_CALL(*ecucfg::g_mockCIConfigManager,
                    getDuration(String{ecucfg::ECURESET_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME}, _))
            .WillOnce(Return(ecucfg::FGM_RESPONSE_TIMEOUT_DURATION_DEFAULT_VALUE));
        EXPECT_CALL(*ecucfg::g_mockCIConfigManager, getFGDataInfoList())
            .WillRepeatedly(Return(Vector<ecucfg::FunctionGroupInfo>{}));
        EXPECT_CALL(*ara::diag::g_MockEcuResetPtr, Offer).WillOnce(Return(ara::core::Result<void>::FromValue()));
        EXPECT_CALL(*pluginmanager::g_mockCIPluginManager,
                    getAll(pluginmanager::EServerPlugin::eh, pluginmanager::EPluginType::externalInterfaceDefault))
            .WillOnce(Return(Vector<std::weak_ptr<pluginmanager::CIPlugin>>{m_ecureset, m_sehEcureset}));
        m_eh->runExternalInterfaces();
    }

    void TearDown() override
    {
        m_eh->stop();
        m_osmFsm.reset();
        m_ecureset.reset();
        m_sehEcureset.reset();
        m_osm.reset();
        m_eh.reset();
        StateManagementTest::TearDown();
    }

protected:
    // Units under test
    std::shared_ptr<eh::CEcuResetRequestPlugin>           m_ecureset;
    std::shared_ptr<eh::CSehEcuRstReqPlugin>              m_sehEcureset;
    std::shared_ptr<eh::CEventHandlerProject>             m_eh;
    std::shared_ptr<osm::COperationalStateManagerProject> m_osm;
    std::shared_ptr<osm::CFsmManagerOsmPlugin>            m_osmFsm;
    eh::CEventNames                                       m_eventNames;

    // mocks
    pluginmanager::CIPluginManagerMockDelegate    m_plugins;
    ecucfg::CIConfigManagerMockDelegate           m_config;
    persistency::CIPersistencyHandlerMockDelegate m_persistency;
};

/// Expect Rapid Shutdown flag to be set on false and
/// EV_OSM_ECUERS_ACCEPTED to be broadcasted to ecureset_request
TEST_F(ECUResetRequest_CT, DisableRapidShutdownBroadcastingEvent)
{
    auto ecureset = std::dynamic_pointer_cast<eh::CEcuResetRequestImpl>(m_ecureset->m_impl);
    auto future   = ecureset->EnableRapidShutdown(false, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{});
    ASSERT_TRUE(future.wait_for(std::chrono::seconds(60)) == ara::core::future_status::kReady);

    auto osmFsm = std::dynamic_pointer_cast<osm::CFsmManagerOsmImpl>(m_osmFsm->m_impl);
    ASSERT_FALSE(osmFsm->m_rapidShutdown);
}

/// Expect Rapid Shutdown flag to be set on true and
/// EV_OSM_ECUERS_ACCEPTED to be broadcasted to ecureset_request
TEST_F(ECUResetRequest_CT, EnableRapidShutdownBroadcastingEvent)
{
    auto ecureset = std::dynamic_pointer_cast<eh::CEcuResetRequestImpl>(m_ecureset->m_impl);
    auto future   = ecureset->EnableRapidShutdown(true, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{});
    ASSERT_TRUE(future.wait_for(std::chrono::seconds(60)) == ara::core::future_status::kReady);

    auto osmFsm = std::dynamic_pointer_cast<osm::CFsmManagerOsmImpl>(m_osmFsm->m_impl);
    ASSERT_TRUE(osmFsm->m_rapidShutdown);
}

/// Expect ecureset_request receive broadcast event EV_EH_ECURR_REJECTED
/// after send ResetRequest to OSM because OSM has not been in RUN state
TEST_F(ECUResetRequest_CT, SendResetRequestError)
{
    auto ecureset = std::dynamic_pointer_cast<eh::CEcuResetRequestImpl>(m_ecureset->m_impl);

    auto future = ecureset->RequestReset(ara::diag::ResetRequestType::kSoftReset, ara::core::Optional<std::uint8_t>{},
                                         ara::diag::MetaInfo{}, ara::diag::CancellationHandler{});
    ASSERT_TRUE(future.wait_for(std::chrono::seconds(60)) == ara::core::future_status::kReady);
    auto result = future.GetResult();
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.Error() == ara::diag::DiagErrc::kRejected);

    future = ecureset->RequestReset(ara::diag::ResetRequestType::kHardReset, ara::core::Optional<std::uint8_t>{},
                                    ara::diag::MetaInfo{}, ara::diag::CancellationHandler{});
    ASSERT_TRUE(future.wait_for(std::chrono::seconds(60)) == ara::core::future_status::kReady);
    result = future.GetResult();
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.Error() == ara::diag::DiagErrc::kRejected);

    future = ecureset->RequestReset(ara::diag::ResetRequestType::kKeyOffOnReset, ara::core::Optional<std::uint8_t>{},
                                    ara::diag::MetaInfo{}, ara::diag::CancellationHandler{});
    ASSERT_TRUE(future.wait_for(std::chrono::seconds(60)) == ara::core::future_status::kReady);
    result = future.GetResult();
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.Error() == ara::diag::DiagErrc::kRejected);

    future = ecureset->RequestReset(ara::diag::ResetRequestType::kCustomReset, ara::core::Optional<std::uint8_t>{},
                                    ara::diag::MetaInfo{}, ara::diag::CancellationHandler{});
    ASSERT_TRUE(future.wait_for(std::chrono::seconds(60)) == ara::core::future_status::kReady);
    result = future.GetResult();
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.Error() == ara::diag::DiagErrc::kCustomResetTypeNotSupported);
}

/// Expect ecureset_request receive broadcast event EV_EH_ECURR_ACCEPTED
/// after send ResetRequest to OSM because OSM has already been in RUN state
TEST_F(ECUResetRequest_CT, SendResetRequestSuccess)
{
    auto ecureset = std::dynamic_pointer_cast<eh::CEcuResetRequestImpl>(m_ecureset->m_impl);

    m_eh->acceptEvent(EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS, String{});

    auto future = ecureset->RequestReset(ara::diag::ResetRequestType::kSoftReset, ara::core::Optional<std::uint8_t>{},
                                         ara::diag::MetaInfo{}, ara::diag::CancellationHandler{});
    ASSERT_TRUE(future.wait_for(std::chrono::seconds(60)) == ara::core::future_status::kReady);
    ASSERT_TRUE(future.GetResult());

    future = ecureset->RequestReset(ara::diag::ResetRequestType::kHardReset, ara::core::Optional<std::uint8_t>{},
                                    ara::diag::MetaInfo{}, ara::diag::CancellationHandler{});
    ASSERT_TRUE(future.wait_for(std::chrono::seconds(60)) == ara::core::future_status::kReady);
    ASSERT_TRUE(future.GetResult());

    future = ecureset->RequestReset(ara::diag::ResetRequestType::kKeyOffOnReset, ara::core::Optional<std::uint8_t>{},
                                    ara::diag::MetaInfo{}, ara::diag::CancellationHandler{});
    ASSERT_TRUE(future.wait_for(std::chrono::seconds(60)) == ara::core::future_status::kReady);
    ASSERT_TRUE(future.GetResult());

    future      = ecureset->RequestReset(ara::diag::ResetRequestType::kCustomReset, ara::core::Optional<std::uint8_t>{},
                                    ara::diag::MetaInfo{}, ara::diag::CancellationHandler{});
    auto result = future.GetResult();
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.Error() == ara::diag::DiagErrc::kCustomResetTypeNotSupported);
}
#endif

}  // namespace stm
}  // namespace vrte
}  // namespace bosch
