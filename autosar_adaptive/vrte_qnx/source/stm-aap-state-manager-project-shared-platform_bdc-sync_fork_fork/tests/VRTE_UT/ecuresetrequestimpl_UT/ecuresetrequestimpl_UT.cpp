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
/// @file      tests/VRTE_UT/ecuresetrequestimpl_UT/ecuresetrequestimpl_UT.cpp
/// @brief     Unit test of CEcuResetRequestImpl
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH

#include "ara/core/mock_abort.hpp"
#include "ara/diag/mock_ecureset.hpp"
#include "bosch/vrte/stm/ecucfg/mock_iconfigmanager.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/mock_eventloop.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"

#include "extras/plugins/external_interfaces/ecureset_request/ecuresetrequestimpl.cpp"

#include <memory>

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::HasSubstr;
using ::testing::Invoke;
using ::testing::Return;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

class CEcuResetRequestImpl_UT : public StateManagementTest
{
public:
    void SetUp() override
    {
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
        EXPECT_CALL(*g_mockCIEventHandler, getEventInfo(_, _)).WillRepeatedly(Return(String{}));
        EXPECT_CALL(*ecucfg::g_mockCIConfigManager, getDuration(_, _))
            .WillRepeatedly(Return(std::chrono::milliseconds(0U)));
        EXPECT_CALL(*g_mockCEventLoop, start());
    }

protected:
    CIEventHandlerMockDelegate          m_eh;
    ecucfg::CIConfigManagerMockDelegate m_config;
};

TEST_F(CEcuResetRequestImpl_UT, registerSuccessfull)
{
    EXPECT_CALL(*g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ara::diag::g_MockEcuResetPtr, Offer).WillOnce(Return(ara::core::Result<void>::FromValue()));
    CEcuResetRequestImpl testObj(m_eh, m_config, "port");
}

TEST_F(CEcuResetRequestImpl_UT, registerFailed)
{
    EXPECT_CALL(*g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::NOT_OK));
    EXPECT_CALL(*g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*ara::diag::g_MockEcuResetPtr, Offer).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("EcuResetRequest failed to register interface at EH")));
    CEcuResetRequestImpl testObj(m_eh, m_config, "port");
}

TEST_F(CEcuResetRequestImpl_UT, offerFailed)
{
    EXPECT_CALL(*g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    ara::core::Result<void> expectedResultError(ara::core::CoreErrc::kInvalidArgument);
    EXPECT_CALL(*ara::diag::g_MockEcuResetPtr, Offer).WillOnce(Return(expectedResultError));
    CEcuResetRequestImpl testObj(m_eh, m_config, "port");
}

class CEcuResetRequestImpl_ExistingTestObj_UT : public CEcuResetRequestImpl_UT
{
public:
    void SetUp() override
    {
        CEcuResetRequestImpl_UT::SetUp();
        EXPECT_CALL(*g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
        EXPECT_CALL(*ara::diag::g_MockEcuResetPtr, Offer).WillOnce(Return(ara::core::Result<void>::FromValue()));
        m_testObj = std::make_shared<CEcuResetRequestImpl>(m_eh, m_config, "port");
    }

    void TearDown() override
    {
        EXPECT_CALL(*g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
        m_testObj.reset();
        CEcuResetRequestImpl_UT::TearDown();
    }

protected:
    std::shared_ptr<CEcuResetRequestImpl> m_testObj;
};

TEST_F(CEcuResetRequestImpl_ExistingTestObj_UT, acceptEventFromEh)
{
    EXPECT_CALL(*g_mockCEventLoop, push(42, String{"data"}));
    m_testObj->acceptEventFromEh(42, "data");
}

TEST_F(CEcuResetRequestImpl_ExistingTestObj_UT, aliveSupervision)
{
    EXPECT_CALL(*g_mockCIEventHandler, acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, _));
    m_testObj->handleEvent(EV_SH_ALIVE_TOKEN, String{});
}

TEST_F(CEcuResetRequestImpl_ExistingTestObj_UT, handleEvent_unhandledEventId)
{
    m_testObj->handleEvent(EV_INVALID, String{});
}

TEST_F(CEcuResetRequestImpl_ExistingTestObj_UT, EnableRapidShutdown_Accepted)
{
    EXPECT_CALL(*g_mockCIEventHandler, acceptEvent(EV_EH_ECUERS_REQUEST, String{"1"}));
    auto future = m_testObj->EnableRapidShutdown(true, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{});
    ASSERT_TRUE(future.valid());

    m_testObj->handleEvent(EV_OSM_ECUERS_ACCEPTED, String{});
    auto result = future.GetResult();
    EXPECT_TRUE(result);
}

TEST_F(CEcuResetRequestImpl_ExistingTestObj_UT, EnableRapidShutdown_ResetTypeNotSupported)
{
    EXPECT_CALL(*g_mockCIEventHandler, acceptEvent(EV_EH_ECUERS_REQUEST, String{"1"}));
    auto future = m_testObj->EnableRapidShutdown(true, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{});
    ASSERT_TRUE(future.valid());

    m_testObj->handleEvent(EV_OSM_ECUERS_REJECTED, String{"ResetTypeNotSupported"});
    auto result = future.GetResult();
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), ara::diag::DiagErrc::kResetTypeNotSupported);
}

