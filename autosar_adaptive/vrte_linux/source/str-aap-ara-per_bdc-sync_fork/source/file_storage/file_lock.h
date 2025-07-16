/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef FILE_STORAGE_FILE_LOCK_H
#define FILE_STORAGE_FILE_LOCK_H

#include "ara/per/file_storage.h"

#include "ara/core/string.h"

#include <memory>

namespace file_storage
{

/// release the file from the lock list
/// \param[in] name identifier of the file
void
releaseFileNameLock(const ara::core::String& name);

/// get the lock for the file
/// \param[in] name identifier of the file
/// \return bool true if lock aquired,false otherwise
bool
acquireFileNameLock(const ara::core::String& name);

}  // namespace file_storage

#endif  // FILE_STORAGE_FILE_LOCK_H
