/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "file_lock.h"

#include "utils/chrono_measurement.h"
#include "utils/logging.h"
#include "utils/pmr.h"

#include <ara/core/pmr/memory_resource.h>

#include <sys/stat.h>

#include <memory>
#include <mutex>
#include <set>

namespace file_storage
{

using file_storage::acquireFileNameLock;
using file_storage::releaseFileNameLock;

// object to hold the name of the successfully opened files
class FileLock
{
public:
    static std::set<utils::pmr::String>&
    names() noexcept
    {
        // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is safe because the static is a function local.", true);
        static std::set<utils::pmr::String> names_ {};
        return names_;
    };

    static std::mutex&
    m() noexcept
    {
        // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is safe because the static is a function local.", true);
        static std::mutex m_ {};
        return m_;
    };
};

// remove the file name from the set if the file operation scope expired
/// @detail Dynamic Allocations mem_pool[GLOBAL_MEM]: 0
void
releaseFileNameLock(const utils::pmr::String& name)
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> lock { FileLock::m() };
    static_cast<void>(FileLock::names().erase(name));
}

// get the lock for the file
/// @detail Dynamic Allocations mem_pool[GLOBAL_MEM]: 0
bool
acquireFileNameLock(const utils::pmr::String& name)
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> lock { FileLock::m() };
    if (FileLock::names().find(name) == FileLock::names().end())
    {
        static_cast<void>(FileLock::names().insert(name));
        return true;
    }
    else
    {
        return false;
    }
}

}  // namespace file_storage
