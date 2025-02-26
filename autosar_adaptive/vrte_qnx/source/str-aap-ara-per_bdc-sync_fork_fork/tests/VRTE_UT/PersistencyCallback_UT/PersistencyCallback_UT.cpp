/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "persistency/VersionChecker.h"
#include "utils/logging.h"

#include "ara/per/per_error_domain.h"

#include "ara/core/instance_specifier.h"
#include "ara/core/result.h"
#include "ara/core/string.h"

#include "tests/mocks/mock_logging.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace ara
{
namespace core
{
// this is used to remove InstanceSpecifier
// namespaces are necessary
typedef void* unused;
}  // namespace core
}  // namespace ara

#define InstanceSpecifier unused
#include "ara/per/persistency_callback.cpp"

using ::testing::_;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

using ara::per::PersistencyCallback;

/// test class to mock various functions

class MockTest
{
public:
    MOCK_METHOD0(callbackCalled, void());
};

MockTest* mockTestPtr = nullptr;

// replacement factory methods

class PersistencyCallback_UT : public testing::Test
{
public:
    static void
    SetUpTestSuite()
    {
        mockTestPtr = new MockTest();
    }

    static void
    TearDownTestSuite()
    {
        delete mockTestPtr;
    }

    void
    SetUp() override
    { }

    void
    TearDown() override
    {
        Mock::VerifyAndClearExpectations(mockTestPtr);
    }

    static void
    callback(const ara::core::InstanceSpecifier&, ara::core::String)
    {
        return mockTestPtr->callbackCalled();
    }

    static void
    callback2(const ara::core::InstanceSpecifier& storage,
              ara::per::RecoveryReportKind recoveryReportKind,
              ara::core::Vector<ara::core::String> reportedElements,
              ara::core::Vector<uint8_t> reportedInstances)
    {
        (void)storage;
        (void)recoveryReportKind;
        (void)reportedElements;
        (void)reportedInstances;
        return mockTestPtr->callbackCalled();
    }
};

namespace persistency_callback_ut
{

/// @brief Unit tests for persistency callback
///
/// @page PersistencyCallbackUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PersistencyCallback_UT
///      :id: TS_UT_PERSISTENCY_CALLBACK
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  PersistencyCallback implementation together with its functions are tested.
///
/// @endverbatim
/// @}

/// @brief This test checks if no callback is called if no callback was set
TEST_F(PersistencyCallback_UT, CallApplicationDataUpdateCallbackWithoutCallback)
{
    PersistencyCallback::CallApplicationDataUpdateCallback(nullptr, "");
}

/// @brief This test checks if a callback can be set and called.
TEST_F(PersistencyCallback_UT, RegisterApplicationDataUpdateCallbackSuccess)
{
    EXPECT_NO_THROW(PersistencyCallback::RegisterApplicationDataUpdateCallback(callback));
    EXPECT_CALL(*mockTestPtr, callbackCalled()).Times(1);
    EXPECT_NO_THROW(PersistencyCallback::CallApplicationDataUpdateCallback(nullptr, ""));
}

/// @brief This test checks if no callback is called if no callback was set
TEST_F(PersistencyCallback_UT, CallRecoveryReportCallbackWithoutCallback)
{
    ara::core::Vector<ara::core::String> reportedElements;
    ara::core::Vector<uint8_t> reportedInstances;
    PersistencyCallback::CallRecoveryReportCallback(
        nullptr, ara::per::RecoveryReportKind::kKeyValueStorageRecoveryFailed, reportedElements, reportedInstances);
}

/// @brief This test checks if a callback can be set and called.
TEST_F(PersistencyCallback_UT, RegisterRecoveryReportCallbackSuccess)
{
    ara::core::Vector<ara::core::String> reportedElements;
    ara::core::Vector<uint8_t> reportedInstances;
    EXPECT_NO_THROW(PersistencyCallback::RegisterRecoveryReportCallback(callback2));
    EXPECT_CALL(*mockTestPtr, callbackCalled()).Times(1);
    EXPECT_NO_THROW(PersistencyCallback::CallRecoveryReportCallback(
        nullptr, ara::per::RecoveryReportKind::kKeyValueStorageRecoveryFailed, reportedElements, reportedInstances));
}

}  // namespace persistency_callback_ut

///
/// @brief generic main for tests
///
/// @param[in] argc number of arguments
/// @param[in] argv argument list
/// @return 0 if all tests run successfully
///

int
main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);
    return RUN_ALL_TESTS();
}
