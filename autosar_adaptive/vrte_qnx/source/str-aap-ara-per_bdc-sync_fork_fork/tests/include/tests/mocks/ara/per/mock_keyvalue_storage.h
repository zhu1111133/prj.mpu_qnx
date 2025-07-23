/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_KEYVALUE_STORE_H
#define MOCK_KEYVALUE_STORE_H

#include "ara/per/key_value_storage.h"

#include <gmock/gmock.h>

using ara::core::Byte;
using ara::core::Result;
using ara::core::String;
using ara::core::StringView;
using ara::core::Vector;

class MockKeyValueStorage
{
public:
    MOCK_METHOD(Result<std::int8_t>, GetValueI8, (StringView), (const, noexcept));
    MOCK_METHOD(Result<std::int16_t>, GetValueI16, (StringView), (const, noexcept));
    MOCK_METHOD(Result<std::int32_t>, GetValueI32, (StringView), (const, noexcept));
    MOCK_METHOD(Result<std::int64_t>, GetValueI64, (StringView), (const, noexcept));
    MOCK_METHOD(Result<std::uint8_t>, GetValueU8, (StringView), (const, noexcept));
    MOCK_METHOD(Result<std::uint16_t>, GetValueU16, (StringView), (const, noexcept));
    MOCK_METHOD(Result<std::uint32_t>, GetValueU32, (StringView), (const, noexcept));
    MOCK_METHOD(Result<std::uint64_t>, GetValueU64, (StringView), (const, noexcept));
    MOCK_METHOD(Result<bool>, GetValueBool, (StringView), (const, noexcept));
    MOCK_METHOD(Result<float>, GetValueF32, (StringView), (const, noexcept));
    MOCK_METHOD(Result<double>, GetValueF64, (StringView), (const, noexcept));
    MOCK_METHOD(Result<String>, GetValueString, (StringView), (const, noexcept));

    MOCK_METHOD(Result<Vector<std::int8_t>>, GetValueVecI8, (StringView), (const, noexcept));
    MOCK_METHOD(Result<Vector<std::int16_t>>, GetValueVecI16, (StringView), (const, noexcept));
    MOCK_METHOD(Result<Vector<std::int32_t>>, GetValueVecI32, (StringView), (const, noexcept));
    MOCK_METHOD(Result<Vector<std::int64_t>>, GetValueVecI64, (StringView), (const, noexcept));
    MOCK_METHOD(Result<Vector<std::uint8_t>>, GetValueVecU8, (StringView), (const, noexcept));
    MOCK_METHOD(Result<Vector<std::uint16_t>>, GetValueVecU16, (StringView), (const, noexcept));
    MOCK_METHOD(Result<Vector<std::uint32_t>>, GetValueVecU32, (StringView), (const, noexcept));
    MOCK_METHOD(Result<Vector<std::uint64_t>>, GetValueVecU64, (StringView), (const, noexcept));
    MOCK_METHOD(Result<Vector<bool>>, GetValueVecBool, (StringView), (const, noexcept));
    MOCK_METHOD(Result<Vector<float>>, GetValueVecF32, (StringView), (const, noexcept));
    MOCK_METHOD(Result<Vector<double>>, GetValueVecF64, (StringView), (const, noexcept));
    MOCK_METHOD(Result<Vector<String>>, GetValueVecString, (StringView), (const, noexcept));

    MOCK_METHOD(Result<Vector<Byte>>, GetValueVecByte, (StringView), (const, noexcept));

