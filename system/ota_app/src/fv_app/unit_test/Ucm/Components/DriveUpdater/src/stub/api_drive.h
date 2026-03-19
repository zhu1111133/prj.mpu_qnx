#ifndef UCM_HORIZON_API_H_
#define UCM_HORIZON_API_H_

#include <cstdint>
#include <memory>

namespace bosch
{
namespace bsw
{
using Bool = bool;
using Char = char;
using Int32 = std::int32_t;
using UInt8 = std::uint8_t;
using UInt32 = std::uint32_t;

namespace swupdate
{
namespace log
{
class Logger
{
public:
    using Ptr = std::shared_ptr<Logger>;
};

class LogSink
{
public:
    template <typename T>
    LogSink& operator<<(const T&)
    {
        return *this;
    }
};

inline LogSink WriteLevel(const Logger::Ptr&)
{
    return {};
}

}  // namespace log
}  // namespace swupdate

namespace ucm
{
struct DummyPersistence
{
    using Ptr = std::shared_ptr<DummyPersistence>;
};

struct DummyDataMgr
{
    using Ptr = std::shared_ptr<DummyDataMgr>;
};

struct ComponentParameterRef
{
    ComponentParameterRef(swupdate::log::Logger::Ptr& logger,
                          DummyPersistence::Ptr& persistenceRef,
                          DummyDataMgr::Ptr& dataMgrRef)
        : log{logger}
        , persistence{persistenceRef}
        , dataMgr{dataMgrRef}
    {
    }

    swupdate::log::Logger::Ptr& log;
    DummyPersistence::Ptr& persistence;
    DummyDataMgr::Ptr& dataMgr;
};

namespace api
{
Bool updateHsmBak(ComponentParameterRef& paraRef);
}
}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#define Log_Info(logger) bosch::bsw::swupdate::log::WriteLevel(logger)
#define Log_Error(logger) bosch::bsw::swupdate::log::WriteLevel(logger)

#define OTA_LOCK_FILE const_cast<char*>("/tmp/ota.lock")
#define HSM_M2B_CMD 0x33
#define BAK 1
#define OTA_NOR 2

typedef struct {
    std::uint32_t num;
    std::uint8_t type[8];
    std::uint8_t medium[8];
} update_part_t;

extern "C" {
int get_file_lock(char* path);
int put_file_lock(char* path);
int ota_get_part_array(update_part_t* updatePart);
int ota_sync_back_part(int cmd);
}

#endif