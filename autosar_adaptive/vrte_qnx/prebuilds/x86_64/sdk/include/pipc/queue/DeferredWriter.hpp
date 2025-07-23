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

#ifndef PIPC_QUEUE_DEFERREDWRITER_HPP
#define PIPC_QUEUE_DEFERREDWRITER_HPP

#include "pipc/queue/SpScOvQueue.hpp"

namespace pipc
{
namespace queue
{
/**
 * @brief Class for an object with deferred writing of type T.
 *
 * Useful building block for single writer single reader scenarios:
 * The variable is kept consistent by deferring write operations to the context
 * of the reader. It will be updated the next time the reader uses it.
 *
 * @todo
 * When we have an arena allocator in place, use a pointer instead of an
 * in-place buffer. The buffer is usually not required and just takes up
 * unnecessary space.
 */
template<typename T>
class DeferredWriter
{
public:
    /**
     * @brief Read the variable.
     *
     * Executes a pending write, if there is one, and then returns a reference
     * to the updated value.
     */
    inline const T& read()
    {
        if (EXPECT_LIKELY(buffer_.empty()))
        {
            return value_;
        }

        // HINT: Not checking for an empty queue, because this means the queue is used in
        // a multi consumer context, which would be UB for this class.
        T tmp{};
        static_cast<void>(buffer_.try_pop(tmp));
        value_ = std::move(tmp);
        return value_;
    }

    /**
     * @brief Copy assignment operator.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
    inline DeferredWriter<T>& operator=(const T& value)
    {
        write(value);
        return *this;
    }

    /**
     * @brief Move assignment operator.
     */
    inline DeferredWriter<T>& operator=(T&& value)
    {
        write(std::move(value));
        return *this;
    }

    /**
     * @brief Write to the variable.
     *
     * Places a new value into the write buffer.
     */
    template<typename... Args>
    void write(Args&&... args)
    {
        /* SpScOvQueue try_emplace always succeeds */
        static_cast<void>(buffer_.try_emplace(std::forward<Args>(args)...));
    }

private:
    /** @brief The value. */
    T value_{};
    /** @brief The write buffer. */
    SpScOvQueue<T, 1U, false> buffer_{};
};

} // namespace utils
} // namespace pipc

#endif // PIPC_QUEUE_DEFERREDWRITER_HPP
