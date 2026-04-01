#ifndef UCMM_VPKGFUNCTIONMANAGER_STEPMGR_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_STEPMGR_STUB_HPP

#include <tuple>
#include "componentParameterRef.hpp"
#include "aratypes.hpp"
#include "vehicle_package_manifest_types.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

class StepMgr
{
public:
    enum class StepCheck : std::uint8_t
    {
        kCurrent = 0U,
        kXferDone,
        kProcDone,
    };

    explicit StepMgr(ComponentParameterRef& paraRef)
        : m_paraRef(paraRef)
    {
    }

    virtual ~StepMgr() = default;

    virtual std::tuple<bool, bool> getVehicleDriverNotification(mnf_parser::VehicleDriverNotificationEnum)
    {
        return std::make_tuple(true, false);
    }

    virtual void setVehicleDriverNotification(mnf_parser::VehicleDriverNotificationEnum state, bool approval)
    {
        m_notifications.push_back(std::make_tuple(state, approval));
    }

    virtual void setRolloutStep(const Vector<mnf_parser::VehicleRolloutStep>& step)
    {
        m_rolloutSteps = step;
    }

    virtual const Vector<mnf_parser::VehicleRolloutStep>& getRolloutSteps() const
    {
        return m_rolloutSteps;
    }

    virtual ARATypes::SafetyConditions& getSafetyConditions() &
    {
        return m_safetyConditions;
    }

    virtual Vector<SoftwarePackageName> getXferList() const { return {"SWP_A"}; }
    virtual Vector<SoftwarePackageName> getProcList() const { return {}; }
    virtual Vector<SoftwarePackageName> getUcmStepTransferList(const UCMIdentifierType&) const { return {"SWP_A"}; }
    virtual Vector<SoftwarePackageName> getUcmStepProcessList(const UCMIdentifierType&) const { return {}; }
    virtual bool isUcmStepCompletedForStepCheck(StepCheck, const UCMIdentifierType&, const SwNameType&) const { return false; }
    virtual bool isAllStepDone() const { return false; }

private:
    ComponentParameterRef& m_paraRef;
    ARATypes::SafetyConditions m_safetyConditions{"safe-cond"};
    Vector<std::tuple<mnf_parser::VehicleDriverNotificationEnum, bool>> m_notifications{};
    Vector<mnf_parser::VehicleRolloutStep> m_rolloutSteps{};
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
