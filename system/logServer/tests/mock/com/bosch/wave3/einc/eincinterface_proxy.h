/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
*/
/**
 * \\file  eincinterface_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for EincInterface
 *
 */
#ifndef COM_BOSCH_WAVE3_EINC_EINCINTERFACE_PROXY_INCLUDED
#define COM_BOSCH_WAVE3_EINC_EINCINTERFACE_PROXY_INCLUDED

#include <vector>
#include <string>
#include <stdint.h>
#include <functional>
#include <memory>
#include "ara/log/logger.h"
#include "ara/com/types.h"
#include "ara/core/result.h"
#include "ara/core/future.hpp"

extern int proxy_mock_flag;
extern int proxy_mock_incData_flag;
extern int proxy_mock_incStatus_flag;
extern int proxy_mock_MethodSendIncDataSync_not_success_flag;

using vector_uint8_t = std::vector<uint8_t>;

using IncData = struct IncData {
                   uint8_t origin;
                   std::string channel;
                   int32_t msg_status;
                   uint8_t msg_id;
                   vector_uint8_t msg_data;
                 };
using IncStatus = struct IncStatus {
                     int32_t inc_status;
                   };

namespace com
{
namespace bosch
{
namespace wave3
{
namespace einc
{
using OutputMethodSendIncDataSync = struct OutputMethodSendIncDataSync {
        int32_t res;
    };
namespace proxy
{

namespace events
{
class EventIncData
{
public:
    ara::core::Result<void> Subscribe(std::size_t maxSampleCount)
    {
        return ara::core::Result<void>();
    }
    
    ara::core::Result<void> Unsubscribe()
    {
        return ara::core::Result<void>();
    }

    ara::core::Result<void> SetReceiveHandler(ara::com::EventReceiveHandler handler)
    {
        handler();
        return ara::core::Result<void>();
    }

    template <typename F>
    ara::core::Result<void> GetNewSamples(F&& f)
    {
        if (proxy_mock_incData_flag == 1)
        {
            return ara::core::Result<void>::FromError(ara::core::MakeErrorCode(
                                static_cast<ara::core::optional_errc>(1U), 0));
        }
        ara::com::SamplePtr<const IncData> t = std::make_unique<IncData>();
        f(std::move(t));
        return ara::core::Result<void>();
    }
    ara::com::SubscriptionState GetSubscriptionState() const
    {
        return ara::com::SubscriptionState::kSubscribed;
    }
};

class EventIncStatus
{
public:
    ara::core::Result<void> Subscribe(std::size_t maxSampleCount)
    {
        return ara::core::Result<void>();
    }
    
    ara::core::Result<void> Unsubscribe()
    {
        return ara::core::Result<void>();
    }

    ara::core::Result<void> SetReceiveHandler(ara::com::EventReceiveHandler handler)
    {
        handler();
        return ara::core::Result<void>();
    }

    template <typename F>
    ara::core::Result<void> GetNewSamples(F&& f)
    {
        if (proxy_mock_incStatus_flag == 1)
        {
            return ara::core::Result<void>::FromError(ara::core::MakeErrorCode(
                                static_cast<ara::core::optional_errc>(1U), 0));
        }
        ara::com::SamplePtr<const IncStatus> t = std::make_unique<IncStatus>();
        f(std::move(t));
        return ara::core::Result<void>();
    }
};

} // namespace events

namespace com
{
class ServiceHandle {
};
} // namespace com


class EincInterfaceProxy
{

public:
    /**
     * @brief The Proxy's HandleType.
     */
    using HandleType = com::ServiceHandle;

    /**
     * @brief Construct the proxy with a handle.
     *
     * @param handle The identification of the service the proxy should represent,
     * obtained via (Start-)FindService.
     *
     * @remark
     * @ID{[SWS_CM_00131]}
     */
    explicit EincInterfaceProxy(const HandleType& handle)
    {

    }

    /**
     * @brief Destructor.
     */
    ~EincInterfaceProxy() {}

    /**
     * @brief Find the available services.
     *
     * FindService is a "one-shot" synchronous find request, which reports the available services at the time of the request.
     *
     * @param specifier Which instance(s) of the service to be requested.
     *
     * @return A Result struct encapsulating a list of of matching service instances, in case the find request executed succesfully.
     * In case errors occurs during find request, a result containing an error code will be returned.
     *
     * @ID{[SWS_CM_00622]}
     */
    static ara::core::Result<ara::com::ServiceHandleContainer<HandleType>> FindService(
        ara::com::InstanceIdentifier instance)
        {
            ara::com::ServiceHandleContainer<HandleType> t;
            if (proxy_mock_flag == 1)
            {
                HandleType a;
                t.push_back(a);
            }
            if (proxy_mock_flag == 2)
            {
                return ara::core::Result<ara::com::ServiceHandleContainer<HandleType>>::FromError(ara::core::MakeErrorCode(
                                    static_cast<ara::core::optional_errc>(1U), 0));
            }

            ara::core::Result<ara::com::ServiceHandleContainer<HandleType>> res{t};
            return res;
        }

    void MethodSendIncDataAsync(const uint8_t dest, const std::string channel, const uint8_t msg_id, const vector_uint8_t msg_data)
    {
        (void)dest;
        (void)channel;
        (void)msg_id;
        (void)msg_data;
    }

    ara::core::Future<OutputMethodSendIncDataSync> MethodSendIncDataSync(const uint8_t dest, const std::string channel, const uint8_t msg_id, const vector_uint8_t msg_data)
    {
        auto ret = ara::core::Future<OutputMethodSendIncDataSync>();
        OutputMethodSendIncDataSync data;
        if(1 == proxy_mock_MethodSendIncDataSync_not_success_flag)
        {
            data.res = 1;
            proxy_mock_MethodSendIncDataSync_not_success_flag = 0;
        }else
        {
            data.res = 0;
        }
        ret.set_value(data);
        return ret;
    }

    /* Events */
    events::EventIncData EventIncData{};
    events::EventIncStatus EventIncStatus{};
};

} // namespace proxy
} // namespace einc
} // namespace wave3
} // namespace bosch
} // namespace com


#endif
