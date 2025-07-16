//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#define protected public
#define private public
#include <exm/psc/ProcessStateClient.hpp>

using testing::_;
using ::testing::Return;

namespace exm
{
namespace testing
{

class PSC_CT : public ::testing::Test
{
public:
    void SetUp() override {}

    void TearDown() override {}

    exm::psc::ProcessStateClient pscClient;
};

TEST_F(PSC_CT, InitSuccess)
{
    EXPECT_CALL(pscClient.m_unrecoverableStateHolder, open()).WillOnce(Return(pipc_sa::ReturnCode::kOk));
    EXPECT_CALL(pscClient.m_EXM_PHM_socket, connect(_, _)).WillOnce(Return(pipc_sa::ReturnCode::kOk));
    ara::core::Result<void> retObject = pscClient.Init();
    EXPECT_TRUE(retObject.HasValue());
    EXPECT_CALL(pscClient.m_EXM_PHM_socket, close()).WillOnce(Return(pipc_sa::ReturnCode::kOk));
}

TEST_F(PSC_CT, GetNextChangedPosixProcessSuccess)
{
    // Return value for m_unrecoverableStateHolder->InState()
    exm::psc::UnrecoverableState* unrecoverable_state_holder = new exm::psc::UnrecoverableState();
    ::testing::DefaultValue<exm::psc::UnrecoverableState const*>::Set(unrecoverable_state_holder);
    EXPECT_CALL(pscClient.m_unrecoverableStateHolder, operatorArrow_()).WillOnce(Return(unrecoverable_state_holder));

    EXPECT_CALL(pscClient.m_EXM_PHM_socket, getOverflowFlag()).WillOnce(Return(false));

    EXPECT_CALL(pscClient.m_EXM_PHM_socket, tryReceive_(_)).WillOnce(Return(pipc_sa::ReturnCode::kQueueEmpty));
    // Call target function
    ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>> retObject = pscClient.GetNextChangedPosixProcess();
    EXPECT_TRUE(retObject.HasValue());
    EXPECT_EQ(retObject.Value(), ara::core::nullopt);
    EXPECT_CALL(pscClient.m_EXM_PHM_socket, close()).WillOnce(Return(pipc_sa::ReturnCode::kOk));
    delete unrecoverable_state_holder;
}
} // namespace testing
} // namespace exm