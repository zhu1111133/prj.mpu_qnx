#ifndef PKGFUNCTIONMANAGER_EVENTSERVICE_STUB_HPP
#define PKGFUNCTIONMANAGER_EVENTSERVICE_STUB_HPP

#include "test_types.hpp"
#include <functional>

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
    using Callback = std::function<void(swupdate::com::Message&)>;

    explicit EventService(swupdate::com::Event::Ptr eventPtr, const String& = "EventService")
        : m_endflag(false)
        , m_eventPtr(std::move(eventPtr))
        , m_event(*m_eventPtr)
    {
    }

    virtual ~EventService() = default;
    virtual void start() {}
    virtual void stop() { m_endflag = true; }

    void registerEventCallback(swupdate::com::MsgId msgId, Callback cb)
    {
        m_callbacks[msgId] = std::move(cb);
    }

    void dispatch(swupdate::com::MsgId msgId, swupdate::com::Message& msg)
    {
        auto it = m_callbacks.find(msgId);
        if (it != m_callbacks.end()) {
            it->second(msg);
        }
    }

    swupdate::com::Event& getEvent()
    {
        return m_event;
    }

protected:
    virtual void Recv() {}

    bool m_endflag;
    std::shared_ptr<swupdate::com::Event> m_eventPtr;
    swupdate::com::Event& m_event;
    Map<swupdate::com::MsgId, Callback> m_callbacks{};
};
}  // namespace app
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif
