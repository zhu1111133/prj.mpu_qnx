#include <utility>

#include "gmock/gmock.h"
#include <gtest/gtest.h>

#include "AlgId.hpp"
#include "util/CryptoLog.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "ara/core/map.h"
#include "ara/core/result.h"
#include "ara/core/vector.h"

#include "IpcCommonTypes.hpp"
#include "CryptoProvidersIds.hpp"
#include "providers/CryptoProviderRegistryFactory.hpp"
#include "handlers/CryptoProviderRegistry.hpp"
#include "ksp/KeyStorageProviderFactory.hpp"
#include "config/flatcfg/FlatCfgParser.hpp"
#include "flatcfg/flatcfg_error.h"


#include <unistd.h>
#include <dirent.h>
#include <dlfcn.h>
#include <string>
#include <vector>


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

const ipc::crypto_providers::CryptoProviderId SAMPLE_PROVIDER_1 = 5U;
const ipc::crypto_providers::CryptoProviderId SAMPLE_PROVIDER_2 = 6U;

class SctDaemonCrypCryptoProviderRegistry : public ::testing::Test
{
protected:
    ipc::CryptoDataType shm;
    uid_t peUId;

    // svc::crypto::providers::CryptoProviderRegistry cpr;
    svc::crypto::handlers::CryptoProviderRegistry handler{
        &shm,
        peUId,
    };
    const std::string dynPath = "/opt/vrte/_bin/share/test/bin/providerlibs";

    static void SetUpTestSuite()
    {
        const char* flatcfgPath = "/opt/vrte/_bin/share/test/bin/flatcfgdata";
        setenv("ECUCFG_ENV_VAR_ROOTFOLDER", flatcfgPath, 1); // to override unwanted env variables
        svc::crypto::config::GetInstance().parse();
    }
};

TEST_F(SctDaemonCrypCryptoProviderRegistry, SCT1_unsupportedRequest)
{
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GetDigest});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(SctDaemonCrypCryptoProviderRegistry, SCT2_getProviderIdWolffProvider)
{
    ara::core::InstanceSpecifier testInstanceWolff1(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP");
    const auto instSpec = testInstanceWolff1.ToString();

    std::memcpy(shm.buffType.inOut_1.data(), instSpec.data(), instSpec.size());

    shm.buffType.inOutSz_1 = instSpec.size();
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GetProviderId});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.u16_1, ipc::crypto_providers::WOLFCRYPT_PROVIDER);
    ASSERT_EQ(shm.ErrorCode, ara::crypto::CryptoErrc::kNoError);
    auto resFact = svc::crypto::providers::CryptoProviderRegistryFactory::GetInstance().GetFactory(ipc::crypto_providers::WOLFCRYPT_PROVIDER);
    ASSERT_NE(resFact, nullptr);
    auto resFactCreateRng = resFact->CreateRng(CtxAlgId::RNG_LOCAL);
    ASSERT_NE(resFactCreateRng, nullptr);
    ASSERT_NO_THROW(resFactCreateRng->Free());
}

TEST_F(SctDaemonCrypCryptoProviderRegistry, SCT3_getProviderIdWolffProvider_WP1)
{
    ara::core::InstanceSpecifier testInstanceWolff2(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP_WP1");
    const auto instSpec = testInstanceWolff2.ToString();

    std::memcpy(shm.buffType.inOut_1.data(), instSpec.data(), instSpec.size());
    shm.buffType.inOutSz_1 = instSpec.size();
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GetProviderId});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.u16_1, ipc::crypto_providers::WOLFCRYPT_PROVIDER);
    ASSERT_EQ(shm.ErrorCode, ara::crypto::CryptoErrc::kNoError);
    auto resFact = svc::crypto::providers::CryptoProviderRegistryFactory::GetInstance().GetFactory(ipc::crypto_providers::WOLFCRYPT_PROVIDER);
    ASSERT_NE(resFact, nullptr);
    auto resFactCreateRng = resFact->CreateRng(CtxAlgId::RNG_LOCAL);
    ASSERT_NE(resFactCreateRng, nullptr);
    ASSERT_NO_THROW(resFactCreateRng->Free());
}

