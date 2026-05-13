#ifndef UCMM_VPKGFUNCTIONMANAGER_CONFIGSTORER_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_CONFIGSTORER_STUB_HPP

#include "typesdefine.hpp"
#include "vehicle_package_manifest_types.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
namespace mnf_parser
{

inline bool& g_configStorerThrowInTry() { static bool v = false; return v; }

class ConfigStorer
{
public:
    ConfigStorer() = default;
    ConfigStorer(const ConfigStorer&) = delete;
    ConfigStorer(ConfigStorer&&) = delete;
    ConfigStorer& operator=(const ConfigStorer&) = delete;
    ConfigStorer& operator=(ConfigStorer&&) = delete;
    virtual ~ConfigStorer() = default;

    bool AddApprovalRequiredValue(bool value);
    bool AddNotificationStateValue(const char* value);
    bool AddSafetyPolicyValue(const char* value);
    bool AddUcmValue(const char* value);
    bool AddActivationSwitchValue(bool value);
    bool AddProcessValue(const char* value);
    bool AddStoringValue(const char* value);
    bool AddSoftwarePackageNameValue(const char* value);
    bool AddSoftwarePackageSizeValue(int32_t value);
    bool AddSoftwarePackageSizeValue(Double value);

    void PushBackDriverNotificationObj(void);
    void PushBackSoftwarePackageObj(void);
    void PushBackSoftwarePackageStoringObj(void);
    void PushBackSoftwarePackageStepObj(void);
    void PushBackUcmStepObj(void);
    void PushBackVehicleRolloutStepObj(void);
    void PrintVehicleRolloutStep() {}
    void PrintDriverNotification() {}

    static std::shared_ptr<ConfigStorer> get_instance();

    const Vector<VehicleDriverNotification>& get_driver_notification() const& { return m_driver_notification; }
    const Vector<VehicleRolloutStep>& get_vehicle_rollout_step() const& { return m_vehicle_rollout_step; }
    Vector<VehicleDriverNotification>& get_driver_notification() & { return m_driver_notification; }
    Vector<VehicleRolloutStep>& get_vehicle_rollout_step() & { return m_vehicle_rollout_step; }

private:
    Vector<VehicleDriverNotification> m_driver_notification{};
    VehicleDriverNotification m_driver_notification_obj{};
    Vector<VehicleRolloutStep> m_vehicle_rollout_step{};
    VehicleRolloutStep m_vehicle_rollout_step_obj{};
    UcmStep m_ucm_step_obj{};
    SoftwarePackageStep m_software_package_step_obj{};
    SoftwarePackageStoring m_software_package_storing_obj{};
    SoftwarePackage m_software_package_obj{};
};

}  // namespace mnf_parser
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
