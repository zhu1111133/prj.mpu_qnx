
#include "config/InstanceSpecCfg.hpp"
#include "esminterface_factory.h"

namespace com {
namespace bosch {
namespace wave3 {
namespace esm {

EsmInterfaceInstanceSpecMapping::EsmInterfaceInstanceSpecMapping()
{
}

void EsmInterfaceInstanceSpecMapping::Init()
{
    static EsmInterfaceInstanceSpecMapping EsmInterfaceSpecMapping;
}

} // namespace esm
} // namespace wave3
} // namespace bosch
} // namespace com
