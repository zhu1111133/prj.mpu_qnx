/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SD_GATEWAYCLIENT_HPP
#define COM_SD_GATEWAYCLIENT_HPP

#include "Client.hpp"

#include "gmock/gmock.h"

namespace com
{
namespace sd
{
inline namespace mockin
{
class GatewayClient : public Client
{
public:
    using BaseClass = Client;

    template<typename T0>
    GatewayClient(T0&& arg0,
                  const NetworkBindingEnum& binding,
                  const pipc::session::ProviderId&,
                  pipc::transport::Port port,
                  pipc::rte::IRuntime& runtime)
        : BaseClass(std::forward<T0>(arg0), binding, port, runtime)
    {
    }
};

} // namespace mockin
} // namespace sd
} // namespace com

#endif // COM_SD_GATEWAYCLIENT_HPP
