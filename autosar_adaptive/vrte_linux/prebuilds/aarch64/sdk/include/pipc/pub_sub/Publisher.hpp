/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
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
    inline void send(const T& value)
    {
        std::lock_guard<Mutex> lock{this->mutex_};
        send(value, utils::NoLock{});
    }

    /**
     * @brief Send data to all subscribers.
     * 
     * Variant without locking the mutex.
     */
    inline void send(const T& value, utils::NoLock)
    {
        if (EXPECT_UNLIKELY(!this->isOffering()))
        {
            PIPC_LOG_ERROR() << "Publisher: Cannot send while not offering." << std::endl;
            return;
        }

        this->getAppLayer().sendData(endpoint_, value, this->isOffering());
    }
};

} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_PUBLISHER_HPP
