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
/// @file      tests/VRTE_UT/mocks/ara/per/mock_persistency.cpp
/// @brief     Mock implementation of methods of ara::per::KeyValueStorage class
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include "mock_persistency.hpp"
#include "ara/per/key_value_storage.h"

namespace ara
{
namespace per
{

// implementation for type string
template <> ara::core::Result<ara::core::String> KeyValueStorage::GetValue(ara::core::StringView key) const noexcept
{
    return CMockAraPerKeyValueStorage::GetDelegatee().GetValue(key);
}

// implementation for type string
template <>
ara::core::Result<void> KeyValueStorage::SetValue(ara::core::StringView key, const ara::core::String& value) noexcept
{
    return CMockAraPerKeyValueStorage::GetDelegatee().SetValue(key, value);
}

ara::core::Result<SharedHandle<KeyValueStorage>>
OpenKeyValueStorage(const ara::core::InstanceSpecifier& /*kvs*/) noexcept
{

    return GKeyValueStorage::g_openKeyValueStorageResult;
}

ara::core::Result<void> RemoveKeyValueStorageCache(std::shared_ptr<void> /*kvsImpl*/) noexcept
{
    ara::core::Result<void> result = ara::core::Result<void>::FromValue();
    return result;
}

}  // namespace per
}  // namespace ara
