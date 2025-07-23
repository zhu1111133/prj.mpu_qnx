//===============================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//===============================================================================================

// PIPC Mockins
#include "mockins/pipc/loan/SamplePtr.hpp"
#include "mockins/pipc/rpc/ClientFireAndForget.hpp"
#include "mockins/pipc/rpc/LoanClientFireAndForget.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// COM fakes
#include "fakes/com/utils/Logger.hpp"

// Common config
#include "Configs.hpp"

#define protected public
#include "binding_pipc/MethodClientFireForget.hpp"
#undef protected

// Other includes
#include "mocks/com/e2e/Mock_IE2EProtector.hpp"
#include "pipc/session/ProviderId.hpp"

#include "gtest/gtest.h"

namespace com
{
namespace binding_pipc
{
namespace tests
{
using namespace ::testing;
using namespace ::com::e2e::testing;

/// @defgroup MethodClientFireForget_UT_Tests MethodClientSerialized tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MethodClientFireForget_UT
///     :id: TS_MethodClientFireForget_UT
///     :status: accepted
///     :tests: SWS_CM_EXT_10462_1, SWS_CM_EXT_90001, SWS_CM_EXT_90479_1, SWS_CM_EXT_90487_1, SWS_CM_EXT_90488_1,
///             PRS_E2E_EXT_00319_00002
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Testing the MethodClientFireForget Request sending is working correctly.
///
///     **Test Design**
///
///         Check the various member functions without output of MethodClientFireForget.
///
///         .. doxygengroup:: MethodClientFireForget_UT_Test_Cases
///             :project:  VRTE
/// @endverbatim
class MethodClientFireForget_UT : public testing::Test
{
public:
    template<typename T>
    using UniquePtr = ara::com::UniquePtr<T>;

    MethodClientFireForget_UT()
    {
        commonExpects();
        voidClient   = std::make_unique<MethodClientFireForget<void>>(contextIpc,
                                                                    methodCfgIpc,
                                                                    std::move(protectorVoidCl));
        outputClient = std::make_unique<MethodClientFireForget<int>>(contextIpc,
                                                                     methodCfgIpc,
                                                                     std::move(asc),
                                                                     std::move(protectorOutCl));
        EXPECT_CALL(voidClient->methodClientImpl_, getProviderId()).WillRepeatedly(ReturnRef(providerId));
        EXPECT_CALL(outputClient->methodClientImpl_, getProviderId()).WillRepeatedly(ReturnRef(providerId));
    }

    /** @brief protector. */
    std::unique_ptr<Mock_IE2EProtector> protectorVoidCl{new Mock_IE2EProtector{}};
    UniquePtr<e2e::IE2EProtector> protectorOutCl{};
    /** @brief serializer. */
    UniquePtr<serializer::ArgumentSerializerCarrier<1, int>> asc{};
    /** @brief Some provider id for output msgs. */
    pipc::session::ProviderId providerId{1, 2, 3};
    std::unique_ptr<MethodClientFireForget<void>> voidClient;
    std::unique_ptr<MethodClientFireForget<int>> outputClient;

