#ifndef UCMM_VPKGFUNCTIONMANAGER_VEHICLE_PACKAGE_MANIFEST_TYPES_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_VEHICLE_PACKAGE_MANIFEST_TYPES_STUB_HPP

#include "typesdefine.hpp"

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
    kProcess,
    kActivate,
    kRollBack,
    kFinish,
    kCancel,
};

enum class SoftwarePackageStoringEnum : std::uint8_t
{
    kNone = 0U,
    kUcmMaster,
    kUcm,
};

class SoftwarePackage
{
public:
    void set_name(const String& value) { m_name = value; }
    const String& get_name() const { return m_name; }
    void set_size(Double value) { m_size = value; }
    Double get_size() const { return m_size; }

private:
    String m_name{};
    Double m_size{0.0};
};

class SoftwarePackageStoring
{
public:
    void set_storing(SoftwarePackageStoringEnum value) { m_storing = value; }
    SoftwarePackageStoringEnum get_storing() const { return m_storing; }
    void set_software_package(const SoftwarePackage& value) { m_software_package.push_back(value); }
    Vector<SoftwarePackage>& get_software_package() { return m_software_package; }
    const Vector<SoftwarePackage>& get_software_package() const { return m_software_package; }

private:
    SoftwarePackageStoringEnum m_storing{SoftwarePackageStoringEnum::kNone};
    Vector<SoftwarePackage> m_software_package{};
};

class SoftwarePackageStep
{
public:
    void set_activation_switch(bool value) { m_activation_switch = value; }
    bool get_activation_switch() const { return m_activation_switch; }
    void set_process(const String& value) { m_process = value; }
    const String& get_process() const { return m_process; }
    void set_transfer(const SoftwarePackageStoring& value) { m_transfer.push_back(value); }
    Vector<SoftwarePackageStoring>& get_transfer() { return m_transfer; }
    const Vector<SoftwarePackageStoring>& get_transfer() const { return m_transfer; }

private:
    bool m_activation_switch{false};
    String m_process{};
    Vector<SoftwarePackageStoring> m_transfer{};
};

class UcmStep
{
public:
    void set_ucm(const String& value) { m_ucm = value; }
    const String& get_ucm() const { return m_ucm; }
    void set_software_package_step(const SoftwarePackageStep& value) { m_software_package_step.push_back(value); }
    Vector<SoftwarePackageStep>& get_software_package_step() { return m_software_package_step; }
    const Vector<SoftwarePackageStep>& get_software_package_step() const { return m_software_package_step; }

private:
    String m_ucm{};
    Vector<SoftwarePackageStep> m_software_package_step{};
};

class VehicleRolloutStep
{
public:
    void set_safety_policy(const String& value) { m_safety_policy.push_back(value); }
    Vector<String>& get_safety_policy() { return m_safety_policy; }
    const Vector<String>& get_safety_policy() const { return m_safety_policy; }
    void set_ucm_processing(const UcmStep& value) { m_ucm_processing.push_back(value); }
    Vector<UcmStep>& get_ucm_processing() { return m_ucm_processing; }
    const Vector<UcmStep>& get_ucm_processing() const { return m_ucm_processing; }

private:
    Vector<String> m_safety_policy{};
    Vector<UcmStep> m_ucm_processing{};
};

class VehicleDriverNotification
{
public:
    void set_notification_state(VehicleDriverNotificationEnum value) { m_notification_state = value; }
    VehicleDriverNotificationEnum get_notification_state() const { return m_notification_state; }
    void set_approval_required(bool value) { m_approval_required = value; }
    bool get_approval_required() const { return m_approval_required; }

private:
    VehicleDriverNotificationEnum m_notification_state{VehicleDriverNotificationEnum::kTransfer};
    bool m_approval_required{false};
};

}  // namespace mnf_parser
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
