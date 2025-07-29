#include "ara/com/types.h"

template<typename proxyType>
std::shared_ptr<proxyType> AsyncFindProxyInTime(ara::com::InstanceIdentifier instanceID,
                                                ara::com::FindServiceHandle& f_handle,
                                                uint32_t secondsToWait = 5u)
{
    std::shared_ptr<proxyType> res;
    std::condition_variable cond;

    auto f_handle_result = proxyType::StartFindService(
        [&](ara::com::ServiceHandleContainer<typename proxyType::HandleType> handles, ara::com::FindServiceHandle) {
            INFO_PRINTF("AsyncFindProxyInTime - Callback from StartFindService handles.size = %d \n", handles.size());

            if (handles.size() > 0)
            {
                for (auto it = handles.begin(); it != handles.end(); ++it)
                {
                    if (it->GetInstanceId() == instanceID)
                    {
                        res = std::make_shared<proxyType>(*it);
                        break;
                    }
                }

                if (!res)
                {
                    INFO_PRINTF("AsyncFindProxyInTime - Did not find Service with instance ID : %s \n",
                                instanceID.ToString().data());
                }
                else
                {
                    if (secondsToWait > 0)
                    {
                        cond.notify_one();
                    }
                }
            }
        },
        instanceID);

    if (f_handle_result.HasValue())
    {
        f_handle = f_handle_result.Value();
    }

    std::mutex mtx;
    std::unique_lock<std::mutex> guard(mtx);
    if (cond.wait_for(guard, std::chrono::seconds(secondsToWait)) == std::cv_status::timeout)
    {
        INFO_PRINTF("AsyncFindProxyInTime - Timeout(%d secs) on finding Service with instance ID : %s\n",
                    secondsToWait,
                    instanceID.ToString().data());
    }

    return res;
}
