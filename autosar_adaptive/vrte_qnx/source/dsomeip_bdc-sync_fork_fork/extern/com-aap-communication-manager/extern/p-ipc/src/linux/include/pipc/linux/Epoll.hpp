//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_LINUX_EPOLL_HPP
#define PIPC_LINUX_EPOLL_HPP

#include "pipc/psx/Psx.hpp"
#include "pipc/utils/ErrorHandler.hpp"

#include <sys/epoll.h>

namespace pipc
{
namespace lnx
{
/**
 * @brief Class wrapper for psx epoll syscalls.
 */
class Epoll final
{
public:
    /**
     * @brief Constructor.
     */
    Epoll() : fd_(epoll_create1(0))
    {
    }

    /** @brief Copy constructor not allowed. */
    Epoll(const Epoll&) = delete;

    /** @brief Move constructor not allowed. */
    Epoll(Epoll&&) = delete;

    /**
     * @brief Destructor.
     */
    ~Epoll()
    {
        static_cast<void>(psx::close(fd_));
    }

    /** @brief Copy assignment operator not allowed. */
    Epoll& operator=(const Epoll&) = delete;

    /** @brief Move assignment operator not allowed. */
    Epoll& operator=(Epoll&&) = delete;

    /**
     * @brief Add a file descriptor to be monitored.
     */
    void addFd(int fd, uint32_t events) const
    {
        /* RULECHECKER_comment(1, 1, check_union_object, "SCA warning triggered by standard library implementation.", true) */
        struct epoll_event event;
        event.events  = events;
        event.data.fd = fd;
        if (psx::epoll_ctl(fd_, EPOLL_CTL_ADD, fd, &event) == -1)
        {
            utils::ErrorHandler::CriticalError(utils::ErrorType::kPosix,
                                               "ProcRegServer: Failed to add fd to monitoring: ");
        }
    }

    /**
     * @brief Waits until an event occurs on the monitored file descriptors.
     *
     * @return Number of events that have occured.
     */
    int waitForEvents(struct epoll_event* events, int maxEvents) const
    {
        int nfds = psx::epoll_wait(fd_, events, maxEvents, -1);
        if (nfds == -1)
        {
            utils::ErrorHandler::CriticalError(utils::ErrorType::kPosix, "ProcRegServer: Failed to monitor fd's: ");
        }
        return nfds;
    }

private:
    int fd_;
};
} // namespace lnx
} // namespace pipc

#endif
