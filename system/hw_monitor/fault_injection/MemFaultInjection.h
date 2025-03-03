#ifndef _MEM_FAULT_INJECTION_H_
#define _MEM_FAULT_INJECTION_H_ /*PRQA S 5003, 0204 EOF*/
#include "FaultInjection.h"

namespace bosch {
namespace hwmonitor {
namespace injection {

class MemFaultInjection : public FaultInjection
{
public:
    explicit MemFaultInjection(uint64_t block, uint32_t count); //default cfg as :block= 10485760u,count = 2584--> 10M * 2584 = 25,840M
    ~MemFaultInjection() override = default;

    ReturnVal handle(uint32_t idx) override;

private:
    uint64_t _block;
    uint32_t _count;

    DISABLE_COPY(MemFaultInjection)
};

} // namespace injection
} // namespace hwmonitor
} // namespace bosch

#endif // _MEM_FAULT_INJECTION_H_
