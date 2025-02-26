/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_PERSISTENCY_ELEMENT_HELPER_H
#define MOCK_PERSISTENCY_ELEMENT_HELPER_H

#include "utils/persistency_elmnt_helper.h"
#include "utils/pmr.h"

#include <gmock/gmock.h>

class MockPerElementHelper
{
public:
    MOCK_METHOD(bool, setup, (utils::pmr::String, unsigned int, bool));
    MOCK_METHOD(bool, verify, (utils::pmr::String, unsigned int, unsigned int, bool));
    MOCK_METHOD(bool, remove, (utils::pmr::String));

    MOCK_METHOD(utils::pmr::String, computePerMetaFilePath, (const utils::pmr::String, const utils::pmr::String));
    MOCK_METHOD(utils::pmr::String, computePerMasterFilePath, (const utils::pmr::String));
    MOCK_METHOD(utils::pmr::String, getStorageUserDataPath, (const utils::pmr::String));
    MOCK_METHOD(utils::pmr::String, getStorageWorkTransactionPath, (const utils::pmr::String));
    MOCK_METHOD(utils::pmr::String, getStorageBackupDirPath, (const utils::pmr::String));
    MOCK_METHOD(bool,
                setupFromInitFile,
                (const utils::pmr::String&,
                 ara::core::StringView,
                 const std::uint32_t,
                 ara::core::Optional<config::RedundancyHandling>));
};

static MockPerElementHelper* mockPerElementHelperPtr = nullptr;

namespace utils
{

bool
PerElementHelper::setup(utils::pmr::String path, unsigned int cfgN, bool cfgCrc)
{
    return mockPerElementHelperPtr->setup(path, cfgN, cfgCrc);
}

bool
PerElementHelper::remove(utils::pmr::String path)
{
    return mockPerElementHelperPtr->remove(path);
}

bool
PerElementHelper::verify(utils::pmr::String perElementPath, unsigned int cfgM, unsigned int cfgN, bool cfgCrc)
{
    return mockPerElementHelperPtr->verify(perElementPath, cfgM, cfgN, cfgCrc);
}

utils::pmr::String
PerElementHelper::computePerMetaFilePath(utils::pmr::String path, utils::pmr::String file)
{
    return mockPerElementHelperPtr->computePerMetaFilePath(path, file);
}

utils::pmr::String
PerElementHelper::computePerMasterFilePath(utils::pmr::String path)
{
    return mockPerElementHelperPtr->computePerMasterFilePath(path);
}

utils::pmr::String
PerElementHelper::getStorageUserDataPath(const utils::pmr::String storagePath)
{
    return mockPerElementHelperPtr->getStorageUserDataPath(storagePath);
}

utils::pmr::String
PerElementHelper::getStorageWorkTransactionPath(const utils::pmr::String storagePath)
{
    return mockPerElementHelperPtr->getStorageWorkTransactionPath(storagePath);
}

utils::pmr::String
PerElementHelper::getStorageBackupDirPath(const utils::pmr::String storagePath)
{
    return mockPerElementHelperPtr->getStorageBackupDirPath(storagePath);
}

bool
PerElementHelper::setupFromInitFile(const utils::pmr::String& perElementPath,
                                    ara::core::StringView initFilePath,
                                    const std::uint32_t cfgN,
                                    ara::core::Optional<config::RedundancyHandling> cfgCrc)
{
    return mockPerElementHelperPtr->setupFromInitFile(perElementPath, initFilePath, cfgN, cfgCrc);
}

}  // namespace utils

#endif  // MOCK_PERSISTENCY_ELEMENT_HELPER_H
