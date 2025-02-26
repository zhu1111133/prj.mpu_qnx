/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "update_and_install/VersionChecker.h"
#include "utils/execution_client.h"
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
using update_and_install::IVersionFileHandler;

/// test class to mock various functions

class MockTest
{
public:
    MOCK_METHOD0(callbackCalled, void());
    MOCK_METHOD0(make_ExecutionClientExt, bool());
    MOCK_METHOD0(make_sharedVersionFileHandler, bool());
    MOCK_METHOD0(GetProcessIdentifier, bool());
};

MockTest* mockTestPtr = nullptr;

// internal mocks for this unittest

class MockExecutionClientExt : public bosch::vrte::exm::IExecutionClientExt
{
public:
    const char*
    GetExecutableVersion() const override
    {
        return nullptr;
    }

    const char*
    GetlogTraceDefaultLogLevel() const override
    {
        return nullptr;
    }

    const char*
    GetLogTraceFilePath() const override
    {
        return nullptr;
    }

    const char*
    GetLogTraceFileSize() const override
    {
        return nullptr;
    }

    const char*
    GetLogTraceLogMode() const override
    {
        return nullptr;
    }

    const char*
    GetLogTraceProcessDesc() const override
    {
        return nullptr;
    }

    const char*
    GetlogTraceProcessId() const override
    {
        return nullptr;
    }

    const char*
    GetProcessIdentifier() const override
    {
        if (mockTestPtr->GetProcessIdentifier())
        {
            return "ProcessIdentifier";
        }
        else
        {
            return nullptr;
        }
    }
};

class MockVersionFileHandler : public update_and_install::IVersionFileHandler
{
public:
    bool
    getVersionFileAvailable() const noexcept override
    {
        return true;
    }

    const ara::core::String&
    getSoftwareClusterVersionString() const noexcept override
    {
        return result;
    }

    const ara::core::String&
    getExecutableVersionString() const noexcept override
    {
        return result;
    }

    void
    setSoftwareClusterVersionString(const ara::core::String&) noexcept override
    { }

    void
    setExecutableVersionString(const ara::core::String&) noexcept override
    { }

    void
    save() noexcept override
    { }

private:
    static ara::core::String result;
};

ara::core::String MockVersionFileHandler::result;

// replacement factory methods

std::shared_ptr<bosch::vrte::exm::IExecutionClientExt>
utils::make_ExecutionClientExt()
{
    if (mockTestPtr->make_ExecutionClientExt())
    {
        return std::make_shared<MockExecutionClientExt>();
    }
    else
    {
        return std::shared_ptr<MockExecutionClientExt>(nullptr);
    }
}

std::shared_ptr<update_and_install::IVersionFileHandler>
update_and_install::make_sharedVersionFileHandler(const ara::core::String&)
{
    if (mockTestPtr->make_sharedVersionFileHandler())
    {
        return std::make_shared<MockVersionFileHandler>();
    }
    else
    {
        return std::shared_ptr<IVersionFileHandler>(nullptr);
    }
}

class PersistencyCallback_UT : public testing::Test
{
public:
    static void
    SetUpTestCase()
    {
        mockTestPtr = new MockTest();
    }

    static void
    TearDownTestCase()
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

///
/// @brief This test checks if no callback is called if no callback was set
///
///
TEST_F(PersistencyCallback_UT, CallApplicationDataUpdateCallbackWithoutCallback)
{
    PersistencyCallback::CallApplicationDataUpdateCallback(nullptr);
}

///
/// @brief This test checks if a callback can be set and called.
///
///
TEST_F(PersistencyCallback_UT, RegisterApplicationDataUpdateCallbackSuccess)
{
    EXPECT_NO_THROW(PersistencyCallback::RegisterApplicationDataUpdateCallback(callback));
    EXPECT_CALL(*mockTestPtr, make_ExecutionClientExt()).WillOnce(Return(true));
    EXPECT_CALL(*mockTestPtr, GetProcessIdentifier()).WillOnce(Return(true));
    EXPECT_CALL(*mockTestPtr, make_sharedVersionFileHandler()).WillOnce(Return(true));
    EXPECT_CALL(*mockTestPtr, callbackCalled()).Times(1);
    EXPECT_NO_THROW(PersistencyCallback::CallApplicationDataUpdateCallback(nullptr));
}

///
/// @brief This test checks if "fileHandle" fail is checked
///
///
TEST_F(PersistencyCallback_UT, RegisterApplicationDataUpdateCallbackFileHandleFail)
{
    EXPECT_NO_THROW(PersistencyCallback::RegisterApplicationDataUpdateCallback(callback));
    EXPECT_CALL(*mockTestPtr, make_ExecutionClientExt()).WillOnce(Return(true));
    EXPECT_CALL(*mockTestPtr, GetProcessIdentifier()).WillOnce(Return(true));
    EXPECT_CALL(*mockTestPtr, make_sharedVersionFileHandler()).WillOnce(Return(false));
    EXPECT_NO_THROW(PersistencyCallback::CallApplicationDataUpdateCallback(nullptr));
}

///
/// @brief This test checks if "processIdentifier" fail is checked
///
///
TEST_F(PersistencyCallback_UT, RegisterApplicationDataUpdateCallbackProcessIdentifierFail)
{
    EXPECT_NO_THROW(PersistencyCallback::RegisterApplicationDataUpdateCallback(callback));
    EXPECT_CALL(*mockTestPtr, make_ExecutionClientExt()).WillOnce(Return(true));
    EXPECT_CALL(*mockTestPtr, GetProcessIdentifier()).WillOnce(Return(false));
    EXPECT_NO_THROW(PersistencyCallback::CallApplicationDataUpdateCallback(nullptr));
}

///
/// @brief This test checks if "execClientExt" fail is checked
///
///
TEST_F(PersistencyCallback_UT, RegisterApplicationDataUpdateCallbackProcessExecClientExtFail)
{
    EXPECT_NO_THROW(PersistencyCallback::RegisterApplicationDataUpdateCallback(callback));
    EXPECT_CALL(*mockTestPtr, make_ExecutionClientExt()).WillOnce(Return(false));
    EXPECT_NO_THROW(PersistencyCallback::CallApplicationDataUpdateCallback(nullptr));
}

///
/// @brief This test checks if no callback is called if no callback was set
///
///
TEST_F(PersistencyCallback_UT, CallRecoveryReportCallbackWithoutCallback)
{
    ara::core::Vector<ara::core::String> reportedElements;
    ara::core::Vector<uint8_t> reportedInstances;
    PersistencyCallback::CallRecoveryReportCallback(
        nullptr, ara::per::RecoveryReportKind::kKeyValueStorageRecoveryFailed, reportedElements, reportedInstances);
}

///
/// @brief This test checks if a callback can be set and called.
///
///
TEST_F(PersistencyCallback_UT, RegisterRecoveryReportCallbackSuccess)
{
    ara::core::Vector<ara::core::String> reportedElements;
    ara::core::Vector<uint8_t> reportedInstances;
    EXPECT_NO_THROW(PersistencyCallback::RegisterRecoveryReportCallback(callback2));
    EXPECT_CALL(*mockTestPtr, callbackCalled()).Times(1);
    EXPECT_NO_THROW(PersistencyCallback::CallRecoveryReportCallback(
        nullptr, ara::per::RecoveryReportKind::kKeyValueStorageRecoveryFailed, reportedElements, reportedInstances));
}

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
