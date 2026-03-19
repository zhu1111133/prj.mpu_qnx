#ifndef DIAGHANDLERBASE_HPP
#define DIAGHANDLERBASE_HPP

#include <cstdint>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <utility>

namespace bosch
{
namespace bsw
{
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

namespace otaclient
{
using SeqId = std::uint32_t;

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

class DiagHandlerBase
{
public:
    using DoPromiseType = std::string;

    explicit DiagHandlerBase(ComponentParameterRef& paraRef);
    virtual ~DiagHandlerBase() = default;

protected:
    void safeMapEmplace(SeqId seqId, DoPromiseType&& pr);
    DoPromiseType&& safeMapAt(SeqId seqId);
    void safeMapErase(SeqId seqId);

    std::map<SeqId, DoPromiseType> m_promiseMap{};
    std::mutex m_promiseMapMutex{};
    ComponentParameterRef& m_paraRef;
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#define Log_Trace(logger) bosch::bsw::swupdate::log::WriteLevel(logger)

#endif