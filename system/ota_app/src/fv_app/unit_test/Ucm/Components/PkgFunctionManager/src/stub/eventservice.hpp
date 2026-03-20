#ifndef PKGFUNCTIONMANAGER_EVENTSERVICE_STUB_HPP
#define PKGFUNCTIONMANAGER_EVENTSERVICE_STUB_HPP

#include "test_types.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace app
{
class EventService
{
public:
    explicit EventService(swupdate::com::Event::Ptr eventPtr, const String& = "EventService")
        : m_endflag(false)
        , m_eventPtr(std::move(eventPtr))
        , m_event(*m_eventPtr)
    {
    }

    virtual ~EventService() = default;
    virtual void start() {}
    virtual void stop() { m_endflag = true; }

protected:
    virtual void Recv() {}

    bool m_endflag;
    std::shared_ptr<swupdate::com::Event> m_eventPtr;
    swupdate::com::Event& m_event;
};
}  // namespace app
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif
