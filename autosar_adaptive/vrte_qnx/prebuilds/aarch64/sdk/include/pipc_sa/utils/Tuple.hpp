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

#ifndef PIPC_SA_UTILS_TUPLE_HPP
#define PIPC_SA_UTILS_TUPLE_HPP

#include "Variadic.hpp"

#include <iostream>
#include <limits>

namespace pipc_sa
{
namespace utils
{
namespace internal
{
/** @brief Forward declarations for all SizeAsStruct helplets. */
template<typename T>
constexpr void SizeAsStruct_(size_t& size);
template<typename T, typename... Types>
constexpr typename std::enable_if<(sizeof...(Types) > 0UL), void>::type SizeAsStruct_(size_t& size);

/**
 * @brief Return the size of the parameter pack as if it were a struct.
 *
 * @tparam Types Types in the parameter pack.
 * @return Size of the parameter pack in bytes.
 */
template<typename... Types>
constexpr size_t SizeAsStruct()
{
    size_t size = 0UL;
    SizeAsStruct_<Types...>(size);
    // Check the total size against the required alignment
    size_t maxAlign          = Variadic::MaxAlign<Types...>();
    size_t padding           = 0UL;
    size_t offset            = (size % maxAlign);
    constexpr size_t sizeMax = std::numeric_limits<size_t>::max();
    if (offset != 0U)
    {
        padding = maxAlign - offset;
    }
    if (size <= sizeMax - padding)
    {
        return size + padding;
    }
    else
    {
        return sizeMax;
    }
}

/**
 * @brief Unrolling of the parameter pack as if adding struct members.
 *
 * @tparam T First type in the parameter pack.
 * @tparam Types Remaining types in the parameter pack.
 * @param size Reference where the size of the parameter pack is stored.
 */
template<typename T, typename... Types>
constexpr typename std::enable_if<(sizeof...(Types) > 0UL), void>::type SizeAsStruct_(size_t& size)
{
    SizeAsStruct_<T>(size);
    SizeAsStruct_<Types...>(size);
}

/**
 * @brief Take T and add it to size as if it were the next struct member.
 *
 * @tparam T First type in the parameter pack.
 * @param size Reference where the size of the parameter pack is stored.
 *
 * @remark
 * Empty structs are considered as placeholders and not added.
 */
template<typename T>
constexpr void SizeAsStruct_(size_t& size)
{
    if (!std::is_empty<T>::value)
    {
        size_t padding           = 0UL;
        size_t offset            = (size % alignof(T));
        constexpr size_t sizeMax = std::numeric_limits<size_t>::max();
        if (offset != 0U)
        {
            padding = alignof(T) - offset;
        }
        if (size <= sizeMax - (sizeof(T) + padding))
        {
            size += sizeof(T) + padding;
        }
        else
        {
            size = sizeMax;
        }
    }
}

/** @brief Forward declarations for all OffsetAsStruct helplets. */
template<size_t I, size_t N, typename T, typename... Types>
constexpr typename std::enable_if<(I < N), void>::type OffsetAsStruct_(size_t& offset);
template<size_t I, size_t N, typename T, typename... Types>
constexpr typename std::enable_if<((I == N) && (alignof(T) != 1U)), void>::type OffsetAsStruct_(size_t& offset);
template<size_t I, size_t N, typename T, typename... Types>
constexpr typename std::enable_if<((I == N) && (alignof(T) == 1U)), void>::type OffsetAsStruct_(size_t& offset);

/**
 * @brief Return the offset of the N'th element of the parameter pack as if it
 * were a struct.
 *
 * @tparam N Index of the element.
 * @tparam Types Types in the parameter pack.
 * @return The calculated offset in bytes.
 */
template<size_t N, typename... Types>
constexpr size_t OffsetAsStruct()
{
    size_t offset = 0UL;
    OffsetAsStruct_<0, N, Types...>(offset);
    return offset;
}

/**
 * @brief Unrolling of the parameter pack as if adding struct members.
 *
 * @tparam I Index of the element.
 * @tparam N Total number of elements.
 * @tparam T First type in the parameter pack.
 * @tparam Types Remaining types in the parameter pack.
 * @param offset Reference where the offset of the element is stored.
 */
template<size_t I, size_t N, typename T, typename... Types>
constexpr typename std::enable_if<(I < N), void>::type OffsetAsStruct_(size_t& offset)
{
    SizeAsStruct_<T>(offset);
    OffsetAsStruct_<I + 1UL, N, Types...>(offset);
}

/**
 * @brief Specialization for the end of parameter pack unrolling when there is padding.
 *
 * @tparam I Index of the element.
 * @tparam N Total number of elements.
 * @tparam T First type in the parameter pack.
 * @tparam Types Remaining types in the parameter pack.
 * @param offset Reference where the offset of the element is stored.
 */
template<size_t I, size_t N, typename T, typename... Types>
constexpr typename std::enable_if<((I == N) && (alignof(T) != 1U)), void>::type OffsetAsStruct_(size_t& offset)
{
    // Check if we need some final padding
    size_t tmp = offset % alignof(T);
    if (tmp != 0U)
    {
        constexpr size_t sizeMax = std::numeric_limits<size_t>::max();
        if (offset <= sizeMax - (alignof(T) - tmp))
        {
            offset += (alignof(T) - tmp);
        }
        else
        {
            offset = sizeMax;
        }
    }
}

/**
 * @brief Specialization for the end of parameter pack unrolling when there is no padding.
 *
 * @tparam I Index of the element.
 * @tparam N Total number of elements.
 * @tparam T First type in the parameter pack.
 * @tparam Types Remaining types in the parameter pack.
 * @param offset Reference where the offset of the element is stored.
 */
template<size_t I, size_t N, typename T, typename... Types>
constexpr typename std::enable_if<((I == N) && (alignof(T) == 1U)), void>::type OffsetAsStruct_(size_t&)
{
}

/**
 * @brief A Tuple with guaranteed memory layout for trivial fields.
 *
 * @tparam Types Types of the contained fields.
 */
// clang-format off
/* RULECHECKER_comment(2, 2, check_incomplete_data_member_construction, "Field cannot be initialized because TrivialTuple must be trivial.", true) */
// clang-format on
template<typename... Types>
class TrivialTuple
{
    template<size_t N>
    using ElementType = typename Variadic::Type<N, Types...>::type;

public:
    /**
     * @brief Return a reference to the N-th element of the tuple.
     *
     * @tparam N Index of the field to access.
     * @return A reference to the N'th field.
     */
    template<size_t N>
    constexpr ElementType<N>& get() const
    {
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast and check_reinterpret_cast_extended below:
        The member-variable 'storage_' is created depending on the template type 'Types'.
        The memory is selected so large that the largest type (in the typename Types) can be saved and the memory is
        also aligned by the largest necessary alignment (in the typename Types). The template parameter 'N' is an index
        on the N-th type in 'Types'. In the first reinterpret cast, the pointer '&storage' is brought into a calculable
        form. Overall, the new address for the N-th type is calculated in addr from 'Types', depending on the correct
        alignment for the N-th type from 'Types'. The second reinterpret-cast interprets the memory as a object of the
        N-th type from 'Types'. In the template function Type, a static_assert ensures that the index 'N' still fits in
        the number of 'Types'. Therefore, the following reinterpret-cast is well defined.
        */
        // clang-format off
        /* RULECHECKER_comment(3, 3, check_reinterpret_cast, "The N-th element is accessed from the basic address of 'storage_'. See rationale.", true) */
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast_extended, "The N-th element is accessed from the basic address of 'storage_'. See rationale.", true) */
        // clang-format on
        size_t addr = reinterpret_cast<size_t>(&storage_) + internal::OffsetAsStruct<N, Types...>();
        // coverity[autosar_cpp14_a4_7_1_violation:FALSE] This reinterpret_cast is well defined.
        return *reinterpret_cast<ElementType<N>*>(addr);
    }

    /** @brief Equal operator (used mainly for testing). */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
    inline bool operator==(const TrivialTuple& other) const
    {
        return check<0, sizeof...(Types)>(other);
    }

    /** @brief Unequal operator (used mainly for testing). */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
    inline bool operator!=(const TrivialTuple& other) const
    {
        return !operator==(other);
    }

private:
    /**
     * @brief Compare the I'th field of the tuple for equivalence.
     *
     * @tparam I Index of the field to compare.
     * @tparam N Total number of fields.
     * @param other The tuple on the right side to compare with.
     * @return true if the fields are equal.
     */
    template<size_t I, size_t N>
    typename std::enable_if<(I == N - 1U), bool>::type check(const TrivialTuple& other) const
    {
        return get<I>() == other.get<I>();
    }

    /**
     * @brief Compare the I'th field and all following of the tuple for
     *        equivalence.
     *
     * @tparam I Index of the first field to compare.
     * @tparam N Total number of fields.
     * @param other The tuple on the right side to compare with.
     * @return true if the fields are equal.
     */
    template<size_t I, size_t N>
    typename std::enable_if<(I < N - 1U), bool>::type check(const TrivialTuple& other) const
    {
        return check<I, I + 1U>(other) && check<I + 1U, N>(other);
    }

    /** @brief The storage for the tuple. */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_union_object, "SCA warning triggered by standard library implementation.", true) */
    // clang-format on
    std::aligned_storage_t<internal::SizeAsStruct<Types...>(), Variadic::MaxAlign<Types...>()> storage_;
};

/**
 * @brief Special struct to mark the uninitializing constructor of
 * TriviallyCopyableTuple.
 */
struct Uninitialized
{
};

/**
 * @brief A Tuple with guaranteed memory layout for trivially copyable &
 *        destructible fields.
 *
 * @tparam Types Types of the contained fields.
 */
template<typename... Types>
class TriviallyCopyableTuple : public TrivialTuple<Types...>
{
    using Base = TrivialTuple<Types...>;

public:
    /**
     * @brief Explicit default constructor that is only usable if all field
     *        types define a default constructor.
     */
    template<typename = typename std::enable_if<Variadic::IsDefaultConstructible<Types...>()>::type>
    TriviallyCopyableTuple() noexcept(Variadic::IsNoThrowDefaultConstructible<Types...>()) : Base()
    {
        defaultConstructFields<0, Types...>();
    }

