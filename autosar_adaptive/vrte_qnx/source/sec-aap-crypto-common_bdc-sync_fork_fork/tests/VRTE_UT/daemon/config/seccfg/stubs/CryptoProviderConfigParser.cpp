/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#include "config/seccfg/CryptoProviderConfigParser.hpp"
#include "MockCryptoProviderConfigParser.hpp"

using namespace ara::crypto::daemon::config::seccfg;
using namespace ara::crypto::daemon::test;

MockCryptoProviderConfigParser* MockCryptoProviderConfigParser::ptr = nullptr;

CryptoProviderConfigParser::CryptoProviderConfigParser(fs::Dir& dir, core::StringView rootPath):
    mDir{dir},
    mRootPath{rootPath}
{
}

ara::core::Result<svc::crypto::config::CryptoProviderConfigMapping>
CryptoProviderConfigParser::Parse()
{
    return MockCryptoProviderConfigParser::ptr->Parse();
}
