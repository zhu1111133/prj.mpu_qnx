/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

// Mockins etc.
// ... PIPC
#include "mockins/pipc/rpc/LoanServerBase.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// ... COM Mockins
#include "mockins/com/e2e/E2EFactory.hpp"
#include "mocks/com/e2e/Mock_IE2EChecker.hpp"
#include "mockins/com/sd/Runtime.hpp"

// ... COM Stubs
#include "stubs/ara/runtime.h"
#include "stubs/com/binding/CallerClassSerialized.hpp"

// Unit(s) under Test
#define private public
#define protected public
#include "com/testing/ct/e2e/testinterface_skeleton.cpp"
#undef private
#undef protected

// Other includes
#include "gtest/gtest.h"
#include "pipc/utils/Semaphore.hpp"

namespace com
{
namespace testing
{
namespace ct
{
namespace e2e
{

using namespace com::testing::ct::e2e::skeleton;
using namespace ::testing;
using namespace std::chrono;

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

///
/// @defgroup CT_E2ECheckSkeletonMethod_tests E2ECheck Templates tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: E2ECheckSkeletonMethod_CT
///     :id: TS_CT_E2ECheckSkeletonMethod
///     :status: verified
///     :tests: SWS_CM_10466, SWS_CM_10468
///
///         **Test Design**
///            Testing context of E2E checking for skeleton's method with different modes
///
///         .. doxygengroup:: CT_E2ECheckSkeletonMethod_Test_Cases
///             :project: VRTE
/// @endverbatim
class E2ECheckSkeletonMethod_CT : public ::testing::Test
{
public:

    void SetUp() override
    {
        EXPECT_CALL(runtimeInstance, registerSkeleton).Times(AnyNumber());
        EXPECT_CALL(runtimeInstance, unregisterSkeleton).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillRepeatedly(Return("E2E_Process2"));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), registerProvider).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), unregisterProvider).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync).Times(AnyNumber());

        com::e2e::mock::MockE2EFactory = &e2eFactory;
    }

    // Receive a dummy request for a configured skeleton method.
    void receiveRequest(binding_pipc::MethodServerBase<OutputTestMethod> *methodServer)
    {
        auto &pipcServer = methodServer->pipcServer_;
        EXPECT_CALL(pipcServer, getNextPendingRequest(_,_)).WillOnce([](auto, auto &dataPtrs) {
            dataPtrs.first = new pipc::utils::Placeholder();
            return pipc::ReturnCode::kOk;
        });
        EXPECT_CALL(pipcServer, reply(_,_)).Times(1);
        pipcServer.requestReceivedCbk();
    }

    /** @brief The mocked(-in) MsgDispatcher. */
    pipc::transport::MsgDispatcher dispatcher;

    /** @brief A mocked(-in) E2EFactory. */
    com::e2e::mock::Mock_E2EFactory e2eFactory;

    com::sd::Runtime& runtimeInstance = com::sd::Runtime::GetInstance();
};

/// @addtogroup CT_E2ECheckSkeletonMethod_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that E2E check is called on same thread id from thread pool for kEventSingleThread.**
///
/// **Test Steps**
///     1. Mock e2e checker
///     2. Create a skeleton with kEventSingleThread mode which has an E2E method configured
///     3. Receive a dummy request from method's pipc server
///     4. Check that profile04m check is called on thread pool's thread id
///
/// **Expected Result:**
///     1. E2E check method is called and thread id matches
///
/// @endverbatim
//@ID{[SWS_CM_10466]}
TEST_F(E2ECheckSkeletonMethod_CT, E2ECheckContextkEventSingleThread)
{
    // getE2EChecker and getE2EProtector are called on skeleton initialization
    auto *checker = new com::e2e::testing::Mock_IE2EChecker();
    EXPECT_CALL(e2eFactory, getE2EChecker).WillOnce(Return(checker));
    EXPECT_CALL(e2eFactory, getE2EProtector);

    TestInterfaceSkeletonImpl testSkeleton(ara::com::InstanceIdentifier("20"), ara::com::MethodCallProcessingMode::kEventSingleThread);

    // Pointer to real TestE2EMethod MethodServerSerialized class
    binding_pipc::MethodServerSerialized<OutputTestMethod, uint32_t> *methodServerSerialized = 
        reinterpret_cast<binding_pipc::MethodServerSerialized<OutputTestMethod, uint32_t>*>(testSkeleton.executerInstanceTestMethod.pImpl.get());

    // Get method's threadPool and the single thread id
    auto &threads = methodServerSerialized->methodQueue_.threadPool_.m_threads;
    ASSERT_EQ(threads.size(), 1);
    std::thread::id threadId = threads[0].get_id();

    // Check is called on different thread, so use a semaphore for synchronization
    pipc::utils::Semaphore sem{0, false};

    EXPECT_CALL(*checker, check(_,_,_,_,_,_,_)).WillOnce(
        [&](auto, auto, auto, auto, auto, auto, auto) {
            EXPECT_EQ(threadId, std::this_thread::get_id());
            sem.post();
            return com::e2e::InternalResult{com::e2e::InternalProfileCheckStatus::kOk, {}};
        }
    );
    EXPECT_CALL(*checker, getE2EHeaderLength);

    receiveRequest(methodServerSerialized);
    EXPECT_TRUE(sem.waitFor(1s));
}

/// @addtogroup CT_E2ECheckSkeletonMethod_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that E2E check is called on same thread id as ProcessNextMethodCall for kPoll.**
///
/// **Test Steps**
///     1. Mock e2e checker
///     2. Create a skeleton with kPoll mode which has an E2E method configured
///     3. Receive a dummy request from method's pipc server
///     4. Call ProcessNextMethodCall and check that profile04m check is called on same thread id
///
/// **Expected Result:**
///     1. E2E check method is called and thread id matches
///
/// @endverbatim
//@ID{[SWS_CM_10468]}
TEST_F(E2ECheckSkeletonMethod_CT, E2ECheckContextkPoll)
{
    // getE2EChecker and getE2EProtector are called on skeleton initialization
    auto *checker = new com::e2e::testing::Mock_IE2EChecker();
    EXPECT_CALL(e2eFactory, getE2EChecker).WillOnce(Return(checker));
    EXPECT_CALL(e2eFactory, getE2EProtector);

    TestInterfaceSkeletonImpl testSkeleton(ara::com::InstanceIdentifier("20"), ara::com::MethodCallProcessingMode::kPoll);

    // Pointer to real TestE2EMethod MethodServerSerialized class
    binding_pipc::MethodServerSerialized<OutputTestMethod, uint32_t> *methodServerSerialized = 
        reinterpret_cast<binding_pipc::MethodServerSerialized<OutputTestMethod, uint32_t>*>(testSkeleton.executerInstanceTestMethod.pImpl.get());

    receiveRequest(methodServerSerialized);

    std::thread::id threadId = std::this_thread::get_id();

    EXPECT_CALL(*checker, check(_,_,_,_,_,_,_)).WillOnce(
        [&](auto, auto, auto, auto, auto, auto, auto) {
            EXPECT_EQ(threadId, std::this_thread::get_id());
            return com::e2e::InternalResult{com::e2e::InternalProfileCheckStatus::kOk, {}};
        }
    );
    EXPECT_CALL(*checker, getE2EHeaderLength);

    testSkeleton.ProcessNextMethodCall();
}

} // namespace skeleton
} // namespace ct
} // namespace testing
} // namespace com
