#ifndef DAEMON_CONFIG_SECCFG_MOCKFSDIR_HPP
#define DAEMON_CONFIG_SECCFG_MOCKFSDIR_HPP

#include <gmock/gmock.h>

#include "config/seccfg/fs/Dir.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace ::testing;

class MockFsDir : public config::seccfg::fs::Dir
{
public:
    MockFsDir()
    {
        ON_CALL(*this, Open).WillByDefault(Return(true));
        ON_CALL(*this, Close).WillByDefault(Return(true));
        ON_CALL(*this, ReadFile).WillByDefault(Return(true));
        ON_CALL(*this, WriteFile).WillByDefault(Return(true));
    }

    MOCK_METHOD(bool, Open, (const char* path), (noexcept, override));

    MOCK_METHOD(bool, Close, (), (noexcept, override));

    MOCK_METHOD(bool,
                ReadFile,
                (core::StringView filename, core::Vector<uint8_t>& data),
                (const, noexcept, override));

    MOCK_METHOD(bool,
                WriteFile,
                (core::StringView filename, core::Span<const std::uint8_t> data),
                (const, noexcept, override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
