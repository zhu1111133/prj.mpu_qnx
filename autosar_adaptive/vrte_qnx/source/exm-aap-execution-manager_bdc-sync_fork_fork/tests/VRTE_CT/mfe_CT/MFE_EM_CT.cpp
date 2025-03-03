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
/// @file      MFE_EM_CT.cpp
/// @brief     Component test for the DependencyVerifier.hpp and IEarlyAppAccessor.hpp header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Andreea Matis
//=====================================================================================

// clang-format off
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "mocks/Mock_ITimeoutServer.hpp"
#include "mocks/Mock_ITimeout.hpp"
#include "mocks/Mock_ExmFlatCfg.hpp"

#define private public
#define protected public
#include "ara/core/initialization.h"
#ifdef __UCM_TRIGGER__
#include "em/UcmTriggerReceiver.hpp"
#include "ucm/ipc/ipc_client.h"
#include "ucm/ipc/message.h"
#endif
#include "utils/StdReturnType.hpp"
#include "utils/PmrTypes.hpp"
#include "utils/DaemonMemoryPool.hpp"

#include "em/ExecutionManagerFull.hpp"
// clang-format on

using ::testing::_;
using ::testing::DoAll;
using ::testing::Return;
using ::testing::SetArgReferee;

namespace exm
{

namespace testing
{

class MFE_EM_CT : public ::testing::Test
{
public:
    MFE_EM_CT() : executionManagerFull(mockTimeoutServer) {}

    ~MFE_EM_CT() {}

    void SetUp() override {}

    void TearDown() override {}

    static void SetUpTestSuite()
    {
        const std::size_t kMemoryPoolCapacity{static_cast<std::size_t>(10U * 1024U * 1024U)}; // 10 mb size
        exm::utils::DaemonMemoryPool::get().initialize(kMemoryPoolCapacity);
        auto rt = ara::core::Initialize();
        if (rt.HasValue() == false)
        {
            ara::core::ErrorCode ec = rt.Error();
            /**
             * An error in Initialize is according to specification not
             * recoverable, we are in an undefined state and ARA APIs SHALL not be
             * called.
             **/
            std::cerr << "init error: " << ec.Message() << "[" << ec.SupportData()
                      << "]\n"; // PRQA S 3803 #Function invocation involves an overloaded operator
        }
    }

    static void TearDownTestSuite()
    {
        exm::utils::DaemonMemoryPool::get().deinitialize();
        auto rt = ara::core::Deinitialize();
        if (rt.HasValue() == false)
        {
            ara::core::ErrorCode ec = rt.Error();
            std::cerr << "deinit error: " << ec.Message() << "[" << ec.SupportData()
                      << "]\n"; // PRQA S 3803 #Function invocation involves an overloaded operator
        }
    }

    // mocks
    Mock_ITimeoutServer mockTimeoutServer;
    Mock_ITimeout mockTimeout;

    //real component
    exm::em::ExecutionManagerFull executionManagerFull;
};

TEST_F(MFE_EM_CT, Verify_GetListOfAppByRole)
{
    // ------------------------------------
    // DependencyVerifier::Verify
    // ------------------------------------

    // The timeoutValue required from ExecutionManagerFull::StartEMUserMode should be different than 0
    // So the timeout is set to 1 via ExecutionManagerFull::ParseArguments
    exm::Integer _argc = 3;
    char arg0[] = "dummy";
    char arg1[] = "-t";
    char arg2[] = "1";
    char* _argv[] = {arg0, arg1, arg2};
    EXPECT_EQ(executionManagerFull.ParseArguments(_argc, _argv), StdReturnType::OK);

    // ExecutionManagerFull::StartEMUserMode -> ExecutionManagerFull::StartServices ->
    // StartupStateStarter::StartTransition
    EXPECT_CALL(mockTimeoutServer, GetNew(_)).WillOnce(DoAll(SetArgReferee<0>(&mockTimeout), Return(StdReturnType::OK)));
    EXPECT_CALL(mockTimeout, Start(_, _, _)).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockTimeout, Cancel()).WillOnce(Return(StdReturnType::OK));

    // MachineFG data are set, because they are required from
    // ExecutionManagerFull::StartEMUserMode -> ExecutionManagerFull::StartServices ->
    // StartupStateStarter::StartTransition
    EXPECT_EQ(executionManagerFull.mfeObject.fgData.InitMachineFGData(), StdReturnType::OK);
    FuncGroupId fgId = executionManagerFull.mfeObject.fgData.FuncGroup_GetOrCreate("/FunctionGroups/MachineFG");
    EXPECT_NE(fgId, FuncGroupId::INVALID);
    FuncGroupStateId fgsId = executionManagerFull.mfeObject.fgData.FuncGroupState_GetOrCreate("/FunctionGroups/MachineFG/Startup", fgId);
    EXPECT_NE(fgsId, FuncGroupStateId::INVALID);

    // ________________________method to be tested________________________
    // ExecutionManagerFull::StartEMUserMode -> DependencyVerifier::Verify()
    EXPECT_EQ(executionManagerFull.StartEMUserMode(), StdReturnType::OK);

    // stop the threads started by executionManagerFull.StartEMUserMode()
    EXPECT_EQ(executionManagerFull.CancelEMUserMode(), StdReturnType::OK);
    EXPECT_EQ(executionManagerFull.JoinEMUserMode(), StdReturnType::OK);

    // ------------------------------------
    // ManifestFrontEnd::GetListOfAppByRole
    // ------------------------------------

    // Register dummyAppInst as SM
    exm::ldr::ILoaderRegistrar& reg(executionManagerFull.mfeObject);
    exm::ldr::InstanceIf* instance = reg.getNewInstance("'dummyAppInst'", "/dummy/path");
    instance->init("'dummyAppInst'", "/dummy/path");
    instance->setRoleAsSM();
    reg.registerInstance(instance);

    // ExecutionManagerFull::PipesForRole -> ManifestFrontEnd::GetListOfAppByRole
    // When GetListOfAppByRole searches through all the Instances, it should
    // find the previously registered dummyAppInst if the search is performed
    // with the dummyAppRole set as Flag::SM
    utils::AppRole dummyAppRole{utils::AppRole::Flag::SM};
    utils::Pipe dummyRxPipe, dummyTxPipe;

    // ________________________method to be tested________________________
    // ExecutionManagerFull::PipesForRole -> ManifestFrontEnd::GetListOfAppByRole
    ASSERT_EQ(
            executionManagerFull.PipesForRole(
                    executionManagerFull.mfeObject,
                    executionManagerFull.fdsObject,
                    dummyAppRole,
                    dummyRxPipe,
                    "dummyRxPipe",
                    dummyTxPipe,
                    "dummyTxPipe"),
            StdReturnType::OK);
}

} // namespace testing
} // namespace exm