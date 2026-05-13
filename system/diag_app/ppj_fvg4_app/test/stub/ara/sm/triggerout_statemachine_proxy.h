#ifndef ARA_SM_TRIGGEROUT_STATEMACHINE_PROXY_H_
#define ARA_SM_TRIGGEROUT_STATEMACHINE_PROXY_H_

#include <cstdint>

namespace ara {
namespace sm {
namespace proxy {

class TriggerOut_StateMachineProxy {
public:
    struct HandleType {
        const char* ToString() const
        {
            return "stub";
        }
    };

    explicit TriggerOut_StateMachineProxy(const HandleType&) {}
};

} // namespace proxy
} // namespace sm
} // namespace ara

#endif // ARA_SM_TRIGGEROUT_STATEMACHINE_PROXY_H_
