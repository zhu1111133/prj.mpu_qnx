#include "gtest/gtest.h"

#include "MockFsUtil.hpp"
#include "config/seccfg/CryptoProviderConfigParser.hpp"
#include "seccfg_config_schema_generated.h"
#include "util/BytesUtil.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{

using namespace api::utils;

TEST(DaemonConfigSeccfgCryptoProviderConfigParser, ParseOk)
{
    NiceMock<MockFsUtil> fs;
    config::seccfg::CryptoProviderConfigParser p{fs};

    config::seccfg::CryptoProviderMappingEntryT m1;
    m1.crypto_provider_name = "WOLFSSL";
    m1.instance_specifier = "/PATH/TO/RPORT_1";

    config::seccfg::CryptoProviderMappingEntryT m2;
    m2.crypto_provider_name = "WOLFSSL";
    m2.instance_specifier = "/PATH/TO/RPORT_2";

    config::seccfg::CryptoProviderMappingsT mappings;
    mappings.crypto_provider_mappings.push_back(
        std::make_unique<config::seccfg::CryptoProviderMappingEntryT>(m1));
    mappings.crypto_provider_mappings.push_back(
        std::make_unique<config::seccfg::CryptoProviderMappingEntryT>(m2));

    flatbuffers::FlatBufferBuilder fbb;
    fbb.Finish(config::seccfg::CryptoProviderMappings::Pack(fbb, &mappings));

    EXPECT_CALL(fs, ReadFile)
        .WillOnce(Invoke([&fbb](const std::string& file, std::vector<uint8_t>& buf) -> bool {
            buf.assign(fbb.GetBufferPointer(), fbb.GetBufferPointer() + fbb.GetSize());
            return true;
        }));

    auto mapping = p.Parse("");
    ASSERT_TRUE(mapping) << mapping.Error().Message();

    ASSERT_EQ(mapping->at("/PATH/TO/RPORT_1"), "WOLFSSL");
    ASSERT_EQ(mapping->at("/PATH/TO/RPORT_2"), "WOLFSSL");
}

TEST(DaemonConfigSeccfgCryptoProviderConfigParser, ParseFails)
{
    NiceMock<MockFsUtil> fs;
    config::seccfg::CryptoProviderConfigParser p{fs};

    EXPECT_CALL(fs, ReadFile).WillOnce(Return(false));

    ASSERT_TRUE(p.Parse(""));
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