    /**
     * @brief Constructor taking values for all fields.
     *
     * @param values Values that are assigned to the fields.
     */
    TriviallyCopyableTuple(Types&&... values) noexcept(Variadic::IsNoThrowMoveConstructible<Types...>()) : Base()
    {
        constructFields<0, Types...>(std::forward<Types>(values)...);
    }

protected:
    /**
     * @brief Constructor that does not initialize the contained fields.
     */
    TriviallyCopyableTuple(Uninitialized) noexcept : Base()
    {
    }

private:
    /**
     * @brief Helper function to construct the I'th field via its default
     *        constructor.
     *
     * @tparam I Index of the field to construct.
     * @tparam T Type of the field with index I.
     */
    template<size_t I, typename T>
    void defaultConstructFields()
    {
        auto& field = this->template get<I>();
        new (&field) T();
    }

    /**
     * @brief Helper function to construct the I'th field and following via
     *        their default constructors.
     *
     * @tparam I Index of the first field to construct.
     * @tparam T Type of the field with index I.
     * @tparam Types2 Types of the remaining fields.
     */
    template<size_t I, typename T, typename... Types2>
    typename std::enable_if<(sizeof...(Types2) > 0U), void>::type defaultConstructFields()
    {
        defaultConstructFields<I, T>();
        defaultConstructFields<I + 1U, Types2...>();
    }

    /**
     * @brief Helper function to construct the I'th field by assignment.
     *
     * @tparam I Index of the field to construct.
     * @tparam T Type of the field with index I.
     * @param value The value to assign to the field.
     */
    template<size_t I, typename T>
    void constructFields(T&& value)
    {
        auto& field = this->template get<I>();
        new (&field) T(std::forward<T>(value));
    }

    /**
     * @brief Helper function to construct the I'th field and following by
     *        assignment.
     *
     * @tparam I Index of the field to construct.
     * @tparam T Type of the field with index I.
     * @tparam Types2 Types of the remaining fields.
     * @param value The value to assign to the field.
     * @param values The values to assign to the remaining fields.
     */
    template<size_t I, typename T, typename... Types2>
    typename std::enable_if<(sizeof...(Types2) > 0U), void>::type constructFields(T&& value, Types2&&... values)
    {
        constructFields<I, T>(std::forward<T>(value));
        constructFields<I + 1U, Types2...>(std::forward<Types2>(values)...);
    }
};

/**
 * @brief A Tuple with guaranteed memory layout without any constraints on the
 *        fields.
 *
 * @tparam Types Types of the contained fields.
 */
template<typename... Types>
class ComplexTuple : public TriviallyCopyableTuple<Types...>
{
    using Base = TriviallyCopyableTuple<Types...>;

public:
    // Inherit constructors from base class
    using Base::Base;

    /**
     * @brief Copy constructor that is only available if all fields are copy
     *        constructable.
     *
     * @param other The tuple to copy the fields from.
     */
    ComplexTuple(const ComplexTuple& other) noexcept(Variadic::IsNoThrowCopyConstructible<Types...>())
        : Base(Uninitialized{})
    {
        copyConstructFields<0, Types...>(other);
    }

