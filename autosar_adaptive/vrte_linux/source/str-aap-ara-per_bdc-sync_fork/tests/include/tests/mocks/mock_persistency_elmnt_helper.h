/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_PERSISTENCY_ELEMENT_HELPER_H
#define MOCK_PERSISTENCY_ELEMENT_HELPER_H

#include "utils/persistency_elmnt_helper.h"

#include <gmock/gmock.h>

using ara::core::String;

class MockPerElementHelper
{
public:
    MOCK_METHOD(bool, setup, (String, unsigned int, bool));
    MOCK_METHOD(bool, verify, (String, unsigned int, unsigned int, bool));
    MOCK_METHOD(bool, remove, (String));

    MOCK_METHOD(String, computePerMetaFilePath, (const String, const String));
    MOCK_METHOD(String, computePerMasterFilePath, (const String));
    MOCK_METHOD(String, getStorageUserDataPath, (const String));
    MOCK_METHOD(String, getStorageWorkTransactionPath, (const String));
    MOCK_METHOD(String, getStorageBackupDirPath, (const String));
};

static MockPerElementHelper* mockPerElementHelperPtr = nullptr;

namespace utils
{

bool
PerElementHelper::setup(String path, unsigned int cfgN, bool cfgCrc)
{
    return mockPerElementHelperPtr->setup(path, cfgN, cfgCrc);
}

bool
PerElementHelper::remove(String path)
{
    return mockPerElementHelperPtr->remove(path);
}

bool
PerElementHelper::verify(String perElementPath, unsigned int cfgM, unsigned int cfgN, bool cfgCrc)
{
    return mockPerElementHelperPtr->verify(perElementPath, cfgM, cfgN, cfgCrc);
}

String
PerElementHelper::computePerMetaFilePath(String path, String file)
{
    return mockPerElementHelperPtr->computePerMetaFilePath(path, file);
}

String
PerElementHelper::computePerMasterFilePath(String path)
{
    return mockPerElementHelperPtr->computePerMasterFilePath(path);
}

String
PerElementHelper::getStorageUserDataPath(const String storagePath)
{
    return mockPerElementHelperPtr->getStorageUserDataPath(storagePath);
}

String
PerElementHelper::getStorageWorkTransactionPath(const String storagePath)
{
    return mockPerElementHelperPtr->getStorageWorkTransactionPath(storagePath);
}

String
PerElementHelper::getStorageBackupDirPath(const String storagePath)
{
    return mockPerElementHelperPtr->getStorageBackupDirPath(storagePath);
}

}  // namespace utils

#endif  // MOCK_PERSISTENCY_ELEMENT_HELPER_H
