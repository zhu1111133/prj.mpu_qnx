/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "key_value_storage/kvs_impl.h"
#include "key_value_storage/kvs_type.h"
#include "utils/global_constants.h"
#include "utils/logging.h"
#include "utils/persistency_helper.h"
#include "utils/serializer.h"

#include <ara/per/key_value_storage.h>
#include <ara/per/per_error_domain.h>

#include <ara/core/pmr/memory_resource.h>
#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include <ara/core/utility.h>
#include <ara/core/vector.h>

#include <cstdint>
#include <cstring>
#include <limits>
#include <type_traits>

using namespace key_value_storage;

using ara::core::Byte;
using ara::core::Result;
using ara::core::String;
using ara::core::StringView;
using ara::core::Vector;
using ara::per::PerErrc;

/// @param type calculate KVS_DATA bits
/// @return the correct bits, or 0 on unsupported type
namespace
{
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

/// @brief Specialization supports Vector<T>: (u)int8-64_t, bool, float, double, Byte.
template <class T>
class UsrKvs<Vector<T>>
{
public:
    /// @brief Returns 0 for an invalid type.
    static constexpr std::uint16_t
    getType() noexcept
    {
        std::uint16_t type { UsrKvs<T>::getType() };

        // check if we're Vector<Byte>
        if (std::is_same<T, Byte>::value)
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

}  // namespace

namespace
{
/// @brief Base definition supporting nothing.
template <class T, class = void>
class ValueHelper
{ };

/// @brief Specialization supports: (u)int8-64_t, bool, float, double.
template <class T>
class ValueHelper<T, typename std::enable_if<UsrKvs<T>::getType() != 0>::type>
{
public:
    static Result<T>
    Get(StringView key, const ara::per::KeyValueStorage& kvs) noexcept
    {
        // check key size is in bounds
        if (key.size() > std::numeric_limits<std::uint16_t>::max())
        {
            ARA_PER_LOG_ERROR() << "Requested key exceeding max length '" << std::numeric_limits<std::uint16_t>::max()
                                << "' with length '" << key.size() << "'";
            return Result<T>::FromError(PerErrc::kExtInternal);
        }

        std::uint16_t storedKvsType { 0U };
        Result<Vector<std::uint8_t>> valueBytesRes { kvs.FetchValueFromRamtable(key, storedKvsType) };
        if (valueBytesRes.HasValue())
        {
            if (storedKvsType == UsrKvs<T>::getType())
            {
                Vector<uint8_t> valueBytes { std::move(valueBytesRes).Value() };
                return utils::Deserializer::convertVectorByteDataType<T>(valueBytes);
            }
            else
            {
                ARA_PER_LOG_ERROR() << "Type requested '" << UsrKvs<T>::getType() << "' did not match type stored '"
                                    << storedKvsType << "'";
                return Result<T>::FromError(PerErrc::kDataTypeMismatch);
            }
        }
        else
        {
            ARA_PER_LOG_ERROR() << "Failed to fetch value from RAM table for key '" << key << "' and type '"
                                << UsrKvs<T>::getType() << "'";
            return Result<T>::FromError(valueBytesRes.Error());
        }
    }

