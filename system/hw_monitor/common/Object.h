#ifndef _HWMON_OBJECT_H_
#define _HWMON_OBJECT_H_/*PRQA S 5003, 1034 EOF*/

#include <string>
#include "ara/log/logger.h"

#include "Log.h"
namespace bosch {
namespace hwmonitor {
namespace common {

class HWMObject
{
public:
    explicit HWMObject(const std::string &ctxDescription)
    : _logger(ara::log::CreateLogger("HWMo", ctxDescription, ara::log::LogLevel::kVerbose))
    {}
    virtual ~HWMObject() = default;


protected:
    ara::log::Logger &_logger;

private:
    HWMObject() = delete;
    HWMObject(const HWMObject &) = delete;
    HWMObject &operator= (const HWMObject &) = delete;
};


#define DISABLE_COPY(Class) \
    Class(const Class&) = delete; \
    Class &operator=(const Class &) = delete;

} // namespace common
} // namespace hwmonitor
} // namespace bosch


#endif // _HWMON_OBJECT_H_
