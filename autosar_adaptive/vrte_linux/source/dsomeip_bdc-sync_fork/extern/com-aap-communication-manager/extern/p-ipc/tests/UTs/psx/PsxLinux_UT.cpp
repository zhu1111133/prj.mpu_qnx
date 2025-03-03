/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#include "pipc/psx/Psx.hpp"

#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;

namespace test
{
namespace psx_ut
{
/**
 * @brief Tests to check for functionality of posix wrapper functions used only in linux.
 *
 * @remark
 * No functionality to test, "coding for coverage".
 */
class PsxLinux_UT : public ::testing::Test
{
public:
    static constexpr int fd = -1;
};

/** @test Call psx wrapper functions. */
TEST_F(PsxLinux_UT, Coverage)
{
    static_cast<void>(psx::accept(fd, nullptr, nullptr));
    static_cast<void>(psx::recv(fd, nullptr, 0, 0));
    static_cast<void>(psx::send(fd, nullptr, 0, 0));
    static_cast<void>(psx::shutdown(fd, 0));
}

} // namespace psx_ut
} // namespace test