    Mock_IE2EProtector* getE2eProtector()
    {
        return static_cast<Mock_IE2EProtector*>(voidClient->protector_.get());
    }
};

/// @addtogroup MethodClientFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Constructor with different deployment**
///
/// **Test Steps**
///
///  1. Create a MethodClientFireForget with an IPC method.
///  2. Create a MethodClientFireForget with an IMPLICIT method.
///
/// **Expected Result**
///
///  Constructor calls succeed.
///
/// @endverbatim
TEST_F(MethodClientFireForget_UT, Constructor)
{
    // IPC checked during UT creation

    voidClient   = std::make_unique<MethodClientFireForget<void>>(contextIpc,
                                                                methodCfgImplicit,
                                                                std::move(protectorVoidCl));
    outputClient = std::make_unique<MethodClientFireForget<int>>(contextIpc,
                                                                 methodCfgImplicit,
                                                                 std::move(asc),
                                                                 std::move(protectorOutCl));
}

/// @addtogroup MethodClientFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: For Fire&Forget - void input, Method invokes E2E protect() upon request sending**
///
/// **Test Steps**
///  1. Client calls operator()().
///
/// **Expected Result**
///  1. protect() is invoked within operator() execution with the following: messageType kRequest (0) & messageResult
///     kOk (0) & the to-be-protected data (only e2e Header here).
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10462_1]}
//@ID{[SWS_CM_EXT_90479_1]}
//@ID{[SWS_CM_EXT_90487_1]}
//@ID{[SWS_CM_EXT_90488_1]}
//@ID{[PRS_E2E_EXT_00319_00002]}
TEST_F(MethodClientFireForget_UT, VoidInput_SendProtect)
{
    const std::size_t e2eHeaderLen = 16U;

    EXPECT_CALL(voidClient->methodClientImpl_, isGrantDenied).WillOnce(Return(false));

    EXPECT_CALL(*getE2eProtector(), getE2EHeaderLength()).WillRepeatedly(Return(e2eHeaderLen));

    // SWS_CM_EXT_10462_1, SWS_CM_EXT_90487_1 & SWS_CM_EXT_90488_1 & SWS_CM_EXT_90479_1
    EXPECT_CALL(*getE2eProtector(),
                protect(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, e2eHeaderLen))
        .Times(1)
        .WillOnce(Return(com::e2e::ProtectStatus::kOk));

    EXPECT_CALL(voidClient->methodClientImpl_, isConnected()).WillOnce(Return(true));
    EXPECT_CALL(voidClient->methodClientImpl_, sendRequest(_, pipc::utils::NoLock{}))
        .WillOnce(Return(pipc::ReturnCode::kOk));
    voidClient->operator()();
}

/// @addtogroup MethodClientFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check init and deinit**
///
/// **Test Steps**
///  1. Call init.
///  2. Call deinit.
///
/// **Expected Result**
///  1. doRegistration is called.
///  2. doUnregistration is called.
///
/// @endverbatim
TEST_F(MethodClientFireForget_UT, init_deinit)
{
    // MethodClient with output
    {
        EXPECT_CALL(outputClient->methodClientImpl_, doRegistration);
        outputClient->init();

        EXPECT_CALL(outputClient->methodClientImpl_, doUnregistration);
        outputClient->deinit();
    }

    // MethodClient without output
    {
        EXPECT_CALL(voidClient->methodClientImpl_, doRegistration);
        voidClient->init();

        EXPECT_CALL(voidClient->methodClientImpl_, doUnregistration);
        voidClient->deinit();
    }
}

/// @addtogroup MethodClientFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method call with input**
///
/// **Test Steps**
///  1. Client calls operator()(input).
///
/// **Expected Result**
///  allocate, isConnected and sendRequest are called once.
///
/// @endverbatim
TEST_F(MethodClientFireForget_UT, sendingAMethodCallSucceeds)
{
    std::tuple<int> allocatedTuple;
    pipc::loan::SamplePtr<std::tuple<int>> samplePtr{&allocatedTuple};
    EXPECT_CALL(outputClient->methodClientImpl_, isGrantDenied).WillOnce(Return(false));
    EXPECT_CALL(outputClient->methodClientImpl_, allocate()).WillOnce(Return(ByMove(std::move(samplePtr))));
    EXPECT_CALL(outputClient->methodClientImpl_, isConnected()).WillOnce(Return(true));
    EXPECT_CALL(outputClient->methodClientImpl_, sendRequest(_, pipc::utils::NoLock{}))
        .WillOnce(Return(pipc::ReturnCode::kOk));
    outputClient->operator()(42);
}

/// @addtogroup MethodClientFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method call with input and implemenation failure**
///
/// **Test Steps**
///  1. Client calls operator()(input).
///
/// **Expected Result**
///  allocate, isConnected and sendRequest are called once.
///
/// @endverbatim
TEST_F(MethodClientFireForget_UT, sendingAMethodCallFailsImplementationFailure)
{
    std::tuple<int> allocatedTuple;
    pipc::loan::SamplePtr<std::tuple<int>> samplePtr{&allocatedTuple};
    EXPECT_CALL(outputClient->methodClientImpl_, isGrantDenied).WillOnce(Return(false));
    EXPECT_CALL(outputClient->methodClientImpl_, allocate()).WillOnce(Return(ByMove(std::move(samplePtr))));
    EXPECT_CALL(outputClient->methodClientImpl_, isConnected()).WillOnce(Return(true));
    EXPECT_CALL(outputClient->methodClientImpl_, sendRequest(_, pipc::utils::NoLock{}))
        .WillOnce(Return(pipc::ReturnCode::kTransportError));
    // Call during error ouput.
    outputClient->operator()(42);
}

/// @addtogroup MethodClientFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method call with input and allocation failure**
///
/// **Test Steps**
///  1. Client calls operator()(input).
///
/// **Expected Result**
///  allocate and MaxSamples are called once.
///
/// @endverbatim
TEST_F(MethodClientFireForget_UT, sendingAMethodCallFailsAllocationFailure)
{
    pipc::loan::SamplePtr<std::tuple<int>> samplePtr;
    EXPECT_CALL(outputClient->methodClientImpl_, isGrantDenied).WillOnce(Return(false));
    EXPECT_CALL(outputClient->methodClientImpl_, allocate()).WillOnce(Return(ByMove(std::move(samplePtr))));
    // Call during error ouput.
    EXPECT_CALL(outputClient->methodClientImpl_, MaxSamples()).WillOnce(Return(5));
    outputClient->operator()(42);
}

/// @addtogroup MethodClientFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method call without input**
///
/// **Test Steps**
///  1. Client calls operator()().
///
/// **Expected Result**
///  Expected calls succeed.
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00002]}
TEST_F(MethodClientFireForget_UT, VoidMethodCallSucceeds)
{
    EXPECT_CALL(*getE2eProtector(), getE2EHeaderLength()).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*getE2eProtector(), protect(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _))
        .Times(1)
        .WillOnce(Return(com::e2e::ProtectStatus::kProtectDisabled));

    EXPECT_CALL(voidClient->methodClientImpl_, isGrantDenied).WillOnce(Return(false));
    EXPECT_CALL(voidClient->methodClientImpl_, isConnected()).WillOnce(Return(true));
    EXPECT_CALL(voidClient->methodClientImpl_, sendRequest(_, pipc::utils::NoLock{}))
        .WillOnce(Return(pipc::ReturnCode::kOk));
    voidClient->operator()();
}

