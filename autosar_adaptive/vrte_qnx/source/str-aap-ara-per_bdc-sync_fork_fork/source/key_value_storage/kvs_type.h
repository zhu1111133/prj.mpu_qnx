#ifndef KEY_VALUE_STORAGE_KVS_TYPE_H
#define KEY_VALUE_STORAGE_KVS_TYPE_H

#include <ara/core/string.h>
#include <ara/core/utility.h>
#include <ara/core/vector.h>

#include <cstdint>
#include <type_traits>

namespace key_value_storage
{

/// @brief  magic pattern for KVS element
static constexpr const std::uint32_t KVP_SYNC { 0x3A40030AU };
/// @brief  magic pattern for end of transaction
static constexpr const std::uint32_t KVS_END { 0x3A40040AU };

static constexpr std::uint16_t KVS_DATA_TYPE_INT { 0x0001U };
static constexpr std::uint16_t KVS_DATA_TYPE_FLOAT { 0x0002U };
static constexpr std::uint16_t KVS_DATA_TYPE_DOUBLE { 0x0004U };
static constexpr std::uint16_t KVS_DATA_TYPE_STRING { 0x0008U };
static constexpr std::uint16_t KVS_DATA_TYPE_BOOL { 0x0010U };
static constexpr std::uint16_t KVS_DATA_TYPE_VECTOR { 0x0020U };
static constexpr std::uint16_t KVS_DATA_TYPE_BIT_LENGTH_8 { 0x0040U };
static constexpr std::uint16_t KVS_DATA_TYPE_BIT_LENGTH_16 { 0x0080U };
static constexpr std::uint16_t KVS_DATA_TYPE_BIT_LENGTH_32 { 0x0100U };
static constexpr std::uint16_t KVS_DATA_TYPE_BIT_LENGTH_64 { 0x0200U };
static constexpr std::uint16_t KVS_DATA_TYPE_SIGNED { 0x0400U };
static constexpr std::uint16_t KVS_DATA_TYPE_UNSIGNED { 0x0800U };
static constexpr std::uint16_t KVS_DATA_TYPE_BYTE { 0x1000U };

/// @brief Specialization supports: (u)int8-64_t, bool, float, double.
template <class T>
class UsrKvs
{
public:
    /// @brief Returns 0 for an unsupported type.
    // RULECHECKER_comment(1, 2, check_max_control_nesting_depth, "Nested conditionals formatted clearly, make understanding intention easier for reviewers.", true);
    static constexpr std::uint16_t
    getType() noexcept
    {
        std::uint16_t type {};

        // check types
        if (std::is_same<T, std::int8_t>::value || std::is_same<T, std::uint8_t>::value)
        {
            type |= static_cast<unsigned>(KVS_DATA_TYPE_BIT_LENGTH_8);
        }
        else if (std::is_same<T, std::int16_t>::value || std::is_same<T, std::uint16_t>::value)
        {
            type |= static_cast<unsigned>(KVS_DATA_TYPE_BIT_LENGTH_16);
        }
        else if (std::is_same<T, std::int32_t>::value || std::is_same<T, std::uint32_t>::value)
        {
            type |= static_cast<unsigned>(KVS_DATA_TYPE_BIT_LENGTH_32);
        }
        else if (std::is_same<T, std::int64_t>::value || std::is_same<T, std::uint64_t>::value)
        {
            type |= static_cast<unsigned>(KVS_DATA_TYPE_BIT_LENGTH_64);
        }
        else if (std::is_same<T, bool>::value)
        {
            type |= static_cast<unsigned>(KVS_DATA_TYPE_BOOL);
        }
        else if (std::is_same<T, float>::value)
        {
            type |= static_cast<unsigned>(KVS_DATA_TYPE_FLOAT);
        }
        else if (std::is_same<T, double>::value)
        {
            type |= static_cast<unsigned>(KVS_DATA_TYPE_DOUBLE);
        }
        else  // required by MISRA 6-4-2
        { }

        // generic info (if type matches one of the above)
        // coverity[autosar_cpp14_m0_1_2_violation] process required by design.
        // coverity[autosar_cpp14_m0_1_9_violation] process required by design.
        if ((type != 0U) && std::is_integral<T>::value && !std::is_same<T, bool>::value)
        {
            type |= static_cast<unsigned>(KVS_DATA_TYPE_INT);
            if (std::is_signed<T>::value)
            {
                type |= static_cast<unsigned>(KVS_DATA_TYPE_SIGNED);
            }
            else
            {
                type |= static_cast<unsigned>(KVS_DATA_TYPE_UNSIGNED);
            }
        }

        return type;
    }
};

/// @cond
/// @brief Specialization supports Vector<T>: (u)int8-64_t, bool, float, double, Byte.
template <class T>
class UsrKvs<ara::core::Vector<T>>
{
public:
    /// @brief Returns 0 for an unsupported type.
    static constexpr std::uint16_t
    getType() noexcept
    {
        std::uint16_t type { UsrKvs<T>::getType() };

        // check if we're Vector<Byte>
        if (std::is_same<T, ara::core::Byte>::value)
        {
            type = KVS_DATA_TYPE_BYTE;
        }

        // only set this if non-zero
        // coverity[autosar_cpp14_m0_1_2_violation] process required by design.
        // coverity[autosar_cpp14_m0_1_9_violation] process required by design.
        if (type != 0U)
        {
            type |= static_cast<unsigned>(KVS_DATA_TYPE_VECTOR);
        }

        return type;
    }
};

/// @endcond

/// @cond
/// @brief Specialization supports String.
template <>
class UsrKvs<ara::core::String>
{
public:
    /// @brief Returns 0 for an unsupported type (never in this case).
    static constexpr std::uint16_t
    getType() noexcept
    {
        return KVS_DATA_TYPE_STRING;
    }
};

/// @endcond

}  // namespace key_value_storage

#endif  // KEY_VALUE_STORAGE_KVS_TYPE_H