    MOCK_METHOD(Result<void>, SetValueI8, (StringView, const std::int8_t&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueI16, (StringView, const std::int16_t&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueI32, (StringView, const std::int32_t&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueI64, (StringView, const std::int64_t&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueU8, (StringView, const std::uint8_t&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueU16, (StringView, const std::uint16_t&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueU32, (StringView, const std::uint32_t&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueU64, (StringView, const std::uint64_t&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueBool, (StringView, const bool&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueF32, (StringView, const float&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueF64, (StringView, const double&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueString, (StringView, const String&), (noexcept));

    MOCK_METHOD(Result<void>, SetValueVecI8, (StringView, const Vector<std::int8_t>&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueVecI16, (StringView, const Vector<std::int16_t>&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueVecI32, (StringView, const Vector<std::int32_t>&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueVecI64, (StringView, const Vector<std::int64_t>&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueVecU8, (StringView, const Vector<std::uint8_t>&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueVecU16, (StringView, const Vector<std::uint16_t>&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueVecU32, (StringView, const Vector<std::uint32_t>&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueVecU64, (StringView, const Vector<std::uint64_t>&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueVecBool, (StringView, const Vector<bool>&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueVecF32, (StringView, const Vector<float>&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueVecF64, (StringView, const Vector<double>&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueVecString, (StringView, const Vector<String>&), (noexcept));

    MOCK_METHOD(Result<void>, SetValueVecByte, (StringView, const Vector<Byte>&), (noexcept));

    MOCK_METHOD(Result<void>, SetValueLocalI8, (StringView, const std::int8_t&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueLocalI16, (StringView, const std::int16_t&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueLocalI32, (StringView, const std::int32_t&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueLocalI64, (StringView, const std::int64_t&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueLocalU8, (StringView, const std::uint8_t&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueLocalU16, (StringView, const std::uint16_t&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueLocalU32, (StringView, const std::uint32_t&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueLocalU64, (StringView, const std::uint64_t&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueLocalBool, (StringView, const bool&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueLocalF32, (StringView, const float&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueLocalF64, (StringView, const double&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueLocalString, (StringView, const String&), (noexcept));

    MOCK_METHOD(Result<void>, SetValueLocalVecI8, (StringView, const Vector<std::int8_t>&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueLocalVecI16, (StringView, const Vector<std::int16_t>&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueLocalVecI32, (StringView, const Vector<std::int32_t>&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueLocalVecI64, (StringView, const Vector<std::int64_t>&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueLocalVecU8, (StringView, const Vector<std::uint8_t>&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueLocalVecU16, (StringView, const Vector<std::uint16_t>&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueLocalVecU32, (StringView, const Vector<std::uint32_t>&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueLocalVecU64, (StringView, const Vector<std::uint64_t>&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueLocalVecBool, (StringView, const Vector<bool>&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueLocalVecF32, (StringView, const Vector<float>&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueLocalVecF64, (StringView, const Vector<double>&), (noexcept));
    MOCK_METHOD(Result<void>, SetValueLocalVecString, (StringView, const Vector<String>&), (noexcept));

    MOCK_METHOD(Result<void>, SetValueLocalVecByte, (StringView, const Vector<Byte>&), (noexcept));
};

MockKeyValueStorage* mockKeyValueStoragePtr = nullptr;

namespace ara
{
// read single
namespace per
{

template <>
Result<std::int8_t>
KeyValueStorage::GetValue(StringView key) const noexcept
{
    return mockKeyValueStoragePtr->GetValueI8(key);
}

template <>
Result<std::int16_t>
KeyValueStorage::GetValue(StringView key) const noexcept
{
    return mockKeyValueStoragePtr->GetValueI16(key);
}

template <>
Result<std::int32_t>
KeyValueStorage::GetValue(StringView key) const noexcept
{
    return mockKeyValueStoragePtr->GetValueI32(key);
}

template <>
Result<std::int64_t>
KeyValueStorage::GetValue(StringView key) const noexcept
{
    return mockKeyValueStoragePtr->GetValueI64(key);
}

template <>
Result<std::uint8_t>
KeyValueStorage::GetValue(StringView key) const noexcept
{
    return mockKeyValueStoragePtr->GetValueU8(key);
}

template <>
Result<std::uint16_t>
KeyValueStorage::GetValue(StringView key) const noexcept
{
    return mockKeyValueStoragePtr->GetValueU16(key);
}

template <>
Result<std::uint32_t>
KeyValueStorage::GetValue(StringView key) const noexcept
{
    return mockKeyValueStoragePtr->GetValueU32(key);
}

template <>
Result<std::uint64_t>
KeyValueStorage::GetValue(StringView key) const noexcept
{
    return mockKeyValueStoragePtr->GetValueU64(key);
}

template <>
Result<bool>
KeyValueStorage::GetValue(StringView key) const noexcept
{
    return mockKeyValueStoragePtr->GetValueBool(key);
}

template <>
Result<float>
KeyValueStorage::GetValue(StringView key) const noexcept
{
    return mockKeyValueStoragePtr->GetValueF32(key);
}

template <>
Result<double>
KeyValueStorage::GetValue(StringView key) const noexcept
{
    return mockKeyValueStoragePtr->GetValueF64(key);
}

template <>
Result<String>
KeyValueStorage::GetValue(StringView key) const noexcept
{
    return mockKeyValueStoragePtr->GetValueString(key);
}

}  // namespace per

// read vector
namespace per
{

template <>
Result<Vector<std::int8_t>>
KeyValueStorage::GetValue(StringView key) const noexcept
{
    return mockKeyValueStoragePtr->GetValueVecI8(key);
}

template <>
Result<Vector<std::int16_t>>
KeyValueStorage::GetValue(StringView key) const noexcept
{
    return mockKeyValueStoragePtr->GetValueVecI16(key);
}

template <>
Result<Vector<std::int32_t>>
KeyValueStorage::GetValue(StringView key) const noexcept
{
    return mockKeyValueStoragePtr->GetValueVecI32(key);
}

template <>
Result<Vector<std::int64_t>>
KeyValueStorage::GetValue(StringView key) const noexcept
{
    return mockKeyValueStoragePtr->GetValueVecI64(key);
}

template <>
Result<Vector<std::uint8_t>>
KeyValueStorage::GetValue(StringView key) const noexcept
{
    return mockKeyValueStoragePtr->GetValueVecU8(key);
}

template <>
Result<Vector<std::uint16_t>>
KeyValueStorage::GetValue(StringView key) const noexcept
{
    return mockKeyValueStoragePtr->GetValueVecU16(key);
}

template <>
Result<Vector<std::uint32_t>>
KeyValueStorage::GetValue(StringView key) const noexcept
{
    return mockKeyValueStoragePtr->GetValueVecU32(key);
}

template <>
Result<Vector<std::uint64_t>>
KeyValueStorage::GetValue(StringView key) const noexcept
{
    return mockKeyValueStoragePtr->GetValueVecU64(key);
}

template <>
Result<Vector<bool>>
KeyValueStorage::GetValue(StringView key) const noexcept
{
    return mockKeyValueStoragePtr->GetValueVecBool(key);
}

template <>
Result<Vector<float>>
KeyValueStorage::GetValue(StringView key) const noexcept
{
    return mockKeyValueStoragePtr->GetValueVecF32(key);
}

template <>
Result<Vector<double>>
KeyValueStorage::GetValue(StringView key) const noexcept
{
    return mockKeyValueStoragePtr->GetValueVecF64(key);
}

template <>
Result<Vector<String>>
KeyValueStorage::GetValue(StringView key) const noexcept
{
    return mockKeyValueStoragePtr->GetValueVecString(key);
}

template <>
Result<Vector<Byte>>
KeyValueStorage::GetValue(StringView key) const noexcept
{
    return mockKeyValueStoragePtr->GetValueVecByte(key);
}

}  // namespace per

// write single
namespace per
{

template <>
Result<void>
KeyValueStorage::SetValue(StringView key, const std::int8_t& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueI8(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValue(StringView key, const std::int16_t& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueI16(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValue(StringView key, const std::int32_t& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueI32(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValue(StringView key, const std::int64_t& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueI64(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValue(StringView key, const std::uint8_t& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueU8(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValue(StringView key, const std::uint16_t& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueU16(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValue(StringView key, const std::uint32_t& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueU32(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValue(StringView key, const std::uint64_t& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueU64(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValue(StringView key, const bool& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueBool(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValue(StringView key, const float& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueF32(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValue(StringView key, const double& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueF64(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValue(StringView key, const String& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueString(key, value);
}


template <>
Result<void>
KeyValueStorage::SetValueLocal(StringView key, const std::int8_t& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueLocalI8(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValueLocal(StringView key, const std::int16_t& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueLocalI16(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValueLocal(StringView key, const std::int32_t& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueLocalI32(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValueLocal(StringView key, const std::int64_t& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueLocalI64(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValueLocal(StringView key, const std::uint8_t& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueLocalU8(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValueLocal(StringView key, const std::uint16_t& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueLocalU16(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValueLocal(StringView key, const std::uint32_t& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueLocalU32(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValueLocal(StringView key, const std::uint64_t& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueLocalU64(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValueLocal(StringView key, const bool& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueLocalBool(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValueLocal(StringView key, const float& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueLocalF32(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValueLocal(StringView key, const double& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueLocalF64(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValueLocal(StringView key, const String& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueLocalString(key, value);
}

}  // namespace per

// write vector
namespace per
{

template <>
Result<void>
KeyValueStorage::SetValue(StringView key, const Vector<std::int8_t>& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueVecI8(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValue(StringView key, const Vector<std::int16_t>& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueVecI16(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValue(StringView key, const Vector<std::int32_t>& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueVecI32(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValue(StringView key, const Vector<std::int64_t>& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueVecI64(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValue(StringView key, const Vector<std::uint8_t>& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueVecU8(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValue(StringView key, const Vector<std::uint16_t>& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueVecU16(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValue(StringView key, const Vector<std::uint32_t>& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueVecU32(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValue(StringView key, const Vector<std::uint64_t>& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueVecU64(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValue(StringView key, const Vector<bool>& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueVecBool(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValue(StringView key, const Vector<float>& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueVecF32(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValue(StringView key, const Vector<double>& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueVecF64(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValue(StringView key, const Vector<String>& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueVecString(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValue(StringView key, const Vector<Byte>& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueVecByte(key, value);
}


template <>
Result<void>
KeyValueStorage::SetValueLocal(StringView key, const Vector<std::int8_t>& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueLocalVecI8(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValueLocal(StringView key, const Vector<std::int16_t>& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueLocalVecI16(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValueLocal(StringView key, const Vector<std::int32_t>& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueLocalVecI32(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValueLocal(StringView key, const Vector<std::int64_t>& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueLocalVecI64(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValueLocal(StringView key, const Vector<std::uint8_t>& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueLocalVecU8(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValueLocal(StringView key, const Vector<std::uint16_t>& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueLocalVecU16(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValueLocal(StringView key, const Vector<std::uint32_t>& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueLocalVecU32(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValueLocal(StringView key, const Vector<std::uint64_t>& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueLocalVecU64(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValueLocal(StringView key, const Vector<bool>& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueLocalVecBool(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValueLocal(StringView key, const Vector<float>& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueLocalVecF32(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValueLocal(StringView key, const Vector<double>& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueLocalVecF64(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValueLocal(StringView key, const Vector<String>& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueLocalVecString(key, value);
}

template <>
Result<void>
KeyValueStorage::SetValueLocal(StringView key, const Vector<Byte>& value) noexcept
{
    return mockKeyValueStoragePtr->SetValueLocalVecByte(key, value);
}

}  // namespace per
}  // namespace ara

#endif  // MOCK_KEYVALUE_STORE_H
