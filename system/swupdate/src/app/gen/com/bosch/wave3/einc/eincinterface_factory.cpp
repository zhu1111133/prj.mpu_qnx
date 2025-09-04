
#include "config/InstanceSpecCfg.hpp"
#include "eincinterface_factory.h"

namespace com {
namespace bosch {
namespace wave3 {
namespace einc {

EincInterfaceInstanceSpecMapping::EincInterfaceInstanceSpecMapping()
{
}

void EincInterfaceInstanceSpecMapping::Init()
{
    static EincInterfaceInstanceSpecMapping EincInterfaceSpecMapping;
}

} // namespace einc
} // namespace wave3
} // namespace bosch
} // namespace com
