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

#ifndef PIPC_SA_UTILS_TRIVIALVARIANT_HPP
#define PIPC_SA_UTILS_TRIVIALVARIANT_HPP

#include "Variadic.hpp"

namespace pipc_sa
{
namespace utils
{
/**
 * @brief A variant, which can hold only trivial types.
 *
 * @remark
 * This is a poor subset of what std::variant would give us, but std::variant is
 * C++17 and the back-ported variant from iox is not a trivial type (so we cannot send it).
 * This class should only be used with simple POD message structs.
 */
template<typename... Types>
class TrivialVariant
{
    using Variadic = utils::Variadic;
    static_assert(Variadic::IsTrivial<Types...>(), "All types must be trivial.");
    static_assert(sizeof...(Types) < 255UL, "Must be at most 254 Types in the parameter pack.");

public:
    /**
     * @brief Equal operator.
     *
     * Used mainly for testing.
     *
     * @todo
     * We have to extend this with parameter pack unrolling to test the
     * actual contents.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
    inline bool operator==(const TrivialVariant& other) const
    {
        return (index() == other.index());
    }

    /**
     * @brief Emplace an object of type T into the variant.
     *
     * @remark
     * If a type is already present in the variant, it is not destroyed.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 2, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
    template<typename T>
    inline T& emplace(const T& val)
    {
        auto& tmp = get<T>();
        tmp       = val;
        idx_      = static_cast<uint8_t>(Variadic::Idx<T, Types...>());
        return tmp;
    }

    /**
     * @brief Emplace an object of type T into the variant (in-place construction).
     *
     * @remark
     * If a type is already present in the variant, it is not destroyed.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 2, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
    template<typename T, typename... Args>
    inline T& emplace(Args&&... args)
    {
        auto& tmp = get<T>();
        new (&storage_) T(std::forward<Args>(args)...);
        idx_ = static_cast<uint8_t>(Variadic::Idx<T, Types...>());
        return tmp;
    }

    /**
     * @brief Cast the variant to the requested type and return a reference to it.
     *
     * @remark
     * No error checking is done whether the requested type is really currently
     * present, it is the responsibility of the caller to retrieve a valid type.
     */
    template<typename T>
    inline T& get()
    {
        static_assert(Variadic::Idx<T, Types...>() != static_cast<size_t>(-1), "T must be included in the variant.");
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        The member-variable 'storage_' is created depending on the template type 'Types'. The memory is
        selected so large that the largest type (in the typename Types) can be saved and the memory is also aligned by
        the largest necessary alignment (in the typename Types). The 'static_assert(Var...)' ensures that the set
        template type 'typname T' for this method is also included in the 'typename type'. This allows the reinterpret
        cast to be carried out without hesitation.
        */
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The memory of 'storage_' is reinterpreted as type 'T'. See rationale.", true) */
        // clang-format on
        return *reinterpret_cast<T*>(&storage_);
    }

    /** @brief Return the index of the type currently held. */
    inline uint8_t index() const
    {
        return idx_;
    }

private:
    /** @brief The storage for the variant. */
    // clang-format off
    // RULECHECKER_comment(2, 1, check_union_object, "No possible workaround for not using this type of struct.", true)
    // clang-format on
    typename std::aligned_storage<Variadic::MaxSize<Types...>(), Variadic::MaxAlign<Types...>()>::type storage_{};
    /** @brief The index of the type currently held. */
    uint8_t idx_{0xFFU};
};

/** @brief Getter function for variants. */
// clang-format off
/* RULECHECKER_comment(4, 1, check_reinterpret_cast, "The generic variant parameter is reinterpreted as a special type of 'Types'.", true) */
// clang-format on
template<size_t N, typename... Types>
inline auto Get(TrivialVariant<Types...>& variant)
    -> decltype(*reinterpret_cast<typename Variadic::Type<N, Types...>::type*>(&variant))&
{
    /*
    Rationale for RULECHECKER_comment check_reinterpret_cast below:
    The parameter 'variant' is of the type 'TrivialVariant<Types...>&', in the 'variant' object
    a piece of memory is reserved, with the correct size and the correct alignment to store each type from Types
    correctly. By pressing 'typename Variadic::Type<N, Types...>::type*', the N-te type is taken from 'Types'. Within
    the method 'Type', a static_assert checks whether 'N' is also smaller than the number of types in 'Types'. For this
    reason, the following reinterpret-cast can be performed without hesitation.
    */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The morge generic variant parameter is reinterpreted as a special type of 'Types'. See rationale.", true) */
    // clang-format on
    return *reinterpret_cast<typename Variadic::Type<N, Types...>::type*>(&variant);
}

} // namespace utils
} // namespace pipc_sa

#endif // PIPC_SA_UTILS_TRIVIALVARIANT_HPP
