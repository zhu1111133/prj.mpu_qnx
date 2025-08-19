/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_BACKUP_FILE_INFO_H
#define MOCK_BACKUP_FILE_INFO_H

#include "update_and_install/backup_file_info.h"
#include "utils/pmr.h"

#include <gmock/gmock.h>

using ara::core::InstanceSpecifier;
using ara::core::Result;

using update_and_install::BackupInfo;

class MockBackupInfo
{
public:
    MOCK_METHOD(Result<std::shared_ptr<BackupInfo>>, getBackupHandle, ());
    MOCK_METHOD(void, addBackupInfo, (const InstanceSpecifier&, utils::pmr::String&, utils::pmr::String&), (noexcept));
    MOCK_METHOD(Result<void>, loadBackupInfoMap, ());
    MOCK_METHOD(Result<void>, sync, ());
    MOCK_METHOD(void, clear, ());
    MOCK_METHOD(Result<utils::pmr::Vector<utils::pmr::String>>, getAllKeys, (), (const));
    MOCK_METHOD(void, removeBackupInfo, (const InstanceSpecifier&));
    MOCK_METHOD(Result<utils::pmr::String>, getStorageVersion, (const InstanceSpecifier&), (const));
    MOCK_METHOD(Result<utils::pmr::String>, getStoragePath, (const InstanceSpecifier&), (const));
    MOCK_METHOD(bool, hasBackupInfo, (const InstanceSpecifier&), (const));
};

static MockBackupInfo* mockBackupInfoPtr = nullptr;

namespace update_and_install
{

BackupInfo::BackupInfo()
{ }

Result<std::shared_ptr<BackupInfo>>
BackupInfo::getBackupHandle()
{
    return mockBackupInfoPtr->getBackupHandle();
}

void
BackupInfo::addBackupInfo(const InstanceSpecifier& instanceSpecifier, utils::pmr::String& storagePath, utils::pmr::String& storedStorageVersion) noexcept
{
    return mockBackupInfoPtr->addBackupInfo(instanceSpecifier, storagePath, storedStorageVersion);
}

Result<void>
BackupInfo::loadBackupInfoMap()
{
    return mockBackupInfoPtr->loadBackupInfoMap();
}

Result<void>
BackupInfo::sync()
{
    return mockBackupInfoPtr->sync();
}

void
BackupInfo::clear()
{
    return mockBackupInfoPtr->clear();
}

Result<utils::pmr::Vector<utils::pmr::String>>
BackupInfo::getAllKeys() const
{
    return mockBackupInfoPtr->getAllKeys();
}

void
BackupInfo::removeBackupInfo(const InstanceSpecifier& instanceSpecifier)
{
    return mockBackupInfoPtr->removeBackupInfo(instanceSpecifier);
}

Result<utils::pmr::String>
BackupInfo::getStorageVersion(const InstanceSpecifier& instanceSpecifier) const
{
    return mockBackupInfoPtr->getStorageVersion(instanceSpecifier);
}

Result<utils::pmr::String>
BackupInfo::getStoragePath(const InstanceSpecifier& instanceSpecifier) const
{
    return mockBackupInfoPtr->getStoragePath(instanceSpecifier);
}

bool
BackupInfo::hasBackupInfo(const InstanceSpecifier& instanceSpecifier) const
{
    return mockBackupInfoPtr->hasBackupInfo(instanceSpecifier);
}

}  // namespace update_and_install

#endif  // MOCK_BACKUP_FILE_INFO_H
