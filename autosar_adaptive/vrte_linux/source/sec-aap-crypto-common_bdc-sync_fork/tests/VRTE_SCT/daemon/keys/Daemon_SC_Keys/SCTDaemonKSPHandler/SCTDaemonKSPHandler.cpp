#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "config/ConfigFactory.hpp"
#include "handlers/keys/KeyStorageProvider.hpp"
#include "ksp/KeyStorageProviderFactory.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
namespace handlers = svc::crypto::handlers;
namespace ipc = ara::crypto::ipc;
class SCTDaemonKSPHandler : public ::testing::Test
{
protected:
    // test data as specified in the test spec .rst file

    // C1
    const ara::core::String validInstanceSpecifier{
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_aes128_1_copy"};

    // C2
    const ara::core::String invalidISpecString{"an/unknown/keyslot"};

    // C3
    const ara::core::InstanceSpecifier instanceSpecifierPointingToEmptyFile{
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_EmptyFile"};

    // instance of the class under test

    // interface base type is used, so that same test suite can be reused for all concrete types
    // possibly by using tped tests / parameterized tests

    std::unique_ptr<svc::crypto::handlers::Handler> mKSPHandlerUnderTest;

    ipc::CryptoDataType shm;
    uid_t peerUid;
    void SetUp() override
    {
        peerUid = 0;

        mKSPHandlerUnderTest =
            std::make_unique<svc::crypto::handlers::KeyStorageProvider>(&shm, peerUid);
    }

    void TearDown() override
    {
    }
    static void SetUpTestSuite()
    {
        const char* flatcfgPath = "/opt/vrte/_bin/share/test/bin/DaemonKeys";
        setenv("ECUCFG_ENV_VAR_ROOTFOLDER", flatcfgPath, 1); // to override unwanted env variables
        svc::crypto::config::GetInstance().parse();
        svc::crypto::keystore::KeyStorageProviderFactory::GetInstance().init();
    }
};

TEST_F(SCTDaemonKSPHandler, SCT1_UnsupportedRequest)
{
    ara::crypto::ipc::IPCRequest req{ipc::ReqID::INVALID_REQ_ID};

    auto ret = mKSPHandlerUnderTest->handleClientRequest(req);

    EXPECT_EQ(ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ, ret);
}

TEST_F(SCTDaemonKSPHandler, SCT2_UnsupportedInstanceSpecifier)
{
    std::copy(invalidISpecString.begin(), invalidISpecString.end(), shm.buffType.inOut_1.data());
    shm.buffType.inOutSz_1 = invalidISpecString.size();

    ara::crypto::ipc::IPCRequest req{ipc::ReqID::KeySlotLoad};

    auto ret = mKSPHandlerUnderTest->handleClientRequest(req);

    EXPECT_EQ(ipc::IPCReturnCode::NO_ERROR, ret);

    EXPECT_EQ(CryptoErrc::kUnreservedResource, shm.ErrorCode);
}

TEST_F(SCTDaemonKSPHandler, SCT3_supportedCall)
{
    std::copy(validInstanceSpecifier.begin(), validInstanceSpecifier.end(), shm.buffType.inOut_1.data());
    shm.buffType.inOutSz_1 = validInstanceSpecifier.size();

    ara::crypto::ipc::IPCRequest req{ipc::ReqID::KeySlotLoad};
    shm.ErrorCode = CryptoErrc::kNoError;

    auto ret = mKSPHandlerUnderTest->handleClientRequest(req);

    EXPECT_EQ(ipc::IPCReturnCode::NO_ERROR, ret);
    EXPECT_EQ(CryptoErrc::kNoError, shm.ErrorCode);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
