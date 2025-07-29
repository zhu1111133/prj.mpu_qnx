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
/// @file      SkeletonWithAppErrors_CT.cpp
/// @brief     This component test case is to verify the behaviour of the skeleton class: forwarding the parameters to
/// someip.
//==============================================================================

// Mockins etc.
// First
#include "mockins/ara/core/abort.h"

// ... PIPC
#include "mockins/pipc/rpc/LoanServerBase.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// ... COM Mockins
#include "mockins/com/sd/Runtime.hpp"

// Unit(s) under Test
#define private public
#define protected public
#include "com/testing/ct/skeleton/testapperrors_skeleton.cpp"
#undef private
#undef protected

// Other includes
#include "gtest/gtest.h"

namespace com
{
namespace testing
{
namespace ct
{
namespace skeleton
{
using namespace ::testing;
using namespace com::testing::bt::app_error;
using namespace com::testing::bt::app_error2;

enum class PromiseType
{
    Promise_Value,
    Promise_AppError,
    Promise_Unmodelled,
};

class AppErrorSkeletonImpl : public skeleton::TestAppErrorsSkeleton
{
    using BaseClass = TestAppErrorsSkeleton;

public:
    using BaseClass::BaseClass;
    ara::core::Future<OutputSingleErrorDomainSomeip> SingleErrorDomainSomeip(const uint32_t) override
    {
        ara::core::Promise<OutputSingleErrorDomainSomeip> promise;
        if (behaviour == PromiseType::Promise_Value)
        {
            OutputSingleErrorDomainSomeip result{};
            promise.set_value(result);
        }
        else if (behaviour == PromiseType::Promise_AppError)
        {
            promise.SetError(AppErrc::kErrorBad);
        }
        else
        {
            promise.SetError(AppExtErrc::kErrorExtWorse);
        }
        return promise.get_future();
    }
    ara::core::Future<OutputMultiErrorDomainSomeip> MultiErrorDomainSomeip(const uint32_t) override
    {
        ara::core::Promise<OutputMultiErrorDomainSomeip> promise;
        if (behaviour == PromiseType::Promise_Value)
        {
            OutputMultiErrorDomainSomeip result{};
            promise.set_value(result);
        }
        else if (behaviour == PromiseType::Promise_AppError)
        {
            promise.SetError(AppExtErrc::kErrorExtWorse);
        }
        else
        {
            promise.SetError(AppExtErrc::kErrorExtBad);
        }
        return promise.get_future();
    }

    PromiseType behaviour{PromiseType::Promise_Value};
};

/// @brief Skeleton Custom Parameter Component Test
///
/// @page CT_SkeletonWithAppErrors
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SkeletonWithAppErrors_CT
///     :id: TS_CT_SkeletonWithAppErrors
///     :status: accepted
///     :tests: SWS_CM_EXT_10447_1, SC_COM_GEN_SERVICE_IF, PUB_COM_PROXY_SKELETON, SC_COM_ARA_COM
///     :tags: test_req_based, test_interface
///
///     **Test Scope**
///
///         This component test is focusing on the behaviour of skeleton which has methods with application errors.
///
///     **Test Design**
///
///         Testing methods with application errors.
///
///     .. doxygenpage:: CT_SkeletonWithAppErrors_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}
class SkeletonWithAppErrors_CT : public ::testing::Test
{
public:
    void SetUp() override
    {
        EXPECT_CALL(runtimeInstance, registerSkeleton).Times(AnyNumber());
        EXPECT_CALL(runtimeInstance, unregisterSkeleton).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillRepeatedly(Return("RenameMe"));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), registerProvider).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), unregisterProvider).Times(AnyNumber());
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), threadSync).Times(AnyNumber());

        requestSample = reinterpret_cast<binding::SerializedSample*>(requestBuffer);
        replySample   = reinterpret_cast<binding::SerializedSample*>(responseBuffer);
        requestSample->resize(4);

        ara::core::Mock_Abort_ptr = &coreAbort;
    }

    /** @brief The mocked(-in) MsgDispatcher. */
    pipc::transport::MsgDispatcher dispatcher;

    /** @brief The mocked(-in) ara::core::Abort(). */
    ara::core::mock::Mock_Abort coreAbort;

    com::sd::Runtime& runtimeInstance = com::sd::Runtime::GetInstance();

    uint8_t requestBuffer[128];
    uint8_t responseBuffer[128];
    binding::SerializedSample* requestSample;
    binding::SerializedSample* replySample;
};

