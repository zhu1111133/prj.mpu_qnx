#define STM_LOG_CONTEXT ALL

#include "logging.hpp"

#include "persistency/persistencyhandler.hpp"

#include "ara/per/key_value_storage.h"


namespace stm
{
namespace persistency
{
CPersistencyHandler::CPersistencyHandler(const std::string& f_storagePortName)
    : CIPersistencyHandler()
    , m_storagePortName{f_storagePortName}
    , m_kvsHandle{}
{
    LOG_DEBUG;
}

void CPersistencyHandler::Initialize()
{
    const ara::core::InstanceSpecifier inst_specifier(m_storagePortName);
    auto const kvsFileHandleResult = ara::per::OpenKeyValueStorage(inst_specifier);

    if (kvsFileHandleResult.HasValue() == false) {
        LOG_ERROR << "Failed to create key-value-storage due to: " << kvsFileHandleResult.Error().Message().data();
        // recovery data
        const auto recoverResult = ara::per::RecoverKeyValueStorage(inst_specifier);
        if (recoverResult.HasValue() == false) {
            //  If Persistency is not able to recover using the redundancy, it shall report kValidationFailed
            LOG_ERROR << "Failed to recovery key-value-storage due to: " << recoverResult.Error().Message().data();

            const auto resetResult = ara::per::ResetKeyValueStorage(inst_specifier);
            if (resetResult.HasValue() == false) {
                LOG_ERROR << "Failed to reset key-value-storage due to: " << resetResult.Error().Message().data();
            }
        }
    } else {
        m_kvsHandle = kvsFileHandleResult.Value();
        LOG_INFO << "Success open storage " << m_storagePortName;
    }
}

bool CPersistencyHandler::WriteToFile(const std::string& f_key, const std::string& f_value)
{
    bool retCode{false};

    if (m_kvsHandle)
    {
        // First check if the key exists
        auto const hasKeyResult = m_kvsHandle->KeyExists(ara::core::String(f_key));
        if (hasKeyResult.HasValue() == true)
        {
            auto const setKeyResult = m_kvsHandle->SetValue(ara::core::String(f_key), ara::core::String(f_value));
            if (setKeyResult.HasValue() == true)
            {
                retCode = true;
                LOG_INFO << "Successfully updated key " << quote(f_key) << " with value " << f_value;
            }
            else
            {
                // Error! Failed to update value
                LOG_ERROR << "Failed to set value: \"" << setKeyResult.Error().Message() << "\"";
            }
        }
        else
        {
            // Error! Key not found
            LOG_ERROR << "Failed to find key: \"" << (hasKeyResult.Error().Message()) // PRQA S 3144
                        << "\"";
        }
    }
    else
    {
        LOG_ERROR << "kvsHandle nullptr";
    }

    return retCode;
}

bool CPersistencyHandler::ReadFromFile(const std::string& f_key, std::string& f_value) const /*PRQA S 2045 ++ #RB_DEVIATION_PJ-W3_qacpp_2045*/
{
    bool retCode{false};
    if (m_kvsHandle)
    {
        // First check if the key exists
        auto const hasKeyResult = m_kvsHandle->KeyExists(ara::core::String(f_key));
        if (hasKeyResult.HasValue() && !!(hasKeyResult.Value()))
        {
            auto const getValueResult = m_kvsHandle->GetValue<ara::core::String>(ara::core::String(f_key.c_str()));
            if (getValueResult)
            {
                f_value = getValueResult.Value().c_str();
                retCode = true;
                LOG_INFO << "Successfully retrieved key " << quote(f_key) << " with value " << quote(f_value);
            }
            else
            {
                // Error! Value not retrieved
                LOG_ERROR << "Failed to retrieve value: \"" << getValueResult.Error().Message() << "\"";
            }
        }
        else
        {
            // Error! Key not found
            LOG_ERROR << "Failed to find key: \"" << (hasKeyResult.Error().Message()) // PRQA S 3144
                        << "\"";
        }
    }
    else
    {
        LOG_ERROR << "kvsHandle nullptr";
    }
    return retCode;
}

bool CPersistencyHandler::Flush()
{
    bool retCode{false};

    if (m_kvsHandle)
    {
        auto const result = m_kvsHandle->SyncToStorage();  // trigger flushing of written data. Value is not persisted
                                                     // automatically. It has to be triggered explicitly.
        if (result)
        {
            retCode = true;
            LOG_INFO << "Sync to storage successful";
        }
        else
        {
            LOG_ERROR << "Failed to sync file storage: \"" << result.Error().Message() << "\"";
        }
    }
    else
    {
        LOG_ERROR << "kvsHandle nullptr";
    }

    return retCode;
}

bool CPersistencyHandler::IsInitializedSuccess()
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
