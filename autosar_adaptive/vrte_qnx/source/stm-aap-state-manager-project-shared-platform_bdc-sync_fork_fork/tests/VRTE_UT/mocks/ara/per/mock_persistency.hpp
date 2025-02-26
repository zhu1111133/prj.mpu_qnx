//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/per/mock_persistency.hpp
/// @brief     Mock implementation of ara::per::KeyValueStorage class
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================
#ifndef MOCK_PERSISTENCY_HPP_INCLUDED
#define MOCK_PERSISTENCY_HPP_INCLUDED

#include "ara/core/result.h"
#include "ara/core/string_view.h"
#define private public
#include "ara/per/key_value_storage.h"
#undef private
#include "utilities/mock_delegatee.hpp"

namespace ara
{
namespace per
{

// The class ara::per::KeyValue storage is not an interface class. Therefore, we cannot mock it in a traditional way.
// We create a MockDelegatee class which mocks all the methods provided by ara::per::KeyValueStorage class. This
// MockDelegatee class will in then be used to provide default implementation for all the methods of
// ara::per::KeyValueStorage class

/// @brief: MockDelegatee class for ara::per::KeyValueStorage
class CMockAraPerKeyValueStorage : public MockDelegatee<CMockAraPerKeyValueStorage>
{
public:
    static inline const char* GetMockName()
    {
        return "AraPerKeyValueStorageMock";
    }
    static CMockAraPerKeyValueStorage& GetDelegatee()
    {
        return MockDelegatee<CMockAraPerKeyValueStorage>::GetDelegatee();
    }

    MOCK_METHOD1(KeyExists, ara::core::Result<bool>(ara::core::StringView key));
    MOCK_METHOD1(GetValue, ara::core::Result<ara::core::String>(ara::core::StringView key));
    MOCK_METHOD2(SetValue, ara::core::Result<void>(ara::core::StringView key, const ara::core::String& value));
    MOCK_METHOD0(SyncToStorage, ara::core::Result<void>());
    MOCK_CONST_METHOD0(GetAllKeys, ara::core::Result<ara::core::Vector<ara::core::String>>());
    MOCK_CONST_METHOD1(KeyExists, ara::core::Result<bool>(ara::core::StringView));
    MOCK_METHOD1(RemoveKey, ara::core::Result<void>(ara::core::StringView));
    MOCK_METHOD1(RecoverKey, ara::core::Result<void>(ara::core::StringView));
    MOCK_METHOD1(ResetKey, ara::core::Result<void>(ara::core::StringView));
    MOCK_METHOD0(RemoveAllKeys, ara::core::Result<void>());
    MOCK_METHOD0(DiscardPendingChanges, ara::core::Result<void>());
    MOCK_METHOD3(SetValueToRamtable, void(ara::core::StringView, const ara::core::Vector<uint8_t>&, uint16_t&));
    MOCK_CONST_METHOD2(FetchValueFromRamtable,
                       ara::core::Result<ara::core::Vector<uint8_t>>(ara::core::StringView, uint16_t&));
    MOCK_METHOD0(IsWritable, bool());
};

/// @brief: This class extends the methods with default implementation provided by KeyValueStorage class.
class KeyValueStorageImplMock : public KeyValueStorage
{
public:
    ara::core::Result<bool> KeyExists(ara::core::StringView key) const noexcept override
    {
        return CMockAraPerKeyValueStorage::GetDelegatee().KeyExists(key);
    }
    ara::core::Result<void> SyncToStorage() noexcept override
    {
        return CMockAraPerKeyValueStorage::GetDelegatee().SyncToStorage();
    }
    ara::core::Result<ara::core::Vector<ara::core::String>> GetAllKeys() const noexcept override
    {
        return CMockAraPerKeyValueStorage::GetDelegatee().GetAllKeys();
    }
    ara::core::Result<void> RemoveKey(ara::core::StringView v) noexcept override
    {
        return CMockAraPerKeyValueStorage::GetDelegatee().RemoveKey(v);
    }
    ara::core::Result<void> RecoverKey(ara::core::StringView v) noexcept override
    {
        return CMockAraPerKeyValueStorage::GetDelegatee().RecoverKey(v);
    }
    ara::core::Result<void> ResetKey(ara::core::StringView v) noexcept override
    {
        return CMockAraPerKeyValueStorage::GetDelegatee().ResetKey(v);
    }
    ara::core::Result<void> RemoveAllKeys() noexcept override
    {
        return CMockAraPerKeyValueStorage::GetDelegatee().RemoveAllKeys();
    }
    ara::core::Result<void> DiscardPendingChanges() noexcept override
    {
        return CMockAraPerKeyValueStorage::GetDelegatee().DiscardPendingChanges();
    }
    void SetValueToRamtable(ara::core::StringView v, const ara::core::Vector<uint8_t>& x, uint16_t& t) noexcept override
    {
        CMockAraPerKeyValueStorage::GetDelegatee().SetValueToRamtable(v, x, t);
    }
    ara::core::Result<ara::core::Vector<uint8_t>> FetchValueFromRamtable(ara::core::StringView v, uint16_t& t) const
        noexcept
    {
        return CMockAraPerKeyValueStorage::GetDelegatee().FetchValueFromRamtable(v, t);
    }

    bool IsWritable() const noexcept
    {
        return CMockAraPerKeyValueStorage::GetDelegatee().IsWritable();
    }
};

/// @brief: This structure holds a global result variable returned by OpenKeyValueStorage(). Its value is set in
/// test cases.
struct GKeyValueStorage
{
    static ara::core::Result<SharedHandle<KeyValueStorage>> g_openKeyValueStorageResult;
};
/// @brief Removes the removable portion of KVS storage cache from memory.
ara::core::Result<void> RemoveKeyValueStorageCache(std::shared_ptr<void> kvsImpl) noexcept;

}  // namespace per
}  // namespace ara

#endif  // MOCK_PERSISTENCY_HPP_INCLUDED
