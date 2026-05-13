#ifndef ARA_DIAG_INTERNAL_SESSIONCONTROL_PROXY_H_
#define ARA_DIAG_INTERNAL_SESSIONCONTROL_PROXY_H_

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#include "ara/com/types.h"

namespace ara {
namespace diag {
namespace internal {
namespace proxy {

class SessionControlProxy {
public:
    struct HandleType {
        struct InstanceIdType {
            std::string ToString() const
            {
                return std::string{"1"};
            }
        };

        InstanceIdType GetInstanceId() const
        {
            return InstanceIdType{};
        }
    };

    class StartFindServiceResult {
    public:
        bool HasValue() const
        {
            return true;
        }

        ara::com::FindServiceHandle Value() const
        {
            return ara::com::FindServiceHandle{};
        }
    };

    explicit SessionControlProxy(const HandleType&) {}

    void SetProgrammingSession(std::uint16_t) {}

    template <typename Callback>
    static StartFindServiceResult StartFindService(Callback&& callback, const ara::com::InstanceIdentifier&)
    {
        ara::com::ServiceHandleContainer<HandleType> handles{};
        handles.emplace_back(HandleType{});
        callback(std::move(handles), ara::com::FindServiceHandle{});
        return StartFindServiceResult{};
    }

    static void StopFindService(const ara::com::FindServiceHandle&) {}
};

} // namespace proxy
} // namespace internal
} // namespace diag
} // namespace ara

#endif // ARA_DIAG_INTERNAL_SESSIONCONTROL_PROXY_H_