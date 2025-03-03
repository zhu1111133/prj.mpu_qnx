/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_FILE_STATE_INFO_H
#define MOCK_FILE_STATE_INFO_H

#include "utils/pmr.h"

#include "file_storage/file_state_info.h"
#include "utils/pmr.h"

#include <gmock/gmock.h>

using ara::core::Result;

using file_storage::FileStateInfo;
using file_storage::FileStateInfoEvent;

class MockFileStateInfo
{
public:
    MOCK_METHOD(Result<void>, createFileStateInfo, (utils::pmr::String, FileStateInfoEvent));
    MOCK_METHOD(Result<FileStateInfo::FileStatesInfo>, getFileStateInfo, (utils::pmr::String));
    MOCK_METHOD(Result<void>, updateFileStateInfo, (utils::pmr::String, FileStateInfoEvent, bool), (noexcept));
    MOCK_METHOD(void, removeFileStateInfo, (utils::pmr::String));
    MOCK_METHOD(void, syncListToStorage, ());

    MOCK_METHOD(utils::pmr::Vector<utils::pmr::String>, getAllInstalledFileNames, (), (const));
    MOCK_METHOD(void, reset, ());
    MOCK_METHOD(bool, hasFileStateInfo, (utils::pmr::String), (const));
    MOCK_METHOD(bool, isValid, (), (const));

    MOCK_METHOD(Result<void>, matchFileStateInfoAndStorage, (FileStateInfoEvent, utils::pmr::Vector<utils::pmr::String>), (noexcept));
    MOCK_METHOD(Result<void>, matchFileStateInfoAndStorage, (FileStateInfoEvent), (noexcept));
};

MockFileStateInfo* mockFileStateInfoPtr = nullptr;

FileStateInfo::FileStateInfo(utils::pmr::String storageDir,
                             std::shared_ptr<resource_management::SizeObserver>& sizeObserver)
{
    (void)storageDir;
    (void)sizeObserver;
}

FileStateInfo::~FileStateInfo()
{ }

ara::core::Result<void>
FileStateInfo::updateFileStateInfo(utils::pmr::String filePath, FileStateInfoEvent event, bool create) noexcept
{
    return mockFileStateInfoPtr->updateFileStateInfo(filePath, event, create);
}

ara::core::Result<void>
FileStateInfo::matchFileStateInfoAndStorage(FileStateInfoEvent event,
                                            utils::pmr::Vector<utils::pmr::String> baseLists) noexcept
{
    return mockFileStateInfoPtr->matchFileStateInfoAndStorage(event, baseLists);
}

ara::core::Result<void>
FileStateInfo::matchFileStateInfoAndStorage(FileStateInfoEvent event) noexcept
{
    return mockFileStateInfoPtr->matchFileStateInfoAndStorage(event);
}

ara::core::Result<file_storage::FileStateInfo::FileStatesInfo>
FileStateInfo::getFileStateInfo(utils::pmr::String filePath)
{
    return mockFileStateInfoPtr->getFileStateInfo(filePath);
}

ara::core::Result<void>
FileStateInfo::createFileStateInfo(utils::pmr::String filePath, FileStateInfoEvent event)
{
    return mockFileStateInfoPtr->createFileStateInfo(filePath, event);
}

void
FileStateInfo::removeFileStateInfo(utils::pmr::String filePath)
{
    mockFileStateInfoPtr->removeFileStateInfo(filePath);
}

bool
FileStateInfo::hasFileStateInfo(utils::pmr::String filePath) const
{
    return mockFileStateInfoPtr->hasFileStateInfo(filePath);
}

utils::pmr::Vector<utils::pmr::String>
FileStateInfo::getAllInstalledFileNames() const
{
    return mockFileStateInfoPtr->getAllInstalledFileNames();
}

void
FileStateInfo::reset()
{
    return mockFileStateInfoPtr->reset();
}

bool
FileStateInfo::isValid() const
{
    return mockFileStateInfoPtr->isValid();
}

#endif  // MOCK_FILE_STATE_INFO_H
