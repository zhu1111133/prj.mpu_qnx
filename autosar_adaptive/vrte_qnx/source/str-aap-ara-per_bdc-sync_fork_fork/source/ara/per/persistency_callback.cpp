/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/persistency_callback.h"

#include "utils/chrono_measurement.h"
#include "utils/logging.h"

namespace ara
{
namespace per
{

///
/// @brief callback function pointer
///
///
// RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "Required by current design.", true)
std::function<void(const ara::core::InstanceSpecifier&, ara::core::String)> PersistencyCallback::dataUpdatecallback{};

///
/// @brief callback function pointer
///
///
// RULECHECKER_comment(1, 5, check_static_object_dynamic_initialization, "Required by current design.", true)
std::function<void(const ara::core::InstanceSpecifier& storage,
                   ara::per::RecoveryReportKind recoveryReportKind,
                   ara::core::Vector<ara::core::String> reportedElements,
                   ara::core::Vector<uint8_t> reportedInstances)>
    PersistencyCallback::dataRecoverCallback{};

///
/// @brief register callback
///
///  @param[in] callback function pointer to register
///
///
void
PersistencyCallback::RegisterApplicationDataUpdateCallback(
    std::function<void(const ara::core::InstanceSpecifier& storage, ara::core::String version)> callback) noexcept
{
    CHRONO_MEASUREMENT;
    dataUpdatecallback = callback;
}

///
/// @brief call register callback
///
/// @param[in] storage storage instance specifier
///
void
PersistencyCallback::CallApplicationDataUpdateCallback(const ara::core::InstanceSpecifier& storage,
                                                       const ara::core::String& executableVersion) noexcept
{
    CHRONO_MEASUREMENT;
    if (!dataUpdatecallback)
    {
        return;
    }

    // call the callback with the given storage and the old executable version
    dataUpdatecallback(storage, executableVersion);
}

void
PersistencyCallback::RegisterRecoveryReportCallback(
    std::function<void(const ara::core::InstanceSpecifier& storage,
                       ara::per::RecoveryReportKind recoveryReportKind,
                       ara::core::Vector<ara::core::String> reportedElements,
                       ara::core::Vector<uint8_t> reportedInstances)> callback) noexcept
{
    CHRONO_MEASUREMENT;
    dataRecoverCallback = callback;
}

/* RULECHECKER_comment(1, 5, check_max_parameters, "Required by current design.", false) */
void
PersistencyCallback::CallRecoveryReportCallback(const ara::core::InstanceSpecifier& storage,
                                                ara::per::RecoveryReportKind recoveryReportKind,
                                                ara::core::Vector<ara::core::String> reportedElements,
                                                ara::core::Vector<uint8_t> reportedInstances) noexcept
{
    CHRONO_MEASUREMENT;
    if (!dataRecoverCallback)
    {
        return;
    }
    /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Enum value is not used in overloaded operator.", false) */
    dataRecoverCallback(storage, recoveryReportKind, reportedElements, reportedInstances);
}

}  // namespace per
}  // namespace ara