/// @page CT_SkeletonWithAppErrors_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Single Domain Method which returns a value.**
///
/// **Test Steps**
///     #. Set the behaviour of the skeleton to return a value.
///     #. Set pipc expectations.
///     #. Call processNextRequest.
///
/// **Expected Result:**
///     #. pipc reply is called with isAppError = False.
/// @endverbatim
/// @}
TEST_F(SkeletonWithAppErrors_CT, SingleDomainReturnValue)
{
    AppErrorSkeletonImpl testSkeleton(ara::com::InstanceIdentifier("1"));

    auto singleDomainMethod
        = reinterpret_cast<com::binding_pipc::MethodServerSerialized<binding::MethodQueue<testSkeleton.Methods>,
                                                                     OutputSingleErrorDomainSomeip,
                                                                     const uint32_t>*>(
            testSkeleton.executerInstanceSingleErrorDomainSomeip.pImpl.get());

    EXPECT_CALL(singleDomainMethod->pipcServer_, getNextPendingRequest(_, _)).WillRepeatedly([&](auto, auto& dataPtrs) {
        dataPtrs.first  = reinterpret_cast<pipc::utils::Placeholder*>(requestSample);
        dataPtrs.second = reinterpret_cast<pipc::utils::Placeholder*>(replySample);
        return pipc::ReturnCode::kOk;
    });

    EXPECT_CALL(singleDomainMethod->pipcServer_, reply(_, true, false));

    singleDomainMethod->processNextRequest();
}

/// @page CT_SkeletonWithAppErrors_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Single Domain Method which returns an Application error.**
///
/// **Test Steps**
///     #. Set the behaviour of the skeleton to return an Application error.
///     #. Set pipc expectations.
///     #. Call processNextRequest.
///
/// **Expected Result:**
///     #. pipc reply is called with isAppError = True.
/// @endverbatim
/// @}
TEST_F(SkeletonWithAppErrors_CT, SingleDomainReturnAppError)
{
    AppErrorSkeletonImpl testSkeleton(ara::com::InstanceIdentifier("1"));
    testSkeleton.behaviour = PromiseType::Promise_AppError;

    auto singleDomainMethod
        = reinterpret_cast<com::binding_pipc::MethodServerSerialized<binding::MethodQueue<testSkeleton.Methods>,
                                                                     OutputSingleErrorDomainSomeip,
                                                                     const uint32_t>*>(
            testSkeleton.executerInstanceSingleErrorDomainSomeip.pImpl.get());

    EXPECT_CALL(singleDomainMethod->pipcServer_, getNextPendingRequest(_, _)).WillRepeatedly([&](auto, auto& dataPtrs) {
        dataPtrs.first  = reinterpret_cast<pipc::utils::Placeholder*>(requestSample);
        dataPtrs.second = reinterpret_cast<pipc::utils::Placeholder*>(replySample);
        return pipc::ReturnCode::kOk;
    });

    EXPECT_CALL(singleDomainMethod->pipcServer_, reply(_, true, true));

    singleDomainMethod->processNextRequest();
}

/// @page CT_SkeletonWithAppErrors_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Single Domain Method which returns an Unmodelled error.**
///
/// **Test Steps**
///     #. Set the behaviour of the skeleton to return an Unmodelled error.
///     #. Set pipc expectations.
///     #. Call processNextRequest.
///
/// **Expected Result:**
///     #. Application aborts.
/// @endverbatim
/// @}
TEST_F(SkeletonWithAppErrors_CT, SingleDomainReturnUnmodeled)
{
    AppErrorSkeletonImpl testSkeleton(ara::com::InstanceIdentifier("1"));
    testSkeleton.behaviour = PromiseType::Promise_Unmodelled;

    auto singleDomainMethod
        = reinterpret_cast<com::binding_pipc::MethodServerSerialized<binding::MethodQueue<testSkeleton.Methods>,
                                                                     OutputSingleErrorDomainSomeip,
                                                                     const uint32_t>*>(
            testSkeleton.executerInstanceSingleErrorDomainSomeip.pImpl.get());

    EXPECT_CALL(singleDomainMethod->pipcServer_, getNextPendingRequest(_, _)).WillRepeatedly([&](auto, auto& dataPtrs) {
        dataPtrs.first  = reinterpret_cast<pipc::utils::Placeholder*>(requestSample);
        dataPtrs.second = reinterpret_cast<pipc::utils::Placeholder*>(replySample);
        return pipc::ReturnCode::kOk;
    });

    EXPECT_CALL(coreAbort, Abort("Method result contains unmodelled ApApplicationError\n"));
    EXPECT_THROW(singleDomainMethod->processNextRequest(), std::runtime_error);
}