/// @addtogroup MethodClientFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method call without input and with E2EProtect**
///
/// **Test Steps**
///  1. Client calls operator()().
///
/// **Expected Result**
///  Expected calls succeed.
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00002]}
TEST_F(MethodClientFireForget_UT, VoidMethodCallWithE2EProtectSucceeds)
{
    EXPECT_CALL(*getE2eProtector(), getE2EHeaderLength()).Times(1).WillOnce(Return(16));
    EXPECT_CALL(*getE2eProtector(), protect(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _))
        .Times(1)
        .WillOnce(Return(com::e2e::ProtectStatus::kOk));

    EXPECT_CALL(voidClient->methodClientImpl_, isGrantDenied).WillOnce(Return(false));
    EXPECT_CALL(voidClient->methodClientImpl_, isConnected()).WillOnce(Return(true));
    EXPECT_CALL(voidClient->methodClientImpl_, sendRequest(_, pipc::utils::NoLock{}))
        .WillOnce(Return(pipc::ReturnCode::kOk));
    voidClient->operator()();
}

/// @addtogroup MethodClientFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method call without input and implementation failure**
///
/// **Test Steps**
///  1. Client calls operator()().
///
/// **Expected Result**
///  Expected calls succeed.
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00002]}
TEST_F(MethodClientFireForget_UT, VoidMethodCallFails_ImplementationFailure)
{
    EXPECT_CALL(*getE2eProtector(), getE2EHeaderLength()).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*getE2eProtector(), protect(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _))
        .Times(1)
        .WillOnce(Return(com::e2e::ProtectStatus::kProtectDisabled));

    EXPECT_CALL(voidClient->methodClientImpl_, isGrantDenied).WillOnce(Return(false));
    EXPECT_CALL(voidClient->methodClientImpl_, isConnected()).WillOnce(Return(true));
    EXPECT_CALL(voidClient->methodClientImpl_, sendRequest(_, pipc::utils::NoLock{}))
        .WillOnce(Return(pipc::ReturnCode::kTransportError));
    // Call during error ouput.
    voidClient->operator()();
}