    /**
     * @brief Move constructor that is only available if all fields are move
     *        constructable.
     *
     * @param other The tuple to move the fields from.
     */
    ComplexTuple(ComplexTuple&& other) noexcept(Variadic::IsNoThrowMoveConstructible<Types...>())
        : Base(Uninitialized{})
    {
        moveConstructFields<0, Types...>(other);
    }

    /**
     * @brief Explicit destructor.
     */
    ~ComplexTuple()
    {
        releaseFields<0, Types...>();
    }

    /**
     * @brief Copy assignment operator that is only available if all fields are
     *        copy assignable.
     *
     * @param other The tuple to copy the fields from.
     * @return A reference to this.
     */
    ComplexTuple& operator=(const ComplexTuple& other) noexcept(Variadic::IsNoThrowCopyAssignable<Types...>())
    {
        copyAssignFields<0, sizeof...(Types)>(other);
        return *this;
    }

    /**
     * @brief Move assignment operator that is only available if all fields are
     *        move assignable.
     *
     * @param other The tuple to copy the fields from.
     * @return A reference to this.
     */
    ComplexTuple& operator=(ComplexTuple&& other) noexcept(Variadic::IsNoThrowMoveAssignable<Types...>())
    {
        moveAssignFields<0, sizeof...(Types)>(other);
        return *this;
    }

private:
    /**
     * @brief Helper function to construct the I'th field via copy constructor.
     *
     * @tparam I Index of the field to construct.
     * @tparam T Type of the field with index I.
     * @param other The tuple to copy fields from.
     */
    template<size_t I, typename T>
    void copyConstructFields(const ComplexTuple& other)
    {
        auto& field = this->template get<I>();
        new (&field) T(other.template get<I>());
    }

    /**
     * @brief Helper function to construct the I'th field and following via
     * copy constructor.
     *
     * @tparam I Index of the field to construct.
     * @tparam T Type of the field with index I.
     * @tparam Types2 Types of the remaining fields.
     * @param other The tuple to copy fields from.
     */
    template<size_t I, typename T, typename... Types2>
    typename std::enable_if<(sizeof...(Types2) > 0U), void>::type copyConstructFields(const ComplexTuple& other)
    {
        copyConstructFields<I, T>(other);
        copyConstructFields<I + 1U, Types2...>(other);
    }

    /**
     * @brief Helper function to construct the I'th field via move constructor.
     *
     * @tparam I Index of the field to construct.
     * @tparam T Type of the field with index I.
     * @param other The tuple to move fields from.
     */
    template<size_t I, typename T>
    void moveConstructFields(ComplexTuple& other)
    {
        auto& field = this->template get<I>();
        new (&field) T(std::move(other.template get<I>()));
    }

    /**
     * @brief Helper function to construct the I'th field and following via
     * move constructor.
     *
     * @tparam I Index of the field to construct.
     * @tparam T Type of the field with index I.
     * @tparam Types2 Types of the remaining fields.
     * @param other The tuple to move fields from.
     */
    template<size_t I, typename T, typename... Types2>
    typename std::enable_if<(sizeof...(Types2) > 0U), void>::type moveConstructFields(ComplexTuple& other)
    {
        moveConstructFields<I, T>(other);
        moveConstructFields<I + 1U, Types2...>(other);
    }

    /**
     * @brief Helper function to release the field value with index I.
     *
     * @tparam I Index of the field to release.
     * @tparam T Type of the field with index I.
     */
    template<size_t I, typename T>
    void releaseFields()
    {
        auto& field = this->template get<I>();
        field.~T();
    }

    /**
     * @brief Helper function to release the field values starting with index I.
     *
     * @tparam I Index of the field to release.
     * @tparam T Type of the field with index I.
     * @tparam Types2 Types of the remaining fields.
     */
    template<size_t I, typename T, typename... Types2>
    typename std::enable_if<(sizeof...(Types2) > 0U), void>::type releaseFields()
    {
        releaseFields<I, T>();
        releaseFields<I + 1U, Types2...>();
    }

    /**
     * @brief Helper function to assign the I'th field via copy.
     *
     * @tparam I Index of the field to assign.
     * @tparam N Total number of fields.
     * @param other The tuple to copy fields from.
     */
    template<size_t I, size_t N>
    typename std::enable_if<(I == N - 1U), void>::type copyAssignFields(const ComplexTuple& other) const
    {
        this->template get<I>() = other.template get<I>();
    }

