/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_UTILS_TRIVIALOPTIONAL_HPP
#define PIPC_UTILS_TRIVIALOPTIONAL_HPP

#include <utility>

namespace pipc
{
namespace utils
{
/**
 * @brief TrivialOptional class with API similar to C++17's std::optional.
 *
 * This class is a subset of Optional, it can only be used with trivially copyable types.
 *
 * @tparam T The type to be wrapped into the TrivialOptional.
 */
template<typename T>
class TrivialOptional
{
    static_assert(std::is_trivially_copyable<T>::value, "T must be trivially copyable.");

public:
    /** @brief Default constructor. */
    TrivialOptional() = default;

    /**
     * @brief Constructor with a value.
     */
    TrivialOptional(const T& val) noexcept : value_(val), hasValue_(true)
    {
    }

    /**
     * @brief Copy assignment with a value.
     */
    TrivialOptional& operator=(const T& val) noexcept
    {
        value_    = val;
        hasValue_ = true;
        return *this;
    }

    /** @brief Move assignment with a value. */
    TrivialOptional& operator=(T&& val) noexcept
    {
        value_    = std::move(val);
        hasValue_ = true;
        return *this;
    }

    /** @brief Dereference the stored value. */
    T& operator*() noexcept
    {
        return value();
    }

    /** @brief Dereference the stored value. */
    T* operator->() noexcept
    {
        return &value();
    }

    /** @brief Check if the TrivialOptional contains a value. */
    explicit operator bool() const noexcept
    {
        return (hasValue_ == true);
    }

    /** @brief Equal operator. */
    bool operator==(const TrivialOptional& other) const noexcept
    {
        bool same = (hasValue_ == other.hasValue_);
        if (same && hasValue_)
        {
            same &= (value() == other.value());
        }
        return same;
    }

    /** @brief Unequal operator. */
    bool operator!=(const TrivialOptional& other) const noexcept
    {
        return !operator==(other);
    }

    /** @brief Emplace something into the TrivialOptional. */
    template<typename... Args>
    void emplace(Args&&... args) noexcept
    {
        new (&value_) T(std::forward<Args>(args)...);
        hasValue_ = true;
    }

    /** @brief Check if the TrivialOptional contains a value. */
    bool hasValue() const noexcept
    {
        return (hasValue_ == true);
    }

    /** @brief Reset the TrivialOptional. */
    void reset() noexcept
    {
        hasValue_ = false;
    }

    /**
     * @brief Return the stored object.
     *
     * @remark
     * Unike the STL API, this one does NOT check whether the value really exists.
     */
    T& value() noexcept
    {
        return value_;
    }

    /**
     * @brief Return the stored object.
     *
     * @remark
     * Unike the STL API, this one does NOT check whether the value really exists.
     */
    const T& value() const noexcept
    {
        return value_;
    }

private:
    /** @brief The value. */
    T value_;
    /** @brief Flag whether the TrivialOptional contains a value. */
    bool hasValue_{false};
};

} // namespace utils
} // namespace pipc

#endif // PIPC_UTILS_TRIVIALOPTIONAL_HPP
