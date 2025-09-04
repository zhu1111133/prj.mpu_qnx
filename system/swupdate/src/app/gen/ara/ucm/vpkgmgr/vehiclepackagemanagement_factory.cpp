
#include "config/InstanceSpecCfg.hpp"
#include "vehiclepackagemanagement_factory.h"

namespace ara {
namespace ucm {
namespace vpkgmgr {

VehiclePackageManagementInstanceSpecMapping::VehiclePackageManagementInstanceSpecMapping()
{
}

void VehiclePackageManagementInstanceSpecMapping::Init()
{
    static VehiclePackageManagementInstanceSpecMapping VehiclePackageManagementSpecMapping;
}

} // namespace vpkgmgr
} // namespace ucm
} // namespace ara
