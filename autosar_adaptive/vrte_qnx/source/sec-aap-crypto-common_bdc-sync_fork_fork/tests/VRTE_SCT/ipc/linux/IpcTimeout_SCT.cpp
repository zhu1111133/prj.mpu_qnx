// @copyright 2023 DENSO CORPORATION. All rights reserved.

#include "ConnectionFactory.hpp"
#include "CryptoLog.hpp"
#include "IpcCommonTypes.hpp"
#include "ListenerFactory.hpp"

#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace sct
{

TEST(IpcUdsShmTimeoutSCT, CT1)
{
    // do nothing for Linux
    ASSERT_TRUE(true);
}

} // namespace sct
} // namespace ipc
} // namespace crypto
} // namespace ara
