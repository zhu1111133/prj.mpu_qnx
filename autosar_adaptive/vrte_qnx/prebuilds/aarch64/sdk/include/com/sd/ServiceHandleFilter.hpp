//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_SD_SERVICEHANDLEFILTER_HPP
#define COM_SD_SERVICEHANDLEFILTER_HPP

#include "config/Service.hpp"
#include "sd/Service.hpp"

namespace com
{
namespace sd
{
class ServiceHandleFilter
{
public:
    /**
     * @brief Constructor.
     */
    ServiceHandleFilter(const FindServiceHandler& findServiceHandler,
                        SomeIpRequiredServiceInstanceContainer&& someIpRequiredServices,
                        const char* interfaceName)
        : findServiceHandler_(findServiceHandler),
          someIpRequiredInstances_(std::move(someIpRequiredServices)),
          interfaceName_(interfaceName)
    {
    }

    /**
     * @brief Call operator.
     *
     * This function intercepts the found service handles returned by the SD client and filters them
     * according to service versioning.
     *
     * @param serviceHandles The unfiltered service handles.
     * @param findServiceHandle The find service handle.
     */
    void operator()(ServiceHandleContainer serviceHandles, FindServiceHandle findServiceHandle)
    {
        return findServiceHandler_(Apply(serviceHandles, someIpRequiredInstances_, interfaceName_), findServiceHandle);
    }

    /**
     * @brief Filter the found service handles.
     *
     * @param serviceHandles The found service handles.
     * @param requestedVersionedInstances The requested required versioned instances.
     * @param serviceCfg The configuration of the service.
     * @return ServiceHandleContainer The filtered
     */
    static ServiceHandleContainer Apply(const ServiceHandleContainer& serviceHandles,
                                        const SomeIpRequiredServiceInstanceContainer& someIpRequiredServiceInstances,
                                        const char* interfaceName);

private:
    /** @brief The find service handler given by the user. */
    FindServiceHandler findServiceHandler_;
    /** @brief List of required SOME/IP service instances, which were required. */
    SomeIpRequiredServiceInstanceContainer someIpRequiredInstances_;
    /** @brief Interface name required to perform additional searches in the Flatbuffer in case of InstanceIdentifier
     * Any or in case of InstanceSpecifier.*/
    const char* interfaceName_;
};

} // namespace sd
} // namespace com

#endif // COM_SD_SERVICEHANDLEFILTER_HPP
