//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/updateallowedinterfaceimpl_UT/updateallowedinterfaceimpl_UT.cpp
/// @brief     unit test for updateallowedinterfaceimpl
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/mock_eventloop.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/mock_stringutils.hpp"

#define private public
#include "external_interfaces/update_allowed/updateallowedinterfaceimpl.hpp"
#undef private

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::HasSubstr;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::StrEq;

namespace ara
{
namespace sm
{
namespace skeleton
{
// Initialization of set-handler hook
UpdateAllowedSetHandler_t UpdateAllowedServiceSkeletonMock::m_updateAllowedGenericSetHandler{nullptr};
struct UpdateAllowedServiceSkeletonMock::UpdateReturn       UpdateAllowedServiceSkeletonMock::updateReturn;
struct UpdateAllowedServiceSkeletonMock::OfferServiceReturn UpdateAllowedServiceSkeletonMock::offerServiceReturn;

}  // namespace skeleton
}  // namespace sm
}  // namespace ara

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

/// @defgroup CUpdateAllowedSkeletonImpl_Test CUpdateAllowedSkeletonImpl unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CUpdateAllowedSkeletonImplTest
///     :id: TS_UNIT_CUpdateAllowedSkeletonImplTest
///     :tags: test_interface 
///
///     Tests behavior of CUpdateAllowedSkeletonImpl on event triggers, setUpdateAllowed functions, and offer service failed scenarios 
///
/// @endverbatim
class CUpdateAllowedSkeletonImplTest : public StateManagementTest
{
public:
    void SetUp() override
    {
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
        EXPECT_CALL(*g_mockCEventLoop, start()).Times(AnyNumber());
    }

    void TearDown() override
    {
        testObj.reset();
        StateManagementTest::TearDown();
    }

protected:
    eh::CIEventHandlerMockDelegate              m_eh;
    std::shared_ptr<CUpdateAllowedSkeletonImpl> testObj;
};

TEST_F(CUpdateAllowedSkeletonImplTest, ConstructorDestructor_Success)
{
    // bosch::vrte::stm::testing::CCaptureTraces traces;
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("OfferService successful"))).Times(1);
    testObj = std::make_shared<CUpdateAllowedSkeletonImpl>(m_eh);
}

TEST_F(CUpdateAllowedSkeletonImplTest, failedToRegisterAtEh)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::NOT_OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    testObj = std::make_shared<CUpdateAllowedSkeletonImpl>(m_eh);
}

TEST_F(CUpdateAllowedSkeletonImplTest, acceptEventFromEh_EV_EH_START_UPDATE_updateAllowed)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("OfferService successful"))).Times(1);
    testObj                  = std::make_shared<CUpdateAllowedSkeletonImpl>(m_eh);
    testObj->m_updateAllowed = ara::sm::UpdateAllowedType::kUpdateAllowed;
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_START_UPDATE_OK, _)).Times(1);
    EXPECT_NO_THROW(testObj->acceptEventFromEh(EV_EH_START_UPDATE, ""));
}

TEST_F(CUpdateAllowedSkeletonImplTest, acceptEventFromEh_EV_EH_START_UPDATE_updateNotAllowed)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("OfferService successful"))).Times(1);
    testObj                  = std::make_shared<CUpdateAllowedSkeletonImpl>(m_eh);
    testObj->m_updateAllowed = ara::sm::UpdateAllowedType::kUpdateNotAllowed;
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_START_UPDATE_NOK, _)).Times(1);
    EXPECT_NO_THROW(testObj->acceptEventFromEh(EV_EH_START_UPDATE, ""));
}

TEST_F(CUpdateAllowedSkeletonImplTest, acceptEventFromEh_EV_SH_ALIVE_TOKEN)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("OfferService successful"))).Times(1);

    testObj = std::make_shared<CUpdateAllowedSkeletonImpl>(m_eh);
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, _)).Times(1);
    EXPECT_NO_THROW(testObj->acceptEventFromEh(EV_SH_ALIVE_TOKEN, ""));
}

TEST_F(CUpdateAllowedSkeletonImplTest, acceptEventFromEh_UNKNOWN)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("OfferService successful"))).Times(1);
    testObj = std::make_shared<CUpdateAllowedSkeletonImpl>(m_eh);
    EXPECT_NO_THROW(testObj->acceptEventFromEh(0ULL, ""));
}

TEST_F(CUpdateAllowedSkeletonImplTest, setUpdateAllowed_kUpdateAllowed)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    testObj                                          = std::make_shared<CUpdateAllowedSkeletonImpl>(m_eh);
    ara::sm::UpdateAllowedType expectedUpdateAllowed = ara::sm::UpdateAllowedType::kUpdateAllowed;

    auto future = testObj->setUpdateAllowed(expectedUpdateAllowed);
    ASSERT_EQ(future.get(), expectedUpdateAllowed);
}

TEST_F(CUpdateAllowedSkeletonImplTest, setUpdateAllowed_kUpdateNotAllowed)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    testObj                                          = std::make_shared<CUpdateAllowedSkeletonImpl>(m_eh);
    ara::sm::UpdateAllowedType expectedUpdateAllowed = ara::sm::UpdateAllowedType::kUpdateNotAllowed;

    auto future = testObj->setUpdateAllowed(expectedUpdateAllowed);
    ASSERT_EQ(future.get(), expectedUpdateAllowed);
}

TEST_F(CUpdateAllowedSkeletonImplTest, RegisterSetHandlerUpdateFailed)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("RegisterSetHandler failed:"))).Times(1);
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("Update failed:"))).Times(1);

    ara::sm::skeleton::UpdateAllowedServiceSkeletonMock::updateReturn.setError();
    auto testObj = std::make_shared<CUpdateAllowedSkeletonImpl>(m_eh);
}

TEST_F(CUpdateAllowedSkeletonImplTest, OfferServiceFailed)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("OfferService failed:"))).Times(1);

    ara::sm::skeleton::UpdateAllowedServiceSkeletonMock::offerServiceReturn.setError();
    auto testObj = std::make_shared<CUpdateAllowedSkeletonImpl>(m_eh);
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
