#include "CryptoLog.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "gmock/gmock.h"
#include <gtest/gtest.h>
#include <utility>

#include "config/flatcfg/EcuCfgKeyManagerConfig.hpp"
#include <string>
#include <unistd.h>

namespace svc
{
namespace crypto
{
namespace config
{
namespace test
{
using namespace ara::crypto;
using namespace svc::crypto::config::test;

TEST(EcuCfgKeyManagerConfig, SCT1_ValidConfiguration)
{
    EcuCfgKeyManagerConfig keyManagerConfig;

    const char* cwd = "/opt/vrte/_bin/share/test/bin/flatcfgdata";
    setenv("ECUCFG_ENV_VAR_ROOTFOLDER", cwd, 1); // to override unwanted env variables

    auto parseResult = keyManagerConfig.parse();
    ASSERT_TRUE(parseResult.HasValue());

    auto configMappingResult = keyManagerConfig.GetCryptoProviderConfigMapping();
    ASSERT_TRUE(configMappingResult.HasValue());

    ASSERT_THAT(configMappingResult.Value(),
                testing::Contains(std::pair<ara::core::String, ara::core::String>(
                    "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP",
                    "WOLFCRYPT_PROVIDER")));

    auto providerMappingResult = keyManagerConfig.GetCryptoProviderIdMapping();
    ASSERT_TRUE(providerMappingResult.HasValue());

    ASSERT_THAT(
        providerMappingResult.Value(),
        testing::Contains(
            std::pair<ara::core::String, ara::crypto::ipc::crypto_providers::CryptoProviderId>(
                "WOLFCRYPT_PROVIDER",
                1)));

    auto providerIdResult = keyManagerConfig.GetCryptoProviderId(
        ara::core::InstanceSpecifier{
            "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP"},
        0);
    ASSERT_TRUE(providerIdResult.HasValue());

}

TEST(EcuCfgKeyManagerConfig, SCT2_NotPresentInstanceSpecifier)
{
    EcuCfgKeyManagerConfig keyManagerConfig;

    const char* cwd = "/opt/vrte/_bin/share/test/bin/flatcfgdata";
    setenv("ECUCFG_ENV_VAR_ROOTFOLDER", cwd, 1); // to override unwanted env variables

    auto parseResult = keyManagerConfig.parse();
    ASSERT_TRUE(parseResult.HasValue());

    auto result =
        keyManagerConfig.GetCryptoProviderId(ara::core::InstanceSpecifier{"blabla/foo/bar/baz"}, 0);

    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(CryptoErrc::kUnreservedResource, result.Error())
        << " EcuCfgKeyManagerConfig returned error : " << (result.Error().Message().data())
        << " , env variable " << getenv("ECUCFG_ENV_VAR_ROOTFOLDER");

    auto providerResult = keyManagerConfig.GetCryptoProviderId(
        ara::core::InstanceSpecifier{
            "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP"},
        0);
    ASSERT_TRUE(providerResult.HasValue());
}

TEST(EcuCfgKeyManagerConfig, SCT3_EmptyFlatCfgBin)
{
    EcuCfgKeyManagerConfig keyManagerConfig;

    const char* cwd = "/opt/vrte/_bin/share/test/bin/sct/testObject/flatCfg/Emptyfile/";
    setenv("ECUCFG_ENV_VAR_ROOTFOLDER", cwd, 1); // to override unwanted env variables

    auto parseResult = keyManagerConfig.parse();
    ASSERT_FALSE(parseResult.HasValue());

    auto result = keyManagerConfig.GetCryptoProviderConfigMapping();
    ASSERT_TRUE(result.HasValue());
    // FIXME: temp workaround to support COM/SecOC usecases, KeySlot MyProvider() impl needed to remove this.
    // Until then GetCryptoProviderConfigMapping() will return by default a map with key,value of "wolfssl, 1"
    // Feature planned in ID: 24179
    ASSERT_EQ(1U, result.Value().size())
        << " cryptoProviderConfigMapping size: " << (result.Value().size()) << " , env variable "
        << getenv("ECUCFG_ENV_VAR_ROOTFOLDER");
}

} // namespace test
} // namespace config
} // namespace crypto
} // namespace svc
