//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SA_UTILS_VARIADIC_HPP
#define PIPC_SA_UTILS_VARIADIC_HPP
#include <cstddef>
#include <cstdint>
#include <limits>
#include <utility>

namespace pipc_sa
{
namespace utils
{
/**
 * @brief Helper methods for variadic templates.
 */
class Variadic
{
private:
    /**
     * @brief Forward declarations for variadic structs.
     */
    template<size_t N, size_t Index, typename T, typename... Types>
    struct Type_;

public:
    /**
     * @brief Return the biggest size of the types in the parameter pack.
     */
    template<typename... Types>
    static constexpr size_t MaxSize()
    {
        return MaxSize_<Types...>();
    }

    /**
     * @brief Return the biggest alignment of types in the parameter pack.
     */
    template<typename... Types>
    static constexpr size_t MaxAlign()
    {
        return maxAlign_<Types...>();
    }

    /**
     * @brief Return the index of T in the parameter pack.
     *
     * Returns the index if it was found, or -1 if not.
     * If T is included multiple times, returns the first finding.
     */
    template<typename T, typename... Types>
    static constexpr size_t Idx()
    {
        return Idx_<T, Types...>();
    }

    /**
     * @brief Return the type of the parameter pack at Index.
     */
    template<size_t Index, typename... Types>
    struct Type
    {
        static_assert(Index < sizeof...(Types), "Index must be within parameter pack.");
        using type = typename Type_<0, Index, Types...>::type;
    };

    /**
     * @brief Check whether all types in the parameter pack are trivial.
     */
    template<typename... Types>
    static constexpr bool IsTrivial()
    {
        return IsTrivial_<Types...>();
    }

    /**
     * @brief Check whether all types in the parameter pack are default
     * Constructible.
     */
    template<typename... Types>
    static constexpr bool IsDefaultConstructible()
    {
        return IsDefaultConstructible_<Types...>();
    }

    /**
     * @brief Check whether all types in the parameter pack are no throw default
     * Constructible.
     */
    template<typename... Types>
    static constexpr bool IsNoThrowDefaultConstructible()
    {
        return IsNoThrowDefaultConstructible_<Types...>();
    }

    /**
     * @brief Check whether all types in the parameter pack are nothrow copy
     * constructible.
     */
    template<typename... Types>
    static constexpr bool IsNoThrowCopyConstructible()
    {
        return IsNoThrowCopyConstructible_<Types...>();
    }

    /**
     * @brief Check whether all types in the parameter pack are nothrow move
     * constructible.
     */
    template<typename... Types>
    static constexpr bool IsNoThrowMoveConstructible()
    {
        return IsNoThrowMoveConstructible_<Types...>();
    }

    /**
     * @brief Check whether all types in the parameter pack are trivially
     * copyable.
     */
    template<typename... Types>
    static constexpr bool IsTriviallyCopyable()
    {
        return IsTriviallyCopyable_<Types...>();
    }

    /**
     * @brief Check whether all types in the parameter pack are trivially
     * destructible.
     */
    template<typename... Types>
    static constexpr bool IsTriviallyDestructible()
    {
        return IsTriviallyDestructible_<Types...>();
    }

    /**
     * @brief Check whether all types in the parameter pack are nothrow copy
     * assignable.
     */
    template<typename... Types>
    static constexpr bool IsNoThrowCopyAssignable()
    {
        return IsNoThrowCopyAssignable_<Types...>();
    }

    /**
     * @brief Check whether all types in the parameter pack are nothrow move
     * assignable.
     */
    template<typename... Types>
    static constexpr bool IsNoThrowMoveAssignable()
    {
        return IsNoThrowMoveAssignable_<Types...>();
    }

private:
    /**
     * @brief Return sizeof(T) if it's bigger than val, otherwise val.
     */
    template<typename T>
    static constexpr size_t MaxSize_(size_t val = 0UL)
    {
        val = (val <= sizeof(T)) ? sizeof(T) : val;
        return val;
    }