/// @page CT_SkeletonWithAppErrors_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Multi Domain Method which returns a value.**
///
/// **Test Steps**
///     #. Set the behaviour of the skeleton to return a value.
///     #. Set pipc expectations.
///     #. Call processNextRequest.
///
/// **Expected Result:**
///     #. pipc reply is called with isAppError = False.
/// @endverbatim
/// @}
TEST_F(SkeletonWithAppErrors_CT, MultiDomainReturnValue)
{
    AppErrorSkeletonImpl testSkeleton(ara::com::InstanceIdentifier("1"));

    auto multiDomainMethod
        = reinterpret_cast<com::binding_pipc::MethodServerSerialized<binding::MethodQueue<testSkeleton.Methods>,
                                                                     OutputMultiErrorDomainSomeip,
                                                                     const uint32_t>*>(
            testSkeleton.executerInstanceMultiErrorDomainSomeip.pImpl.get());

    EXPECT_CALL(multiDomainMethod->pipcServer_, getNextPendingRequest(_, _)).WillRepeatedly([&](auto, auto& dataPtrs) {
        dataPtrs.first  = reinterpret_cast<pipc::utils::Placeholder*>(requestSample);
        dataPtrs.second = reinterpret_cast<pipc::utils::Placeholder*>(replySample);
        return pipc::ReturnCode::kOk;
    });

    EXPECT_CALL(multiDomainMethod->pipcServer_, reply(_, true, false));

    multiDomainMethod->processNextRequest();
}

/// @page CT_SkeletonWithAppErrors_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Multi Domain Method which returns an Application error.**
///
/// **Test Steps**
///     #. Set the behaviour of the skeleton to return an Application error.
///     #. Set pipc expectations.
///     #. Call processNextRequest.
///
/// **Expected Result:**
///     #. pipc reply is called with isAppError = True.
/// @endverbatim
/// @}
TEST_F(SkeletonWithAppErrors_CT, MultiDomainReturnAppError)
{
    AppErrorSkeletonImpl testSkeleton(ara::com::InstanceIdentifier("1"));
    testSkeleton.behaviour = PromiseType::Promise_AppError;

    auto multiDomainMethod
        = reinterpret_cast<com::binding_pipc::MethodServerSerialized<binding::MethodQueue<testSkeleton.Methods>,
                                                                     OutputMultiErrorDomainSomeip,
                                                                     const uint32_t>*>(
            testSkeleton.executerInstanceMultiErrorDomainSomeip.pImpl.get());

    EXPECT_CALL(multiDomainMethod->pipcServer_, getNextPendingRequest(_, _)).WillRepeatedly([&](auto, auto& dataPtrs) {
        dataPtrs.first  = reinterpret_cast<pipc::utils::Placeholder*>(requestSample);
        dataPtrs.second = reinterpret_cast<pipc::utils::Placeholder*>(replySample);
        return pipc::ReturnCode::kOk;
    });

    EXPECT_CALL(multiDomainMethod->pipcServer_, reply(_, true, true));

    multiDomainMethod->processNextRequest();
}

/// @page CT_SkeletonWithAppErrors_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Multi Domain Method which returns an Unmodeled error.**
///
/// **Test Steps**
///     #. Set the behaviour of the skeleton to return an Unmodeled error.
///     #. Set pipc expectations.
///     #. Call processNextRequest.
///
/// **Expected Result:**
///     #. Application aborts.
/// @endverbatim
/// @}
TEST_F(SkeletonWithAppErrors_CT, MultiDomainReturnUnmodeled)
{
    AppErrorSkeletonImpl testSkeleton(ara::com::InstanceIdentifier("1"));
    testSkeleton.behaviour = PromiseType::Promise_Unmodelled;

    auto multiDomainMethod
        = reinterpret_cast<com::binding_pipc::MethodServerSerialized<binding::MethodQueue<testSkeleton.Methods>,
                                                                     OutputMultiErrorDomainSomeip,
                                                                     const uint32_t>*>(
            testSkeleton.executerInstanceMultiErrorDomainSomeip.pImpl.get());

    EXPECT_CALL(multiDomainMethod->pipcServer_, getNextPendingRequest(_, _)).WillRepeatedly([&](auto, auto& dataPtrs) {
        dataPtrs.first  = reinterpret_cast<pipc::utils::Placeholder*>(requestSample);
        dataPtrs.second = reinterpret_cast<pipc::utils::Placeholder*>(replySample);
        return pipc::ReturnCode::kOk;
    });

    EXPECT_CALL(coreAbort, Abort("Method result contains unmodelled ApApplicationError\n"));
    EXPECT_THROW(multiDomainMethod->processNextRequest(), std::runtime_error);
}

} // namespace skeleton
} // namespace ct
} // namespace testing
} // namespace com
