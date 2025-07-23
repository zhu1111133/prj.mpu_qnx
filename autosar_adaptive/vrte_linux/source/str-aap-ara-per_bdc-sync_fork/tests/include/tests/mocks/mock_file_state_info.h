/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_FILE_STATE_INFO_H
#define MOCK_FILE_STATE_INFO_H

#include "file_storage/file_state_info.h"

#include <gmock/gmock.h>

using ara::core::Result;
using ara::core::String;
using ara::core::Vector;

using file_storage::FileStateInfo;
using file_storage::FileStateInfoEvent;

class MockFileStateInfo
{
public:
    MOCK_METHOD(Result<void>, createFileStateInfo, (String, FileStateInfoEvent));
    MOCK_METHOD(Result<FileStateInfo::FileStatesInfo>, getFileStateInfo, (String));
    MOCK_METHOD(Result<void>, updateFileStateInfo, (String, FileStateInfoEvent, bool), (noexcept));
    MOCK_METHOD(void, removeFileStateInfo, (String));

    MOCK_METHOD(void, reset, ());
    MOCK_METHOD(Result<bool>, hasFileStateInfo, (String), (const));
    MOCK_METHOD(bool, isValid, (), (const));

    MOCK_METHOD(Result<void>, matchFileStateInfoAndStorage, (FileStateInfoEvent, Vector<String>), (noexcept));
    MOCK_METHOD(Result<void>, matchFileStateInfoAndStorage, (FileStateInfoEvent), (noexcept));
};

MockFileStateInfo* mockFileStateInfoPtr = nullptr;

FileStateInfo::FileStateInfo(ara::core::String storageDir,
                             std::shared_ptr<resource_management::SizeObserver>& sizeObserver)
{
    (void)storageDir;
    (void)sizeObserver;
}

FileStateInfo::~FileStateInfo()
{ }

ara::core::Result<void>
FileStateInfo::updateFileStateInfo(ara::core::String filePath, FileStateInfoEvent event, bool create) noexcept
{
    return mockFileStateInfoPtr->updateFileStateInfo(filePath, event, create);
}

ara::core::Result<void>
FileStateInfo::matchFileStateInfoAndStorage(FileStateInfoEvent event,
                                            ara::core::Vector<ara::core::String> baseLists) noexcept
{
    return mockFileStateInfoPtr->matchFileStateInfoAndStorage(event, baseLists);
}

ara::core::Result<void>
FileStateInfo::matchFileStateInfoAndStorage(FileStateInfoEvent event) noexcept
{
    return mockFileStateInfoPtr->matchFileStateInfoAndStorage(event);
}

ara::core::Result<file_storage::FileStateInfo::FileStatesInfo>
FileStateInfo::getFileStateInfo(ara::core::String filePath)
{
    return mockFileStateInfoPtr->getFileStateInfo(filePath);
}

ara::core::Result<void>
FileStateInfo::createFileStateInfo(ara::core::String filePath, FileStateInfoEvent event)
{
    return mockFileStateInfoPtr->createFileStateInfo(filePath, event);
}

void
FileStateInfo::removeFileStateInfo(ara::core::String filePath)
{
    mockFileStateInfoPtr->removeFileStateInfo(filePath);
}

ara::core::Result<bool>
FileStateInfo::hasFileStateInfo(ara::core::String filePath) const
{
    return mockFileStateInfoPtr->hasFileStateInfo(filePath);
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
