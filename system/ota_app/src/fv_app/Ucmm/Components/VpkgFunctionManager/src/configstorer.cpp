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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/src/configstorer.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#include "configstorer.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
namespace mnf_parser
{
namespace
{
std::shared_ptr<ConfigStorer> the_config_storer_instance{std::make_shared<ConfigStorer>()};
}  // namespace

std::shared_ptr<ConfigStorer> ConfigStorer::get_instance()
{
/* PRQA S 1165 1 # __has_include required to conditionally include UT stubs */
#if __has_include("posix_stubs.hpp")
    if (g_configStorerThrowInTry()) { throw 42; }
#endif
    return the_config_storer_instance;
}

bool ConfigStorer::AddApprovalRequiredValue(bool value)
{
    m_driver_notification_obj.set_approval_required(value);
    return true;
}

bool ConfigStorer::AddNotificationStateValue(const char* value)
{
    m_driver_notification_obj.set_notification_state([&value]() -> VehicleDriverNotificationEnum {
        VehicleDriverNotificationEnum result{VehicleDriverNotificationEnum::kTransfer};

        if (String(value).compare("transfer") == 0) {
            result = VehicleDriverNotificationEnum::kTransfer;
        }
        else if (String(value).compare("process") == 0) {
            result = VehicleDriverNotificationEnum::kProcess;
        }
        else if (String(value).compare("activate") == 0) {
            result = VehicleDriverNotificationEnum::kActivate;
        }
        else if (String(value).compare("rollBack") == 0) {
            result = VehicleDriverNotificationEnum::kRollBack;
        }
        else if (String(value).compare("finish") == 0) {
            result = VehicleDriverNotificationEnum::kFinish;
        }
        else if (String(value).compare("cancel") == 0) {
            result = VehicleDriverNotificationEnum::kCancel;
        }
        else {
            // DO NOTHING!
        }

        return result;
    }());

    return true;
}

bool ConfigStorer::AddSafetyPolicyValue(const char* value)
{
    const String sfty_policy = value;
    m_vehicle_rollout_step_obj.set_safety_policy(sfty_policy);
    return true;
}

bool ConfigStorer::AddUcmValue(const char* value)
{
    const String id = value;
    m_ucm_step_obj.set_ucm(id);
    return true;
}

/* RULECHECKER_comment(1,1, check_member_function_missing_const, "false positive, see PWI #35782", false); */
bool ConfigStorer::AddActivationSwitchValue(const bool value)
{
    m_software_package_step_obj.set_activation_switch(value);
    return true;
}

/* RULECHECKER_comment(1,1, check_member_function_missing_const, "false positive, see PWI #35782", false); */
bool ConfigStorer::AddProcessValue(const char* value)
{
    const String proc = value;
    m_software_package_step_obj.set_process(proc);
    return true;
}

bool ConfigStorer::AddStoringValue(const char* value)
{
    m_software_package_storing_obj.set_storing(
        [&value]() -> SoftwarePackageStoringEnum {
            SoftwarePackageStoringEnum result{SoftwarePackageStoringEnum::kNone};

            if (String(value).compare("none") == 0) {
                result = SoftwarePackageStoringEnum::kNone;
            }
            else if (String(value).compare("ucmMaster") == 0) {
                result = SoftwarePackageStoringEnum::kUcmMaster;
            }
            else if (String(value).compare("ucm") == 0) {
                result = SoftwarePackageStoringEnum::kUcm;
            }
            else {
                // DO NOTHING!
            }

            return result;
        }());
    return true;
}

/* RULECHECKER_comment(1,1, check_member_function_missing_const, "false positive, see PWI #35782", false); */
bool ConfigStorer::AddSoftwarePackageNameValue(const char* value)
{
    const String name = value;
    m_software_package_obj.set_name(name);
    return true;
}

/* RULECHECKER_comment(1,1, check_member_function_missing_const, "false positive, see PWI #35782", false); */
bool ConfigStorer::AddSoftwarePackageSizeValue(const int32_t value)
{
    m_software_package_obj.set_size(static_cast<Double>(value));
    return true;
}

bool ConfigStorer::AddSoftwarePackageSizeValue(const Double value)
{
    m_software_package_obj.set_size(value);
    return true;
}

void ConfigStorer::PushBackDriverNotificationObj(void)
{
    m_driver_notification.push_back(m_driver_notification_obj);
}

void ConfigStorer::PushBackSoftwarePackageObj(void)
{
    m_software_package_storing_obj.set_software_package(m_software_package_obj);
    // reset object
    const String name = "";
    constexpr Double value = 0.0;
    m_software_package_obj.set_name(name);
    m_software_package_obj.set_size(value);
}

void ConfigStorer::PushBackSoftwarePackageStoringObj(void)
{
    m_software_package_step_obj.set_transfer(m_software_package_storing_obj);
    // reset object
    m_software_package_storing_obj.set_storing(SoftwarePackageStoringEnum::kNone);
    m_software_package_storing_obj.get_software_package().clear();
}

void ConfigStorer::PushBackSoftwarePackageStepObj(void)
{
    m_ucm_step_obj.set_software_package_step(m_software_package_step_obj);
    // reset object
    const String proc = "";
    m_software_package_step_obj.set_activation_switch(false);
    m_software_package_step_obj.set_process(proc);
    m_software_package_step_obj.get_transfer().clear();
}

/* RULECHECKER_comment(1,1, check_member_function_missing_const, "false positive, see PWI #35782", false); */
void ConfigStorer::PushBackUcmStepObj(void)
{
    m_vehicle_rollout_step_obj.set_ucm_processing(m_ucm_step_obj);
    // reset object
    const String id = "";
    m_ucm_step_obj.set_ucm(id);
    m_ucm_step_obj.get_software_package_step().clear();
}

/* RULECHECKER_comment(1,1, check_member_function_missing_static, "at the moment not used, but is the same as other similar functions, see PWI #35782", true_no_defect); */
void ConfigStorer::PushBackVehicleRolloutStepObj(void)
{
    m_vehicle_rollout_step.push_back(m_vehicle_rollout_step_obj);
    // reset object
    m_vehicle_rollout_step_obj.get_safety_policy().clear();
    m_vehicle_rollout_step_obj.get_ucm_processing().clear();
}

}  // namespace mnf_parser
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
