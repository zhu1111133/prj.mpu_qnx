//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      src/bosch/vrte/stm/persistency/persistencyhandler.cpp
/// @brief     Implementation of persistency handler
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================
#define STM_LOG_CONTEXT ALL
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/persistency/persistencyhandler.hpp"

#include "ara/per/key_value_storage.h"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace persistency
{
CPersistencyHandler::CPersistencyHandler(const String& f_storagePortName)
    : CIPersistencyHandler()
    , m_storagePortName(f_storagePortName)
    , m_kvsHandle{}
{
    initialize();
}

void CPersistencyHandler::initialize()
{
    static_cast<void>(LOG_INFO());
    auto kvsFileHandleResult{ara::per::OpenKeyValueStorage(ara::core::InstanceSpecifier(m_storagePortName))};
    if (kvsFileHandleResult.HasValue())
    {
        m_kvsHandle = kvsFileHandleResult.Value();
    }
    else
    {
        LOG_ERROR() << "Failed to open file storage: \"" << kvsFileHandleResult.Error().Message() << "\"";
    }
}

bool CPersistencyHandler::writeToFile(const String& f_key, const String& f_value)
{
    bool retCode{false};

    if (m_kvsHandle)
    {
        // First check if the key exists
        auto hasKeyResult{m_kvsHandle->KeyExists(ara::core::String(f_key))};
        if (hasKeyResult && hasKeyResult.Value())
        {
            auto setKeyResult{m_kvsHandle->SetValue(ara::core::String(f_key), ara::core::String(f_value))}; // HEAP_DOCUMENTATION https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-StorageManagement/per-lib/6.4.2/docs/product_doc/product_doc.html#key-value-storage-kvs
            if (setKeyResult)
            {
                retCode = true;
                LOG_DEBUG() << "Successfully updated key " << quote(f_key) << " with value " << f_value;
            }
            else
            {
                // Error! Failed to update value
                LOG_ERROR() << "Failed to set value: \"" << setKeyResult.Error().Message() << "\"";
            }
        }
        else
        {
            // Error! Key not found
            LOG_ERROR() << "Failed to find key: \"" << (hasKeyResult ? "key not found" : hasKeyResult.Error().Message())
                        << "\"";
        }
    }
    else
    {
        LOG_ERROR() << "kvsHandle nullptr";
    }

    return retCode;
}

bool CPersistencyHandler::readFromFile(const String& f_key, String& f_value) const
{
    bool retCode{false};
    if (m_kvsHandle)
    {
        // First check if the key exists
        auto hasKeyResult{m_kvsHandle->KeyExists(ara::core::String(f_key))};
        if (hasKeyResult.HasValue() && hasKeyResult.Value())
        {
            auto getValueResult{m_kvsHandle->GetValue<ara::core::String>(f_key.c_str())}; // HEAP_DOCUMENTATION: https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-StorageManagement/per-lib/6.4.2/docs/product_doc/product_doc.html#key-value-storage-kvs
            if (getValueResult)
            {
                // coverity[cert_str51_cpp_violation] getValueResult has been checked for null above
                f_value = getValueResult.Value().c_str();
                retCode = true;
                LOG_DEBUG() << "Successfully retrieved key " << quote(f_key) << " with value " << quote(f_value);
            }
            else
            {
                // Error! Value not retrieved
                LOG_ERROR() << "Failed to retrieve value: \"" << getValueResult.Error().Message() << "\"";
            }
        }
        else
        {
            // Error! Key not found
            LOG_ERROR() << "Failed to find key: \"" << (hasKeyResult ? "key not found" : hasKeyResult.Error().Message())
                        << "\"";
        }
    }
    else
    {
        LOG_ERROR() << "kvsHandle nullptr";
    }
    return retCode;
}

bool CPersistencyHandler::resetValue(const String& f_key)
{
    // we dont have a direct api to reset a key. So we write null-string to storage.
    // with ar20-11, ResetKey() api will be available.
    return writeToFile(f_key, String(""));
}

void CPersistencyHandler::flush()
{
    if (m_kvsHandle)
    {
         // trigger flushing of written data. Value is not persisted
        // automatically. It has to be triggered explicitly.
        auto result{m_kvsHandle->SyncToStorage()}; // HEAP_DOCUMENTATION: https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-StorageManagement/per-lib/6.4.2/docs/product_doc/product_doc.html#key-value-storage-kvs
        if (result)
        {
            LOG_INFO() << "Sync to storage successful";
        }
        else
        {
            LOG_ERROR() << "Failed to sync file storage: \"" << result.Error().Message() << "\"";
        }
    }
    else
    {
        LOG_ERROR() << "kvsHandle nullptr";
    }
}

bool CPersistencyHandler::isInitializedSuccess()
{
    bool isInitSuccess{false};

    if (m_kvsHandle)
    {
        isInitSuccess = true;
    }

    return isInitSuccess;
}

}  // namespace persistency
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
