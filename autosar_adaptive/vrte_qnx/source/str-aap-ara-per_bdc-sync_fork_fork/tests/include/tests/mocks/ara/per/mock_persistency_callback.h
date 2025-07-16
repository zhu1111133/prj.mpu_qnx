/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_PERSISTENCY_CALLBACK_H
#define MOCK_PERSISTENCY_CALLBACK_H

#include "ara/per/persistency_callback.h"

#include <gmock/gmock.h>

using ara::core::InstanceSpecifier;
using ara::core::String;
using ara::core::Vector;

using ara::per::RecoveryReportKind;

class MockPersistencyCallback
{
public:
    MOCK_METHOD(void,
                RegisterApplicationDataUpdateCallback,
                (std::function<void(const InstanceSpecifier&, String)>),
                (noexcept));
    MOCK_METHOD(void, CallApplicationDataUpdateCallback, (const InstanceSpecifier&, const String&), (noexcept));
    MOCK_METHOD(void,
                RegisterRecoveryReportCallback,
                (std::function<void(const InstanceSpecifier, RecoveryReportKind, Vector<String>, Vector<std::uint8_t>)>),
                (noexcept));
    MOCK_METHOD(void,
                CallRecoveryReportCallback,
                (const InstanceSpecifier&, RecoveryReportKind, Vector<String>, Vector<std::uint8_t>),
                (noexcept));
};

static MockPersistencyCallback* mockPersistencyCallbackPtr = nullptr;

namespace ara
{
namespace per
{

void
PersistencyCallback::RegisterApplicationDataUpdateCallback(
    std::function<void(const InstanceSpecifier& storage, String version)> callback) noexcept
{
    mockPersistencyCallbackPtr->RegisterApplicationDataUpdateCallback(callback);
}

void
PersistencyCallback::CallApplicationDataUpdateCallback(const InstanceSpecifier& storage,
                                                       const String& executableVersion) noexcept
{
    mockPersistencyCallbackPtr->CallApplicationDataUpdateCallback(storage, executableVersion);
}

void
PersistencyCallback::RegisterRecoveryReportCallback(std::function<void(const InstanceSpecifier& storage,
                                                                       RecoveryReportKind recoveryReportKind,
                                                                       Vector<String> reportedElements,
                                                                       Vector<std::uint8_t> reportedInstances)> callback) noexcept
{
    mockPersistencyCallbackPtr->RegisterRecoveryReportCallback(callback);
}

void
PersistencyCallback::CallRecoveryReportCallback(const InstanceSpecifier& storage,
                                                RecoveryReportKind recoveryReportKind,
                                                Vector<String> reportedElements,
                                                Vector<std::uint8_t> reportedInstances) noexcept
{
    mockPersistencyCallbackPtr->CallRecoveryReportCallback(
        storage, recoveryReportKind, reportedElements, reportedInstances);
}

}  // namespace per
}  // namespace ara

#endif  // MOCK_PERSISTENCY_CALLBACK_H
