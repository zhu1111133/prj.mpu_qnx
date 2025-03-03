/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#ifndef UT_IPC_UDSSHM_MOCKS_MOCKPOLLEVENTLIST_HPP
#define UT_IPC_UDSSHM_MOCKS_MOCKPOLLEVENTLIST_HPP

#include <sys/poll.h>

#include <gmock/gmock.h>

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

using namespace ::testing;

class MockPollEventList
{
public:
    static MockPollEventList* mPtr;

    std::vector<struct pollfd> events;

    MockPollEventList()
    {
        mPtr = this;
    }

    ~MockPollEventList()
    {
        mPtr = nullptr;
    }

    MOCK_METHOD(void, add, (int fd));
    MOCK_METHOD(struct pollfd*, data, ());
    MOCK_METHOD(std::size_t, size, ());
    MOCK_METHOD(void, remove, (std::size_t i));

    struct pollfd& operator[](std::size_t i)
    {
        return events[i];
    }
};

} // namespace ut
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
