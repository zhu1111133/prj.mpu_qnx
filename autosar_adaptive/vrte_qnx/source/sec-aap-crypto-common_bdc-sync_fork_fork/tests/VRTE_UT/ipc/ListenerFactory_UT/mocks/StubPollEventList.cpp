/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "PollEventList.hpp"

#include <unistd.h>

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{

EventList::EventList(const Syscaller& sys, bool closeFds): mSys{sys}, mCloseFds{closeFds}
{
}

EventList::~EventList()
{
    if (!mCloseFds)
    {
        return;
    }

    for (size_t i = 0U; i < mPollFds.size(); ++i)
    {
        static_cast<void>(mSys.Close(mPollFds[i].fd));
    }
    mPollFds.clear();
}

void EventList::add(int fd)
{
    struct pollfd pollFd;
    pollFd.fd = fd;
    pollFd.revents = 0;
    // clang-format off
    // RULECHECKER_comment(2, 1, check_bitop_type, "on QNX, POLLIN is a macro with value (POLLRDNORM | POLLRDBAND), see #36457", false)
    // clang-format on
    pollFd.events = static_cast<decltype(pollFd.events)>(POLLIN);

    mPollFds.push_back(pollFd);
}

struct pollfd* EventList::data()
{
    return mPollFds.data();
}

nfds_t EventList::size() const
{
    return static_cast<nfds_t>(mPollFds.size());
}

void EventList::remove(std::size_t i)
{
    int fd = mPollFds[i].fd;
    mPollFds[i] = mPollFds.back();
    mPollFds.pop_back();
    static_cast<void>(mSys.Close(fd));
}

int EventList::fd(std::size_t i)
{
    return mPollFds[i].fd;
}

bool EventList::hasEvent(std::size_t i, int event) const
{
    const auto events = static_cast<uint>(mPollFds[i].revents);
    const auto uevent = static_cast<uint>(event);
    return (events & uevent) != 0U;
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
