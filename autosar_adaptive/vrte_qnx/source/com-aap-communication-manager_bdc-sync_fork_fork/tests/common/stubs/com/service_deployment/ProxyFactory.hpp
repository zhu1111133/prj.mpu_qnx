/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SERVICE_DEPLOYMENT_PROXY_FACTORY_HPP
#define COM_SERVICE_DEPLOYMENT_PROXY_FACTORY_HPP

#include "com/Types.hpp"

// Dependent includes of the old factory
#include "serializer/ArgumentDeserializerCarrier.hpp"
#include "serializer/ArgumentSerializerCarrier.hpp"

namespace com
{
namespace service_deployment
{
inline namespace stub
{
template<NetworkBindingEnum NetworkBinding>
class ProxyFactory
{
    template<typename... TArgs>
    ProxyFactory(TArgs&&...)
    {
    }

    template<typename... TArgs>
    void createObjects(TArgs&&...)
    {
    }
};

} // namespace stub

template<NetworkBindingEnum NetworkBinding>
using ProxyFactory = stub::ProxyFactory<NetworkBinding>;

} // namespace service_deployment
} // namespace com

#endif // COM_SERVICE_DEPLOYMENT_PROXY_FACTORY_HPP
