
#include "config/InstanceSpecCfg.hpp"
#include "packagemanagement_factory.h"

namespace ara {
namespace ucm {
namespace pkgmgr {

PackageManagementInstanceSpecMapping::PackageManagementInstanceSpecMapping()
{
}

void PackageManagementInstanceSpecMapping::Init()
{
    static PackageManagementInstanceSpecMapping PackageManagementSpecMapping;
}

} // namespace pkgmgr
} // namespace ucm
} // namespace ara
