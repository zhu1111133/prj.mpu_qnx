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
extern int sub_status_mock;
extern int proxy_mock_IncDataAsync;

using vector_uint8_t = std::vector<uint8_t>;

using IncData = struct IncData {
                   uint8_t origin;
                   std::string channel;
                   int32_t msg_status;
                   uint8_t msg_id;
                   vector_uint8_t msg_data;
                   int32_t inc_status;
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

    ara::core::Result<void> SetReceiveHandler(ara::com::EventReceiveHandler handler)
    {
        handler();
        return ara::core::Result<void>();
    }

    template <typename F>
    ara::core::Result<void> GetNewSamples(F&& f)
    {
        ara::com::SamplePtr<const IncData> t = std::make_unique<IncData>();
        f(std::move(t));
        return ara::core::Result<void>();

    }
    ara::com::SubscriptionState GetSubscriptionState() const
    {
        if(sub_status_mock == 0) return ara::com::SubscriptionState::kSubscribed;
        else if(sub_status_mock == 1) return ara::com::SubscriptionState::kNotSubscribed;
        else if(sub_status_mock == 2) return ara::com::SubscriptionState::kSubscriptionPending;
        else return  ara::com::SubscriptionState::kerror;
    }
};

class EventIncStatus
{
public:
    ara::core::Result<void> Subscribe(std::size_t maxSampleCount)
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
        if (proxy_mock_IncDataAsync == 1) {
            OutputMethodSendIncDataSync t;
            t.res = 1;
            ara::core::Future<OutputMethodSendIncDataSync> res;
            res.set_value(t);
            return res;
        }
        if (proxy_mock_IncDataAsync == 0) {
            OutputMethodSendIncDataSync t;
            t.res = 0;
            ara::core::Future<OutputMethodSendIncDataSync> res;
            res.set_value(t);
            return res;
        }
        return ara::core::Future<OutputMethodSendIncDataSync>();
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
