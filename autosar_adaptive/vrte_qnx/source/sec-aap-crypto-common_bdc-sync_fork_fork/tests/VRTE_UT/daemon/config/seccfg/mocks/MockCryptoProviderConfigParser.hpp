#ifndef DAEMON_CONFIG_SECCFG_MOCKCRYPTOPROVIDERCONFIGPARSER_HPP
#define DAEMON_CONFIG_SECCFG_MOCKCRYPTOPROVIDERCONFIGPARSER_HPP

#include <gmock/gmock.h>

#include "config/seccfg/CryptoProviderConfigParser.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace ::testing;

class MockCryptoProviderConfigParser
{
public:
    static MockCryptoProviderConfigParser* ptr;
    MockCryptoProviderConfigParser();
    virtual ~MockCryptoProviderConfigParser();

    MOCK_METHOD(core::Result<svc::crypto::config::CryptoProviderConfigMapping>, Parse, (), (const));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
