//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SA_E2E_INTERNAL_INTEGRALINVERSEPROTECTED_HPP
#define PIPC_SA_E2E_INTERNAL_INTEGRALINVERSEPROTECTED_HPP

#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace pipc_sa
{
namespace e2e
{
namespace internal
{
/** @brief A type which provides twice the storage width of the type which is
 * actually used. */
template<typename T, typename T2 = void>
struct StorageType;

template<>
struct StorageType<uint8_t>
{
    using type = uint16_t;
    static constexpr uint8_t bits()
    {
        return 8U;
    };
    static constexpr uint8_t bitmask()
    {
        return 0xFFU;
    }
};

template<>
struct StorageType<uint16_t>
{
    using type = uint32_t;
    static constexpr uint16_t bits()
    {
        return 16U;
    };
    static constexpr uint16_t bitmask()
    {
        return 0xFFFFU;
    }
};

template<>
struct StorageType<uint32_t>
{
    using type = uint64_t;
    static constexpr uint32_t bits()
    {
        return 32U;
    };
    static constexpr uint32_t bitmask()
    {
        return 0xFFFFFFFFU;
    }
};

} // namespace internal

/**
 * @brief Untrusted Integral with redundant inverse storage.
 *
 * The class holds a storage with double the size of the required value to have
 * an inverse value right next to it.
 *
 * Examples for 16-bit values:
 * - Init: FFFF0000
 * - Increment: FFFF0001
 * - Before overflow: 0000FFFF
 * - After overflow: 0
 *
 * TODO:
 * - Introduce incr() and decr() functions with optimized overflow handling
 * - Introduce incr_no_ov() and decr_no_ov() functions without overflow handling
 *
 *
 * @remark
 * The implementation is optimized to work on a single register.
 * It packs value + inverse into one value of twice of T's size.
 */
template<typename T>
class IntegralInverseProtected
{
public:
    using StorageType = internal::StorageType<T>;

    constexpr IntegralInverseProtected() noexcept : storage_(calcStorage(0U))
    {
    }

    inline IntegralInverseProtected(T init) noexcept
        : storage_(calcStorage(static_cast<typename StorageType::type>(init)))
    {
    }

    /** @brief Get the variable and report whether it's actually valid. */
    inline bool get(T& value)
    {
        value = get();
        return check();
    }

    /** @brief Get without checking. */
    inline T get() const
    {
        return static_cast<T>(storage_ & StorageType::bitmask());
    }

    /** @brief Reset the variable. */
    inline void reset(T value)
    {
        storage_ = calcStorage(value);
    }

    /**
     * @brief Add without checking.
     */
    inline void add(T value)
    {
        storage_ = calcStorage(static_cast<typename StorageType::type>(storage_ + value));
    };

    /**
     * @brief Subtract without checking.
     */
    inline void sub(T value)
    {
        storage_ = calcStorage(static_cast<typename StorageType::type>(storage_ - value));
    }

    /** @brief Check if the value is valid. */
    inline bool check() const
    {
        typename StorageType::type tmp = static_cast<typename StorageType::type>(~storage_);
        // Hint: A decent compiler should be able to translate this to a rotation.
        typename StorageType::type tmpRev = static_cast<typename StorageType::type>(
            (storage_ << StorageType::bits()) | (storage_ >> StorageType::bits()));
        return (tmp == tmpRev);
    }

private:
    /**
     * @brief Calculate the associated storage to a given value.
     *
     * @remark
     * Value is of type StorageType::type to prevent early truncation, this enables
     * bit field insert instructions when available.
     */
    static inline typename StorageType::type calcStorage(typename StorageType::type value)
    {
        return static_cast<typename StorageType::type>((value & StorageType::bitmask())
                                                       | (~value << StorageType::bits()));
    }

    /**
     * @brief The stored value.
     *
     * The value in storage is double the size of the handled variable,
     * since it needs to contain its inverse.
     */
    typename StorageType::type storage_;

    static_assert(std::is_integral<T>::value, "Integral required.");
    static_assert(2U * sizeof(T) == sizeof(typename StorageType::type), "Storage must be twice as big as T.");
};

} // namespace e2e
} // namespace pipc_sa

#endif // PIPC_SA_E2E_INTERNAL_INTEGRALINVERSEPROTECTED_HPP