/// @addtogroup MethodClientFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method call without input and protection failure**
///
/// **Test Steps**
///  1. Client calls operator()().
///
/// **Expected Result**
///  Expected calls succeed.
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00002]}
TEST_F(MethodClientFireForget_UT, VoidMethodCallFails_ProtectionFailure)
{
    EXPECT_CALL(*getE2eProtector(), getE2EHeaderLength()).Times(1).WillOnce(Return(16));
    EXPECT_CALL(*getE2eProtector(), protect(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _))
        .Times(1)
        .WillOnce(Return(com::e2e::ProtectStatus::kError));

    EXPECT_CALL(voidClient->methodClientImpl_, isGrantDenied).WillOnce(Return(false));
    EXPECT_CALL(voidClient->methodClientImpl_, sendRequest(_, pipc::utils::NoLock{})).Times(0);

    voidClient->operator()();
}

/// @addtogroup MethodClientFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method call without input and various scenarios**
///
/// **Test Steps**
///  1. Client calls operator()() and onServerAvailabilityChange within the following scenarios:
///
///     * IAM check failed
///     * Not connected & no buffered request.
///     * Not connected & a buffered request exists & new request arrived.
///     * A buffered request is processed.
///     * Not connected & new request arrives.
///
/// **Expected Result**
///  Expected calls succeed.
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00002]}
TEST_F(MethodClientFireForget_UT, voidInput_CallOperator_FullScenario)
{
    // Scenario:
    // IAM grant deny
    EXPECT_CALL(*getE2eProtector(), getE2EHeaderLength()).Times(0);
    EXPECT_CALL(voidClient->methodClientImpl_, isGrantDenied).WillOnce(Return(true));

    voidClient->operator()();

    EXPECT_CALL(*getE2eProtector(), getE2EHeaderLength()).Times(3).WillRepeatedly(Return(0));
    EXPECT_CALL(*getE2eProtector(), protect(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _))
        .Times(3)
        .WillRepeatedly(Return(com::e2e::ProtectStatus::kProtectDisabled));
    // Scenario:
    // not connected & no buffered request
    EXPECT_CALL(voidClient->methodClientImpl_, isGrantDenied).WillOnce(Return(false));
    EXPECT_CALL(voidClient->methodClientImpl_, isConnected()).WillOnce(Return(false));

    voidClient->operator()();
    // Scenario:
    // not connected & a buffered request exists & new request arrived
    EXPECT_CALL(voidClient->methodClientImpl_, isGrantDenied).WillOnce(Return(false));
    EXPECT_CALL(voidClient->methodClientImpl_, isConnected()).WillOnce(Return(false));

    voidClient->operator()();

    // Scenario:
    // server availability changes to true -> the buffered request is processed
    EXPECT_CALL(voidClient->methodClientImpl_, sendRequest(_, pipc::utils::NoLock{}))
        .WillOnce(Return(pipc::ReturnCode::kOk));
    voidClient->onServerAvailabilityChange(true);

    // not connected & new request arrives then server availability changes to true & sendRequest() fails
    EXPECT_CALL(voidClient->methodClientImpl_, isGrantDenied).WillOnce(Return(false));
    EXPECT_CALL(voidClient->methodClientImpl_, isConnected()).WillOnce(Return(false));
    voidClient->operator()();
    EXPECT_CALL(voidClient->methodClientImpl_, sendRequest(_, pipc::utils::NoLock{}))
        .WillOnce(Return(pipc::ReturnCode::kNotConnected));
    voidClient->onServerAvailabilityChange(true);
}

