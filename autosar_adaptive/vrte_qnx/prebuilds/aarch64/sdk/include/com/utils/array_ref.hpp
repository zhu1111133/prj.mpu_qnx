//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
/// @copyright (c) 2021-2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_UTILS_ARRAY_REF_HPP
#define COM_UTILS_ARRAY_REF_HPP

#include <cstddef>
#include <stdexcept>

namespace com
{
namespace utils
{
/**
 * \brief Reference to a mutable array with fixed size
 *
 * This class is designed for safely using fixed size arrays while
 * staying independent from the array size in the class type.
 *
 * \remark Since the class points to a mutable array, it will
 * always return non-const references.
 */
template<typename T>
class array_ref final
{
public:
    /** \brief Default constructor */
    array_ref() = default;

    /** \brief Constructor for a C-style fixed-size array */
    template<size_t N>
    array_ref(T (&vals)[N]) : m_values(vals), m_size(N)
    {
    }

    /** \brief Constructor for a pointer with separate size argument */
    array_ref(T* vals, size_t size) : m_values(vals), m_size(size)
    {
    }

    /** \brief Copy constructor */
    array_ref(const array_ref&) = default;

    /** \brief No move operations, as there is no ownership */
    array_ref(array_ref&&) = delete;

    /** \brief Explicit destructor to comply to rule of five */
    ~array_ref() = default;

    /** \brief Copy assignment */
    array_ref& operator=(const array_ref&) = default;

    /** \brief No move operations, as there is no ownership */
    array_ref& operator=(array_ref&&) = delete;

    /** \brief Begin iterator */
    T* begin() const
    {
        // it makes more sense to check for nullptr to avoid coverity warnings, rather than including comments here and
        // adding coverity warnings (marked as intentional, however), so a manual fix is preferred
        if (m_values != nullptr)
        {
            return m_values;
        }
        return nullptr;
    }

    /** \brief End iterator */

    // rational for the coverity comments below (for cpp14_m5_0_15_violation): it is difficult to not use the
    // indexing operator, since the underlying data of the class is represented as a classic C-style pointer. the
    // potential fix for the pointer arithmetic would have been consisted of using, as an alternative, the STL arrays or
    // vectors with their iterators methods. But, as they are not currently used, there is no possible workaround for
    // the classic C-style arrays. Please see also the other rational, for the check_pointer_arithmetic_with_non_final warnings.

    T* end() const
    {
        if (m_values != nullptr)
        {
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here by using the indexing operator, which is compliant.
            return &m_values[m_size];
        }
        return nullptr;
    }

    /** \brief Returns the size of the array */
    size_t size() const
    {
        return m_size;
    }

    /** \brief Dereference operator */
    constexpr T& operator[](size_t idx) const
    {
        if (m_values == nullptr || idx > m_size)
        {
            // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is the only way to notify the caller of this function of an error.
            throw std::out_of_range("either the array does not exist or index is out of range");
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here by using the indexing operator, which is compliant.
        return m_values[idx];
    }

private:
    T* m_values{};
    size_t m_size{};
};

/**
 * \brief Reference to an immutable array with fixed size
 *
 * This class is designed for safely using fixed size arrays while
 * staying independent from the array size in the class type.
 *
 * \remark Since the class points to an immutable array, it will
 * always return const references.
 */
template<typename T>
class const_array_ref
{
public:
    /**
     * @brief Default constructor.
     */
    constexpr const_array_ref() : m_values(nullptr), m_size(0)
    {
    }

    /** @brief Constructor with explicit nullptr assignment. */
    constexpr const_array_ref(std::nullptr_t) : const_array_ref()
    {
    }

    /** \brief Constructor for a C-style fixed-size array */
    template<size_t N>
    const_array_ref(const T (&vals)[N]) : m_values(vals), m_size(N)
    {
    }

    /** \brief Constructor for a pointer with separate size argument */
    const_array_ref(const T* vals, size_t size) : m_values(vals), m_size(size)
    {
    }

    // /** \brief No move operations, as there is no ownership */
    // // TODO: We need this for the empty initializer use case !?
    // const_array_ref(const_array_ref&& other) = default;

    // /** \brief No move operations, as there is no ownership */
    // const_array_ref& operator=(const_array_ref&& other) = default;

    // /** \brief Copy constructor */
    // const_array_ref(const const_array_ref& other) = default;

    // /** \brief Copy assignment */
    // const_array_ref& operator=(const const_array_ref& other) = default;

    /** \brief Begin iterator */
    const T* begin() const
    {
        // it makes more sense to check for nullptr to avoid coverity warnings, rather than including comments here and
        // adding coverity warnings (marked as intentional, however), so a manual fix is preferred
        if (m_values != nullptr)
        {
            return m_values;
        }
        return nullptr;
    }

    /** \brief End iterator */
    const T* end() const
    {
        if (m_values == nullptr)
        {
            return nullptr;
        }
        // coverity[autosar_cpp14_m5_0_15_violation] the array is not null and the size is not out of bounds, since it keeps the number of the elements of the array.
        return end(&m_values);
    }

    /** \brief Returns the size of the array */
    size_t size() const
    {
        return m_size;
    }

    /** \brief Dereference operator */
    constexpr const T& operator[](size_t idx) const
    {
        if (idx > m_size || m_values == nullptr)
        {
            // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is the only way to notify the caller of this function of an error.
            throw std::out_of_range("either the array does not exist or index is out of range");
        }
        return get(&m_values, idx);
    }

private:
    // rational for the RULECHECKER for check_pointer_arithmetic_with_non_final: a manual fix in the code cannot be
    // provided. the options that are viable for the fix can be either using the const end method (which does not solve
    // the warning), or using an std::array or std::vector and use their end method, which returns the pointer to the
    // end of the array (but the underlying current representation is based on classic C-style pointers, so also these
    // solutions cannot be currently applied)

    // RULECHECKER_comment(3, 8, check_pointer_arithmetic_with_non_final, "the array is not null and the size is not out of bounds, since it keeps the number of the elements of the array. the warning would have been completely eliminated if STL vectors or arrays were used for the underlying object representation.", true);
    /** \brief End iterator */
    const T* end(const T* const values[]) const
    {
        // coverity[autosar_cpp14_m5_0_15_violation] the array is not null and the size is not out of bounds, since it keeps the number of the elements of the array.
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here by using the indexing operator, which is compliant.
        return &(*values)[m_size];
    }

    /** \brief Dereference operator */
    static constexpr const T& get(const T* const values[], size_t idx)
    {
        if (values != nullptr)
        {
            return (*values)[idx];
        }
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is the only way to notify the caller of this function of an error.
        throw std::invalid_argument("The values array is null");
    }

    const T* m_values;
    size_t m_size;
};

} // namespace utils
} // namespace com

#endif // COM_UTILS_ARRAY_REF_HPP