    /**
     * @brief Return the biggest size of types {T, ...Types}.
     */
    template<typename T, typename... Types>
    static constexpr typename std::enable_if<(sizeof...(Types) > 0UL), size_t>::type MaxSize_(size_t val = 0UL)
    {
        return MaxSize_<Types...>(MaxSize_<T>(val));
    }

    /**
     * @brief Return alignof(T) if it's bigger than val, otherwise val.
     */
    template<typename T>
    static constexpr size_t maxAlign_(size_t val = 0UL)
    {
        val = (val <= alignof(T)) ? alignof(T) : val;
        return val;
    }

    /**
     * @brief Return the biggest alignment of types {T, ...Types}.
     */
    template<typename T, typename... Types>
    static constexpr typename std::enable_if<(sizeof...(Types) > 0UL), size_t>::type maxAlign_(size_t val = 0UL)
    {
        return maxAlign_<Types...>(maxAlign_<T>(val));
    }

    /**
     * @brief Return the given idx if T & U are the same, -1 if not.
     */
    template<typename T, typename U>
    static constexpr size_t Idx_(size_t idx = 0UL)
    {
        idx = (std::is_same<T, U>::value) ? idx : static_cast<size_t>(-1);
        return idx;
    }

    /**
     * @brief Return the index of T in the parameter pack.
     */
    template<typename T, typename U, typename... Types>
    static constexpr typename std::enable_if<(sizeof...(Types) > 0UL), size_t>::type Idx_(size_t idx = 0UL)
    {
        if (std::is_same<T, U>::value)
        {
            return idx;
        }
        else
        {
            constexpr size_t sizeMax = std::numeric_limits<size_t>::max();
            if (sizeMax > idx)
            {
                idx++;
            }
            else
            {
                return static_cast<size_t>(-1);
            }
            return Idx_<T, Types...>(idx);
        }
    }

    /**
     * @brief Slicer for Type selector.
     */
    template<size_t N, size_t Index, typename T, typename... Types>
    struct Type_
    {
        using type = typename Type_<N + 1UL, Index, Types...>::type;
    };

    /**
     * @brief Match for Type selector.
     */
    template<size_t N, typename T, typename... Types>
    struct Type_<N, N, T, Types...>
    {
        using type = T;
    };

    /**
     * @brief Return whether T is trivial.
     */
    template<typename T>
    static constexpr bool IsTrivial_()
    {
        return std::is_trivial<T>::value;
    }

    /**
     * @brief Return whether all of {T, ...Types} are trivial.
     */
    template<typename T, typename... Types>
    static constexpr typename std::enable_if<(sizeof...(Types) > 0UL), bool>::type IsTrivial_()
    {
        return IsTrivial_<T>() && IsTrivial_<Types...>();
    }

    /**
     * @brief Return whether T is default Constructible.
     */
    template<typename T>
    static constexpr bool IsDefaultConstructible_()
    {
        return std::is_default_constructible<T>::value;
    }

    /**
     * @brief Return whether all of {T, ...Types} are default Constructible.
     */
    template<typename T, typename... Types>
    static constexpr typename std::enable_if<(sizeof...(Types) > 0UL), bool>::type IsDefaultConstructible_()
    {
        return IsDefaultConstructible_<T>() && IsDefaultConstructible_<Types...>();
    }

    /**
     * @brief Return whether T is no throw default Constructible.
     */
    template<typename T>
    static constexpr bool IsNoThrowDefaultConstructible_()
    {
        return std::is_nothrow_default_constructible<T>::value;
    }

    /**
     * @brief Return whether all of {T, ...Types} are no throw default
     * Constructible.
     */
    template<typename T, typename... Types>
    static constexpr typename std::enable_if<(sizeof...(Types) > 0UL), bool>::type IsNoThrowDefaultConstructible_()
    {
        return IsNoThrowDefaultConstructible_<T>() && IsNoThrowDefaultConstructible_<Types...>();
    }

