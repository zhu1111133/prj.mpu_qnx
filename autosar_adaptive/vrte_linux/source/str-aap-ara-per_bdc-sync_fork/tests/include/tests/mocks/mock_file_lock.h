/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_FILE_LOCK_H
#define MOCK_FILE_LOCK_H

#include "file_storage/file_lock.h"

#include <gmock/gmock.h>

using ara::core::String;

class MockFileLock
{
public:
    MOCK_METHOD(bool, acquireFileNameLock, (const String&));
    MOCK_METHOD(void, releaseFileNameLock, (const String&));
};

static MockFileLock* mockFileLockPtr = nullptr;

namespace file_storage
{

/// remove the file name from the set if the file operation scope expired
void
releaseFileNameLock(const ara::core::String& name)
{
    return mockFileLockPtr->releaseFileNameLock(name);
}

/// Return false if the file name cannot be set
bool
acquireFileNameLock(const ara::core::String& name)
{
    return mockFileLockPtr->acquireFileNameLock(name);
}

}  // namespace file_storage

#endif  // MOCK_FILE_LOCK_H
