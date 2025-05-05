#ifndef _FAULT_INJECTION_H_
#define _FAULT_INJECTION_H_ /*PRQA S 5003, 0204, 4117 EOF*/

#include <string>

#include "Object.h"

namespace bosch {
namespace hwmonitor {
namespace injection {
enum class ReturnVal : uint32_t{
    OK,
    Failed,
    Unsupported,
    OutOfRange,
};
class FaultInjection : public common::HWMObject
{
public:
    FaultInjection(uint32_t moduleId, uint32_t submoduleId, const std::string &ctxDesc);
    ~FaultInjection() override = default;

    virtual bool initialize() { return true; }
    virtual void release() {}

    virtual ReturnVal checkModuleId(uint32_t idx);

    virtual ReturnVal handle(uint32_t idx) = 0;

protected:
    inline uint32_t getModuleId(uint32_t idx) /* PRQA S 4212 EOF #RB_DEVIATION_PJ-W3_qacpp_4212 */
    {
        return ((idx >> 16) & 0xFF);
    }

    inline uint32_t getSubModuleId(uint32_t idx)
    {
        uint32_t c = (idx >> 8) & 0xFFu;
        return ((c >> 2) & 0xFFu);
    }

    inline uint32_t getErrorLevel(uint32_t idx)
    {
        uint32_t c = (idx >> 8) & 0xFF;
        return (c & 0x3);
    }

    inline uint32_t getTestcaseIndex(uint32_t idx)
    {
        return (idx & 0xFF);
    }

protected:
    uint32_t _moduleId;
    uint32_t _submoduleId;
    DISABLE_COPY(FaultInjection)
};
} // namespace injection
} // namespace hwmonitor
} // namespace bosch

#endif // _FAULT_INJECTION_H_
