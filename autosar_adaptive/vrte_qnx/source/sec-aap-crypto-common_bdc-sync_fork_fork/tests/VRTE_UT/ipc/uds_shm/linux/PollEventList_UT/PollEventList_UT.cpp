/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>

#include "MockSyscallerLinux.hpp"
#include "PollEventList.hpp"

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

class IpcUdsShmPollEventList : public ::testing::Test
{
protected:
    NiceMock<MockSyscaller> mSys;
};

TEST_F(IpcUdsShmPollEventList, TestAll)
{
    EventList l{mSys};

    const std::array<int, 5> fds{1, 2, 3, 4, 5};

    for (size_t i = 0; i < fds.size(); ++i)
    {
        l.add(fds[i]);
        ASSERT_EQ(l.size(), i + 1);

        auto fd = l.fd(i);
        ASSERT_EQ(fd, fds[i]);
    }

    ASSERT_NE(l.data(), nullptr);

    // leave one element for dtor
    const auto n = l.size() - 1;

    for (size_t i = 0; i < n; ++i)
    {
        l.remove(i);
    }

    ASSERT_EQ(l.size(), 1);

    l.hasEvent(0, POLLIN);
}

} // namespace ut
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
