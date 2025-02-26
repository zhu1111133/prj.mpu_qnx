//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2021-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <array>
#include <condition_variable>
#include <cstring>
#include <mutex>
#include <thread>
#include <utility>

#include "MockFunctionGroup.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "ara/core/error_code.h"
#include "ara/phm/phm_error_domain.h"
#include "ara/phm/recoverynotification/RecoveryActionImpl.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "helper/string_conversion.hpp"
#include "libcpp/MockNewDeleteOperators.hpp"

using ::testing::_;
using ::testing::Eq;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

using namespace ara::phm;
using namespace xaap::vrte::saf;
using namespace bosch::vrte::saf;

namespace ara
{
namespace phm
{
/// @todo Get rid of this and use MockRecoveryAction.hpp
/// @brief The following are the stub implementation for RecoveryAction methods
/// @note The reason why Mock of RecoveryAction class is not used here is that the mock of RecoveryAction
/// class contains stub definition of the RecoveryActionImpl class which would then conflict with the real
/// RecoveryActionImpl class method definitions in this UT.
RecoveryAction::RecoveryAction(const ara::core::InstanceSpecifier& instance) noexcept(false)
{
    static_cast<void>(instance);
}

RecoveryAction::RecoveryAction(const ara::core::InstanceSpecifier& instance,
                               std::size_t memory_resource_size) noexcept(false)
{
    static_cast<void>(instance);
    static_cast<void>(memory_resource_size);
}

RecoveryAction::RecoveryAction(RecoveryAction&& ra) noexcept
{
    static_cast<void>(ra);
}

RecoveryAction& RecoveryAction::operator=(RecoveryAction&& ra) noexcept
{
    static_cast<void>(ra);
    return *this;
}

RecoveryAction::~RecoveryAction() noexcept
{
}

ara::core::Result<void> RecoveryAction::Offer() noexcept(true)
{
    ara::core::Result<void> offerResult;
    return offerResult;
}

void RecoveryAction::StopOffer() noexcept(true)
{
}

ara::core::Result<GlobalSupervisionStatus> RecoveryAction::GetGlobalSupervisionStatus(void) const noexcept(true)
{
    return ara::core::Result<GlobalSupervisionStatus>::FromError(ara::phm::PhmErrc::kServiceNotAvailable);
}

}  // namespace phm
}  // namespace ara

