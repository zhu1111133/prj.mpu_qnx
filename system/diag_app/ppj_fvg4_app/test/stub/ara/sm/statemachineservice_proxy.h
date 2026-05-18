#ifndef ARA_SM_STATEMACHINESERVICE_PROXY_H_
#define ARA_SM_STATEMACHINESERVICE_PROXY_H_

namespace ara {
namespace sm {
namespace proxy {

class StateMachineServiceProxy {
public:
    struct HandleType {
        const char* ToString() const
        {
            return "stub";
        }
    };

    explicit StateMachineServiceProxy(const HandleType&) {}
};

} // namespace proxy
} // namespace sm
} // namespace ara

#endif // ARA_SM_STATEMACHINESERVICE_PROXY_H_
