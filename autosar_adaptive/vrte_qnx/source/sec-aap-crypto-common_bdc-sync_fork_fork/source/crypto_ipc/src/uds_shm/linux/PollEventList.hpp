/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#ifndef _CRYPTO_IPC_SERVER_SRC_POLLEVENTLIST_HPP_
#define _CRYPTO_IPC_SERVER_SRC_POLLEVENTLIST_HPP_

#include <poll.h>

#include <vector>

#include "Syscaller.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{

class EventList final
{
public:
    EventList(const Syscaller& sys, bool closeFds = true);
    ~EventList();

    EventList(const EventList&) = delete;
    EventList& operator=(const EventList&) = delete;

    EventList(EventList&&) = delete;
    EventList& operator=(EventList&&) = delete;

    void add(int fd);
    void remove(std::size_t i);

    struct pollfd* data();
    nfds_t size() const;

    int fd(std::size_t i);

    bool hasEvent(std::size_t i, int event) const;

private:
    std::vector<struct pollfd> mPollFds{};

    const Syscaller& mSys;

    bool mCloseFds{false};
};

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
