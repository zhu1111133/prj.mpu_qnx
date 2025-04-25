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
 * \\file  sysinfointerface_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for SysInfoInterface
 *
 */
#ifndef COM_BOSCH_WAVE3_SYSINFO_SYSINFOINTERFACE_PROXY_INCLUDED
#define COM_BOSCH_WAVE3_SYSINFO_SYSINFOINTERFACE_PROXY_INCLUDED


#include "com/bosch/wave3/sysinfo/sysinfointerface_common.h"
#include "ara/com/types.h"
#include "ara/core/future.hpp"
#include "ara/core/instance_specifier.h"

extern int proxy_mock_flag_1;
namespace com
{
class ServiceHandle {
};
} // namespace com

namespace com
{
namespace bosch
{
namespace wave3
{
namespace sysinfo
{
namespace proxy
{

namespace events
{
template<typename SampleType_T>
class ProxyEvent {
};

using SysInfoEvent = ProxyEvent<SysInfo>;

} // namespace events

namespace methods
{
using GetSysInfo = ara::com::ProxyMethod<OutputGetSysInfo>;
using GetSparePartNumber = ara::com::ProxyMethod<OutputGetSparePartNumber>;
using SetSparePartNumber = ara::com::ProxyMethod<OutputSetSparePartNumber, string>;
using GetEcuSerialNumber = ara::com::ProxyMethod<OutputGetEcuSerialNumber>;
using SetEcuSerialNumber = ara::com::ProxyMethod<OutputSetEcuSerialNumber, string>;
using GetVinDataIdentifier = ara::com::ProxyMethod<OutputGetVinDataIdentifier>;
using SetVinDataIdentifier = ara::com::ProxyMethod<OutputSetVinDataIdentifier, string>;
using GetProductPartNumber = ara::com::ProxyMethod<OutputGetProductPartNumber>;
using SetProductPartNumber = ara::com::ProxyMethod<OutputSetProductPartNumber, string>;
using GetProductSerialNumber = ara::com::ProxyMethod<OutputGetProductSerialNumber>;
using SetProductSerialNumber = ara::com::ProxyMethod<OutputSetProductSerialNumber, string>;
using GetHardwareNumber = ara::com::ProxyMethod<OutputGetHardwareNumber>;
using SetHardwareNumber = ara::com::ProxyMethod<OutputSetHardwareNumber, string>;
using GetByDID = ara::com::ProxyMethod<OutputGetByDID, string>;
using SetByDID = ara::com::ProxyMethod<OutputSetByDID, string, UNION_Type>;
using GetUpdateInfo = ara::com::ProxyMethod<OutputGetUpdateInfo>;
} // namespace methods



class SysInfoInterfaceProxy
{
    // using BaseClass = ::com::service_deployment::Proxy;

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
    explicit SysInfoInterfaceProxy(const HandleType& handle)
    {

    }

    /**
     * @brief Destructor.
     */
    ~SysInfoInterfaceProxy()
    {

    }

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
    static ara::core::Result<ara::com::ServiceHandleContainer<HandleType>> FindService(
        ara::core::InstanceSpecifier instance)
        {
            ara::com::ServiceHandleContainer<HandleType> t;
            return ara::core::Result<ara::com::ServiceHandleContainer<HandleType>>(t);
        }

    static ara::core::Result<ara::com::ServiceHandleContainer<HandleType>> FindService(
        ara::com::InstanceIdentifier instance)
        {
            ara::com::ServiceHandleContainer<HandleType> t;
            if (proxy_mock_flag_1 == 1)
            {
                HandleType a;
                t.push_back(a);
            }
            if (proxy_mock_flag_1 == 2)
            {
                return ara::core::Result<ara::com::ServiceHandleContainer<HandleType>>::FromError(ara::core::MakeErrorCode(
                                    static_cast<ara::core::optional_errc>(1U), 0));
            }

            ara::core::Result<ara::com::ServiceHandleContainer<HandleType>> res{t};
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
     * @param instance Which instance of the service to be requested, wildcards may be given (i.e. ara::com::InstanceIdentifier::Any).
     * Default value is wildcard.
     *
     * @return A Result struct encapsulating a handle for this request, which shall be used to stop the availability monitoring
     * and related firing of the given handler (see StopFindService()).
     * In case errors occur during request, a Result containing an error code will be returned.
     *
     * @ID{[SWS_CM_00123]}
     */
    // static ara::core::Result<ara::com::FindServiceHandle> StartFindService(
    //     ara::com::FindServiceHandler<SysInfoInterfaceProxy::HandleType> handler,
    //     ara::com::InstanceIdentifier instance =
    //     ara::com::InstanceIdentifier::Any);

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
    // static ara::core::Result<ara::com::FindServiceHandle> StartFindService(
    //     ara::com::FindServiceHandler<SysInfoInterfaceProxy::HandleType> handler,
    //     ara::core::InstanceSpecifier instance);

    /**
     * @brief Method to stop finding service request.
     *
     * @ID{[SWS_CM_00125]}
     */
    // using BaseClass::StopFindService;

    // /* Events */
    // events::SysInfoEvent SysInfoEvent{};
    // /* Methods */
    // methods::GetSysInfo GetSysInfo{};
    // methods::GetSparePartNumber GetSparePartNumber{};
    // methods::SetSparePartNumber SetSparePartNumber{};
    // methods::GetEcuSerialNumber GetEcuSerialNumber{};
    // methods::SetEcuSerialNumber SetEcuSerialNumber{};
    // methods::GetVinDataIdentifier GetVinDataIdentifier{};
    // methods::SetVinDataIdentifier SetVinDataIdentifier{};
    // methods::GetProductPartNumber GetProductPartNumber{};
    // methods::SetProductPartNumber SetProductPartNumber{};
    // methods::GetProductSerialNumber GetProductSerialNumber{};
    // methods::SetProductSerialNumber SetProductSerialNumber{};
    // methods::GetByDID GetByDID{};  
    // methods::SetByDID SetByDID{};  
    // methods::GetUpdateInfo GetUpdateInfo{};

      virtual ara::core::Future<OutputGetEcuSerialNumber> GetEcuSerialNumber()
      {
          return ara::core::Future<OutputGetEcuSerialNumber>();
      }
    //   virtual ara::core::Future<OutputSetEcuSerialNumber> SetEcuSerialNumber(const string input0) = 0;
      virtual ara::core::Future<OutputGetVinDataIdentifier> GetVinDataIdentifier()
      {
          return ara::core::Future<OutputGetVinDataIdentifier>();
      }

};

} // namespace proxy
} // namespace sysinfo
} // namespace wave3
} // namespace bosch
} // namespace com


#endif
