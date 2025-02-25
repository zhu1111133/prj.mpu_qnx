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
 * \\file  svi_soceventdata_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for Svi_SocEventData
 *
 */
#ifndef RB_DIAG_SVI_SOCEVENTDATA_PROXY_INCLUDED
#define RB_DIAG_SVI_SOCEVENTDATA_PROXY_INCLUDED

#include "ara/com/ProxyMethod.hpp"
//#include "ara/core/instance_specifier.h"
#include "ara/com/types.h"
#include "ara/core/result.h"


//extern int Svi_SocEventDataProxy_proxy_mock_flag;
//extern int Svi_SocEventDataProxy_proxy_find_mock_flag;
//int Svi_SocEventDataProxy_proxy_find_mock_flag = 1;


//using namespace ::rb::diag::proxy;

using EventID_type = enum class EventID_type:uint16_t {
	FAULT_Main_SOC_Load_High = 0xF0u,
	FAULT_Slave_SOC_Load_High
};

using EventStatus_type = enum class EventStatus_type:uint8_t {
                            FAULT_STATUS_PASSED, 
                            FAULT_STATUS_FAILED, 
                            FAULT_STATUS_PREPASSED, 
                            FAULT_STATUS_PREFAILED, 
                            FAULT_STATUS_MAXVALUE
};


namespace rb
{
namespace diag
{
namespace proxy
{

/** Output structure for setEventStatus. **/
using OutputsetEventStatus = struct OutputsetEventStatus {
	uint8_t err_code;		 
};



namespace methods
{
using SetEventStatus = ara::com::ProxyMethod<OutputsetEventStatus, EventID_type, EventStatus_type>;
//using SetEventStatusVector = ara::com::ProxyMethodFireForget<Vector_EventListItem>;
} // namespace methods



class Svi_SocEventDataProxy /*: private ::com::service_deployment::Proxy*/
{
    // using BaseClass = ::com::service_deployment::Proxy;

public:
    /**
     * @brief The Proxy's HandleType.
     */
    using HandleType = ::com::ServiceHandle;

    /**
     * @brief Construct the proxy with a handle.
     *
     * @param handle The identification of the service the proxy should represent,
     * obtained via (Start-)FindService.
     *
     * @remark
     * @ID{[SWS_CM_00131]}
     */
    explicit Svi_SocEventDataProxy(const HandleType& handle){}

    /**
     * @brief Destructor.
     */
    ~Svi_SocEventDataProxy(){}

    /**
     * @brief Find the available services.
     *
     * FindService is a "one-shot" synchronous find request, which reports the available services at the time of the request.
     *
     * @param instance Which instance of the service to be requested, wildcards may be given (i.e. ara::com::InstanceIdentifier::Any).
     * Default value is wildcard.
     *
     * @return A Result struct encapsulating a list of of matching service instances, in case the find request executed succesfully.
     * In case errors occurs during find request, a result containing an error code will be returned.
     *
     * @ID{[SWS_CM_00122]}
     */
    // static ara::core::Result<ara::com::ServiceHandleContainer<HandleType>> FindService(
    //     ara::com::InstanceIdentifier instance =
    //     ara::com::InstanceIdentifier::Any);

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
 #if 0
    static ara::core::Result<ara::com::ServiceHandleContainer<HandleType>> FindService(
        ara::core::InstanceSpecifier instance)
        {
            ara::com::ServiceHandleContainer<HandleType> t;
            if (Svi_SocEventDataProxy_proxy_mock_flag == 1)
            {
                HandleType a;
                t.push_back(a);
            }
            ara::core::Result<ara::com::ServiceHandleContainer<HandleType>> res{t};
            return res;
        }
#endif
    /**
     * @brief Start to find the available services.
     *
     * StartFindService allows the registration of a handler, which gets called anytime the service availability changes.
     *
     * @param handler This handler gets called any time the service availability of the services matching the given
     * instance criteria changes. The middleware will continuously monitor
     * the availability of the services and call the handler on any change.
     *
     * @param instance Which instance of the service to be requested, wildcards may be given (i.e. ara::com::InstanceIdentifier::Any).
     * Default value is wildcard.
     *
     * @return A Result struct encapsulating a handle for this request, which shall be used to stop the availability monitoring
     * and related firing of the given handler (see StopFindService()).
     * In case errors occur during request, a Result containing an error code will be returned.
     *
     * @ID{[SWS_CM_00123]}
     */
    static ara::core::Result<ara::com::FindServiceHandle> StartFindService(
        ara::com::FindServiceHandler<Svi_SocEventDataProxy::HandleType> handler,
        ara::com::InstanceIdentifier instance)
        {
            //printf("%s:%d, Svi_SocEventDataProxy_proxy_find_mock_flag:%d\n", __func__, __LINE__, Svi_SocEventDataProxy_proxy_find_mock_flag);
            //printf("%s:%d, StartFindService enter \n", __func__, __LINE__);
            ara::com::ServiceHandleContainer<HandleType> s;
	#if 0
            if (Svi_SocEventDataProxy_proxy_find_mock_flag == 1)
            {
                printf(":%s:%d\n", __func__, __LINE__);
                HandleType a;
                s.push_back(a);
            }
            else if (Svi_SocEventDataProxy_proxy_find_mock_flag == 2)
            {
                printf(":%s:%d\n", __func__, __LINE__);
                HandleType a;
                s.push_back(a);
                HandleType a11;
                s.push_back(a11);
            }
	#else
			printf(":%s:%d\n", __func__, __LINE__);
			HandleType a;
			s.push_back(a);
			HandleType a11;
			s.push_back(a11);

	#endif

            ara::com::FindServiceHandle t;
            handler(s, t);
            ara::core::Result<ara::com::FindServiceHandle> res{t};
            return res;
        }

    /**
     * @brief Start to find the available services.
     *
     * StartFindService allows the registration of a handler, which gets called anytime the service availability changes.
     *
     * @param handler This handler gets called any time the service availability of the services matching the given
     * instance criteria changes. The middleware will continuously monitor
     * the availability of the services and call the handler on any change.
     *
     * @param specifier Which instance(s) of the service to be requested.
     *
     * @return A Result struct encapsulating a handle for this request, which shall be used to stop the availability monitoring
     * and related firing of the given handler (see StopFindService()).
     * In case errors occur during request, a Result containing an error code will be returned.
     *
     * @ID{[SWS_CM_00623]}
     */
 #if 0
    static ara::core::Result<ara::com::FindServiceHandle> StartFindService(
        ara::com::FindServiceHandler<Svi_SocEventDataProxy::HandleType> handler,
        ara::core::InstanceSpecifier instance)
        {
            ara::com::FindServiceHandle t;
            ara::core::Result<ara::com::FindServiceHandle> res{t};
            return res;
        }
#endif

    /**
     * @brief Method to stop finding service request.
     *
     * @ID{[SWS_CM_00125]}
     */
    // using BaseClass::StopFindService;

    /* Methods */
    methods::SetEventStatus setEventStatus{};
    //methods::SetEventStatusVector setEventStatusVector{};

};

} // namespace proxy
} // namespace diag
} // namespace rb


#endif
