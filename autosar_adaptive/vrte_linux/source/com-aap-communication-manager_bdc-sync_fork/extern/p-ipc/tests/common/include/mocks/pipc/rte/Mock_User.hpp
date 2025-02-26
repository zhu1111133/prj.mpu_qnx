/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_RTE_MOCK_USER_HPP
#define PIPC_RTE_MOCK_USER_HPP

#include "pipc/protocol/DefaultLayer.hpp"
#include "pipc/utils/Tags.hpp"

#include <gmock/gmock.h>
#include <mutex>

namespace pipc
{
namespace rte
{
namespace mock
{
/** @brief Mock of the Provider interface. */
template<typename TAppLayer = protocol::DefaultLayer>
class Mock_User
{
public:
    using Mutex = std::mutex;

    Mock_User()
    {
        // Suppress warnings about doRegistration and doUnregistration,
        // as this is sometimes called in constructors
        EXPECT_CALL(*this, doRegistration).Times(testing::AnyNumber());
        EXPECT_CALL(*this, doUnregistration).Times(testing::AnyNumber());
    }

    Mutex& getMutex()
    {
        return mutex_;
    }

    MOCK_METHOD0_T(getAppLayer, TAppLayer&());
    MOCK_METHOD0_T(doRegistration, void());
    MOCK_METHOD0_T(doUnregistration, void());
    MOCK_METHOD0_T(isConnected, bool());

    /** @brief Members, which are required for testing and we don't want to mock. */
    Mutex mutex_;
};

} // namespace mock
} // namespace rte
} // namespace pipc

#endif // PIPC_RTE_MOCK_USER_HPP