TEST_F(SctDaemonCrypCryptoProviderRegistry, SCT4_getProviderIdDummyProvider)
{
    ara::core::InstanceSpecifier testInstanceDummy(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_DummyCP");
    const auto instSpec = testInstanceDummy.ToString();

    std::memcpy(shm.buffType.inOut_1.data(), instSpec.data(), instSpec.size());
    shm.buffType.inOutSz_1 = instSpec.size();
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GetProviderId});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.u16_1, ipc::crypto_providers::DUMMY_CP);
    ASSERT_EQ(shm.ErrorCode, ara::crypto::CryptoErrc::kNoError);
    auto resFact = svc::crypto::providers::CryptoProviderRegistryFactory::GetInstance().GetFactory(ipc::crypto_providers::DUMMY_CP);
    ASSERT_NE(resFact, nullptr);
    ASSERT_EQ(resFact->CreateRng(CtxAlgId::RNG_LOCAL), nullptr);
}

TEST_F(SctDaemonCrypCryptoProviderRegistry, SCT5_dynamicNotLoaded_getProviderIdSampleProvider)
{
    ara::core::InstanceSpecifier testInstanceSample(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP_SP1");
    const auto instSpec = testInstanceSample.ToString();
    std::memcpy(shm.buffType.inOut_1.data(), instSpec.data(), instSpec.size());
    shm.buffType.inOutSz_1 = instSpec.size();
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GetProviderId});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.u16_1, SAMPLE_PROVIDER_1);
    ASSERT_EQ(shm.ErrorCode, ara::crypto::CryptoErrc::kNoError);
    auto resFact = svc::crypto::providers::CryptoProviderRegistryFactory::GetInstance().GetFactory(SAMPLE_PROVIDER_1);
    ASSERT_EQ(resFact, nullptr);
}

TEST_F(SctDaemonCrypCryptoProviderRegistry, SCT6_dynamicNotLoaded_getProviderIdSampleProvider)
{
    ara::core::InstanceSpecifier testInstanceSample(
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP_SP2"); // NOT EXISTING
    const auto instSpec = testInstanceSample.ToString();
    std::memcpy(shm.buffType.inOut_1.data(), instSpec.data(), instSpec.size());
    shm.buffType.inOutSz_1 = instSpec.size();
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GetProviderId});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.u16_1, ipc::crypto_providers::PROVIDER_NOT_DEFINED);
    ASSERT_EQ(shm.ErrorCode, ara::crypto::CryptoErrc::kUnreservedResource);
    auto resFact = svc::crypto::providers::CryptoProviderRegistryFactory::GetInstance().GetFactory(SAMPLE_PROVIDER_2);
    ASSERT_EQ(resFact, nullptr);
}

TEST_F(SctDaemonCrypCryptoProviderRegistry, SCT7_validPathLoadSampleProvider)
{
    auto resInit = svc::crypto::providers::CryptoProviderRegistryFactory::GetInstance().Init(dynPath);
    ASSERT_TRUE(resInit);
    auto resFactScp =
        svc::crypto::providers::CryptoProviderRegistryFactory::GetInstance().GetFactory(
            SAMPLE_PROVIDER_1);
    ASSERT_NE(resFactScp, nullptr);
    auto factCreateRng = resFactScp->CreateRng(CtxAlgId::RNG_LOCAL);
    ASSERT_NE(factCreateRng, nullptr);
    ASSERT_NO_THROW(factCreateRng->Free());
}

TEST_F(SctDaemonCrypCryptoProviderRegistry, SCT8_sampleProviderWithNoIspecLoad)
{
    auto resInit =
        svc::crypto::providers::CryptoProviderRegistryFactory::GetInstance().Init(dynPath);
    ASSERT_TRUE(resInit);
    auto resFactScp =
        svc::crypto::providers::CryptoProviderRegistryFactory::GetInstance().GetFactory(
            SAMPLE_PROVIDER_2);
    ASSERT_NE(resFactScp, nullptr);
    auto factCreateRng = resFactScp->CreateRng(CtxAlgId::RNG_LOCAL);
    ASSERT_NE(factCreateRng, nullptr);
    ASSERT_NO_THROW(factCreateRng->Free());
}

TEST_F(SctDaemonCrypCryptoProviderRegistry, SCT9_deinit)
{
    svc::crypto::providers::CryptoProviderRegistryFactory::GetInstance().Deinit();
    auto resFact = svc::crypto::providers::CryptoProviderRegistryFactory::GetInstance().GetFactory(
        SAMPLE_PROVIDER_1);
    ASSERT_EQ(resFact, nullptr);
    auto resFact2 = svc::crypto::providers::CryptoProviderRegistryFactory::GetInstance().GetFactory(
        SAMPLE_PROVIDER_2);
    ASSERT_EQ(resFact2, nullptr);
}

} // namespace test
} // namespace config
} // namespace crypto
} // namespace svc
