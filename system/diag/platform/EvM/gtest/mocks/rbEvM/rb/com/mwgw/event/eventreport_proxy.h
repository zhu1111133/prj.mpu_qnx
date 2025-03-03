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
 * \\file  eventreport_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for eventReport
 *
 */
#ifndef RB_COM_MWGW_EVENT_EVENTREPORT_PROXY_INCLUDED
#define RB_COM_MWGW_EVENT_EVENTREPORT_PROXY_INCLUDED


#include <cstdint>


#include <functional>

#include "ara/com/types.h"
#include "ara/core/vector.h"
#include <ara/common/mock_aracomproxybase.h>
#include "impl_type_efaulteventid.h"
/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/

using EFaultEventStatus = enum class EFaultEventStatus:uint8_t {
                            FAULT_STATUS_PASSED = 0U,
                            FAULT_STATUS_FAILED,
                            FAULT_STATUS_PREPASSED,
                            FAULT_STATUS_PREFAILED,
                            FAULT_STATUS_INVALID
                        };



using FaultEventListItem = struct FaultEventListItem {
                              EFaultEventId FAULTEVENT_ID;
                              EFaultEventStatus FAULTEVENT_STATUS;
                            };

using vector_FaultEventListItem = ara::core::Vector<FaultEventListItem>;


namespace rb
{
namespace com
{
namespace mwgw
{
namespace event
{
namespace proxy
{
template <typename SampleType_T>

class Mock_IncEvent
{
public:
    MOCK_METHOD1_T(Subscribe, void(std::size_t));
    MOCK_METHOD1_T(GetNewSamples,
                   ara::core::Result<std::size_t>(std::function<void(ara::com::SamplePtr<SampleType_T const>)>));
    MOCK_METHOD1_T(SetReceiveHandler, void(std::function<void(void)>));
    MOCK_METHOD0_T(Unsubscribe, void());
    MOCK_METHOD0_T(UnsetSubscriptionStateChangeHandler, void());
    MOCK_METHOD0_T(GetSubscriptionState, ara::com::SubscriptionState());
    MOCK_METHOD0_T(Update, bool());
};




class EventReportProxy : public ara::common::AraComProxyBase
{
public:
    using FindServiceHandler = std::function<void(ara::com::ServiceHandleContainer<rb::com::mwgw::event::proxy::EventReportProxy::HandleType> f_container,
                       ara::com::FindServiceHandle f_handle)>;
    // /**
    //  * @brief The Proxy's HandleType.
    //  */
    // using HandleType = ::com::ServiceHandle;

    explicit EventReportProxy(const HandleType& handle)
    {
        std::ignore = handle;
    };

    static uint8_t StartFindService(FindServiceHandler handles, ara::com::InstanceIdentifier insIden)
    {
        return 0;
    };

    static  ara::core::Result<std::vector<HandleType>> FindService(ara::com::InstanceIdentifier insIden)
    {
        std::ignore = insIden;
        using HandleType = ara::common::AraComProxyBase::HandleType;
        std::vector<HandleType> handlers{HandleType(insIden)};
        return ara::core::Result(std::move(handlers));
        // return getInstance().FindServiceImpl();
    };

    /* Events */
    ::testing::NiceMock<Mock_IncEvent<vector_FaultEventListItem>> eventdata{};

};

} // namespace proxy
} // namespace event
} // namespace mwgw
} // namespace com
} // namespace rb


#endif
