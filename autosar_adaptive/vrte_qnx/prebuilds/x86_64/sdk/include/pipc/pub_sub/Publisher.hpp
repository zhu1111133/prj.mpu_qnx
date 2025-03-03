//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_PUB_SUB_PUBLISHER_HPP
#define PIPC_PUB_SUB_PUBLISHER_HPP

#include "PublisherBase.hpp"
#include "pipc/transport/Port.hpp"

namespace pipc
{
namespace pub_sub
{
/**
 * @brief Publisher for data of type T.
 *
 * @todo
 * Error handling when sending msgs.
 */
template<typename T>
class Publisher : public internal::PublisherBase<>
{
    using BaseClass = internal::PublisherBase<>;

public:
    /** @brief Constructor. */
    Publisher(const session::ProviderId& providerId, rte::IRuntime& runtime = rte::StandaloneRuntime::GetInstance())
        : BaseClass(providerId, runtime)
    {
    }

    /**
     * @brief Send data to all subscribers.
     */
    inline ReturnCode send(const T& value)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{this->mutex_};
        // clang-format on
        return send(value, utils::NoLock{});
    }

    /**
     * @brief Send data to all subscribers.
     *
     * Variant without locking the mutex.
     */
    inline ReturnCode send(const T& value, utils::NoLock)
    {
        if (EXPECT_UNLIKELY(!this->isOffering()))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Publisher: Cannot send while not offering." ;
            // clang-format on
            return ReturnCode::kServiceNotOffered;
        }

        return this->getAppLayer().sendData(endpoint_, value, this->isOffering());
    }
};

} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_PUBLISHER_HPP