    /**
     * @brief Helper function to assign the I'th field and following via copy.
     *
     * @tparam I Index of the field to assign.
     * @tparam N Total number of fields.
     * @param other The tuple to copy fields from.
     */
    template<size_t I, size_t N>
    typename std::enable_if<(I < N - 1U), void>::type copyAssignFields(const ComplexTuple& other) const
    {
        copyAssignFields<I, I + 1U>(other);
        copyAssignFields<I + 1U, N>(other);
    }

    /**
     * @brief Helper function to assign the I'th field via move.
     *
     * @tparam I Index of the field to assign.
     * @tparam N Total number of fields.
     * @param other The tuple to move fields from.
     */
    template<size_t I, size_t N>
    typename std::enable_if<(I == N - 1U), void>::type moveAssignFields(ComplexTuple& other) const
    {
        this->template get<I>() = std::move(other.template get<I>());
    }

    /**
     * @brief Helper function to assign the I'th field and following via move.
     *
     * @tparam I Index of the field to assign.
     * @tparam N Total number of fields.
     * @param other The tuple to move fields from.
     */
    template<size_t I, size_t N>
    typename std::enable_if<(I < N - 1U), void>::type moveAssignFields(ComplexTuple& other) const
    {
        moveAssignFields<I, I + 1U>(other);
        moveAssignFields<I + 1U, N>(other);
    }
};

/**
 * @brief Internal definition of a Tuple that inherits different degrees of
 *        triviality from the contained members.
 *
 * @tparam Types Types of the contained fields.
 *
 * @remark It is not possible to use this definition directly without wrapping
 *         it again into a class because the compiler is not able to deduce
 *         template parameters for calls to pipc_sa::utils::Get() otherwise.
 */
template<typename... Types>
using Tuple = typename std::conditional<Variadic::IsTrivial<Types...>(),
                                        TrivialTuple<Types...>,
                                        typename std::conditional<(Variadic::IsTriviallyCopyable<Types...>()
                                                                   && Variadic::IsTriviallyDestructible<Types...>()),
                                                                  TriviallyCopyableTuple<Types...>,
                                                                  ComplexTuple<Types...>>::type>::type;

} // namespace internal

/**
 * @brief A Tuple with guaranteed memory layout.
 *
 * The Types are layed out left to right as if they were sequential members of a
 * struct. Empty structs are considered as placeholders and not taken into
 * account.
 *
 * @tparam Types Types of the contained fields.
 *
 * @remark
 * Depending on the template parameters the resulting tuple will by trivial,
 * trivially copyable and destructible or complex.
 */
template<typename... Types>
class Tuple : public internal::Tuple<Types...>
{
    using Base = typename internal::Tuple<Types...>;

public:
    // Inherit constructors from base class
    using Base::Base;
};

/**
 * @brief Getter function for Tuple.
 *
 * @tparam N Index of the field to get.
 * @tparam Types Types of the fields inside the tuple.
 * @param tuple The tuple value.
 * @return Reference to the field at position N.
 */
template<size_t N, typename... Types>
constexpr auto& Get(Tuple<Types...>& tuple)
{
    /*
    Rationale for RULECHECKER_comment check_reinterpret_cast below:
    The parameter 'tuple' is of the type 'Tuple<Types...>&', in the 'tuple' object a piece
    of memory is reserved, with the correct size and the correct alignment to store each type from Types correctly. In
    the first reinterpret cast, the pointer '&storage' is brought into a calculable form. Overall, the new address for
    the N-th type is calculated in addr from 'Types', depending on the correct alignment for the N-th type from 'Types'.
    By pressing 'typename Variadic::Type<N, Types...>::type*', the N-te type is taken from 'Types'. Within the method
    'Type', a static_assert checks whether 'N' is also smaller than the number of types in 'Types'.
    Therefore, the following reinterpret-cast is well defined.
    */
    // clang-format off
    /* RULECHECKER_comment(2, 2, check_reinterpret_cast, "The N-th element is accessed here starting from the base address of 'tuple'. See rationale.", true) */
    // clang-format on
    size_t addr = reinterpret_cast<size_t>(&tuple) + internal::OffsetAsStruct<N, Types...>();
    return *reinterpret_cast<typename Variadic::Type<N, Types...>::type*>(addr);
}

/**
 * @brief Getter function for std::tuple.
 *
 * @tparam N Index of the field to get.
 * @tparam Types Types of the fields inside the tuple.
 * @param tuple The tuple value.
 * @return Reference to the field at position N.
 */
template<size_t N, typename... Types>
constexpr auto& Get(std::tuple<Types...>& tuple)
{
    return std::get<N>(tuple);
}

} // namespace utils
} // namespace pipc_sa

#endif // PIPC_SA_UTILS_TUPLE_HPP