    static Result<void>
    Set(StringView key, const T& value, ara::per::KeyValueStorage& kvs) noexcept
    {
        // check key size is in bounds
        if (key.size() > std::numeric_limits<std::uint16_t>::max())
        {
            ARA_PER_LOG_ERROR() << "Requested key exceeding max length '" << std::numeric_limits<std::uint16_t>::max()
                                << "' with length '" << key.size() << "'";
            return Result<void>::FromError(PerErrc::kExtInternal);
        }

        // check type of value stored matches
        std::uint16_t storedKvsType { 0U };
        Result<Vector<std::uint8_t>> res { kvs.FetchValueFromRamtable(key, storedKvsType) };
        // res.HasValue() is false both on error, and if key doesn't exist
        if (res.HasValue() && (storedKvsType != UsrKvs<T>::getType()))
        {
            ARA_PER_LOG_ERROR() << "Type requested '" << UsrKvs<T>::getType() << "' did not match type stored '"
                                << storedKvsType << "'";
            return Result<void>::FromError(PerErrc::kDataTypeMismatch);
        }

        // serialize our value
        Vector<std::uint8_t> valueBytes {};
        utils::Serializer::convertDataTypeToByteArray(value, valueBytes);
        // store value
        std::uint16_t usrKvsType { UsrKvs<T>::getType() };
        kvs.SetValueToRamtable(key, valueBytes, usrKvsType);
        return {};
    }
};

/// @brief Specialization supports Vector<T>: (u)int8-64_t, bool, float, double, Byte.
template <class T>
class ValueHelper<Vector<T>, typename std::enable_if<UsrKvs<Vector<T>>::getType() != 0>::type>
{
public:
    static Result<Vector<T>>
    Get(StringView key, const ara::per::KeyValueStorage& kvs) noexcept
    {
        // check key size is in bounds
        if (key.size() > std::numeric_limits<std::uint16_t>::max())
        {
            ARA_PER_LOG_ERROR() << "Requested key exceeding max length '" << std::numeric_limits<std::uint16_t>::max()
                                << "' with length '" << key.size() << "'";
            return Result<Vector<T>>::FromError(PerErrc::kExtInternal);
        }

        std::uint16_t storedKvsType { 0U };
        Result<Vector<std::uint8_t>> valueBytesRes { kvs.FetchValueFromRamtable(key, storedKvsType) };
        if (valueBytesRes.HasValue())
        {
            if (storedKvsType == UsrKvs<Vector<T>>::getType())
            {
                // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
                uint32_t size { static_cast<std::uint32_t>(valueBytesRes.Value().size()) };
                Vector<T> value {};
                Vector<std::uint8_t> valueBytes { std::move(valueBytesRes).Value() };
                utils::Deserializer::convertByteArrayToVector<T>(valueBytes, size, value);
                return value;
            }
            else
            {
                ARA_PER_LOG_ERROR() << "Type requested '" << UsrKvs<Vector<T>>::getType()
                                    << "' did not match type stored '" << storedKvsType << "'";
                return Result<Vector<T>>::FromError(PerErrc::kDataTypeMismatch);
            }
        }
        else
        {
            ARA_PER_LOG_ERROR() << "Failed to fetch value from RAM table for key '" << key << "' and type '"
                                << UsrKvs<Vector<T>>::getType() << "'";
            return Result<Vector<T>>::FromError(valueBytesRes.Error());
        }
    }

