#ifndef _HWM_EPL_FAULT_INJECTION_H_
#define _HWM_EPL_FAULT_INJECTION_H_/*PRQA S 5003, 4050, 0204 EOF*/

#include <vector>
#include "FaultInjection.h"

namespace bosch {
namespace hwmonitor {
namespace injection {
class EplFaultInjection : public FaultInjection
{
public:
    struct Error
    {
        Error() : errorCode(0), attribute(0)
        {}

        Error(uint32_t code, uint32_t attr, const std::string &info)
        : errorCode(code), attribute(attr), desc(info)
        {}
        uint32_t errorCode;
        uint32_t attribute;
        std::string desc;
    };
    using Errors = std::vector<Error>;

public:
    EplFaultInjection(uint32_t moduleId, uint32_t submoduleId, uint16_t reportId, const Errors &errors);

    ~EplFaultInjection() override = default;

    bool initialize() override;
    void release() override;

    ReturnVal handle(uint32_t idx) override;

private:
    uint16_t _reportId;
    Errors _errors;

    DISABLE_COPY(EplFaultInjection)
};

} // namespace injection
} // namespace hwmonitor
} // namespace bosch

#endif // _HWM_EPL_FAULT_INJECTION_H_
