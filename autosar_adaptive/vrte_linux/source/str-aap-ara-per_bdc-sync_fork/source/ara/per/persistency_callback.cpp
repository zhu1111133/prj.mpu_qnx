/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <ara/per/persistency_callback.h>

#include <update_and_install/IVersionPersistency.h>
#include <update_and_install/VersionFileHandler.h>
#include <utils/chrono_measurement.h>
#include <utils/logging.h>
#include <utils/persistency_elmnt_helper.h>

namespace ara
{
namespace per
{

using utils::Log;
using utils::make_ExecutionClientExt;

using update_and_install::make_sharedVersionFileHandler;
using update_and_install::pathToCfgFile;
using update_and_install::versionFilePostfix;

///
/// @brief callback function pointer
///
///
std::function<void(const ara::core::InstanceSpecifier&, ara::core::String)> PersistencyCallback::dataUpdatecallback;

///
/// @brief callback function pointer
///
///
std::function<void(const ara::core::InstanceSpecifier& storage,
                   ara::per::RecoveryReportKind recoveryReportKind,
                   ara::core::Vector<ara::core::String> reportedElements,
                   ara::core::Vector<uint8_t> reportedInstances)>
    PersistencyCallback::dataRecoverCallback;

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
PersistencyCallback::CallApplicationDataUpdateCallback(const ara::core::InstanceSpecifier& storage) noexcept
{
    CHRONO_MEASUREMENT;
    if (!dataUpdatecallback)
    {
        return;
    }
    // build up the path for the old version
    auto execClientExt = make_ExecutionClientExt();
    if (!execClientExt)
    {
        Log.LogError() << "Unable to get executable client";
        return;
    }
    ara::core::String file = pathToCfgFile;
    file += "/";
    auto processIdentifier = execClientExt->GetProcessIdentifier();
    if (!processIdentifier)
    {
        return;
    }
    file += processIdentifier;
    file += versionFilePostfix;
    // get a file handle for the old version
    auto fileHandle = make_sharedVersionFileHandler(file);
    if (!fileHandle)
    {
        Log.LogError() << "Unable to get version file handle";
        return;
    }
    // call the callback with the given storage and the old executable version
    dataUpdatecallback(storage, fileHandle->getExecutableVersionString());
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