    static Result<void>
    Set(StringView key, const Vector<T>& value, ara::per::KeyValueStorage& kvs) noexcept
    {
        // check value is not empty
        if (value.empty())
        {
            ARA_PER_LOG_ERROR() << "Passed empty value";
            return Result<void>::FromError(PerErrc::kExtInternal);
        }

        // check key size is in bounds
        if (key.size() > std::numeric_limits<std::uint16_t>::max())
        {
            ARA_PER_LOG_ERROR() << "Requested key exceeding max length '" << std::numeric_limits<std::uint16_t>::max()
                                << "' with length '" << key.size() << "'";
            return Result<void>::FromError(PerErrc::kExtInternal);
        }

        // check type of value stored matches
        std::uint16_t storedKvsType { 0U };
        Result<Vector<std::uint8_t>> res { kvs.FetchValueFromRamtable(key, storedKvsType) };
        // res.HasValue() is false both on error, and if key doesn't exist
        if (res.HasValue() && (storedKvsType != UsrKvs<Vector<T>>::getType()))
        {
            ARA_PER_LOG_ERROR() << "Type requested '" << UsrKvs<Vector<T>>::getType() << "' did not match type stored '"
                                << storedKvsType << "'";
            return Result<void>::FromError(PerErrc::kDataTypeMismatch);
        }

        // serialize value
        Vector<std::uint8_t> valueBytes {};
        valueBytes.resize(sizeof(T) * value.size());
        // necessary to support Vector<bool>
        std::uint8_t* dst { valueBytes.data() };
        for (T elem : value)
        {
            static_cast<void>(std::memcpy(dst, &elem, sizeof(T)));
            // coverity[autosar_cpp14_m5_0_15_violation] Case of array indexing, memory position is moved to next position in serialised data
            dst += sizeof(T);
        }

        // store value
        std::uint16_t usrKvsType { UsrKvs<Vector<T>>::getType() };
        kvs.SetValueToRamtable(key, valueBytes, usrKvsType);
        return {};
    }
};

/// @brief Specialization supports: String.
/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: VALUE_MAX
template <>
class ValueHelper<String>
{
public:
    static Result<String>
    Get(StringView key, const ara::per::KeyValueStorage& kvs) noexcept
    {
        // check key size is in bounds
        if (key.size() > std::numeric_limits<std::uint16_t>::max())
        {
            ARA_PER_LOG_ERROR() << "Requested key exceeding max length '" << std::numeric_limits<std::uint16_t>::max()
                                << "' with length '" << key.size() << "'";
            return Result<String>::FromError(PerErrc::kExtInternal);
        }

        std::uint16_t storedKvsType { 0U };
        Result<Vector<std::uint8_t>> valueBytesRes { kvs.FetchValueFromRamtable(key, storedKvsType) };
        if (valueBytesRes.HasValue())
        {
            if (storedKvsType == KVS_DATA_TYPE_STRING)
            {
                ara::core::pmr::polymorphic_allocator<void> alloc { GLOBAL_MEM::get().get_memory_resource() };
                utils::pmr::String value { alloc };
                Vector<std::uint8_t> valueBytes { std::move(valueBytesRes).Value() };
                utils::Deserializer::convertByteArrayToDataString(valueBytes, value);
                ara::core::String output;
                try
                {
                    output = value;
                }
                catch (std::bad_alloc&)
                {
                    ARA_PER_LOG_ALLOC_FAILED(value.size(), "ara::core::String");
                    return Result<String>::FromError(PerErrc::kExtInternal);
                }
                return output;
            }
            else
            {
                ARA_PER_LOG_ERROR() << "Type requested '" << KVS_DATA_TYPE_STRING << "' did not match type stored '"
                                    << storedKvsType << "'";
                return Result<String>::FromError(PerErrc::kDataTypeMismatch);
            }
        }
        else
        {
            ARA_PER_LOG_ERROR() << "Failed to fetch value from RAM table for key '" << key << "' and type '"
                                << KVS_DATA_TYPE_STRING << "'";
            return Result<String>::FromError(valueBytesRes.Error());
        }
    }

