
#include "config/InstanceSpecCfg.hpp"
#include "vehiclestatemanager_factory.h"

namespace ara {
namespace ucm {
namespace pkgmgr {

VehicleStateManagerInstanceSpecMapping::VehicleStateManagerInstanceSpecMapping()
{
}

void VehicleStateManagerInstanceSpecMapping::Init()
{
    static VehicleStateManagerInstanceSpecMapping VehicleStateManagerSpecMapping;
}

} // namespace pkgmgr
} // namespace ucm
} // namespace ara