/// @addtogroup MethodClientFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method call without input while server is not available**
///
/// **Test Steps**
///  1. Client sets server availability to true.
///  2. Client calls operator()().
///  3. Client sets server availability to false.
///
/// **Expected Result**
///  If server is not available send_request should not be called.
///
/// @endverbatim
//@ID{[PRS_E2E_EXT_00319_00002]}
TEST_F(MethodClientFireForget_UT, void_onServerAvailabilityChange_notAvailable)
{
    EXPECT_CALL(*getE2eProtector(), getE2EHeaderLength()).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*getE2eProtector(), protect(::com::e2e::MessageType::kRequest, ::com::e2e::MessageResult::kOk, _, _, _))
        .Times(1)
        .WillOnce(Return(com::e2e::ProtectStatus::kProtectDisabled));

    EXPECT_CALL(voidClient->methodClientImpl_, isGrantDenied).WillOnce(Return(false));
    EXPECT_CALL(voidClient->methodClientImpl_, sendRequest(_, pipc::utils::NoLock{})).Times(0);
    // do nothing in case no buffered request
    voidClient->onServerAvailabilityChange(true);
    // if onServerAvailabilityChange to false then no send_request should be called even if there's a buffered request
    EXPECT_CALL(voidClient->methodClientImpl_, isConnected()).WillOnce(Return(false));
    voidClient->operator()();
    voidClient->onServerAvailabilityChange(false);
}

/// @addtogroup MethodClientFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method call with input and various scenarios**
///
/// **Test Steps**
///  1. Client calls operator()(input) and onServerAvailabilityChange within the following scenarios:
///
///     * IAM check failed
///     * Not connected & no buffered request.
///     * Not connected & a buffered request exists & new request arrived.
///     * A buffered request is processed.
///     * Not connected & new request arrives.
///
/// **Expected Result**
///  Expected calls succeed.
///
/// @endverbatim
TEST_F(MethodClientFireForget_UT, out_fullScenario)
{
    std::tuple<int> allocatedTuple;
    pipc::loan::SamplePtr<std::tuple<int>> samplePtr{&allocatedTuple};
    pipc::loan::SamplePtr<std::tuple<int>> samplePtr_1{&allocatedTuple};
    pipc::loan::SamplePtr<std::tuple<int>> samplePtr_2{&allocatedTuple};

    EXPECT_CALL(outputClient->methodClientImpl_, allocate()).Times(0);
    EXPECT_CALL(outputClient->methodClientImpl_, isGrantDenied).WillOnce(Return(true));
    outputClient->operator()(1337u);

    EXPECT_CALL(outputClient->methodClientImpl_, isGrantDenied).WillOnce(Return(false));
    EXPECT_CALL(outputClient->methodClientImpl_, allocate()).WillOnce(Return(ByMove(std::move(samplePtr))));
    // Scenario:
    // not connected & no buffered request
    EXPECT_CALL(outputClient->methodClientImpl_, isConnected()).WillOnce(Return(false));
    outputClient->operator()(11u);

    // Scenario:
    // not connected & a buffered request exists & new request arrived
    EXPECT_CALL(outputClient->methodClientImpl_, isGrantDenied).WillOnce(Return(false));
    EXPECT_CALL(outputClient->methodClientImpl_, isConnected()).WillOnce(Return(false));
    EXPECT_CALL(outputClient->methodClientImpl_, allocate()).WillOnce(Return(ByMove(std::move(samplePtr_1))));
    outputClient->operator()(11u);

    // Scenario:
    // server availability changes to true -> the buffered request is processed
    EXPECT_CALL(outputClient->methodClientImpl_, sendRequest(_, pipc::utils::NoLock{}))
        .WillOnce(Return(pipc::ReturnCode::kOk));
    outputClient->onServerAvailabilityChange(true);

    // not connected & new request arrives then server availability changes to true & sendRequest() fails
    EXPECT_CALL(outputClient->methodClientImpl_, isGrantDenied).WillOnce(Return(false));
    EXPECT_CALL(outputClient->methodClientImpl_, isConnected()).WillOnce(Return(false));
    EXPECT_CALL(outputClient->methodClientImpl_, allocate()).WillOnce(Return(ByMove(std::move(samplePtr_2))));
    outputClient->operator()(11u);
    EXPECT_CALL(outputClient->methodClientImpl_, sendRequest(_, pipc::utils::NoLock{}))
        .WillOnce(Return(pipc::ReturnCode::kNotConnected));
    outputClient->onServerAvailabilityChange(true);
}

