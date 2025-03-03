/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_FILE_LOCK_H
#define MOCK_FILE_LOCK_H

#include "utils/pmr.h"

#include "file_storage/file_lock.h"
#include "utils/pmr.h"

#include <gmock/gmock.h>

class MockFileLock
{
public:
    MOCK_METHOD(bool, acquireFileNameLock, (const utils::pmr::String&));
    MOCK_METHOD(void, releaseFileNameLock, (const utils::pmr::String&));
};

static MockFileLock* mockFileLockPtr = nullptr;

namespace file_storage
{

/// remove the file name from the set if the file operation scope expired
void
releaseFileNameLock(const utils::pmr::String& name)
{
    return mockFileLockPtr->releaseFileNameLock(name);
}

/// Return false if the file name cannot be set
bool
acquireFileNameLock(const utils::pmr::String& name)
{
    return mockFileLockPtr->acquireFileNameLock(name);
}

}  // namespace file_storage

#endif  // MOCK_FILE_LOCK_H
