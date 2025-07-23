/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_BACKUP_FILE_INFO_H
#define MOCK_BACKUP_FILE_INFO_H

#include "update_and_install/backup_file_info.h"

#include <gmock/gmock.h>

using ara::core::InstanceSpecifier;
using ara::core::Result;
using ara::core::String;
using ara::core::Vector;

using update_and_install::BackupInfo;

class MockBackupInfo
{
public:
    MOCK_METHOD(Result<std::shared_ptr<BackupInfo>>, getBackupHandle, ());
    MOCK_METHOD(void, addBackupInfo, (const InstanceSpecifier&, String&, String&), (noexcept));
    MOCK_METHOD(Result<void>, loadBackupInfoMap, ());
    MOCK_METHOD(Result<void>, sync, ());
    MOCK_METHOD(void, clear, ());
    MOCK_METHOD(Result<Vector<String>>, getAllKeys, (), (const));
    MOCK_METHOD(void, removeBackupInfo, (const InstanceSpecifier&));
    MOCK_METHOD(Result<String>, getSwcVersion, (const InstanceSpecifier&), (const));
    MOCK_METHOD(Result<String>, getStoragePath, (const InstanceSpecifier&), (const));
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
BackupInfo::addBackupInfo(const InstanceSpecifier& instanceSpecifier, String& storagePath, String& storedSWCVersion) noexcept
{
    return mockBackupInfoPtr->addBackupInfo(instanceSpecifier, storagePath, storedSWCVersion);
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

Result<Vector<String>>
BackupInfo::getAllKeys() const
{
    return mockBackupInfoPtr->getAllKeys();
}

void
BackupInfo::removeBackupInfo(const InstanceSpecifier& instanceSpecifier)
{
    return mockBackupInfoPtr->removeBackupInfo(instanceSpecifier);
}

Result<String>
BackupInfo::getSwcVersion(const InstanceSpecifier& instanceSpecifier) const
{
    return mockBackupInfoPtr->getSwcVersion(instanceSpecifier);
}

Result<String>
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
