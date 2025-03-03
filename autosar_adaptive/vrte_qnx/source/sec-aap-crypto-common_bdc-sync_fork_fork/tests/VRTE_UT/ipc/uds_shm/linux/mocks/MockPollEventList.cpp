/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#include "PollEventList.hpp"

#include "MockPollEventList.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{

namespace ut
{
MockPollEventList* MockPollEventList::mPtr = nullptr;
}

EventList::EventList(const Syscaller& sys, bool closeFds): mSys{sys}, mCloseFds{closeFds}
{
}

EventList::~EventList() = default;

void EventList::add(int fd)
{
    struct pollfd v
    {
    };
    v.fd = fd;
    v.events = POLLIN;
    ut::MockPollEventList::mPtr->events.push_back(v);
}

struct pollfd* EventList::data()
{
    return ut::MockPollEventList::mPtr->events.data();
}

nfds_t EventList::size() const
{
    return ut::MockPollEventList::mPtr->events.size();
}

void EventList::remove(std::size_t i)
{
    ut::MockPollEventList::mPtr->events.erase(ut::MockPollEventList::mPtr->events.begin() + i);
}

int EventList::fd(std::size_t i)
{
    return ut::MockPollEventList::mPtr->events[i].fd;
}

bool EventList::hasEvent(std::size_t i, int event) const
{
    return (ut::MockPollEventList::mPtr->events[i].revents & event) != 0;
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