    static Result<void>
    Set(StringView key, const String& value, ara::per::KeyValueStorage& kvs) noexcept
    {
        // check key size is in bounds
        if (key.size() > std::numeric_limits<std::uint16_t>::max())
        {
            ARA_PER_LOG_ERROR() << "Requested key exceeding max length '" << std::numeric_limits<std::uint16_t>::max()
                                << "' with length '" << key.size() << "'";
            return Result<void>::FromError(PerErrc::kExtInternal);
        }

        // check type of value stored matches
        std::uint16_t storedKvsType { 0U };
        Result<Vector<std::uint8_t>> res { kvs.FetchValueFromRamtable(key, storedKvsType) };
        // res.HasValue() is false both on error, and if key doesn't exist
        if (res.HasValue() && (storedKvsType != KVS_DATA_TYPE_STRING))
        {
            ARA_PER_LOG_ERROR() << "Type requested '" << KVS_DATA_TYPE_STRING << "' did not match type stored '"
                                << storedKvsType << "'";
            return Result<void>::FromError(PerErrc::kDataTypeMismatch);
        }

        // serialize value
        Vector<std::uint8_t> valueBytes {};
        utils::Serializer::convertDataStringToByteArray(value, valueBytes);

        // store value
        std::uint16_t usrKvsType { KVS_DATA_TYPE_STRING };
        kvs.SetValueToRamtable(key, valueBytes, usrKvsType);
        return {};
    }
};

}  // namespace

namespace ara
{
namespace per
{

template <class T>
Result<T>
KeyValueStorage::GetValue(StringView key) const noexcept
{
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << key;
    utils::AbortIfPersistencyNotInitialized();
    return ValueHelper<T>::Get(key, *this);
}

// clang-format off
template Result<std::int8_t> KeyValueStorage::GetValue(StringView) const noexcept;
template Result<std::int16_t> KeyValueStorage::GetValue(StringView) const noexcept;
template Result<std::int32_t> KeyValueStorage::GetValue(StringView) const noexcept;
template Result<std::int64_t> KeyValueStorage::GetValue(StringView) const noexcept;
template Result<std::uint8_t> KeyValueStorage::GetValue(StringView) const noexcept;
template Result<std::uint16_t> KeyValueStorage::GetValue(StringView) const noexcept;
template Result<std::uint32_t> KeyValueStorage::GetValue(StringView) const noexcept;
template Result<std::uint64_t> KeyValueStorage::GetValue(StringView) const noexcept;
template Result<bool> KeyValueStorage::GetValue(StringView) const noexcept;
template Result<float> KeyValueStorage::GetValue(StringView) const noexcept;
template Result<double> KeyValueStorage::GetValue(StringView) const noexcept;

template Result<Vector<std::int8_t>> KeyValueStorage::GetValue(StringView) const noexcept;
template Result<Vector<std::int16_t>> KeyValueStorage::GetValue(StringView) const noexcept;
template Result<Vector<std::int32_t>> KeyValueStorage::GetValue(StringView) const noexcept;
template Result<Vector<std::int64_t>> KeyValueStorage::GetValue(StringView) const noexcept;
template Result<Vector<std::uint8_t>> KeyValueStorage::GetValue(StringView) const noexcept;
template Result<Vector<std::uint16_t>> KeyValueStorage::GetValue(StringView) const noexcept;
template Result<Vector<std::uint32_t>> KeyValueStorage::GetValue(StringView) const noexcept;
template Result<Vector<std::uint64_t>> KeyValueStorage::GetValue(StringView) const noexcept;
template Result<Vector<bool>> KeyValueStorage::GetValue(StringView) const noexcept;
template Result<Vector<float>> KeyValueStorage::GetValue(StringView) const noexcept;
template Result<Vector<double>> KeyValueStorage::GetValue(StringView) const noexcept;
template Result<Vector<Byte>> KeyValueStorage::GetValue(StringView) const noexcept;

template Result<String> KeyValueStorage::GetValue(StringView) const noexcept;

// clang-format on

template <class T>
Result<void>
KeyValueStorage::SetValue(StringView key, const T& value) noexcept
{
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << key;
    utils::AbortIfPersistencyNotInitialized();

    // check if the KVS is writable
    if (!IsWritable())
    {
        ARA_PER_LOG_ERROR() << "Tried to modify a key value storage which is not writable";
        return Result<void>::FromError(PerErrc::kIllegalWriteAccess);
    }

    return SetValueLocal(key, value);
}

template <class T>
Result<void>
KeyValueStorage::SetValueLocal(StringView key, const T& value) noexcept
{
    return ValueHelper<T>::Set(key, value, *this);
}

// clang-format off
template Result<void> KeyValueStorage::SetValue(StringView, const std::int8_t&) noexcept;
template Result<void> KeyValueStorage::SetValue(StringView, const std::int16_t&) noexcept;
template Result<void> KeyValueStorage::SetValue(StringView, const std::int32_t&) noexcept;
template Result<void> KeyValueStorage::SetValue(StringView, const std::int64_t&) noexcept;
template Result<void> KeyValueStorage::SetValue(StringView, const std::uint8_t&) noexcept;
template Result<void> KeyValueStorage::SetValue(StringView, const std::uint16_t&) noexcept;
template Result<void> KeyValueStorage::SetValue(StringView, const std::uint32_t&) noexcept;
template Result<void> KeyValueStorage::SetValue(StringView, const std::uint64_t&) noexcept;
template Result<void> KeyValueStorage::SetValue(StringView, const bool&) noexcept;
template Result<void> KeyValueStorage::SetValue(StringView, const float&) noexcept;
template Result<void> KeyValueStorage::SetValue(StringView, const double&) noexcept;

template Result<void> KeyValueStorage::SetValue(StringView, const Vector<std::int8_t>&) noexcept;
template Result<void> KeyValueStorage::SetValue(StringView, const Vector<std::int16_t>&) noexcept;
template Result<void> KeyValueStorage::SetValue(StringView, const Vector<std::int32_t>&) noexcept;
template Result<void> KeyValueStorage::SetValue(StringView, const Vector<std::int64_t>&) noexcept;
template Result<void> KeyValueStorage::SetValue(StringView, const Vector<std::uint8_t>&) noexcept;
template Result<void> KeyValueStorage::SetValue(StringView, const Vector<std::uint16_t>&) noexcept;
template Result<void> KeyValueStorage::SetValue(StringView, const Vector<std::uint32_t>&) noexcept;
template Result<void> KeyValueStorage::SetValue(StringView, const Vector<std::uint64_t>&) noexcept;
template Result<void> KeyValueStorage::SetValue(StringView, const Vector<bool>&) noexcept;
template Result<void> KeyValueStorage::SetValue(StringView, const Vector<float>&) noexcept;
template Result<void> KeyValueStorage::SetValue(StringView, const Vector<double>&) noexcept;
template Result<void> KeyValueStorage::SetValue(StringView, const Vector<Byte>&) noexcept;

template Result<void> KeyValueStorage::SetValue(StringView, const String&) noexcept;


template Result<void> KeyValueStorage::SetValueLocal(StringView, const std::int8_t&) noexcept;
template Result<void> KeyValueStorage::SetValueLocal(StringView, const std::int16_t&) noexcept;
template Result<void> KeyValueStorage::SetValueLocal(StringView, const std::int32_t&) noexcept;
template Result<void> KeyValueStorage::SetValueLocal(StringView, const std::int64_t&) noexcept;
template Result<void> KeyValueStorage::SetValueLocal(StringView, const std::uint8_t&) noexcept;
template Result<void> KeyValueStorage::SetValueLocal(StringView, const std::uint16_t&) noexcept;
template Result<void> KeyValueStorage::SetValueLocal(StringView, const std::uint32_t&) noexcept;
template Result<void> KeyValueStorage::SetValueLocal(StringView, const std::uint64_t&) noexcept;
template Result<void> KeyValueStorage::SetValueLocal(StringView, const bool&) noexcept;
template Result<void> KeyValueStorage::SetValueLocal(StringView, const float&) noexcept;
template Result<void> KeyValueStorage::SetValueLocal(StringView, const double&) noexcept;

template Result<void> KeyValueStorage::SetValueLocal(StringView, const Vector<std::int8_t>&) noexcept;
template Result<void> KeyValueStorage::SetValueLocal(StringView, const Vector<std::int16_t>&) noexcept;
template Result<void> KeyValueStorage::SetValueLocal(StringView, const Vector<std::int32_t>&) noexcept;
template Result<void> KeyValueStorage::SetValueLocal(StringView, const Vector<std::int64_t>&) noexcept;
template Result<void> KeyValueStorage::SetValueLocal(StringView, const Vector<std::uint8_t>&) noexcept;
template Result<void> KeyValueStorage::SetValueLocal(StringView, const Vector<std::uint16_t>&) noexcept;
template Result<void> KeyValueStorage::SetValueLocal(StringView, const Vector<std::uint32_t>&) noexcept;
template Result<void> KeyValueStorage::SetValueLocal(StringView, const Vector<std::uint64_t>&) noexcept;
template Result<void> KeyValueStorage::SetValueLocal(StringView, const Vector<bool>&) noexcept;
template Result<void> KeyValueStorage::SetValueLocal(StringView, const Vector<float>&) noexcept;
template Result<void> KeyValueStorage::SetValueLocal(StringView, const Vector<double>&) noexcept;
template Result<void> KeyValueStorage::SetValueLocal(StringView, const Vector<Byte>&) noexcept;

template Result<void> KeyValueStorage::SetValueLocal(StringView, const String&) noexcept;
// clang-format on

}  // namespace per
}  // namespace ara
