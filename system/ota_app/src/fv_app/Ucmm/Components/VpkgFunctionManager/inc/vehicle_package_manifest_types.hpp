/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/inc/vehicle_package_manifest_types.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef VEHICLE_PACKAGE_MANIFEST_TYPES_HPP
#define VEHICLE_PACKAGE_MANIFEST_TYPES_HPP

#include "typesdefine.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 4024 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4024 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ucmm
{
namespace mnf_parser
{
enum class VehicleDriverNotificationEnum : std::uint8_t
{
    kTransfer = 0U,
    kProcess = 1U,
    kActivate = 2U,
    kRollBack = 3U,
    kFinish = 4U,
    kCancel = 5U
};

enum class SoftwarePackageStoringEnum : std::uint8_t
{
    kNone = 0U,
    kUcmMaster = 1U,
    kUcm = 2U
};

/// \brief Provides the ability to configure a notification of the vehicle driver with respect to the update of vehicle software.
class VehicleDriverNotification
{
public:
    /// \brief Getter for approval_required.
    bool get_approval_required() const
    {
        return m_approval_required;
    }

    /// \brief Setter m_approval_required.
    void set_approval_required(bool value)
    {
        m_approval_required = value;
    }

    /// \brief Getter for m_notification_state.
    VehicleDriverNotificationEnum get_notification_state() const
    {
        return m_notification_state;
    }

    /// \brief Setter for m_notification_state.
    void set_notification_state(VehicleDriverNotificationEnum value)
    {
        m_notification_state = value;
    }

private:
    /// Controls whether approval is required for the driver notification.
    bool m_approval_required{};

    /// Used to configure the notification state.
    VehicleDriverNotificationEnum m_notification_state{};
};

/// \brief Configuration of the Software Package.
// FixMe: According with TpsManifest this structure should contain more elements.
class SoftwarePackage
{
public:
    /// \brief Getter for m_name field.
    String get_name() const
    {
        return m_name;
    }

    /// \brief Setter for m_m_name field.
    void set_name(String const& value)
    {
        m_name = value;
    }

    /// \brief Getter for m_size field.
    Double get_size() const
    {
        return m_size;
    }

    /// \brief Setter for m_size field.
    void set_size(Double value)
    {
        m_size = value;
    }

private:
    /// Name of the Software Package.
    String m_name{};

    /// Size of the Software Package.
    Double m_size{};
};

/// \brief Configuration of the Software Package(s) to be transfered in the enclosing SoftwarePackageStep.
class SoftwarePackageStoring
{
public:
    /// \brief Getter for m_storing field.
    SoftwarePackageStoringEnum get_storing() const
    {
        return m_storing;
    }

    /// \brief Setter for m_storing field.
    void set_storing(SoftwarePackageStoringEnum value)
    {
        m_storing = value;
    }

    /// \brief Getter for m_software_package field.
    /* PRQA S 4024 EOF #RB_DEVIATION_PJ-W3_qacpp_4024 */
    void get_software_package() && = delete;
    Vector<SoftwarePackage>& get_software_package() &
    {
        return m_software_package;
    }

    /// \brief Setter for m_software_package field.
    void set_software_package(SoftwarePackage const& value)
    {
        m_software_package.push_back(value);
    }

private:
    /// Enum that state where the SoftwarePackage is stored.
    SoftwarePackageStoringEnum m_storing{};

    /// SoftwarePackage(s) to be transfered in the enclosing SoftwarePackageStep.
    Vector<SoftwarePackage> m_software_package{};
};

/// \brief Configuration of the Software Package Step
class SoftwarePackageStep
{
public:
    /// \brief Getter for m_activation_switch field.
    bool get_activation_switch() const
    {
        return m_activation_switch;
    }

    /// \brief Setter for m_activation_switch field.
    void set_activation_switch(bool value)
    {
        m_activation_switch = value;
    }

    /// \brief Getter for m_process field.
    /* PRQA S 4024 EOF #RB_DEVIATION_PJ-W3_qacpp_4024 */
    void get_process() && = delete;
    String& get_process() &
    {
        return m_process;
    }

    /// \brief Getter for process field.
    const String& get_process() const&
    {
        return m_process;
    }

    /// \brief Setter for m_process field.
    void set_process(String const& value)
    {
        m_process = value;
    }

    /// \brief Getter for m_transfer field.
    /* PRQA S 4024 EOF #RB_DEVIATION_PJ-W3_qacpp_4024 */
    void get_transfer() && = delete;
    Vector<SoftwarePackageStoring>& get_transfer() &
    {
        return m_transfer;
    }

    /// \brief Getter for transfer field.
    const Vector<SoftwarePackageStoring>& get_transfer() const&
    {
        return m_transfer;
    }

    /// \brief Setter for m_transfer field.
    void set_transfer(SoftwarePackageStoring const& value)
    {
        m_transfer.push_back(value);
    }

private:
    /// If set to true, SoftwarePackageStep represents the actual activation of all affected SoftwarePackages.
    bool m_activation_switch{};
    /// Identifies the SoftwarePackage to be processed in the enclosing SoftwarePackageStep.
    // FixMe: According to TpsManifest, this should be of type SoftwarePackage not string.
    String m_process{};
    /// Clarifies the storing of the SoftwarePackage.
    Vector<SoftwarePackageStoring> m_transfer{};
};

/// \brief Configuration of the Ucm Step. Matches ucmProcessing in vehicle package manifest.
class UcmStep
{
public:
    /// \brief Getter for m_ucm field.
    /* PRQA S 4024 EOF #RB_DEVIATION_PJ-W3_qacpp_4024 */
    String get_ucm() const
    {
        return m_ucm;
    }

    /// \brief Setter for m_ucm field.
    void set_ucm(String const& value)
    {
        m_ucm = value;
    }

    /// \brief Getter for m_software_package_step field.
    /* PRQA S 4024 EOF #RB_DEVIATION_PJ-W3_qacpp_4024 */
    void get_software_package_step() && = delete;
    Vector<SoftwarePackageStep>& get_software_package_step() &
    {
        return m_software_package_step;
    }

    /// \brief Getter for m_software_package_step field.
    const Vector<SoftwarePackageStep>& get_software_package_step() const&
    {
        return m_software_package_step;
    }

    /// \brief Setter for m_software_package_step field.
    void set_software_package_step(SoftwarePackageStep const& value)
    {
        m_software_package_step.push_back(value);
    }

private:
    /// Identifies the UCM for which the software package steps applies.
    String m_ucm{};
    /// Represents the sequence of activities to be carried out in the context of the respective UCM.
    Vector<SoftwarePackageStep> m_software_package_step{};
};

/// \brief Configuration of Vehicle Rollout Step. Matches rolloutQualification in vehicle package manifest.
class VehicleRolloutStep
{
public:
    /// \brief Getter for m_safety_policy field.
    Vector<String> get_safety_policy() const
    {
        return m_safety_policy;
    }

    /// \brief Setter for m_safety_policy field.
    void set_safety_policy(String const& value)
    {
        m_safety_policy.push_back(value);
    }

    /// \brief Getter for m_ucm_processing field.
    /* PRQA S 4024 EOF #RB_DEVIATION_PJ-W3_qacpp_4024 */
    void get_ucm_processing() && = delete;
    Vector<UcmStep>& get_ucm_processing() &
    {
        return m_ucm_processing;
    }

    /// \brief Setter for m_ucm_processing field.
    void set_ucm_processing(UcmStep const& value)
    {
        m_ucm_processing.push_back(value);
    }

private:
    /// Represents the applicable safety policy for the enclosing SoftwarePackageStep.
    // FixMe: TpsManifest specifies that this element can have multiplicity of 0 or 1,
    // but in manifest-model-proposal it has 3 strings.
    Vector<String> m_safety_policy{};

    /// Represents Ucm steps that make up the current VehicleRolloutStep.
    Vector<UcmStep> m_ucm_processing{};
};

}  // namespace mnf_parser
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
#endif