    /**
     * @brief Return whether T is nothrow copy constructible.
     */
    template<typename T>
    static constexpr bool IsNoThrowCopyConstructible_()
    {
        return std::is_nothrow_copy_constructible<T>::value;
    }

    /**
     * @brief Return whether all of {T, ...Types} are nothrow copy
     * constructible.
     */
    template<typename T, typename... Types>
    static constexpr typename std::enable_if<(sizeof...(Types) > 0UL), bool>::type IsNoThrowCopyConstructible_()
    {
        return IsNoThrowCopyConstructible_<T>() && IsNoThrowCopyConstructible_<Types...>();
    }

    /**
     * @brief Return whether T is nothrow move constructible.
     */
    template<typename T>
    static constexpr bool IsNoThrowMoveConstructible_()
    {
        return std::is_nothrow_move_constructible<T>::value;
    }

    /**
     * @brief Return whether all of {T, ...Types} are nothrow move
     * constructible.
     */
    template<typename T, typename... Types>
    static constexpr typename std::enable_if<(sizeof...(Types) > 0UL), bool>::type IsNoThrowMoveConstructible_()
    {
        return IsNoThrowMoveConstructible_<T>() && IsNoThrowMoveConstructible_<Types...>();
    }

    /**
     * @brief Return whether T is trivially copyable.
     */
    template<typename T>
    static constexpr bool IsTriviallyCopyable_()
    {
        return std::is_trivially_copyable<T>::value;
    }

    /**
     * @brief Return whether all of {T, ...Types} are trivially copyable.
     */
    template<typename T, typename... Types>
    static constexpr typename std::enable_if<(sizeof...(Types) > 0UL), bool>::type IsTriviallyCopyable_()
    {
        return IsTriviallyCopyable_<T>() && IsTriviallyCopyable_<Types...>();
    }

    /**
     * @brief Return whether T is trivially destructible.
     */
    template<typename T>
    static constexpr bool IsTriviallyDestructible_()
    {
        return std::is_trivially_destructible<T>::value;
    }

    /**
     * @brief Return whether all of {T, ...Types} are trivially destructible.
     */
    template<typename T, typename... Types>
    static constexpr typename std::enable_if<(sizeof...(Types) > 0UL), bool>::type IsTriviallyDestructible_()
    {
        return IsTriviallyDestructible_<T>() && IsTriviallyDestructible_<Types...>();
    }

    /**
     * @brief Return whether T is nothrow copy assignable.
     */
    template<typename T>
    static constexpr bool IsNoThrowCopyAssignable_()
    {
        return std::is_nothrow_copy_assignable<T>::value;
    }

    /**
     * @brief Return whether all of {T, ...Types} are nothrow copy
     * assignable.
     */
    template<typename T, typename... Types>
    static constexpr typename std::enable_if<(sizeof...(Types) > 0UL), bool>::type IsNoThrowCopyAssignable_()
    {
        return IsNoThrowCopyAssignable_<T>() && IsNoThrowCopyAssignable_<Types...>();
    }

    /**
     * @brief Return whether T is nothrow move assignable.
     */
    template<typename T>
    static constexpr bool IsNoThrowMoveAssignable_()
    {
        return std::is_nothrow_move_assignable<T>::value;
    }

    /**
     * @brief Return whether all of {T, ...Types} are nothrow move
     * assignable.
     */
    template<typename T, typename... Types>
    static constexpr typename std::enable_if<(sizeof...(Types) > 0UL), bool>::type IsNoThrowMoveAssignable_()
    {
        return IsNoThrowMoveAssignable_<T>() && IsNoThrowMoveAssignable_<Types...>();
    }
};

} // namespace utils
} // namespace pipc_sa

#endif // PIPC_SA_UTILS_VARIADIC_HPP
