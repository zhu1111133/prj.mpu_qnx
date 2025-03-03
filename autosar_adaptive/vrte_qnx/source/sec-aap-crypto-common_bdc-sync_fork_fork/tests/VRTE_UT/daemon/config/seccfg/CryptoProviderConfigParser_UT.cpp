/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#include "gtest/gtest.h"

#include "MockFsDir.hpp"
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
    NiceMock<MockFsDir> dir;
    config::seccfg::CryptoProviderConfigParser p{dir, ""};

    config::seccfg::CryptoProviderMappingT m1;
    m1.name = "WOLFSSL";
    m1.instance_specifiers.emplace_back("/PATH/TO/RPORT_1");
    m1.instance_specifiers.emplace_back("/PATH/TO/RPORT_2");

    config::seccfg::CryptoProviderMappingsT mappings;
    mappings.mappings.push_back(std::make_unique<config::seccfg::CryptoProviderMappingT>(m1));

    EXPECT_CALL(dir, Open).WillRepeatedly(Return(true));

    flatbuffers::FlatBufferBuilder fbb;
    fbb.Finish(config::seccfg::CryptoProviderMappings::Pack(fbb, &mappings));

    EXPECT_CALL(dir, ReadFile)
        .WillOnce(Invoke([&fbb](core::StringView filename, core::Vector<uint8_t>& data) -> bool {
            data.assign(fbb.GetBufferPointer(), fbb.GetBufferPointer() + fbb.GetSize());
            return true;
        }));

    auto mapping = p.Parse();
    ASSERT_TRUE(mapping) << mapping.Error().Message();

    ASSERT_STREQ(mapping->at("/PATH/TO/RPORT_1").c_str(), "WOLFSSL");
    ASSERT_STREQ(mapping->at("/PATH/TO/RPORT_2").c_str(), "WOLFSSL");
}

TEST(DaemonConfigSeccfgCryptoProviderConfigParser, ParseFails)
{
    NiceMock<MockFsDir> dir;
    config::seccfg::CryptoProviderConfigParser p{dir, ""};

    // dir open fails
    {
        EXPECT_CALL(dir, Open).WillOnce(Return(false));
        ASSERT_FALSE(p.Parse());
    }

    EXPECT_CALL(dir, Open).WillRepeatedly(Return(true));

    // file read fails
    {
        EXPECT_CALL(dir, ReadFile).WillOnce(Return(false));
        ASSERT_FALSE(p.Parse());
    }

    // corrupted flatbuffer
    {
        EXPECT_CALL(dir, ReadFile)
            .WillOnce(Invoke([](core::StringView, core::Vector<uint8_t>& data) {
                data = {1, 2, 3, 4};
                return true;
            }));

        ASSERT_FALSE(p.Parse());
    }
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