namespace tests
{
namespace unittests
{

// clang-format off
/// @brief Unit Test of RecoveryActionImpl class
///
/// @page RecoveryActionImplUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: RecoveryActionImpl_UT
///     :id: TS_UT_RECOVERYNOTIFICATION-RECOVERYACTIONIMPL
///     :status: accepted
///     :tests: SC_ARA_PHM_RECOVERY-NOTIFICATION
///     :tags:
///        test_req_based,
///        test_boundary,
///        test_equi_class,
///        test_fault_inj,
///        test_interface,
///        test_SWS_SAF_PHM_RECOVERY_ACTION_00036
///
///     **Test Scope**
///
///         This unit test case is to verify interfacing of the generated ara::com RecoveryActionSkeleton class with
///         PHM Recovery notification, using RecoveryActionImpl class
///
///     **Test Design**
///
///         Google test with mocked interfaces for RecoveryAction and RecoveryActionSkeleton classes.
///
///     **Test Method Rationale**
///
///         The following table shows equivalence classes of the public interface of RecoveryActionImpl and links to the test cases where 
///         those classes and their boundary values have been tested:
///
///         +------------------------------------------------------------------------------+----------------+--------------------------------------------------------+--------------------------------------------------------------------------------------+
///         | API                                                                          | Test Method    | Details                                                |  Test                                                                                |
///         +==============================================================================+================+========================================================+======================================================================================+
///         | :cpp:func:`ara::phm::RecoveryActionImpl::RecoveryActionImpl()`               | Interface,     | | - Successful construction                            | | - `VerifyRecoveryActionImplConstruction`_                                          |
///         |                                                                              | Equivalence,   | | - Failed construction due to exception               | | - `VerifyRecoveryActionImplConstruction_rethrowsExceptions`_                       |
///         |                                                                              | Failure Inj.   |                                                        | |                                                                                    |
///         +------------------------------------------------------------------------------+----------------+--------------------------------------------------------+--------------------------------------------------------------------------------------+
///         | :cpp:func:`ara::phm::RecoveryActionImpl::~RecoveryActionImpl()`              | Interface      | | (Default destructor)                                 | | Destructor exercised in every test                                                 |
///         +------------------------------------------------------------------------------+----------------+--------------------------------------------------------+--------------------------------------------------------------------------------------+
///         | :cpp:func:`ara::phm::RecoveryActionImpl::RecoveryHandlerWrapper`             | Interface,     | | - Successful invocation of RecoveryHandlerAsync      | | - `VerifyAsyncRecoveryHandler_WithPairValues`_                                     |
///         |                                                                              | Equivalence,   | |   - ACK returned (true)                              | |                                                                                    |
///         |                                                                              | Failure Inj.,  | |   - NACK returned (false)                            | |                                                                                    |
///         |                                                                              | Boundary       | |   - Promise Error                                    | |                                                                                    |
///         |                                                                              |                | |                                                      | |                                                                                    |
///         |                                                                              |                | | - Error during invocation of RecoveryHandlerAsync    | |                                                                                    |
///         |                                                                              |                | |   - Error creating FG                                | | - `VerifyRecoveryHandlerWrapper_FGCreationFails`_                                  |
///         |                                                                              |                | |                                                      | |                                                                                    |
///         |                                                                              |                | | - Equivalence Classes SupervisionErrorInfo:          | |                                                                                    |
///         |                                                                              |                | |   - failedfunctionGroupMetaModelIdentifier           | |                                                                                    |
///         |                                                                              |                | |     - Valid: [0 <= string length <= 1024]            | | - `BoundaryTest_ConversionOfCharArrayToString`_ note: FunctionGroup::Create()      |
///         |                                                                              |                | |                                                      | |   limits the characters to  MAXSIZE_FUNC_GROUP_OR_STATE_NAME.                      |
///         |                                                                              |                | |     - Invalid: [string length > 1024]                | | - Impossible: DSL check prevents  configuration of FG path > 1024 chars,           |
///         |                                                                              |                | |                                                      | |   see :need:`CONSTR_SAF_RECOVERY_NOTIFICATION_LIMITED_FG_LENGTH_00029`             |
///         |                                                                              |                | |   - failedSupervisionType                            | |                                                                                    |
///         |                                                                              |                | |     - Valid: [0, 1, 2]                               | | - `VerifyRecoveryHandlerWrapper_FGCreationSucceeds`_                               |
///         |                                                                              |                | |     - Invalid: [3..UINT32_MAX]                       | | - No benefit in testing those, the value is only provided as parameter to          |
///         |                                                                              |                | |       (see :cpp:enum:`ara::phm::TypeOfSupervision`)  | |   RecoveryHandler() which is mocked                                                |
///         |                                                                              |                | |   - failedProcessExecutionError                      | |                                                                                    |
///         |                                                                              |                | |     -  Valid: [0..UINT32_MAX]                        | | - `VerifyRecoveryHandlerWrapper_FGCreationSucceeds`_                               |
///         |                                                                              |                | |                                                      | |                                                                                    |
///         +------------------------------------------------------------------------------+----------------+--------------------------------------------------------+--------------------------------------------------------------------------------------+
///         | :cpp:func:`ara::phm::RecoveryActionImpl::offerRecoveryHandlerService()`      | Interface,     | | - Offer successful                                   | | - `VerifyOfferRecoveryHandlerService`_                                             |
///         |                                                                              | Equivalence,   | | - Offer failed                                       | | - `VerifyOfferRecoveryHandlerService`_                                             |
///         |                                                                              | Failure Inj.   | |                                                      | |                                                                                    |
///         +------------------------------------------------------------------------------+----------------+--------------------------------------------------------+--------------------------------------------------------------------------------------+
///         | :cpp:func:`ara::phm::RecoveryActionImpl::stopOfferRecoveryHandlerService()`  | Interface      | | /                                                    | | `VerifyStopOfferRecoveryHandlerService`_                                           |
///         +------------------------------------------------------------------------------+----------------+--------------------------------------------------------+--------------------------------------------------------------------------------------+
///         | :cpp:func:`ara::phm::RecoveryActionImpl::updateRecoveryActionInstance()`     | Interface      | | /                                                    | | `VerifyUpdateRecoveryActionInstance`_                                              |
///         +------------------------------------------------------------------------------+----------------+--------------------------------------------------------+--------------------------------------------------------------------------------------+
///
///     **Test cases**
///
///     .. doxygenpage:: RecoveryActionImplUnitTestCases
///        :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

/// @brief Test wrapper class for ara::phm::RecoveryAction, to provide a dummy implementation of the
/// RecoveryHandler method
class RecoveryActionTestWrapper : public RecoveryAction
{
public:
    explicit RecoveryActionTestWrapper(const ara::core::InstanceSpecifier& instance) :
        ara::phm::RecoveryAction(instance)
    {
    }

    RecoveryActionTestWrapper(const ara::core::InstanceSpecifier& instance, std::size_t memory_resource_size) :
        ara::phm::RecoveryAction(instance, memory_resource_size)
    {
    }

    RecoveryActionTestWrapper(const RecoveryActionTestWrapper&) = delete;
    RecoveryActionTestWrapper(RecoveryActionTestWrapper&&) noexcept = default;
    RecoveryActionTestWrapper& operator=(const RecoveryActionTestWrapper&) & = delete;
    RecoveryActionTestWrapper& operator=(RecoveryActionTestWrapper&&) & noexcept = default;

    void RecoveryHandler(const ara::exec::ExecutionErrorEvent& executionError,
                         ara::phm::TypeOfSupervision supervision) override;
    PmrFuture<bool> RecoveryHandlerAsync(const ara::exec::ExecutionErrorEvent& executionError,
                                         ara::phm::TypeOfSupervision supervision) override;
};

/// @brief GMock of Test wrapper class for ara::phm::RecoveryAction, such that EXPECT_CALL(...) can be performed
/// on the ara::phm::RecoveryAction::RecoveryHandler method
class MockRecoveryActionTestWrapper : public RecoveryActionTestWrapper
{
public:
    using RecoveryActionTestWrapper::RecoveryActionTestWrapper;

    MockRecoveryActionTestWrapper(const MockRecoveryActionTestWrapper&) = delete;
    MockRecoveryActionTestWrapper(MockRecoveryActionTestWrapper&&) noexcept = default;
    MockRecoveryActionTestWrapper& operator=(const MockRecoveryActionTestWrapper&) & = delete;
    MockRecoveryActionTestWrapper& operator=(MockRecoveryActionTestWrapper&&) & noexcept = default;

