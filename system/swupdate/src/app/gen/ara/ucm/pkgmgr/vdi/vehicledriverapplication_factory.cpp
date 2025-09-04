
#include "config/InstanceSpecCfg.hpp"
#include "vehicledriverapplication_factory.h"

namespace ara {
namespace ucm {
namespace pkgmgr {
namespace vdi {

VehicleDriverApplicationInstanceSpecMapping::VehicleDriverApplicationInstanceSpecMapping()
{
}

void VehicleDriverApplicationInstanceSpecMapping::Init()
{
    static VehicleDriverApplicationInstanceSpecMapping VehicleDriverApplicationSpecMapping;
}

} // namespace vdi
} // namespace pkgmgr
} // namespace ucm
} // namespace ara
