/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SD_SERVICEHANDLEFILTER_HPP
#define COM_SD_SERVICEHANDLEFILTER_HPP

#include "config/Service.hpp"
#include "sd/Service.hpp"

namespace com
{
namespace sd
{
inline namespace stub
{
class ServiceHandleFilter
{
public:
    ServiceHandleFilter(const FindServiceHandler& findServiceHandler,
                        SomeIpRequiredServiceInstanceContainer&& someIpRequiredServices,
                        const config::Service&)
        : findServiceHandler_(findServiceHandler), someIpRequiredServices_(std::move(someIpRequiredServices))
    {
    }

    void operator()(ServiceHandleContainer, FindServiceHandle findServiceHandle)
    {
        return findServiceHandler_(FoundServiceHandles, findServiceHandle);
    }

    static ServiceHandleContainer Apply(const ServiceHandleContainer&,
                                        const SomeIpRequiredServiceInstanceContainer&,
                                        const config::Service&)
    {
        return FoundServiceHandles;
    }

    /** @brief Container which will always be returned. */
    static ServiceHandleContainer FoundServiceHandles;

private:
    FindServiceHandler findServiceHandler_;
    SomeIpRequiredServiceInstanceContainer someIpRequiredServices_;
};

} // namespace stub
} // namespace sd
} // namespace com

#endif // COM_SD_SERVICEHANDLEFILTER_HPP