/// @addtogroup MethodClientFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method call with input while server is not available**
///
/// **Test Steps**
///  1. Client sets server availability to true.
///  2. Client calls operator()().
///  3. Client sets server availability to false.
///
/// **Expected Result**
///  If server is not available send_request should not be called.
///
/// @endverbatim
TEST_F(MethodClientFireForget_UT, out_onServerAvailabilityChange_notAvailable)
{
    std::tuple<int> allocatedTuple;
    pipc::loan::SamplePtr<std::tuple<int>> samplePtr{&allocatedTuple};
    EXPECT_CALL(outputClient->methodClientImpl_, isGrantDenied).WillOnce(Return(false));
    EXPECT_CALL(outputClient->methodClientImpl_, allocate()).WillOnce(Return(ByMove(std::move(samplePtr))));
    EXPECT_CALL(outputClient->methodClientImpl_, sendRequest(_)).Times(0);
    // do nothing in case no buffered request
    outputClient->onServerAvailabilityChange(true);
    // if onServerAvailabilityChange to false then no send_request should be called even if there's a buffered request
    EXPECT_CALL(outputClient->methodClientImpl_, isConnected()).WillOnce(Return(false));
    outputClient->operator()(11u);
    outputClient->onServerAvailabilityChange(false);
}

/// @addtogroup MethodClientFireForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Method call with input after connection loss**
///
/// **Test Steps**
///
///  1. Set the server availability to true.
///  2. Simulate a disconnect by setting the server availability to false.
///  3. Perform a method call via the client.
///
/// **Expected Result**
///
///  1. If server is not available, send_request should not be called.
///  2. The internal buffer of the client does not store a sample.
///
/// @endverbatim
TEST_F(MethodClientFireForget_UT, discardCallAfterDisconnect)
{
    // Make the server available
    outputClient->onServerAvailabilityChange(true);

    // Disconnect
    outputClient->onServerAvailabilityChange(false);

    // Call the method
    std::tuple<int> allocatedTuple;
    pipc::loan::SamplePtr<std::tuple<int>> samplePtr{&allocatedTuple};
    EXPECT_CALL(outputClient->methodClientImpl_, isGrantDenied).WillOnce(Return(false));
    EXPECT_CALL(outputClient->methodClientImpl_, allocate()).WillOnce(Return(ByMove(std::move(samplePtr))));
    EXPECT_CALL(outputClient->methodClientImpl_, sendRequest(_)).Times(0);
    EXPECT_CALL(outputClient->methodClientImpl_, isConnected()).WillOnce(Return(false));
    outputClient->operator()(11u);

    EXPECT_EQ(outputClient->bufferedSamplePtr_.get(), nullptr);
}
} // namespace tests
} // namespace binding_pipc
} // namespace com
