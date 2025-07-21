//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// Copyright © 2024, ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_UTILS_FIXED_SIZE_QUEUE_HPP
#define COM_UTILS_FIXED_SIZE_QUEUE_HPP

#include "ara/com/com_error_domain.h"
#include "ara/core/result.h"
#include "com/ErrorHandler.hpp"
#include "utils/Logger.hpp"

#include <array>
#include <cstddef>
#include <utility>

namespace com
{
namespace utils
{
/**
 * @brief Class used to create a fixed size queue.
 *
 * @tparam T The type of the queue elements.
 * @tparam N The maximal number of queue elements.
 */
template<typename T, size_t N>
class FixedSizeQueue final
{
public:
    /** @brief Default constructor. */
    FixedSizeQueue() : queue_{}, elements_{0U}, front_{0U}, back_{0U}
    {
    }

    /** Return the first element. This method lead to undefined behavior if the queue is empty.*/
    T& front() noexcept
    {
        if (elements_ == 0U)
        {
            ErrorHandler::CriticalError("Queue is empty.");
        }
        return queue_[front_];
    }

    /** Return the last element. This method lead to undefined behavior if the queue is empty.*/
    T& back() noexcept
    {
        if (elements_ == 0U)
        {
            ErrorHandler::CriticalError("Queue is empty.");
        }
        return queue_[(N + back_ - 1U) % N];
    }

    /** Checks if the queue is empty. */
    bool empty() const noexcept
    {
        return (elements_ == 0U);
    }

    /** Returns the number of currently stored elements. */
    size_t size() const noexcept
    {
        return elements_;
    }

    /** Inserts element at the end. */
    ara::core::Result<void> push(const T& element)
    {
        return emplace(element);
    }

    /** Constructs element at the end. */
    template<typename... Args>
    ara::core::Result<void> emplace(Args&&... args)
    {
        if (elements_ < N)
        {
            new (&queue_[back_]) T(std::forward<Args>(args)...);
            back_ = (back_ + 1U) % N;
            elements_++;
            return ara::core::Result<void>::FromValue();
        }
        else
        {
            Logger::GetInstance().LogError() << "Queue is full, element can not be added.";
            return ara::core::Result<void>::FromError(ara::com::ComErrc::kCommunicationStackError);
        }
    }

    /** Removes the first element. */
    void pop()
    {
        if (elements_ != 0U)
        {
            queue_[front_].~T();
            front_ = (front_ + 1U) % N;
            elements_--;
        }
        else
        {
            Logger::GetInstance().LogError() << "Queue is empty, nothing to remove.";
        }
    }

private:
    /** @brief The fixed sized queue is implemented as an array. */
    std::array<T, N> queue_;
    /** @brief Number of currently stored elements in queue. */
    size_t elements_;
    /** @brief Index of the first element of the queue. */
    size_t front_;
    /** @brief Index of the last element of the queue. */
    size_t back_;
};

} // namespace utils
} // namespace com

#endif // COM_UTILS_FIXED_SIZE_QUEUE_HPP
