/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "file_lock.h"

#include "utils/chrono_measurement.h"
#include "utils/logging.h"

#include <sys/stat.h>

#include <memory>
#include <mutex>
#include <set>

namespace file_storage
{

using file_storage::acquireFileNameLock;
using file_storage::releaseFileNameLock;

// object to hold the name of the successfully opened files
class Filelock
{
public:
    static std::set<ara::core::String> names_;
    static std::mutex m_;
} Filelockobj;

std::set<ara::core::String> Filelock::names_ = std::set<ara::core::String>();
std::mutex Filelock::m_;

// remove the file name from the set if the file operation scope expired
void
releaseFileNameLock(const ara::core::String& name)
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> lock(Filelockobj.m_);
    static_cast<void>(Filelockobj.names_.erase(name));
}

// get the lock for the file
bool
acquireFileNameLock(const ara::core::String& name)
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> lock(Filelockobj.m_);
    if (Filelockobj.names_.find(name) == Filelockobj.names_.end())
    {
        static_cast<void>(Filelockobj.names_.insert(name));
        return true;
    }
    else
    {
        return false;
    }
}

}  // namespace file_storage
