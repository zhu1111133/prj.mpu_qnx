#include <chrono>
#include <csignal>
#include <iostream>
#include <thread>

#include <ara/core/initialization.h>
#include <ara/exec/execution_client.h>
#include <ara/log/logger.h>
#include <ara/per/file_storage.h>
#include <ara/per/key_value_storage.h>
#include <ara/runtime.h>

//printtime
#include <stdlib.h>
#include <stdio.h>
#include <sys/time.h>
#include <unistd.h>
//end
#include <stdlib.h>
#include <stdio.h>
#include <sys/time.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <errno.h>
#include <chrono>
#include "PersisUtils.hpp"

PersisUtils::PersisUtils():
    m_kvsHandle{},
    myLogger { ara::log::CreateLogger("DVDIAG", "PersisUtils",
                                       ara::log::LogLevel::kVerbose)}
{
    initialize();
}

void PersisUtils::initialize()
{
    auto kvsFileHandleResult = ara::per::OpenKeyValueStorage(ara::core::InstanceSpecifier("DV"));
    if (kvsFileHandleResult.HasValue())
    {
        m_kvsHandle = kvsFileHandleResult.Value();
        myLogger.LogInfo() << "OpenKeyValueStorage for DV success";
    }
    else
    {
        myLogger.LogError() << "Failed to create key-value-storage due to: " << kvsFileHandleResult.Error().Message();
    }
}

bool PersisUtils::writeToDB(const string& f_key, const string& f_value)
{
    bool retCode{false};

    if (m_kvsHandle)
    {
        // First check if the key exists
        auto hasKeyResult = m_kvsHandle->KeyExists(f_key);
        if (hasKeyResult && hasKeyResult.Value())
        {
            auto setKeyResult = m_kvsHandle->SetValue(f_key, f_value);
            if (setKeyResult)
            {
                if(! flush())
                {
                    retCode = true;
                    myLogger.LogInfo() << "writeToDB Successfully:" << f_value;
                }
                else
                {
                    myLogger.LogError() << "Failed to set value: " << setKeyResult.Error().Message();
                }

            }
            else
            {
                // Error! Failed to update value
                myLogger.LogError() << "Failed to set value: " << setKeyResult.Error().Message();
            }
        }
        else
        {
            // Error! Key not found
            myLogger.LogError() << "Failed to find key: " << (hasKeyResult ? "key not found" : hasKeyResult.Error().Message());
        }
    }
    else
    {
        myLogger.LogError() << "kvsHandle nullptr";
    }

    return retCode;
}

bool PersisUtils::readFromDB(const string& f_key, string& f_value)
{
    bool retCode{false};
    if (m_kvsHandle)
    {
        // First check if the key exists
        auto hasKeyResult = m_kvsHandle->KeyExists(f_key);
        if (hasKeyResult.HasValue() && hasKeyResult.Value())
        {
            auto getValueResult = m_kvsHandle->GetValue<string>(ara::core::StringView(f_key.c_str()));
            if (getValueResult)
            {
                f_value = getValueResult.Value();
                retCode = true;
                 myLogger.LogInfo() << "Successfully retrieved key " << " with value " << f_value;
            }
            else
            {
                // Error! Value not retrieved
                myLogger.LogError() << "Failed to retrieve value:" << getValueResult.Error().Message();
            }
        }
        else
        {
            // Error! Key not found
            myLogger.LogError() << "Failed to find key:" << (hasKeyResult ? "key not found" : hasKeyResult.Error().Message());
        }
    }
    else
    {
        myLogger.LogError() << "kvsHandle nullptr";
    }
    return retCode;
}

bool PersisUtils::flush()
{
    if (m_kvsHandle)
    {
        auto result = m_kvsHandle->SyncToStorage();

        if (result)
        {
            return 0;
        }
        else
        {
            myLogger.LogError() << "Failed to sync file storage:" << result.Error().Message();
            return 1;
        }
    }
    else
    {
        myLogger.LogError()  << "kvsHandle nullptr";
        return 1;
    }
}