    MOCK_METHOD(void, RecoveryHandler, (const ara::exec::ExecutionErrorEvent&, TypeOfSupervision), (override));
    MOCK_METHOD(PmrFuture<bool>, RecoveryHandlerAsync, (const ara::exec::ExecutionErrorEvent&, TypeOfSupervision),
                (override));
};

class SynchronousRecoveryActionTestWrapper : public RecoveryAction
{
public:
    using RecoveryAction::RecoveryAction;
    MOCK_METHOD(void, RecoveryHandler, (const ara::exec::ExecutionErrorEvent&, TypeOfSupervision), (override));
};

ara::core::StringView s_mockServiceInstanceSpecifierPath(
    "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
    "StmAdaptiveApp/PPortActionRedAlert");

// TODO: Replace with InstanceSpecifier inside Fixture and get rid of static object
ara::core::InstanceSpecifier s_mockServiceInstanceSpecifier{
    ara::core::InstanceSpecifier::Create(s_mockServiceInstanceSpecifierPath).Value()};

MockRecoveryActionTestWrapper* s_mockRecoveryAction_p{
    new MockRecoveryActionTestWrapper(s_mockServiceInstanceSpecifier)};

void RecoveryActionTestWrapper::RecoveryHandler(const ara::exec::ExecutionErrorEvent& executionError,
                                                ara::phm::TypeOfSupervision supervision)
{
    s_mockRecoveryAction_p->RecoveryHandler(executionError, supervision);
}

PmrFuture<bool> RecoveryActionTestWrapper::RecoveryHandlerAsync(const ara::exec::ExecutionErrorEvent& executionError,
                                                                ara::phm::TypeOfSupervision supervision)
{
    return s_mockRecoveryAction_p->RecoveryHandlerAsync(executionError, supervision);
}

std::mutex s_mutex;

struct TestAsync
{
    ~TestAsync()
    {
        joinExistingThread();
    }

    TestAsync() :
        resourcePtr(std::make_unique<ara::core::pmr::safe_memory_resource>(4096)), allocator(resourcePtr.get())
    {
    }

    std::unique_ptr<ara::core::pmr::safe_memory_resource> resourcePtr;
    ara::core::pmr::polymorphic_allocator<bool> allocator;

    void TestSyncFunction(const ara::exec::ExecutionErrorEvent& executionError,
                          ara::phm::TypeOfSupervision supervision);

    PmrFuture<bool> TestAsyncFunction(const ara::exec::ExecutionErrorEvent&, TypeOfSupervision)
    {
        joinExistingThread();  // if method has been called before on this object, make sure that thread of old call is
                               // finished
        PmrPromise<bool> mypromise{std::allocator_arg, allocator};
        PmrFuture<bool> myfuture = mypromise.get_future();
        backgroundThread_ = std::make_unique<std::thread>(
            [promise = std::move(mypromise), future_result = this->futureResult_, waitForTest = this->waitForTest_,
             setError = this->setError_]() mutable
            {
                if (waitForTest)
                {
                    std::unique_lock<std::mutex> lck(s_mutex);
                }
                if (setError)
                {
                    promise.SetError(ara::core::ErrorCode(ara::core::future_errc::no_state));
                }
                else
                {
                    promise.set_value(future_result);
                }
            });
        if (!waitForTest_)  // if delay == 0, simulate synchronous impl
        {
            joinExistingThread();
        }
        return myfuture;
    }

    void joinExistingThread()
    {
        if (backgroundThread_ && backgroundThread_->joinable())
        {
            backgroundThread_->join();
        }
    }

