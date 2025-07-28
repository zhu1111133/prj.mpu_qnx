#ifndef CHECKED_ARITHMETIC_H
#define CHECKED_ARITHMETIC_H

#include <ara/per/per_error_domain.h>

#include <ara/core/result.h>

#include <limits>

namespace utils
{
/// @brief Utility class for arithmetic operation with error check.
template <typename T>
class CheckedArithmetic
{
public:
    /**
     * @brief Adds argument variables, and checks that min and max boundaries are not exceeded.  
     * @param[in] lhs first value
     * @param[in] rhs second value
     * @return Arithmetic result or error code if there was an overflow.
     */
    static ara::core::Result<T>
    add(T lhs, T rhs)
    {
        // check max side over flow case
        if ((static_cast<T>(0) < lhs) && (static_cast<T>(0) < rhs))
        {
            if (lhs > (std::numeric_limits<T>::max() - rhs))
            {
                return ara::core::Result<T>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
            }
        }
        // check min side over flow case
        // coverity[autosar_cpp14_m0_1_2_violation] process required by design.
        // coverity[autosar_cpp14_m0_1_9_violation] process required by design.
        else if ((lhs < static_cast<T>(0)) && (rhs < static_cast<T>(0)))
        {
            if (lhs < (std::numeric_limits<T>::min() - rhs))
            {
                return ara::core::Result<T>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
            }
        }
        else
        {
            // not need to check
        }
        return ara::core::Result<T>::FromValue(lhs + rhs);
    }

    /**
     * @brief Subtractions argument variables, and checks that min and max boundaries are not exceeded. 
     * @param[in] lhs first value
     * @param[in] rhs second value
     * @return Arithmetic result or error code if there was an overflow. 
     */
    static ara::core::Result<T>
    sub(T lhs, T rhs)
    {
        // check max side over flow case
        if ((static_cast<T>(0) <= lhs) && (rhs < static_cast<T>(0)))
        {
            if (lhs > (std::numeric_limits<T>::max() + rhs))
            {
                return ara::core::Result<T>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
            }
        }
        // check min side over flow case
        else if (static_cast<T>(0) < rhs)
        {
            if (lhs < (std::numeric_limits<T>::min() + rhs))
            {
                return ara::core::Result<T>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
            }
        }
        else
        {
            // not need to check
        }
        return ara::core::Result<T>::FromValue(lhs - rhs);
    }

    /**
     * @brief Increment the value of the argument. Guard the limit value.
     * @param[in] value target value
     * @return Arithmetic result.
     */
    static T
    safeIncrement(T value)
    {
        T tempValue { value };
        if (value < std::numeric_limits<T>::max())
        {
            tempValue++;
        }
        return tempValue;
    }

    /**
     * @brief Increment the value of the argument, and checks that and max boundaries are not exceeded. 
     * @param[in] value target value
     * @return Arithmetic result or error code if there was an overflow. 
     */
    static ara::core::Result<T>
    increment(T value)
    {
        if (value < std::numeric_limits<T>::max())
        {
            T tempValue { value };
            tempValue++;
            return tempValue;
        }
        else
        {
            return ara::core::Result<T>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
        }
    }

    /**
     * @brief Multiply argument variables, and checks that min and max boundaries are not exceeded. 
     * @param[in] lhs first value
     * @param[in] rhs second value
     * @return Arithmetic result or error code if there was an overflow. 
     */
    // RULECHECKER_comment(2, 1, check_max_control_nesting_depth, "Safety considered in core function already", true);
    static ara::core::Result<T>
    multiply(T lhs, T rhs)
    {
        // check over flow case
        if ((lhs != static_cast<T>(0)) && (rhs != static_cast<T>(0)))
        {
            if ((static_cast<T>(0) < lhs) && (static_cast<T>(0) < rhs))
            {
                // check max side over flow case
                if (lhs > (std::numeric_limits<T>::max() / rhs))
                {
                    return ara::core::Result<T>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
                }
            }
            // coverity[autosar_cpp14_m0_1_2_violation] process required by design.
            // coverity[autosar_cpp14_m0_1_9_violation] process required by design.
            else if ((lhs < static_cast<T>(0)) && (rhs < static_cast<T>(0)))
            {
                // check max side over flow case
                if ((lhs == std::numeric_limits<T>::min()) || (rhs == std::numeric_limits<T>::min()))
                {
                    return ara::core::Result<T>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
                }

                // check max side over flow case
                T absLhs { lhs * static_cast<T>(-1) };
                T absRhs { rhs * static_cast<T>(-1) };
                if (absLhs > (std::numeric_limits<T>::max() / absRhs))
                {
                    return ara::core::Result<T>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
                }
            }
            else if ((lhs < static_cast<T>(0)) && (static_cast<T>(0) < rhs))
            {
                // check min side over flow case
                if (lhs < (std::numeric_limits<T>::min() / rhs))
                {
                    return ara::core::Result<T>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
                }
            }
            else
            {
                // case: (static_cast<T>(0) < lhs) && (rhs < static_cast<T>(0))
                // check min side over flow case
                if (rhs < (std::numeric_limits<T>::min() / lhs))
                {
                    return ara::core::Result<T>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
                }
            }
        }
        else
        {
            // not need to check
        }
        return ara::core::Result<T>::FromValue(lhs * rhs);
    }
};
}  // namespace utils

#endif  // CHECKED_ARITHMETIC_H