/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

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