    std::unique_ptr<std::thread> backgroundThread_;
    bool futureResult_{true};
    bool waitForTest_{false};
    bool setError_{false};
};

class RecoveryActionImpl_UT : public ::testing::Test
{
protected:
    RecoveryActionImpl_UT()
    {
        // Do nothing
    }
    void SetUp() override
    {
        // Do nothing
    }
    void TearDown() override
    {
        Mock::VerifyAndClearExpectations(s_mockRecoveryAction_p);
        Mock::VerifyAndClearExpectations(recovery::supervision::skeleton::s_mockRecoveryActionSkeleton_p);
    }
    ~RecoveryActionImpl_UT()
    {
        // Do nothing
    }
    ara::core::pmr::polymorphic_allocator<bool> allocatorTest;
    test::LogCheck logCheck;
};

/// @brief enum for describing each state of the source future used in VerifyAsyncRecoveryHandler_WithPairValues
enum class EResultOfSourceFuture : uint8_t
{
    rFalse,
    rTrue,
    rErrorneous
};

/// @brief array for describing each combination of source future and expected target future, used in
/// VerifyAsyncRecoveryHandler_WithPairValues
std::array<std::pair<EResultOfSourceFuture, bool>, 3> s_testPairs{{{EResultOfSourceFuture::rFalse, false},
                                                                   {EResultOfSourceFuture::rTrue, true},
                                                                   {EResultOfSourceFuture::rErrorneous, false}}};

/// @brief Test fixture with parameterized instance specifier value
class RecoveryActionImpl_ParameterizedFutureResult
    : public RecoveryActionImpl_UT,
      public ::testing::WithParamInterface<std::pair<EResultOfSourceFuture, bool>>
{
};

/// @page RecoveryActionImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the construction of RecoveryActionImpl class**
///
/// _`VerifyRecoveryActionImplConstruction`
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///| Test Scenario 1: Construction of RecoveryActionImpl and RecoveryActionSkeleton classes with             |
///| instance specifier containing PPortPrototype name                                                       |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryActionImpl class     |  None                          |
///|         |using the instance specifier containing PortPrototype name    |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Check if the construction of RecoveryActionImpl and           |  TRUE(RecoveryActionSkeleton   |
///|         |RecoveryActionSkeleton classes are successful and             |  class was constructed with    |
///|         |by verifying that the instance specifier with suffix "_COM"   |  instance specifier +"_COM"    |
///|         |is passed on to the RecoveryActionSkeleton                    |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryActionImpl_UT, VerifyRecoveryActionImplConstruction)
{
    ara::core::String recoveryActionInstanceSpecifierPath(
        "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
        "StmAdaptiveApp/PPortActionRedAlert");
    ara::core::String expectedComInstanceSpecifierPath = recoveryActionInstanceSpecifierPath + "_COM";

    ara::core::InstanceSpecifier recoveryActionSpecifier{
        ara::core::InstanceSpecifier::Create(recoveryActionInstanceSpecifierPath).Value()};

    RecoveryActionTestWrapper recoveryActionInstance(recoveryActionSpecifier);
    RecoveryActionImpl recoveryActionImplInstance(&recoveryActionInstance, recoveryActionSpecifier, allocatorTest);

    // Verify that the RecoveryActionSkeleton class was constructed with the expected instance identifier
    EXPECT_STREQ(recovery::supervision::skeleton::s_mockServiceInstanceSpecifierResult.data(),
                 expectedComInstanceSpecifierPath.data());
}

/// @page RecoveryActionImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the construction of RecoveryActionImpl class**
///
/// _`VerifyRecoveryActionImplConstruction_rethrowsExceptions`
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|  Setup  |Make the Skeleton throw an exception upon construction        |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryActionImpl class     | RecoveryActionImpl constructor |
///|         |using the instance specifier containing PortPrototype name    | throws exception               |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryActionImpl_UT, VerifyRecoveryActionImplConstruction_rethrowsExceptions)
{
    ara::core::String recoveryActionInstanceSpecifierPath(
        "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
        "StmAdaptiveApp/PPortActionRedAlert");
    ara::core::InstanceSpecifier recoveryActionSpecifier{
        ara::core::InstanceSpecifier::Create(recoveryActionInstanceSpecifierPath).Value()};

    RecoveryActionTestWrapper recoveryActionInstance(recoveryActionSpecifier);
    recovery::supervision::skeleton::s_mockRecoveryActionSkeletonThrowException = true;
    EXPECT_THROW(RecoveryActionImpl(&recoveryActionInstance, recoveryActionSpecifier, allocatorTest),
                 std::runtime_error);
    recovery::supervision::skeleton::s_mockRecoveryActionSkeletonThrowException = false;
}

struct SupervisionFailureParam
{
    ara::phm::TypeOfSupervision supervision{};
    ara::exec::ExecutionError error{};
};

class RecoveryActionImplWithParameterizedSupervisionFailure
    : public ::testing::WithParamInterface<SupervisionFailureParam>,
      public RecoveryActionImpl_UT
{
protected:
    recovery::supervision::SupervisionErrorInfo createSupervisionErrorInfo(const SupervisionFailureParam& param)
    {
        recovery::supervision::SupervisionErrorInfo testSupervisionErrorInfo{};
        testSupervisionErrorInfo.failedProcessExecutionError = param.error;
        testSupervisionErrorInfo.failedfunctionGroupMetaModelIdentifier =
            toArray("/RB/VRTE/Mode_Declaration_Groups/MachineState");
        testSupervisionErrorInfo.failedSupervisionType = static_cast<uint32_t>(param.supervision);
        return testSupervisionErrorInfo;
    }
};

/// @page RecoveryActionImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that RecoveryHandlerWrapper() successfully invokes RecoveryHandler()
/// if FG creation succeeds.**
///
/// _`VerifyRecoveryHandlerWrapper_FGCreationSucceeds`
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|      1  |Construct an object of ara::phm::RecoveryActionImpl class     |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Set the test condition so that the pre-construct of the       |  None                          |
///|         |ara::exec::FunctionGroup succeeds                             |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  | | Set the test value process execution error information.    |  None                          |
///|         | | Test is executed with parameters:                          |                                |
///|         | |   - failedSupervisionType: Alive,Deadline,Logical          |                                |
///|         | |   - failedProcessExecutionError: 0,500,UINT32_MAX          |                                |
///|         | |                                                            |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      4  |Call the RecoveryHandlerWrapper() method                      |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      5  |Check if the method ara::phm::RecoveryAction::RecoveryHandler |  TRUE(RecoveryHandler method   |
///|         |method was called with the same type of failed supervision    |  was called with the same      |
///|         |which was passed to the RecoveryHandlerWrapper() method       |  supervision type)             |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      6  |Check if the method RecoveryHandlerWrapper()                  |                                |
///|         |method returned with a valid ara::core::Future result         |  1. Future result is valid     |
///|         |                                                              |  2. Future result is ready     |
///|         |                                                              |  3. Future result is           |
///|         |                                                              |     accessible without any     |
///|         |                                                              |     exception                  |
///|         |                                                              |  4. Result of RecoveryHandler  |
///|         |                                                              |     call is successful         |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_P(RecoveryActionImplWithParameterizedSupervisionFailure, VerifyRecoveryHandlerWrapper_FGCreationSucceeds)
{
    const auto param = GetParam();

    RecoveryActionTestWrapper recoveryActionInstance(s_mockServiceInstanceSpecifier);
    RecoveryActionImpl recoveryActionImplInstance(&recoveryActionInstance, s_mockServiceInstanceSpecifier,
                                                  allocatorTest);
    recovery::supervision::SupervisionErrorInfo testSupervisionErrorInfo = createSupervisionErrorInfo(param);

    // Set the test condition so that the pre-construct of the ara::exec::ExecutionErrorEvent succeeds
    ara::exec::s_mockFGCreationSuccessCondition = true;

    // Verify if the method ara::phm::RecoveryAction::RecoveryHandlerAsync was called
    TestAsync helperObject;
    EXPECT_CALL(*s_mockRecoveryAction_p, RecoveryHandlerAsync(_, param.supervision))
        .WillOnce(Invoke(&helperObject, &TestAsync::TestAsyncFunction));

    auto futureRecoveryHandlerWrapperResult =
        recoveryActionImplInstance.RecoveryHandlerWrapper(testSupervisionErrorInfo);

    // Verify the result of the call to RecoveryHandlerWrapper method using its ara::core::Future object
    EXPECT_EQ(futureRecoveryHandlerWrapperResult.valid(), true);
    EXPECT_EQ(futureRecoveryHandlerWrapperResult.is_ready(), true);
    const auto futureResult = futureRecoveryHandlerWrapperResult.GetResult();
    EXPECT_EQ(futureResult.HasValue(), true);
    EXPECT_EQ(futureResult.Value().isSuccess, true);
}

/// @page RecoveryActionImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify RecoveryHandlerWrapper() return an error when FG creation fails.**
///
/// _`VerifyRecoveryHandlerWrapper_FGCreationFails`
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|      1  |Construct an object of ara::phm::RecoveryActionImpl class     |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Set the test condition so that the pre-construct of the       |  None                          |
///|         |ara::exec::FunctionGroup fails                                |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  | | Set the test value process execution error information.    |  None                          |
///|         | | Test is executed with parameters:                          |                                |
///|         | |   - failedSupervisionType: Alive,Deadline,Logical          |                                |
///|         | |   - failedProcessExecutionError: 0,500,UINT32_MAX          |                                |
///|         | |                                                            |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      4  |Call the RecoveryHandlerWrapper() method                      |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      5  |Check if the method ara::phm::RecoveryAction::RecoveryHandler |  TRUE(RecoveryHandler method   |
///|         |method was NOT called                                         |  was NOT called)               |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      6  |Check if the method RecoveryHandlerWrapper()                  |                                |
///|         |method returned with a valid ara::core::Future result         |  1. Future result is valid     |
///|         |                                                              |  2. Future result is ready     |
///|         |                                                              |  3. Future result is           |
///|         |                                                              |     accessible without any     |
///|         |                                                              |     exception                  |
///|         |                                                              |  4. Result of RecoveryHandler  |
///|         |                                                              |     call is failure            |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_P(RecoveryActionImplWithParameterizedSupervisionFailure, VerifyRecoveryHandlerWrapper_FGCreationFails)
{
    const auto param = GetParam();

    RecoveryActionTestWrapper recoveryActionInstance_2(s_mockServiceInstanceSpecifier);
    RecoveryActionImpl recoveryActionImplInstance_2(&recoveryActionInstance_2, s_mockServiceInstanceSpecifier,
                                                    allocatorTest);
    recovery::supervision::SupervisionErrorInfo testSupervisionErrorInfo = createSupervisionErrorInfo(param);

    // Set the test condition so that the pre-construct of the ara::exec::ExecutionErrorEvent fails
    ara::exec::s_mockFGCreationSuccessCondition = false;

    // Verify if the method ara::phm::RecoveryAction::RecoveryHandler was NOT called
    EXPECT_CALL(*s_mockRecoveryAction_p, RecoveryHandler(_, param.supervision)).Times(0);

    logCheck.capture();
    auto futureRecoveryHandlerWrapperResult =
        recoveryActionImplInstance_2.RecoveryHandlerWrapper(testSupervisionErrorInfo);
    logCheck.expectLogs(__LINE__, {{"WARN", "Creation of FunctionGroup failed"}});

    // Reset the test condition so that the pre-construct
    ara::exec::s_mockFGCreationSuccessCondition = true;

    // Verify the result of the call to RecoveryHandlerWrapper method using its ara::core::Future object
    EXPECT_EQ(futureRecoveryHandlerWrapperResult.valid(), true);
    EXPECT_EQ(futureRecoveryHandlerWrapperResult.is_ready(), true);
    const auto futureResult = futureRecoveryHandlerWrapperResult.GetResult();
    EXPECT_EQ(futureResult.HasValue(), true);
    EXPECT_EQ(futureResult.Value().isSuccess, false);
}

INSTANTIATE_TEST_CASE_P(
    RecoveryAction_DifferentParameters, RecoveryActionImplWithParameterizedSupervisionFailure,
    ::testing::Values(SupervisionFailureParam{ara::phm::TypeOfSupervision::AliveSupervision, 0U},
                      SupervisionFailureParam{ara::phm::TypeOfSupervision::DeadlineSupervision, 500U},
                      SupervisionFailureParam{ara::phm::TypeOfSupervision::LogicalSupervision, UINT32_MAX}),
    [](const ::testing::TestParamInfo<RecoveryActionImplWithParameterizedSupervisionFailure::ParamType>& info)
    {
        const std::string name = "Sup_" + std::to_string(static_cast<int>(info.param.supervision)) + "_error_" +
                                 std::to_string(info.param.error);
        return name;
    });

class RecoveryActionWithParameterizedFGString : public ::testing::WithParamInterface<ara::core::String>,
                                                public RecoveryActionImpl_UT
{
};

/// @page RecoveryActionImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the function group char array is correctly converted to a function group string**
///
/// _`BoundaryTest_ConversionOfCharArrayToString`
///
///+---------+-----------------------------------------------------------------+------------------------------------+
///|Test Step|        Description                                              |    Expected Result                 |
///+=========+=================================================================+====================================+
///|      1  |Construct an object of ara::phm::RecoveryActionImpl class        |  None                              |
///|         |and helper classes                                               |                                    |
///+---------+-----------------------------------------------------------------+------------------------------------+
///|      2  |Get the function group string parameter                          |  None                              |
///+---------+-----------------------------------------------------------------+------------------------------------+
///|      3  |Call RecoveryHandlerWrapper(..) passing the char array parameter | RecoveryHandlerAsync is invoked    |
///|         |                                                                 | with a function group string       |
///|         |  Run 1: String with length 0                                    | with identical content to the char |
///|         |  Run 2: String with length 1                                    | array parameter                    |
///|         |  Run 3: String with max length - 1                              |                                    |
///|         |  Run 4: String with max length                                  |                                    |
///+---------+-----------------------------------------------------------------+------------------------------------+
///
/// @endverbatim
/// @}
TEST_P(RecoveryActionWithParameterizedFGString, BoundaryTest_ConversionOfCharArrayToString)
{
    // #1
    RecoveryActionTestWrapper recoveryActionInstance(s_mockServiceInstanceSpecifier);
    RecoveryActionImpl recoveryActionImplInstance(&recoveryActionInstance, s_mockServiceInstanceSpecifier,
                                                  allocatorTest);
    recovery::supervision::SupervisionErrorInfo testSupervisionErrorInfo{};
    ara::exec::s_mockFGCreationSuccessCondition = true;

    // #2
    ara::core::String expectedString = GetParam();
    testSupervisionErrorInfo.failedfunctionGroupMetaModelIdentifier = toArray(expectedString);

    // #3
    TestAsync helperObject;
    EXPECT_CALL(*s_mockRecoveryAction_p, RecoveryHandlerAsync(_, _))
        .WillOnce(Invoke(
            [&](const ara::exec::ExecutionErrorEvent& executionError, TypeOfSupervision supervision)
            {
                EXPECT_THAT(executionError.functionGroup.GetFunctionGroupNamePath(),
                            Eq(expectedString.substr(0, exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME)));
                return helperObject.TestAsyncFunction(executionError, supervision);
            }));

    (void)recoveryActionImplInstance.RecoveryHandlerWrapper(testSupervisionErrorInfo);
}

INSTANTIATE_TEST_CASE_P(RecoveryActionWithFGStrings, RecoveryActionWithParameterizedFGString,
                        ::testing::Values("", "a", ara::core::String(kMaxFGStringLength - 1, 'a'),
                                          ara::core::String(kMaxFGStringLength, 'a')),
                        [](const ::testing::TestParamInfo<RecoveryActionWithParameterizedFGString::ParamType>& info)
                        {
                            const std::string name = "FGStringLength" + std::to_string(info.param.size());
                            return name;
                        });

/// @page RecoveryActionImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the execution of offerRecoveryHandlerService() method.**
///
/// _`VerifyOfferRecoveryHandlerService`
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///| Test Scenario 1: Verify method offerRecoveryHandlerService() is called and returns an empty result      |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryActionImpl class     |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Call the method offerRecoveryHandlerService() one or more     | result.HasValue(TRUE)          |
///|         |times                                                         |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Check if the OfferService() method from RecoveryActionSkeleton| TRUE(OfferService() method     |
///|         |class was called the same number of times                     | was called the same number of  |
///|         |                                                              | times)                         |
///+---------+--------------------------------------------------------------+--------------------------------+
///| Test Scenario 2: Verify method offerRecoveryHandlerService() is called and returns a                    |
///| a specific error code                                                                                   |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryActionImpl class     |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Call the method offerRecoveryHandlerService() one time        | result.HasValue(FALSE), error  |
///|         |                                                              | code kOfferFailed              |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Check if the OfferService() method from RecoveryActionSkeleton| TRUE(OfferService() method     |
///|         |class was called the same number of times                     | was called the same number of  |
///|         |                                                              | times)                         |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryActionImpl_UT, VerifyOfferRecoveryHandlerService)
{
    RecoveryActionTestWrapper recoveryActionInstance(s_mockServiceInstanceSpecifier);
    RecoveryActionImpl recoveryActionImplInstance(&recoveryActionInstance, s_mockServiceInstanceSpecifier,
                                                  allocatorTest);

    ara::core::Result<void> expectedResultOk;
    ara::core::Result<void> expectedResultError(ara::core::CoreErrc::kInvalidArgument);
    ara::core::Result<void> result;

    // *****Test Scenario 1: Verify method offerRecoveryHandlerService() is called and returns an empty result*****
    // *************** When the offerRecoveryHandlerService() is called  once ******************
    EXPECT_CALL(*recovery::supervision::skeleton::s_mockRecoveryActionSkeleton_p, OfferService())
        .Times(1)
        .WillOnce(Return(expectedResultOk));

    result = recoveryActionImplInstance.offerRecoveryHandlerService();
    EXPECT_EQ(result.HasValue(), true);

    // *************** When the offerRecoveryHandlerService() is called more than once ******************
    EXPECT_CALL(*recovery::supervision::skeleton::s_mockRecoveryActionSkeleton_p, OfferService()).Times(2);

    recoveryActionImplInstance.offerRecoveryHandlerService();
    recoveryActionImplInstance.offerRecoveryHandlerService();

    // *****Test Scenario 2: Verify method offerRecoveryHandlerService() is called and returns a ******
    // *****a specific error code *****
    // *************** When the offerRecoveryHandlerService() is called  once ******************
    EXPECT_CALL(*recovery::supervision::skeleton::s_mockRecoveryActionSkeleton_p, OfferService())
        .Times(1)
        .WillOnce(Return(expectedResultError));

    result = recoveryActionImplInstance.offerRecoveryHandlerService();
    EXPECT_EQ(result.HasValue(), false);
    EXPECT_EQ(result.Error(), ara::core::Result<void>::FromError(ara::phm::PhmErrc::kOfferFailed));
}

/// @page RecoveryActionImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the execution of stopOfferRecoveryHandlerService() method.**
///
/// _`verifystopofferrecoveryhandlerservice`
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|      1  |Construct an object of ara::phm::RecoveryActionImpl class     | None                           |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Call the method stopOfferRecoveryHandlerService() one or more | None                           |
///|         |times                                                         |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Check if the StopOfferService() method from                   | TRUE(StopOfferService() method |
///|         |RecoveryActionSkeleton class was called the same number of    | was called the same number of  |
///|         |times                                                         | times)                         |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryActionImpl_UT, VerifyStopOfferRecoveryHandlerService)
{
    RecoveryActionTestWrapper recoveryActionInstance(s_mockServiceInstanceSpecifier);
    RecoveryActionImpl recoveryActionImplInstance(&recoveryActionInstance, s_mockServiceInstanceSpecifier,
                                                  allocatorTest);

    // *************** When the stopOfferRecoveryHandlerService() is called  once ******************
    EXPECT_CALL(*recovery::supervision::skeleton::s_mockRecoveryActionSkeleton_p, StopOfferService()).Times(1);

    recoveryActionImplInstance.stopOfferRecoveryHandlerService();

    // *************** When the stopOfferRecoveryHandlerService() is called more than once ******************
    EXPECT_CALL(*recovery::supervision::skeleton::s_mockRecoveryActionSkeleton_p, StopOfferService()).Times(2);

    recoveryActionImplInstance.stopOfferRecoveryHandlerService();
    recoveryActionImplInstance.stopOfferRecoveryHandlerService();
}

/// @page RecoveryActionImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the execution of updateRecoveryActionInstance() method.**
///
/// _`VerifyUpdateRecoveryActionInstance`
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|      1  |Update the internal RecoveryAction class instance in the      |  None                          |
///|         |previously created ara::phm::RecoveryActionImpl class object  |                                |
///|         |by calling the method updateRecoveryActionInstance()          |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Set the test condition so that the pre-construct of the       |  None                          |
///|         |ara::exec::ExecutionErrorEvent succeeds                       |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Set the test value process execution error information        |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      4  |Call the RecoveryHandlerWrapper() method                      |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      5  |Check if the method ara::phm::RecoveryAction::RecoveryHandler |  TRUE(RecoveryHandler method   |
///|         |method was still called with the same type of failed          |  was called with the same      |
///|         |supervision which was passed to the RecoveryHandlerWrapper()  |  supervision type)             |
///|         |(this method will be called on the RecoveryAction instance)   |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      6  |Check if the method RecoveryHandlerWrapper()                  |                                |
///|         |method still returned with a valid ara::core::Future result   |  1. Future result is valid     |
///|         |                                                              |  2. Future result is ready     |
///|         |                                                              |  3. Future result is           |
///|         |                                                              |     accessible without any     |
///|         |                                                              |     exception                  |
///|         |                                                              |  4. Result of RecoveryHandler  |
///|         |                                                              |     call is successful         |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryActionImpl_UT, VerifyUpdateRecoveryActionInstance)
{
    RecoveryActionTestWrapper recoveryActionInstance(s_mockServiceInstanceSpecifier);
    RecoveryActionImpl recoveryActionImplInstance(&recoveryActionInstance, s_mockServiceInstanceSpecifier,
                                                  allocatorTest);

    s_mockServiceInstanceSpecifierPath =
        "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
        "StmAdaptiveApp/PPortActionRedAlertAbcXyzAbcXyzAbcXyzAbcXyzAbcXyzAbcXyzAbc";
    s_mockServiceInstanceSpecifier = ara::core::InstanceSpecifier::Create(s_mockServiceInstanceSpecifierPath).Value();
    RecoveryActionTestWrapper recoveryActionInstance_2(s_mockServiceInstanceSpecifier);

    // Update the instance of RecoveryAction class in the previous object of RecoveryActionImpl class
    recoveryActionImplInstance.updateRecoveryActionInstance(&recoveryActionInstance_2);

    // Set the supervision error information to be sent to the RecoveryHandler method
    recovery::supervision::SupervisionErrorInfo testSupervisionErrorInfo{};
    testSupervisionErrorInfo.failedProcessExecutionError = 15654U;
    testSupervisionErrorInfo.failedfunctionGroupMetaModelIdentifier =
        toArray("/RB/VRTE/Mode_Declaration_Groups/MachineState");
    testSupervisionErrorInfo.failedSupervisionType =
        static_cast<uint32_t>(ara::phm::TypeOfSupervision::LogicalSupervision);

    // Set the test condition so that the pre-construct of the ara::exec::ExecutionErrorEvent succeeds
    ara::exec::s_mockFGCreationSuccessCondition = true;
    const auto expectedFailedSupervisionType = ara::phm::TypeOfSupervision::LogicalSupervision;

    // Verify if the method ara::phm::RecoveryAction::RecoveryHandlerAsync was called (on the updated RecoveryAction
    // class object)
    TestAsync helperObject;
    EXPECT_CALL(*s_mockRecoveryAction_p, RecoveryHandlerAsync(_, expectedFailedSupervisionType))
        .WillOnce(Invoke(&helperObject, &TestAsync::TestAsyncFunction));

    auto futureRecoveryHandlerWrapperResult =
        recoveryActionImplInstance.RecoveryHandlerWrapper(testSupervisionErrorInfo);

    // Verify the result of the call to RecoveryHandlerWrapper method using its ara::core::Future object
    EXPECT_EQ(futureRecoveryHandlerWrapperResult.valid(), true);
    EXPECT_EQ(futureRecoveryHandlerWrapperResult.is_ready(), true);
    const auto futureResult = futureRecoveryHandlerWrapperResult.GetResult();
    EXPECT_EQ(futureResult.HasValue(), true);
    EXPECT_EQ(futureResult.Value().isSuccess, true);
}

/// @page RecoveryActionImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the correct conversion of future types and the async behaviour, also for error case**
///
/// :need:`SWS_SAF_PHM_RECOVERY_ACTION_00036`
/// _`VerifyAsyncRecoveryHandler_WithPairValues`
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///| Test Scenario 1: Verify that if PmrFuture<bool> result is false,                                        |
///| ara::core::Future<recovery::supervision::OutputRecoveryHandlerWrapper> .isSuccess is also false         |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryActionImpl class     |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Initialize the TestAsync helperObject so the future is not    |  None                          |
///|         |immediately ready after the call to RecoveryHandlerWrapper    |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Set the bool result in the helperObject to false              |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      4  |Call the RecoveryHandlerWrapper() method                      |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      5  |Check for async completion and wait via condition variable    |  future is set asynchronously  |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      6  |Check the futures result                                      |  isSuccess == false            |
///+---------+--------------------------------------------------------------+--------------------------------+
///| Test Scenario 2: Verify that if PmrFuture<bool> result is true,                                         |
///| ara::core::Future<recovery::supervision::OutputRecoveryHandlerWrapper> .isSuccess is also true          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |See Scenario 1 Step 1                                         |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |See Scenario 1 Step 2                                         |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Set the bool result in the helperObject to true               |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      4  |See Scenario 1 Step 4                                         |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      5  |See Scenario 1 Step 5                                         |  future is set asynchronously  |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      6  |Check the futures result                                      |  isSuccess == true             |
///+---------+--------------------------------------------------------------+--------------------------------+
///| Test Scenario 3: Verify that if PmrFuture<bool> has an error set                                        |
///| ara::core::Future<recovery::supervision::OutputRecoveryHandlerWrapper> .isSuccess is set to false       |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |See Scenario 1 Step 1                                         |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |See Scenario 1 Step 2                                         |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Set the bool result in the helperObject to true               |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      4  |See Scenario 1 Step 4                                         |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      5  |See Scenario 1 Step 5                                         |  future is set asynchronously  |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      6  |Check the futures result                                      |  isSuccess == false            |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_P(RecoveryActionImpl_ParameterizedFutureResult, VerifyAsyncRecoveryHandler_WithPairValues)
{
    RecoveryActionTestWrapper recoveryActionInstance(s_mockServiceInstanceSpecifier);
    RecoveryActionImpl recoveryActionImplInstance(&recoveryActionInstance, s_mockServiceInstanceSpecifier,
                                                  allocatorTest);

    TestAsync helperObject;
    helperObject.waitForTest_ = true;

    EXPECT_CALL(*s_mockRecoveryAction_p, RecoveryHandlerAsync(_, _))
        .WillRepeatedly(Invoke(&helperObject, &TestAsync::TestAsyncFunction));

    recovery::supervision::SupervisionErrorInfo dontCareSupervisionErrorInfo;

    // The value for each scenario is given as param
    if (GetParam().first != EResultOfSourceFuture::rErrorneous)
    {
        // Scenario 1 & 2: Returned future contains the bool value of the original future
        helperObject.futureResult_ = GetParam().second;
    }
    else
    {
        // Scenario 3: If an error is set on the original future, the returned future contains bool value false
        helperObject.setError_ = true;
    }
    ara::core::Future<recovery::supervision::OutputRecoveryHandlerWrapper> future;
    {
        std::unique_lock<std::mutex> lck(s_mutex);
        future = recoveryActionImplInstance.RecoveryHandlerWrapper(dontCareSupervisionErrorInfo);
        ASSERT_FALSE(future.is_ready());
    }
    ASSERT_EQ(GetParam().second, future.get().isSuccess);
}

/// Above test case is run multiple times with the pairs defined in s_testPairs
INSTANTIATE_TEST_SUITE_P(RecoveryActionImpl_FutureValues, RecoveryActionImpl_ParameterizedFutureResult,
                         ::testing::ValuesIn(s_testPairs));

/// @page RecoveryActionImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify if the default implementation of RecoveryHandlerAsync() is synchronous**
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|      1  |Set expectation to MockRecoveryActionTestWrapper that         |  None                          |
///|         |original implementation gets called                           |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Call the RecoveryHandlerWrapper() method                      |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Check if the returned future is ready                         |  future is ready               |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryActionImpl_UT, VerifyAsyncRecoveryHandlerIsSyncByDefault)
{
    SynchronousRecoveryActionTestWrapper synchronousRecoveryActionInstance(s_mockServiceInstanceSpecifier);
    RecoveryActionImpl recoveryActionImplInstance(&synchronousRecoveryActionInstance, s_mockServiceInstanceSpecifier,
                                                  allocatorTest);

    EXPECT_CALL(synchronousRecoveryActionInstance, RecoveryHandler(_, _)).Times(1);

    recovery::supervision::SupervisionErrorInfo dontCareSupervisionErrorInfo;
    ara::core::Future<recovery::supervision::OutputRecoveryHandlerWrapper> future =
        recoveryActionImplInstance.RecoveryHandlerWrapper(dontCareSupervisionErrorInfo);
    ASSERT_TRUE(future.is_ready());
    ASSERT_EQ(true, future.get().isSuccess);
}
}  // namespace unittests
}  // namespace tests

// main function of test script
int main(int argc, char** argv)
{
    int retval;

    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    retval = RUN_ALL_TESTS();

    delete recovery::supervision::skeleton::s_mockRecoveryActionSkeleton_p;
    delete tests::unittests::s_mockRecoveryAction_p;

    return retval;
}
