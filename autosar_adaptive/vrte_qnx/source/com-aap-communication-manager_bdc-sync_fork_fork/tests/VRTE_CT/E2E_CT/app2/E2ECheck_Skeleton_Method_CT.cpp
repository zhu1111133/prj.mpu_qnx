//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
//
/// @file      E2ECheck_Skeleton_Method_CT.cpp
/// @brief     This component test case is to verify the behaviour of E2E on Skeleton with methods.
//==============================================================================

// Mockins etc.
// ... PIPC
#include "mockins/pipc/rpc/LoanServerBase.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// ... COM Mockins
#include "mockins/com/e2e/E2EFactory.hpp"
#include "mockins/com/sd/Runtime.hpp"
#include "mocks/com/e2e/Mock_IE2EChecker.hpp"

// ... COM Stubs
#include "mocks/com/e2e/Mock_IE2EProtector.hpp"
#include "stubs/ara/runtime.h"
#include "stubs/com/binding/CallerClassSerialized.hpp"

#include <memory>

// Unit(s) under Test
#define private public
#define protected public
#include "ClientFlatConfig.cpp"
#include "com/testing/ct/e2e/testinterface_skeleton.cpp"
#undef private
#undef protected

// Other includes
#include "binding_pipc/MethodServerSerialized.hpp"
#include "config/someip/Service.hpp"
#include "e2e/E2EProfiles.hpp"

#include "gtest/gtest.h"

namespace com
{
namespace testing
{
namespace ct
{
namespace e2e
{
using namespace com::testing::ct::e2e;
using namespace com::testing::ct::e2e::skeleton;
using namespace ::testing;
using namespace std::chrono;

/// @brief E2E Skeleton Method Component Test
///
/// @page CT_E2ECheckSkeletonMethod
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: E2ECheckSkeletonMethod_CT
///     :id: TS_CT_E2ECheckSkeletonMethod
///     :status: accepted
///     :tests: SWS_CM_EXT_10466_1, SWS_CM_EXT_10468_1, SC_COM_E2E
///     :tags: test_req_based
///
///     **Test Scope**
///
///         We verify that the receipt of messages for methods occurs within the same thread, alongside conducting an
///         E2E check.
///
///     **Test Design**
///
///         Testing context of E2E checking for skeleton's method with different modes
///
///     .. doxygenpage:: CT_E2ECheckSkeletonMethod_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

class TestInterfaceSkeletonImpl : public TestInterfaceSkeleton
{
public:
    using TestInterfaceSkeleton::TestInterfaceSkeleton;

    ara::core::Future<OutputTestMethod> TestMethod(const uint8_t) override
    {
        ara::core::Promise<OutputTestMethod> promise;
        return promise.get_future();
    }
};

/** @brief Stubbed function for error checks to avoid ara::core::Abort. */
void stubFunction(const ara::core::ErrorCode&)
{
    return;
}

class E2ECheckSkeletonMethod_CT : public ::testing::Test
{
public:
    void SetUp() override
    {
        EXPECT_CALL(runtimeInstance, registerSkeleton).Times(AnyNumber());
        EXPECT_CALL(runtimeInstance, unregisterSkeleton).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillRepeatedly(Return("e2e_process2"));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), registerProvider).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), unregisterProvider).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), setConnectionThreadPoolSize).Times(AnyNumber());

        com::e2e::mock::MockE2EFactory = &e2eFactory;
    }

    // Receive a dummy request for a configured skeleton method.
    void receiveRequest(binding_pipc::MethodServerBase<OutputTestMethod>* methodServer)
    {
        auto& pipcServer = methodServer->pipcServer_;
        EXPECT_CALL(pipcServer, getNextPendingRequest(_, _)).WillOnce([](auto, auto& dataPtrs) {
            dataPtrs.first = new pipc::utils::Placeholder();
            return pipc::ReturnCode::kOk;
        });
        EXPECT_CALL(pipcServer, reply(_, _, _)).Times(1);
        pipcServer.requestReceivedCbk();
    }

    /** @brief The mocked(-in) MsgDispatcher. */
    pipc::transport::MsgDispatcher dispatcher;

    /** @brief A mocked(-in) E2EFactory. */
    com::e2e::mock::Mock_E2EFactory e2eFactory;

    com::sd::Runtime& runtimeInstance = com::sd::Runtime::GetInstance();
};

// clang-format off
/// @page CT_E2ECheckSkeletonMethod_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==============================================================================
/// Case      Test Case                                                                                           Expected result
/// ========= ================================================================================================== ==============================================================================
///     1     Check that E2E check is called on same thread id from thread pool for kEventSingleThread.             E2Echeck method is called and thread id matches.
/// ========= ================================================================================================== ==============================================================================
///
/// **Test Steps**
///     1. Mock e2e checker
///     2. Create a skeleton with kEventSingleThread mode which has an E2E method configured
///     3. Receive a dummy request from method's pipc server
///     4. Check that profile04m check is called on thread pool's thread id
///
/// @endverbatim
/// @}
// clang-format on

