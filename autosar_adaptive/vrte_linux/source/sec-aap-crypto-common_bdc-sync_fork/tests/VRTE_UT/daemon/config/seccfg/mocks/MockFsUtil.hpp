#ifndef DAEMON_CONFIG_SECCFG_MOCKFSUTIL_HPP
#define DAEMON_CONFIG_SECCFG_MOCKFSUTIL_HPP

#include <gmock/gmock.h>

#include "config/seccfg/FsUtil.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace ::testing;

class MockFsUtil : public config::seccfg::FsUtil
{
public:
    MockFsUtil()
    {
        ON_CALL(*this, ReadFile).WillByDefault(Return(true));
        ON_CALL(*this, WriteFile).WillByDefault(Return(true));
    }

    MOCK_METHOD(bool,
                ReadFile,
                (const std::string& file, std::vector<uint8_t>& buf),
                (const, noexcept, override));

    MOCK_METHOD(bool,
                WriteFile,
                (const std::string& file, const std::vector<std::uint8_t>& buf),
                (const, noexcept, override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