TEST_F(CEcuResetRequestImpl_ExistingTestObj_UT, EnableRapidShutdown_CustomResetTypeNotSupported)
{
    EXPECT_CALL(*g_mockCIEventHandler, acceptEvent(EV_EH_ECUERS_REQUEST, String{"0"}));
    auto future = m_testObj->EnableRapidShutdown(false, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{});
    ASSERT_TRUE(future.valid());

    m_testObj->handleEvent(EV_OSM_ECUERS_REJECTED, String{"CustomResetTypeNotSupported"});
    auto result = future.GetResult();
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), ara::diag::DiagErrc::kCustomResetTypeNotSupported);
}

TEST_F(CEcuResetRequestImpl_ExistingTestObj_UT, EnableRapidShutdown_OtherError)
{
    EXPECT_CALL(*g_mockCIEventHandler, acceptEvent(EV_EH_ECUERS_REQUEST, String{"1"}));
    auto future = m_testObj->EnableRapidShutdown(true, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{});
    ASSERT_TRUE(future.valid());

    m_testObj->handleEvent(EV_OSM_ECUERS_REJECTED, String{"other-reason"});
    auto result = future.GetResult();
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), ara::diag::DiagErrc::kRejected);
}

TEST_F(CEcuResetRequestImpl_ExistingTestObj_UT, EnableRapidShutdown_otherEvent)
{
    EXPECT_CALL(*g_mockCIEventHandler, acceptEvent(EV_EH_ECUERS_REQUEST, String{"1"}));
    auto future = m_testObj->EnableRapidShutdown(true, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{});
    ASSERT_TRUE(future.valid());
    m_testObj->handleEvent(EV_INVALID, String{});
}

TEST_F(CEcuResetRequestImpl_ExistingTestObj_UT, EnableRapidShutdown_alreadyActive)
{
    EXPECT_CALL(*g_mockCIEventHandler, acceptEvent(EV_EH_ECUERS_REQUEST, String{"1"}));
    auto future1 = m_testObj->EnableRapidShutdown(true, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{});
    auto future2 = m_testObj->EnableRapidShutdown(true, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{});
    auto result  = future2.GetResult();
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), ara::diag::DiagErrc::kRejected);
}

TEST_F(CEcuResetRequestImpl_ExistingTestObj_UT, RequestReset_Accepted)
{
    EXPECT_CALL(*g_mockCIEventHandler, acceptEvent(EV_EH_ECURR_REQUEST, String{"42"}));
    auto future =
        m_testObj->RequestReset(static_cast<ara::diag::ResetRequestType>(42U), ara::core::Optional<std::uint8_t>{8U},
                                ara::diag::MetaInfo{}, ara::diag::CancellationHandler{});
    ASSERT_TRUE(future.valid());

    m_testObj->handleEvent(EV_EH_ECURR_ACCEPTED, String{});
    auto result = future.GetResult();
    EXPECT_TRUE(result);
}

TEST_F(CEcuResetRequestImpl_ExistingTestObj_UT, RequestReset_Rejected)
{
    EXPECT_CALL(*g_mockCIEventHandler, acceptEvent(EV_EH_ECURR_REQUEST, String{"42"}));
    auto future =
        m_testObj->RequestReset(static_cast<ara::diag::ResetRequestType>(42U), ara::core::Optional<std::uint8_t>{8U},
                                ara::diag::MetaInfo{}, ara::diag::CancellationHandler{});
    ASSERT_TRUE(future.valid());

    m_testObj->handleEvent(EV_EH_ECURR_REJECTED, String{"ResetTypeNotSupported"});
    auto result = future.GetResult();
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), ara::diag::DiagErrc::kResetTypeNotSupported);
}

TEST_F(CEcuResetRequestImpl_ExistingTestObj_UT, RequestReset_alreadyActive)
{
    EXPECT_CALL(*g_mockCIEventHandler, acceptEvent(EV_EH_ECURR_REQUEST, String{"42"}));
    auto future1 =
        m_testObj->RequestReset(static_cast<ara::diag::ResetRequestType>(42U), ara::core::Optional<std::uint8_t>{8U},
                                ara::diag::MetaInfo{}, ara::diag::CancellationHandler{});
    auto future2 =
        m_testObj->RequestReset(static_cast<ara::diag::ResetRequestType>(42U), ara::core::Optional<std::uint8_t>{8U},
                                ara::diag::MetaInfo{}, ara::diag::CancellationHandler{});
    auto result = future2.GetResult();
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), ara::diag::DiagErrc::kRejected);
}

TEST_F(CEcuResetRequestImpl_ExistingTestObj_UT, ExecuteReset)
{
    EXPECT_CALL(*g_mockCIEventHandler, acceptEvent(EV_EH_ECURR_EXEC_RESET, String{}));
    m_testObj->ExecuteReset(ara::diag::MetaInfo{});
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
