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

#ifndef PIPC_SA_E2E_INTERNAL_TYPEUNPROTECTED_HPP
#define PIPC_SA_E2E_INTERNAL_TYPEUNPROTECTED_HPP

#include <cstdint>
#include <type_traits>
#include <utility>

namespace pipc_sa
{
namespace e2e
{
/**
 * @brief 'Trusted' Type without protection.
 *
 * The class holds only the actual object.
 */
template<typename T>
class TypeUnprotected
{
public:
    constexpr TypeUnprotected() noexcept
    {
    }

    /** @brief Copy the object and report whether it's actually valid. */
    inline bool copy(T& obj)
    {
        obj = *get();
        return true;
    }

    /**
     * @brief Get a pointer to the object in-place.
     *
     * Can be used for direct access without copying first,
     * if reducing copies is desired.
     */
    inline T* get()
    {
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        In the construct method, an object of type T is created with the placement new operator at the address obj_.
        The alignment is not a problem here, since obj_ is already of the type "std:aligned_storage<sizeof(T),
        alignof(T)>:type", which means that the correct alignment for the type T already exists. The memory at obj_ can
        now also be used by a reinterpret_cast to the type T as such. May lead to undefined behavior if construct 
        (or another placement new) is not call before using T*. This lies in the responsibility of the caller.
        */
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The memory at the address obj_ is re-interpreted as type T, see Additional information.", true) */
        // clang-format on
        return reinterpret_cast<T*>(&obj_);
    }

    /**
     * @brief Construct an object by emplacing it.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 2, check_member_function_missing_const, "the placement new is a non-const operation",false) */
    // clang-format on
    template<typename... Args>
    inline void construct(Args&&... args) noexcept
    {
        static_assert(std::is_nothrow_constructible<T, Args&&...>::value,
                      "T must be nothrow constructible with Args&&...");
        new (&obj_) T(std::forward<Args>(args)...);
    }

    /** @brief Check if the value is valid. */
    static constexpr bool check()
    {
        return true;
    }

private:
    /** @brief A storage of the actual object. */
    typename std::aligned_storage<sizeof(T), alignof(T)>::type obj_{};

    static_assert(std::is_trivially_destructible<T>::value, "T must be trivially destructible.");
};

} // namespace e2e
} // namespace pipc_sa

#endif // PIPC_SA_E2E_INTERNAL_TYPEUNPROTECTED_HPP
