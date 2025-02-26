//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_RTE_MOCK_PROVIDER_HPP
#define PIPC_RTE_MOCK_PROVIDER_HPP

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
template<size_t NUsers = 1U, typename TAppLayer = protocol::DefaultLayer, typename TAppPtmpLayer = protocol::DefaultLayer>
class Mock_Provider
{
public:
    using Mutex = std::mutex;

    Mock_Provider()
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

    MOCK_METHOD0_T(getAppLayer, TAppPtmpLayer&());
    MOCK_METHOD0_T(doRegistration, void());
    MOCK_METHOD0_T(doUnregistration, void());
    MOCK_METHOD0_T(startOffer, ReturnCode());
    MOCK_METHOD0_T(stopOffer, ReturnCode());
    MOCK_METHOD0_T(isOffering, bool());

    /** @brief Members, which are required for testing and we don't want to mock. */
    Mutex mutex_;
};

} // namespace mock
} // namespace rte
} // namespace pipc

#endif // PIPC_RTE_MOCK_PROVIDER_HPP
