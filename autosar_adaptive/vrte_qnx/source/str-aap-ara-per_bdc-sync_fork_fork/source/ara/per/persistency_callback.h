/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PERSISTENCY_PERSISTENCY_CALLBACK_H
#define PERSISTENCY_PERSISTENCY_CALLBACK_H

#include <ara/per/recovery.h>

#include <ara/core/instance_specifier.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>

namespace ara
{
namespace per
{

///
/// @brief this class is used to handle the callback for update
///

class PersistencyCallback
{
public:
    ///
    /// @brief register callback
    ///
    /// @param[in] callback function pointer to register
    ///
    static void
    RegisterApplicationDataUpdateCallback(
        std::function<void(const ara::core::InstanceSpecifier& storage, ara::core::String version)> callback) noexcept;

    ///
    /// @brief call register callback
    ///
    /// @param[in] storage storage instance specifier
    ///
    static void
    CallApplicationDataUpdateCallback(const ara::core::InstanceSpecifier& storage,
                                      const ara::core::String& executableVersion) noexcept;

    ///
    /// @brief register callback
    ///
    /// @param[in] callback function pointer to register
    ///
    static void
    RegisterRecoveryReportCallback(std::function<void(const ara::core::InstanceSpecifier& storage,
                                                      ara::per::RecoveryReportKind recoveryReportKind,
                                                      ara::core::Vector<ara::core::String> reportedElements,
                                                      ara::core::Vector<uint8_t> reportedInstances)> callback) noexcept;

    ///
    /// @brief call register callback
    ///
    /// @param[in] storage storage instance specifier
    ///
    static void
    CallRecoveryReportCallback(const ara::core::InstanceSpecifier& storage,
                               ara::per::RecoveryReportKind recoveryReportKind,
                               ara::core::Vector<ara::core::String> reportedElements,
                               ara::core::Vector<uint8_t> reportedInstances) noexcept;

private:
    // forbid instanciating class
    PersistencyCallback() = delete;

    ///
    /// @brief callback function pointer
    ///
    static std::function<void(const ara::core::InstanceSpecifier&, ara::core::String)> dataUpdatecallback;
    static std::function<void(const ara::core::InstanceSpecifier& storage,
                              ara::per::RecoveryReportKind recoveryReportKind,
                              ara::core::Vector<ara::core::String> reportedElements,
                              ara::core::Vector<uint8_t> reportedInstances)>
        dataRecoverCallback;
};

}  // namespace per
}  // namespace ara

#endif  // PERSISTENCY_PERSISTENCY_CALLBACK_H
