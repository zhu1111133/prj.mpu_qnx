//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SA_E2E_INTERNAL_INTEGRALUNPROTECTED_HPP
#define PIPC_SA_E2E_INTERNAL_INTEGRALUNPROTECTED_HPP

#include <cstddef>
#include <type_traits>

namespace pipc_sa
{
namespace e2e
{
/** @brief Integral value for with unprotected value storage. */
template<typename T>
class IntegralUnprotected
{
public:
    static_assert(std::is_integral<T>::value, "Integral required.");

    constexpr IntegralUnprotected() noexcept : val_(0)
    {
    }

    inline IntegralUnprotected(T init) noexcept : val_(init)
    {
    }

    /** @brief Get the variable and report whether it's actually valid. */
    inline bool get(T& value)
    {
        value = get();
        return true;
    }

    /** @brief Get without checking. */
    inline T get() const
    {
        return val_;
    }

    /** @brief Reset the variable. */
    inline void reset(T value)
    {
        val_ = value;
    }

    /** @brief Add without checking. */
    inline void add(T value)
    {
        val_ = static_cast<T>(val_ + value);
    };

    /** @brief Subtract without checking. */
    inline void sub(T value)
    {
        val_ = static_cast<T>(val_ - value);
    }

    /** @brief Check if the value is valid. */
    static constexpr bool check()
    {
        return true;
    }

private:
    T val_;
};

} // namespace e2e
} // namespace pipc_sa

#endif // PIPC_SA_E2E_INTERNAL_INTEGRALUNPROTECTED_HPP
