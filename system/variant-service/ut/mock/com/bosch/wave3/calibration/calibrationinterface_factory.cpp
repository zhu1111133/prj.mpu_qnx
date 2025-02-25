
#include "config/InstanceSpecCfg.hpp"
#include "calibrationinterface_factory.h"

namespace com {
namespace bosch {
namespace wave3 {
namespace calibration {

CalibrationInterfaceInstanceSpecMapping::CalibrationInterfaceInstanceSpecMapping()
{
}

void CalibrationInterfaceInstanceSpecMapping::Init()
{
    static CalibrationInterfaceInstanceSpecMapping CalibrationInterfaceSpecMapping;
}

} // namespace calibration
} // namespace wave3
} // namespace bosch
} // namespace com
