

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/src/stepmgr.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "stepmgr.hpp"

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

namespace bosch
{
namespace bsw
{
namespace ucmm
{
void StepMgr::setRolloutStep(const Vector<mnf_parser::VehicleRolloutStep>& steps)
{
    STUB;
    m_vehicleRolloutSteps = steps;
    if (m_vehicleRolloutSteps.size() > 0U) {
        m_running = m_vehicleRolloutSteps[static_cast<std::uint64_t>(m_rolloutStepCount)].get_ucm_processing().size();
    }
}

// coverity[routine_not_emitted] Function is valid; parse diagnostic is a false positive.
std::tuple<bool, bool> StepMgr::getVehicleDriverNotification(mnf_parser::VehicleDriverNotificationEnum phase)
{
    STUB;
    const auto it = m_vehicleDriverNotification.find(phase);
    bool notificationReq = (it != m_vehicleDriverNotification.end());
    bool approvalReq = notificationReq ? it->second : false;
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    return std::forward_as_tuple(notificationReq, approvalReq);
}

/* PRQA S 4024 EOF #RB_DEVIATION_PJ-W3_qacpp_4024 */
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
ARATypes::SafetyConditions& StepMgr::getSafetyConditions() &
{
    STUB;
    if (m_vehicleRolloutSteps.size() > 0U) {
        m_safetyPolicy = m_vehicleRolloutSteps[static_cast<std::uint64_t>(m_rolloutStepCount)].get_safety_policy();
    }
    else {
        m_safetyPolicy.clear();
    }
    return m_safetyPolicy;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Vector<SoftwarePackageName> StepMgr::getProcList()
{
    STUB;
    Vector<SoftwarePackageName> list{};
    if (m_vehicleRolloutSteps.size() > 0U) {
        for (auto& sub : m_vehicleRolloutSteps[static_cast<std::uint64_t>(m_rolloutStepCount)].get_ucm_processing()) { //PRQA S 4691 # Range-based for with multiple calls, safe in this context
            for (auto& step : sub.get_software_package_step()) {
                list.push_back(step.get_process());
            }
        }
    }
    return list;
}

/* RULECHECKER_comment(1,1, check_max_control_nesting_depth, "all cases are to be covered", true_no_defect); */
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Vector<SoftwarePackageName> StepMgr::getXferList()
{
    STUB;
    Vector<SoftwarePackageName> list{};
    if (m_vehicleRolloutSteps.size() > 0U) {
        for (auto& sub : m_vehicleRolloutSteps[static_cast<std::uint64_t>(m_rolloutStepCount)].get_ucm_processing()) { //PRQA S 4691 # Range-based for with multiple calls, safe in this context
            for (auto& step : sub.get_software_package_step()) {
                for (auto& transfer : step.get_transfer()) {
                    for (auto& i : transfer.get_software_package()) {
                        list.push_back(i.get_name());
                    }
                }
            }
        }
    }
    return list;
}

/* RULECHECKER_comment(1,1, check_max_control_nesting_depth, "all cases are to be covered", true_no_defect); */
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Vector<SoftwarePackageName> StepMgr::getUcmStepTransferList(const String& ucm_id)
{
    STUB;
    Vector<SoftwarePackageName> list{};
    Vector<mnf_parser::UcmStep> ucm_steps;
    if (m_vehicleRolloutSteps.size() > 0U) {
        ucm_steps = m_vehicleRolloutSteps[static_cast<std::uint64_t>(m_rolloutStepCount)].get_ucm_processing();
    }

    // iterate through the vector of UcmStep
    // (ucm_processing member of VehicleRolloutStep struct)
    for (auto& ucm_step : ucm_steps) {
        // find requested ucm id
        if (ucm_step.get_ucm() == ucm_id) {
            // iterate through the vector of SoftwarePackageStep
            // (software_package_step member of UcmStep struct)
            for (auto& swp_step : ucm_step.get_software_package_step()) {
                // iterate through the vector of SoftwarePackageStoring to be transferred
                // (transfer member of SoftwarePackageStep struct)
                for (auto& transfer_swp : swp_step.get_transfer()) {
                    // iterate through the vector of SoftwarePackage
                    // (software_package member of SoftwarePackageStoring struct)
                    for (auto& swp : transfer_swp.get_software_package()) {
                        list.push_back(swp.get_name());
                    }
                }
            }
        }
    }
    // FixMe: Enable this only on verbose logs
    Log_Debug(m_paraRef.log) << "StepMgr::getUcmStepTransferList() transfer list = ";
    for (auto& itr : list) {
        Log_Debug(m_paraRef.log) << itr << " ";
    }

    return list;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Vector<SoftwarePackageName> StepMgr::getUcmStepProcessList(const String& ucm_id)
{
    STUB;
    Vector<SoftwarePackageName> list{};
    Vector<mnf_parser::UcmStep> ucm_steps;
    if (m_vehicleRolloutSteps.size() > 0U) {
        ucm_steps = m_vehicleRolloutSteps[static_cast<std::uint64_t>(m_rolloutStepCount)].get_ucm_processing();
    }

    // iterate through the vector of UcmStep
    // (ucm_processing member of VehicleRolloutStep struct)
    for (auto& ucm_step : ucm_steps) {
        Log_Debug(m_paraRef.log) << "StepMgr::getUcmStepTransferList() ucm_step.ucm = " << ucm_step.get_ucm();
        Log_Debug(m_paraRef.log) << "StepMgr::getUcmStepTransferList() ucm_id = " << ucm_id;
        // find requested ucm id
        if (ucm_step.get_ucm() == ucm_id) {
            // iterate through the vector of SoftwarePackageStep
            // (software_package_step member of UcmStep struct)
            for (auto& swp_step : ucm_step.get_software_package_step()) {
                list.push_back(swp_step.get_process());
            }
        }
    }
    // FixMe: Enable this only on verbose logs
    Log_Debug(m_paraRef.log) << "StepMgr::getUcmStepProcessList() process list:";
    for (auto& itr : list) {
        Log_Debug(m_paraRef.log) << itr << " ";
    }
    return list;
}

// FixMe: isUcmStepCompletedForStepCheck needs to be splitted in multiple smaller functions
/* RULECHECKER_comment(3,1, check_max_control_nesting_depth, "all cases are to be covered", true_no_defect); */
/* RULECHECKER_comment(2,1, check_max_cyclomatic_complexity, "all cases are to be covered", true_no_defect); */
/* RULECHECKER_comment(1,1, check_max_number_of_called_functions, "all cases are to be covered", true_no_defect); */
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
bool StepMgr::isUcmStepCompletedForStepCheck(StepCheck type, const String& ucm_id, const SoftwarePackageName& name) /*PRQA S 2755 EOF*/
{
    Log_Debug(m_paraRef.log) << "StepMgr::isUcmStepCompletedForStepCheck() type = " << static_cast<std::uint32_t>(type) << ", ucm_id = " << ucm_id << ", swp name = " << name;
    bool is_completed{false};

    // iterate through the vector of UcmStep
    // (ucm_processing member of VehicleRolloutStep class)
    /* PRQA S 4297 EOF #RB_DEVIATION_PJ-W3_qacpp_4297 */
    for (auto ucm_step_itr = m_vehicleRolloutSteps[static_cast<UInt64>(m_rolloutStepCount)].get_ucm_processing().begin(); ucm_step_itr != m_vehicleRolloutSteps[static_cast<UInt64>(m_rolloutStepCount)].get_ucm_processing().end();) {
        Log_Debug(m_paraRef.log) << "StepMgr::isUcmStepCompletedForStepCheck() ucm = " << ucm_step_itr->get_ucm();
        // find requested ucm id
        if (ucm_step_itr->get_ucm() == ucm_id) {
            // iterate through the vector of SoftwarePackageStep
            // (software_package_step member of UcmStep class)
            for (auto swp_step_itr = ucm_step_itr->get_software_package_step().begin(); swp_step_itr != ucm_step_itr->get_software_package_step().end();) {
                if (type == StepCheck::kCurrent) {
                    is_completed = true;
                }
                else if (type == StepCheck::kXferDone) {
                    // iterate through the vector of SoftwarePackageStoring to be transferred
                    // (transfer member of SoftwarePackageStep class)
                    for (auto transfer_itr = swp_step_itr->get_transfer().begin(); transfer_itr != swp_step_itr->get_transfer().end();) {
                        Log_Debug(m_paraRef.log) << "StepMgr::isUcmStepCompletedForStepCheck() storing = " << static_cast<std::uint32_t>(transfer_itr->get_storing());
                        // iterate through the vector of SoftwarePackage
                        for (auto swp_itr = transfer_itr->get_software_package().begin(); swp_itr != transfer_itr->get_software_package().end();) {
                            Log_Debug(m_paraRef.log) << "StepMgr::isUcmStepCompletedForStepCheck() swp name = " << swp_itr->get_name();
                            // if SoftwarePackage name mathces
                            if (swp_itr->get_name() == name) {
                                Log_Debug(m_paraRef.log) << "StepMgr::isUcmStepCompletedForStepCheck() delete software package";
                                // delete SoftwarePackage element from Vector<SoftwarePackage>
                                std::ignore = transfer_itr->get_software_package().erase(static_cast<Vector<mnf_parser::SoftwarePackage>::const_iterator>(swp_itr));
                            }
                            else {
                                ++swp_itr;
                            }
                        }
                        // if Vector<SoftwarePackage> is empty
                        if (transfer_itr->get_software_package().empty()) {
                            Log_Debug(m_paraRef.log) << "StepMgr::isUcmStepCompletedForStepCheck() delete software package storing";
                            // delete SoftwarePackageStoring element from Vector<SoftwarePackageStoring>
                            std::ignore = swp_step_itr->get_transfer().erase(static_cast<Vector<mnf_parser::SoftwarePackageStoring>::const_iterator>(transfer_itr));
                        }
                        else {
                            ++transfer_itr;
                        }
                    }
                    if (swp_step_itr->get_transfer().empty()) {
                        is_completed = true;
                    }
                }
                else {
                    if (type == StepCheck::kProcDone) {
                        if (swp_step_itr->get_process() == name) {
                            swp_step_itr->get_process().clear();
                            is_completed = true;
                        }
                    }
                }
                if (isSoftwarePackageStepCompleted(*swp_step_itr)) {
                    // XXX what to do for persistence?
                    // distance between first ucm_step and current ucm_step
                    //std::int64_t ucm_step_index = std::distance(m_vehicleRolloutSteps[static_cast<std::uint64_t>(m_rolloutStepCount)].get_ucm_processing().begin(), ucm_step_itr);
                    //std::uint8_t ucm_step_value = static_cast<std::uint8_t>(ucm_step_index);

                    // distance between first swp_step and current swp_step
                    //std::int64_t swp_step_index = std::distance(ucm_step_itr->get_software_package_step().begin(), swp_step_itr);
                    // because SwpSteps start from 1
                    //std::uint8_t swp_step_value = static_cast<std::uint8_t>(static_cast<std::uint8_t>(swp_step_index) + static_cast<std::uint8_t>(1));
                    //auto res = Persistence::GetInstance()->Store(ucm_step_value, swp_step_value);
                    //(void)res;
                    std::ignore = ucm_step_itr->get_software_package_step().erase(static_cast<Vector<mnf_parser::SoftwarePackageStep>::const_iterator>(swp_step_itr));
                }
                else {
                    ++swp_step_itr;
                }
            }
            if (isUcmStepCompleted(*ucm_step_itr)) {
                m_running--;
                Log_Debug(m_paraRef.log) << "StepMgr::isUcmStepCompletedForStepCheck() m_running = " << m_running;
            }
        }
        ++ucm_step_itr;
    }
    Log_Debug(m_paraRef.log) << "StepMgr::isUcmStepCompletedForStepCheck() is_completed = " << is_completed;
    return is_completed;
}

bool StepMgr::isSoftwarePackageStepCompleted(const mnf_parser::SoftwarePackageStep& step)
{
    const auto result = (step.get_transfer().empty() && step.get_process().empty());
    return result;
}

bool StepMgr::isUcmStepCompleted(const mnf_parser::UcmStep& step)
{
    return step.get_software_package_step().empty();
}

//#if 0
//bool StepMgr::isVehicleRolloutStepCompleted(const mnf_parser::VehicleRolloutStep& step)
//{
//    auto result = step.get_ucm_processing().empty();
//    return result;
//}
//#endif

bool StepMgr::isAllStepDone() const
{
    if (m_running > 0U) {
        return false;
    }
    else {
        return true;
    }
}
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