namespace single
{
TEST_F(E2ECheckSkeletonMethod_CT, E2ECheckContextkEventSingleThread)
{
    // getE2EChecker and getE2EProtector are called on skeleton initialization
    auto* checker = new com::e2e::testing::Mock_IE2EChecker();
    std::unique_ptr<com::e2e::IE2EChecker> checkerPtr(checker);

    EXPECT_CALL(e2eFactory,
                getMethodE2EProtector_(Matcher<const config::someip::ProvidedServiceInstance&>(_),
                                       Matcher<const com::config::someip::Method&>(_)))
        .WillOnce(Return(ByMove(std::unique_ptr<com::e2e::IE2EProtector>(new com::e2e::testing::Mock_IE2EProtector()))));

    EXPECT_CALL(e2eFactory,
                getMethodE2EChecker_(Matcher<const config::someip::ProvidedServiceInstance&>(_),
                                     Matcher<const com::config::someip::Method&>(_)))
        .WillOnce(Return(ByMove(std::move(checkerPtr))));

    TestInterfaceSkeletonImpl testSkeleton(ara::com::InstanceIdentifier("SOMEIP:20"),
                                           ara::com::MethodCallProcessingMode::kEventSingleThread);

    // Pointer to real TestE2EMethod MethodServerSerialized class
    binding_pipc::MethodServerSerialized<binding::MethodQueue<testSkeleton.Methods>, OutputTestMethod, uint32_t>*
        methodServerSerialized
        = reinterpret_cast<
            binding_pipc::MethodServerSerialized<binding::MethodQueue<testSkeleton.Methods>, OutputTestMethod, uint32_t>*>(
            testSkeleton.executerInstanceTestMethod.pImpl.get());
    methodServerSerialized->abortIfInvalidErrorCode_ = stubFunction;

    EXPECT_CALL(methodServerSerialized->pipcServer_, startOffer);
    EXPECT_CALL(runtimeInstance, offerService(_));

    testSkeleton.OfferService();

    // Get method's threadPool and the single thread id
    auto& threads = methodServerSerialized->methodQueue_.threadPool_.m_threads;
    ASSERT_EQ(threads.size(), 1);
    std::thread::id threadId = threads[0].get_id();

    // Check is called on different thread, so use a semaphore for synchronization
    pipc::utils::Semaphore sem{0, false};

    EXPECT_CALL(*checker, check(_, _, _, _, _, _, _)).WillOnce([&](auto, auto, auto, auto, auto, auto, auto) {
        EXPECT_EQ(threadId, std::this_thread::get_id());
        sem.post();
        // return kError not to run into the writeOutput method
        return com::e2e::InternalResult{com::e2e::InternalProfileCheckStatus::kError, {}};
    });

    receiveRequest(methodServerSerialized);
    EXPECT_TRUE(sem.waitFor(1s));
}
} // namespace single

// clang-format off
/// @page CT_E2ECheckSkeletonMethod_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ========================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ========================================================================================
///     1     Check that E2E check is called on same thread id as ProcessNextMethodCall for kPoll.                  E2E check method is called and thread id matches.
/// ========= ================================================================================================== ========================================================================================
///
/// **Test Steps**
///     1. Mock e2e checker
///     2. Create a skeleton with kPoll mode which has an E2E method configured
///     3. Receive a dummy request from method's pipc server
///     4. Call ProcessNextMethodCall and check that profile04m check is called on same thread id
///
/// @endverbatim
/// @}
// clang-format on

namespace poll
{
TEST_F(E2ECheckSkeletonMethod_CT, E2ECheckContextkPoll)
{
    // getE2EChecker and getE2EProtector are called on skeleton initialization
    auto* checker = new com::e2e::testing::Mock_IE2EChecker();
    std::unique_ptr<com::e2e::IE2EChecker> checkerPtr(checker);

    EXPECT_CALL(e2eFactory,
                getMethodE2EProtector_(Matcher<const config::someip::ProvidedServiceInstance&>(_),
                                       Matcher<const com::config::someip::Method&>(_)))
        .Times(1)
        .WillOnce(Return(ByMove(std::unique_ptr<com::e2e::IE2EProtector>(new com::e2e::testing::Mock_IE2EProtector()))));

    EXPECT_CALL(e2eFactory,
                getMethodE2EChecker_(Matcher<const config::someip::ProvidedServiceInstance&>(_),
                                     Matcher<const com::config::someip::Method&>(_)))
        .Times(1)
        .WillOnce(Return(ByMove(std::move(checkerPtr))));

    TestInterfaceSkeletonImpl testSkeleton(ara::com::InstanceIdentifier("SOMEIP:20"),
                                           ara::com::MethodCallProcessingMode::kPoll);

    // Pointer to real TestE2EMethod MethodServerSerialized class
    binding_pipc::MethodServerSerialized<binding::MethodQueue<testSkeleton.Methods>, OutputTestMethod, uint32_t>*
        methodServerSerialized
        = reinterpret_cast<
            binding_pipc::MethodServerSerialized<binding::MethodQueue<testSkeleton.Methods>, OutputTestMethod, uint32_t>*>(
            testSkeleton.executerInstanceTestMethod.pImpl.get());
    methodServerSerialized->abortIfInvalidErrorCode_ = stubFunction;

    receiveRequest(methodServerSerialized);

    std::thread::id threadId = std::this_thread::get_id();

    EXPECT_CALL(*checker, check(_, _, _, _, _, _, _)).WillOnce([&](auto, auto, auto, auto, auto, auto, auto) {
        EXPECT_EQ(threadId, std::this_thread::get_id());
        // return kError not to run into the writeOutput method
        return com::e2e::InternalResult{com::e2e::InternalProfileCheckStatus::kError, {}};
    });

    testSkeleton.ProcessNextMethodCall();
}
} // namespace poll
} // namespace e2e
} // namespace ct
} // namespace testing
} // namespace com
