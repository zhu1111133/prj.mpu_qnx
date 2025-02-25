#ifndef _HWMON_EPL_REPORTER_H_
#define _HWMON_EPL_REPORTER_H_ /*PRQA S 5003, 0204 EOF*/

#include "Object.h"

namespace bosch {
namespace hwmonitor {
namespace common {

class EPLReporter : public HWMObject
{
public:
    explicit EPLReporter(uint16_t reportId);
    ~EPLReporter() override = default;

    int32_t report(uint32_t code, uint32_t attr = 0);

protected:
    uint32_t getTimestamp();

private:
    uint16_t _reportId;
    EPLReporter() = delete;
    DISABLE_COPY(EPLReporter)
};


} // namespace common
} // namespace hwmonitor
} // namespace bosch

#endif // _HWMON_EPL_REPORTER_H_
