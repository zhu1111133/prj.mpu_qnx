//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_LINUX_MOCK_MOCK_EPOLL_HPP
#define PIPC_LINUX_MOCK_MOCK_EPOLL_HPP

#include <gmock/gmock.h>
#include <sys/epoll.h>

namespace pipc
{
namespace lnx
{
namespace mock
{
class Mock_Epoll
{
public:
    MOCK_METHOD2(addFd, void(int, uint32_t));
    MOCK_METHOD2(waitForEvents, int(struct epoll_event*, int));
};

} // namespace mock
} // namespace lnx
} // namespace pipc

#endif // PIPC_LINUX_MOCK_MOCK_EPOLL_HPP
