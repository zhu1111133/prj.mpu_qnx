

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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/inc/stepmgr.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef STEPMNG_HPP
#define STEPMNG_HPP

#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "manifestparser.hpp"
#include "stepinfo.hpp"
//#include "ara/ara_ucm_ucmm_includes.h" /*PRQA S 1012 ++*/ // do not include any autosar headers in VpkgFunctionManager

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using VehicleDriverNotificationMap = Map<mnf_parser::VehicleDriverNotificationEnum, bool>;

///
/// \brief Class which handles the manifest information for the current VehiclePackage
///
class StepMgr
{
public:
    enum class StepCheck : std::uint16_t
    {
        kCurrent = 0U,
        kXferDone = 1U,
        kProcDone = 2U,
    };
    explicit StepMgr(ComponentParameterRef& paraRef)
        : m_paraRef{paraRef}
    {
    }
    /// Default constructor
    StepMgr() = delete;
    /// Default destructor
    virtual ~StepMgr() = default;

    /// Copy constructor.
    StepMgr(const StepMgr&) = delete;
    /// Move constructor.
    StepMgr(StepMgr&&) = delete;
    /// Copy assignment.
    StepMgr& operator=(const StepMgr&) = delete;
    /// Move assignment.
    StepMgr& operator=(StepMgr&&) = delete;

    /// \brief Sets the rollout step
    ///
    /// \param[in] steps steps to be perfomed by UCM subs
    void setRolloutStep(const Vector<mnf_parser::VehicleRolloutStep>& steps);

    /// \brief Sets the vehicle driver notification
    ///
    /// \param[in] phase phase to send driver notification
    /// \param[in] required argument indicatating whether driver notification is required or not
    void setVehicleDriverNotification(mnf_parser::VehicleDriverNotificationEnum phase, bool required)
    {
        std::ignore = m_vehicleDriverNotification.insert(std::make_pair(phase, required));
    }

    /// \brief Gets the vehicle driver notification
    ///
    /// \param[in] phase phase to send driver notification
    virtual std::tuple<bool, bool> getVehicleDriverNotification(mnf_parser::VehicleDriverNotificationEnum phase);

    /// \brief Get the safety conditions of the current VehicleRolloutStep
    ///
    /// \return the safety conditions of the current VehicleRolloutStep
    virtual ARATypes::SafetyConditions& getSafetyConditions() &;

    /// \brief Get the list of the software packages to be transferred
    ///
    /// \return the list of the software packages to be transferred
    virtual Vector<SoftwarePackageName> getXferList();

    /// \brief Get the list of the software packages to be processed
    ///
    /// \return the list of the software packages to be processed
    virtual Vector<SoftwarePackageName> getProcList();

    /// \brief Get the list of the software packages to be transferred in the current step
    ///
    /// \param[in] id ucm id in the current step
    /// \return the list of the software packages to be transferred in the current step
    virtual Vector<SoftwarePackageName> getUcmStepTransferList(const String& ucm_id);

    /// \brief Get the list of the software packages to be processed in the current step
    ///
    /// \param[in] id ucm id in the current step
    /// \return the list of the software packages to be processed in the current step
    virtual Vector<SoftwarePackageName> getUcmStepProcessList(const String& ucm_id);

    /// \brief Judge whether each swp step is done or not
    ///
    /// \param[in] type step type to judge
    /// \param[in] id ucm id of the step to judge
    /// \param[in] name name of the software package
    /// \return true if swp step is completed or it is not started yet, false if not
    virtual bool isUcmStepCompletedForStepCheck(StepCheck type, const String& ucm_id, const SoftwarePackageName& name = SoftwarePackageName());

    /// \brief Judge whether all the ucm steps are done or not
    ///
    /// \return true if all the ucm steps are done, false if not
    bool isAllStepDone() const;

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "StepMgr"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

    /// \brief Judge whether the swp step is done or not
    ///
    /// \param[in] step swp step to judge
    /// \return true if the swp step is completed, false if not
    static bool isSoftwarePackageStepCompleted(const mnf_parser::SoftwarePackageStep& step);

    /// \brief Judge whether the ucm step is done or not
    ///
    /// \param[in] step ucm step to judge
    /// \return true if the ucm step is completed, false if not
    static bool isUcmStepCompleted(const mnf_parser::UcmStep& step);

    /// \brief Handle transfer-done step check for a single software package step
    ///
    /// \param[in,out] swp_step software package step to process
    /// \param[in] name name of the software package to remove
    /// \return true if all transfers in this step are completed
    bool handleXferDoneCheck(mnf_parser::SoftwarePackageStep& swp_step, const SoftwarePackageName& name) const;

    /// \brief Handle process-done step check for a single software package step
    ///
    /// \param[in,out] swp_step software package step to process
    /// \param[in] name name of the software package
    /// \return true if the matching process was found and cleared
    static bool handleProcDoneCheck(mnf_parser::SoftwarePackageStep& swp_step, const SoftwarePackageName& name);

//#if 0
//    /// \brief Judge whether the vehicle rollout step is done or not
//    ///
//    /// \param[in] step vehicle rollout step to judge
//    /// \return true if the vehicle rollout step is completed, false if not
//    static bool isVehicleRolloutStepCompleted(const mnf_parser::VehicleRolloutStep& step);
//#endif

private:
    ComponentParameterRef& m_paraRef;
    Vector<mnf_parser::VehicleRolloutStep> m_vehicleRolloutSteps{};  /// array containing all VehicleRolloutSteps defined in the manifest
    VehicleDriverNotificationMap m_vehicleDriverNotification{};      /// Map of phase and notification
    std::uint8_t m_rolloutStepCount{0U};                             /// variable holding the number of VehicleRolloutSteps defined in the manifest
    UInt64 m_running{0UL};                                           /// the number of running ucm steps
    Vector<String> m_safetyPolicy{};                                 /// default empty safety conditions
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif  //STEPMNG_HPP
