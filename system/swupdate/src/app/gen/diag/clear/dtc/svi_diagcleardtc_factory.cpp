
#include "config/InstanceSpecCfg.hpp"
#include "svi_diagcleardtc_factory.h"

namespace diag {
namespace clear {
namespace dtc {

Svi_DiagClearDtcInstanceSpecMapping::Svi_DiagClearDtcInstanceSpecMapping()
{
}

void Svi_DiagClearDtcInstanceSpecMapping::Init()
{
    static Svi_DiagClearDtcInstanceSpecMapping Svi_DiagClearDtcSpecMapping;
}

} // namespace dtc
} // namespace clear
} // namespace diag
