#include "persist_handle.hpp"

namespace SecManager {

PersistHandle::PersistHandle(/* args */)
// : (ara::log::CreateLogger("SecM", "SecManager",
//                                      ara::log::LogLevel::kVerbose))
{
    SECM_LOG_I() << "Init PersistHandle.";
}

bool PersistHandle::WriteToDB(const std::string &key, uint8_t &value) {
    const auto file_handle = ara::per::OpenKeyValueStorage(
        ara::core::InstanceSpecifier("SecureProperty"));
    if (file_handle.HasValue()) {
        auto storage_handle = file_handle.Value();

        const auto has_key = storage_handle->KeyExists(key);
        if (has_key.HasValue() && has_key.Value()) {
            const auto key_res = storage_handle->SetValue(key, value);
            if (key_res) {
                if (storage_handle->SyncToStorage()) {
                    SECM_LOG_D()
                        << "Successfully updated (" << key << ") with value ("
                        << std::to_string(value) << ")";
                    return true;
                } else {
                    SECM_LOG_E() << "Failed to flush value";
                }
            } else {
                SECM_LOG_E() << "Failed to set value";
            }
        } else {
            SECM_LOG_E() << "Failed to find key";
        }
    } else {
        SECM_LOG_E() << "Failed to initialize persist handle";
    }
    return false;
}

bool PersistHandle::ReadFromDB(const std::string &key, uint8_t &value) const {
    const auto file_handle = ara::per::OpenKeyValueStorage(
        ara::core::InstanceSpecifier("SecureProperty"));
    if (file_handle.HasValue()) {
        auto storage_handle = file_handle.Value();

        const auto has_key = storage_handle->KeyExists(key);
        if (has_key.HasValue() && has_key.Value()) {
            const auto key_res = storage_handle->GetValue<uint8_t>(key);

            if (key_res) {
                value = key_res.Value();
                SECM_LOG_D() << "Successfully retrieved " << key
                             << " with value " << std::to_string(value);
                return true;
            } else {
                SECM_LOG_E() << "Failed to retrieve value";
            }
        } else {
            SECM_LOG_E() << "Failed to find key";
        }
    } else {
        SECM_LOG_E() << "Failed to initialize persist handle";
    }
    return false;
}

bool PersistHandle::SetSecureFlag(uint8_t flag) {
    if (!WriteToDB("SecureFlag", flag)) {
        SECM_LOG_E() << "SetSecureFlag WriteToDB failed";
        return false;
    }

    SECM_LOG_I() << " SetSecureFlag successful with value: (" << flag << ")";
    return true;
}

bool PersistHandle::GetSecureFlag(uint8_t &flag) {
    if (!ReadFromDB("SecureFlag", flag)) {
        SECM_LOG_E() << "read flag failed!";
        return false;
    }

    SECM_LOG_I() << " GetSecureFlag successful with value: (" << flag << ")";

    return true;
}

}  // namespace SecManager
