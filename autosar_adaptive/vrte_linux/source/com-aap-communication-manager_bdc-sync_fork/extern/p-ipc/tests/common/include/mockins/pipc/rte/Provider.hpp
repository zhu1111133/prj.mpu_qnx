/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_RTE_PROVIDER_HPP
#define PIPC_RTE_PROVIDER_HPP

#include "mocks/pipc/pub_sub/Mock_PublisherPtmpLayer.hpp"
// #include "pipc/protocol/DefaultLayer.hpp"
#include "pipc/rte/ProviderEndpoint.hpp"
#include "pipc/utils/Mutex.hpp"
#include "pipc/utils/Tags.hpp"

namespace pipc
{
namespace rte
{
template<size_t NUsers, typename TAppLayer = protocol::DefaultLayer, typename TAppPtmpLayer = protocol::DefaultLayer>
// using Provider = mock::Mock_Provider<NUsers, TAppLayer, TAppPtmpLayer>;
class Provider
{
public:
    using Mutex = utils::Mutex;

    Provider() : mock_PublisherPtmpLayer(){};

    /** @brief Shortcut to get the app layer. */
    constexpr TAppPtmpLayer& getAppLayer()
    {
        return mock_PublisherPtmpLayer;
    }

    /** @brief Members, which are required by some tests. */
    pub_sub::mock::Mock_PublisherPtmpLayer mock_PublisherPtmpLayer;
    rte::ProviderEndpoint<NUsers> endpoint_;
    Mutex mutex_;
};

} // namespace rte
} // namespace pipc

#endif // PIPC_RTE_PROVIDER_HPP
