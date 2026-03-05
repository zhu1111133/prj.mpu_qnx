//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) [2024-2025] ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

/// @file version_info.h
//==============================================================================

#ifndef ARA_CORE_EXTENSION_VERSION_INFO_H
#define ARA_CORE_EXTENSION_VERSION_INFO_H

#include "ara/core/string_view.h"

namespace ara {
namespace core {
namespace extension {

/// @brief Helper type to represent version information.
class VersionInfoView {
   public:
    /// @brief Constructs the version info.
    VersionInfoView(int major, int minor, int patch, StringView version_string, StringView version_control_id) noexcept;

    /// @brief Copy constructor is provided.
    VersionInfoView(const VersionInfoView&) noexcept = default;

    /// @brief Move constructor is provided.
    VersionInfoView(VersionInfoView&&) noexcept = default;

    /// @brief Copy assignment is provided.
    VersionInfoView& operator=(const VersionInfoView&) noexcept = default;

    /// @brief Move assignment is provided.
    VersionInfoView& operator=(VersionInfoView&&) noexcept = default;

    /// @brief Returns the major component of the version.
    int Major() const noexcept;

    /// @brief Returns the minor component o fthe version.
    int Minor() const noexcept;

    /// @brief Returns the patch component of the version.
    int Patch() const noexcept;

    /// @brief Returns the complete version string.
    StringView VersionString() const noexcept;

    /// @brief Returns the version control identifier.
    StringView VersionControlId() const noexcept;

   private:
    int major_{};
    int minor_{};
    int patch_{};
    StringView version_string_{};
    StringView version_control_id_{};
};

}  // namespace extension
}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_EXTENSION_VERSION_INFO_H
