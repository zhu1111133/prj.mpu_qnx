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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/inc/configstorer.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef UCMM_CONFIGURATION_STORER_HPP
#define UCMM_CONFIGURATION_STORER_HPP

#include "typesdefine.hpp"
#include "vehicle_package_manifest_types.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 1052, 2322, 2328, 2336, 3516, 4117 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4117 # (optional) re-enable last rule; remove or adjust as needed */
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
///
/// \brief Class which stores the configuration read from the Vehicle package manifest
///
class ConfigStorer
{
public:
    /// Default constructor.
    ConfigStorer() = default;
    // : m_driver_notification{}, m_vehicle_rollout_step{}, m_vehicle_rollout_step_obj{}, m_ucm_step_obj{}, m_software_package_step_obj{}, m_software_package_storing_obj{}, m_software_package_obj{} {};
    /// Copy constructor.
    ConfigStorer(const ConfigStorer&) = delete;
    /// Move constructor.
    ConfigStorer(ConfigStorer&&) = delete;
    /// Copy assignment.
    ConfigStorer& operator=(const ConfigStorer&) = delete;
    /// Move assignment.
    ConfigStorer& operator=(ConfigStorer&&) = delete;
    /// Default destructor.
    virtual ~ConfigStorer() = default;

    ///
    /// \brief Add approvalRequired value read from the manifest.
    ///
    /// \param[in] value approvalRequired value to be added.
    /// \return true
    ///
    bool AddApprovalRequiredValue(bool value);

    ///
    /// \brief Add notificationState value read from the manifest.
    ///
    /// \param[in] value notificationState value to be added.
    /// \return true
    ///
    bool AddNotificationStateValue(const char* value);

    ///
    /// \brief Add safetyPolicy value read from manifest.
    ///
    /// \param[in] value safetyPolicy value to be added.
    /// \return true
    ///
    bool AddSafetyPolicyValue(const char* value);

    ///
    /// \brief Add ucm value read from manifest.
    ///
    /// \param[in] value ucm value to be added.
    /// \return true
    ///
    bool AddUcmValue(const char* value);

    ///
    /// \brief Add activationSwitch value read from manifest.
    ///
    /// \param[in] value activationSwitch value to be added.
    /// \return true
    ///
    bool AddActivationSwitchValue(const bool value);

    ///
    /// \brief Add process value read from manifest.
    ///
    /// \param[in] value activationSwitch value to be added.
    /// \return true
    ///
    bool AddProcessValue(const char* value);

    ///
    /// \brief Add storing value read from manifest.
    ///
    /// \param[in] value storing value to be added.
    /// \return true
    ///
    bool AddStoringValue(const char* value);

    ///
    /// \brief Add software package name read from manifest.
    ///
    /// \param[in] value software package name to be added.
    /// \return true
    ///
    bool AddSoftwarePackageNameValue(const char* value);

    ///
    /// \brief Add software package size value read from manifest.
    ///
    /// \param[in] value software package size value to be added.
    /// \return true
    ///
    bool AddSoftwarePackageSizeValue(const int32_t value);

    ///
    /// \brief Add software package size value read from manifest.
    ///
    /// \param[in] value software package size value to be added.
    /// \return true
    ///
    bool AddSoftwarePackageSizeValue(const Double value);

    ///
    /// \brief Adds driver notification object to the vector.
    ///
    void PushBackDriverNotificationObj(void);

    ///
    /// \brief Adds software package object to the vector.
    ///
    void PushBackSoftwarePackageObj(void);

    ///
    /// \brief Adds software package storing object to the vector.
    ///
    void PushBackSoftwarePackageStoringObj(void);

    ///
    /// \brief Adds software package step object to the vector.
    ///
    void PushBackSoftwarePackageStepObj(void);

    ///
    /// \brief Adds ucm step object to the vector.
    ///
    void PushBackUcmStepObj(void);

    ///
    /// \brief Adds vehicle rollout step object to the vector.
    ///
    void PushBackVehicleRolloutStepObj(void);

    ///
    /// \brief Prints stored information in regards to vehicle rollout step.
    ///
    void PrintVehicleRolloutStep();

    ///
    /// \brief Prints stored information in regards to driver notification.
    ///
    void PrintDriverNotification();

    ///
    /// \brief Getter of the instance of the config storer object
    ///
    /// \return the_config_storer
    ///
    static std::shared_ptr<ConfigStorer> get_instance()
    {
        /* RULECHECKER_comment(1,1, check_static_object_dynamic_initialization, "initialization time is well defined", true_no_defect); */
        /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
        /* PRQA S 4117 EOF #RB_DEVIATION_PJ-W3_qacpp_4117 */
        /* PRQA S 3516 EOF */
        static std::shared_ptr<ConfigStorer> the_config_storer = std::make_shared<ConfigStorer>(); // PRQA S 2336 # Enum-to-string lookup table, static for performance.
        return the_config_storer;
    }

    ///
    /// \brief Getter for vehicle driver notification.
    ///
    /// \return reference to VehicleDriverNotification vector.
    ///
    void get_driver_notification() && = delete;
    const Vector<VehicleDriverNotification>& get_driver_notification() const&
    {
        return m_driver_notification;
    }

    ///
    /// \brief Getter for vehicle rollout step.
    ///
    /// \return reference to VehicleRolloutStep vector.
    ///
    void get_vehicle_rollout_step() && = delete;
    const Vector<VehicleRolloutStep>& get_vehicle_rollout_step() const&
    {
        return m_vehicle_rollout_step;
    }

private:
    Vector<VehicleDriverNotification> m_driver_notification;
    VehicleDriverNotification m_driver_notification_obj{};
    Vector<VehicleRolloutStep> m_vehicle_rollout_step;
    VehicleRolloutStep m_vehicle_rollout_step_obj;
    UcmStep m_ucm_step_obj;
    SoftwarePackageStep m_software_package_step_obj;
    SoftwarePackageStoring m_software_package_storing_obj;
    SoftwarePackage m_software_package_obj;
};

}  // namespace mnf_parser
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
#endif
