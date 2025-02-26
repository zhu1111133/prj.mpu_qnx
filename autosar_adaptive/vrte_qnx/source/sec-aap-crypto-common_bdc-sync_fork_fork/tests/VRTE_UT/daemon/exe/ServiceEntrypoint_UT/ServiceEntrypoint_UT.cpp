#include "ServiceEntrypoint.hpp"

#include <thread>

#include "MockIKeyManagerConfig.hpp"
#include "MockSyscaller.hpp"
#include "config/ConfigFactory.hpp"
#include "certificates/config/CertConfigFactory.hpp"
#include "stubs/ExternVars.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace ara
{

// mock ara::core::Initialize/Deinitialize
namespace core
{

bool shouldFail = false;

Result<void> Initialize() noexcept
{
    if (shouldFail)
    {
        return Result<void>::FromError(CoreErrc::kInvalidArgument);
    }
    return {};
}

Result<void> Deinitialize() noexcept
{
    if (shouldFail)
    {
        return Result<void>::FromError(CoreErrc::kInvalidArgument);
    }
    return {};
}

} // namespace core

namespace crypto
{
namespace daemon
{
namespace ut
{

using namespace ::testing;
using namespace svc::crypto;

namespace
{

// waits for the given time(in ms) then sends givem signal to current PID
struct Killer
{
    std::thread t;

    Killer(int waitMs, int sig = SIGTERM)
    {
        t = std::thread([waitMs, sig]() {
            std::this_thread::sleep_for(std::chrono::milliseconds(waitMs));
            kill(getpid(), sig);
        });
    }

    ~Killer()
    {
        t.join();
    }
};

} // namespace

class UtDaemonExeServiceEntrypoint : public ::testing::Test
{
protected:
    NiceMock<MockSyscaller> mSys;
    ServiceEntrypoint mSvc{mSys};
};

TEST_F(UtDaemonExeServiceEntrypoint, AraCoreInitializeFails)
{
    ara::core::shouldFail = true;
    EXPECT_NE(mSvc.Run(0, nullptr), 0);
    ara::core::shouldFail = false;
}

TEST_F(UtDaemonExeServiceEntrypoint, WithEcucfgKeyConfig)
{
    auto& configMock =
        dynamic_cast<config::test::MockIKeyManagerConfig&>(svc::crypto::config::GetInstance());

    EXPECT_CALL(configMock, parse).WillOnce(Return(core::Result<void>::FromValue()));

    EXPECT_CALL(configMock, GetCryptoProviderConfigMapping)
        .WillOnce(Return(core::Result<config::CryptoProviderConfigMapping>::FromValue(
            config::CryptoProviderConfigMapping{
                {"foo", "bar"},
            })));
    EXPECT_CALL(configMock, GetCryptoProviderIdMapping)
        .WillOnce(Return(core::Result<config::CryptoProviderIdMapping>::FromValue(
            config::CryptoProviderIdMapping{
                {"foo", 1},
            })));

    const size_t n = strlen(config::kEcucfgParser);
    std::unique_ptr<char[]> kFlag = std::make_unique<char[]>(n + 1);
    strncpy(kFlag.get(), config::kEcucfgParser, n);
    kFlag[n] = 0;

    char* argv[] = {kFlag.get()};

    Killer killer{250};

    EXPECT_EQ(mSvc.Run(0, argv), 0);
}

TEST_F(UtDaemonExeServiceEntrypoint, WithSeccfgKeyConfig)
{
    auto& configMock =
        dynamic_cast<config::test::MockIKeyManagerConfig&>(svc::crypto::config::GetInstance());

    EXPECT_CALL(configMock, parse).WillOnce(Return(core::Result<void>::FromValue()));

    EXPECT_CALL(configMock, GetCryptoProviderConfigMapping)
        .WillOnce(Return(core::Result<config::CryptoProviderConfigMapping>::FromValue(
            config::CryptoProviderConfigMapping{
                {"foo", "bar"},
            })));
    EXPECT_CALL(configMock, GetCryptoProviderIdMapping)
        .WillOnce(Return(core::Result<config::CryptoProviderIdMapping>::FromValue(
            config::CryptoProviderIdMapping{
                {"foo", 1},
            })));

    const size_t n = strlen(config::kSeccfgParser);
    std::unique_ptr<char[]> kFlag = std::make_unique<char[]>(n + 1);
    strncpy(kFlag.get(), config::kSeccfgParser, n);
    kFlag[n] = 0;

    char* argv[] = {kFlag.get()};

    Killer killer{250};

    EXPECT_EQ(mSvc.Run(0, argv), 0);
}

TEST_F(UtDaemonExeServiceEntrypoint, FlagParsingFails)
{
    // this makes FlagParser::Parse return false
    FlagParserParseFails flagParseFails;

    ASSERT_NE(mSvc.Run(0, nullptr), 0);
}

TEST_F(UtDaemonExeServiceEntrypoint, ConfigInitFails)
{
    // this makes config::Init return false
    ConfigInitFails configInitFails;

    ASSERT_NE(mSvc.Run(0, nullptr), 0);
}

TEST_F(UtDaemonExeServiceEntrypoint, PipeCreationFails)
{
    EXPECT_CALL(mSys, Pipe).WillOnce(Return(-1));

    ASSERT_NE(mSvc.Run(0, nullptr), 0);
}

TEST_F(UtDaemonExeServiceEntrypoint, ConfigParseFails)
{
    auto& configMock =
        dynamic_cast<config::test::MockIKeyManagerConfig&>(svc::crypto::config::GetInstance());

    EXPECT_CALL(configMock, parse)
        .WillOnce(Return(core::Result<void>::FromError(CryptoErrc::kRuntimeFault)));

    ASSERT_NE(mSvc.Run(0, nullptr), 0);
}

TEST_F(UtDaemonExeServiceEntrypoint, CryptoProviderRegistryFactoryInitFails)
{
    auto& configMock =
        dynamic_cast<config::test::MockIKeyManagerConfig&>(svc::crypto::config::GetInstance());

    EXPECT_CALL(configMock, parse).WillOnce(Return(core::Result<void>::FromValue()));
    EXPECT_CALL(configMock, GetCryptoProviderConfigMapping)
        .WillOnce(Return(core::Result<config::CryptoProviderConfigMapping>::FromValue()));
    EXPECT_CALL(configMock, GetCryptoProviderIdMapping)
        .WillOnce(Return(core::Result<config::CryptoProviderIdMapping>::FromValue()));

    // this makes CryptoProviderRegistryFactory::Init return false
    CryptoProviderRegistryFactoryInitFails cpRegistryFactoryInitFails;

    ASSERT_NE(mSvc.Run(0, nullptr), 0);
}

TEST_F(UtDaemonExeServiceEntrypoint, CertConfigInitFails)
{
    auto& configMock =
        dynamic_cast<config::test::MockIKeyManagerConfig&>(svc::crypto::config::GetInstance());

    EXPECT_CALL(configMock, parse).WillOnce(Return(core::Result<void>::FromValue()));
    EXPECT_CALL(configMock, GetCryptoProviderConfigMapping)
        .WillOnce(Return(core::Result<config::CryptoProviderConfigMapping>::FromValue()));
    EXPECT_CALL(configMock, GetCryptoProviderIdMapping)
        .WillOnce(Return(core::Result<config::CryptoProviderIdMapping>::FromValue()));
    
    // this makes certstore::Init return false
    CertConfigInitFails certconfigInitFails;

    ASSERT_NE(mSvc.Run(0, nullptr), 0);
}

TEST_F(UtDaemonExeServiceEntrypoint, CertFactoryInitFails)
{
    auto& configMock =
        dynamic_cast<config::test::MockIKeyManagerConfig&>(svc::crypto::config::GetInstance());

    EXPECT_CALL(configMock, parse).WillOnce(Return(core::Result<void>::FromValue()));
    EXPECT_CALL(configMock, GetCryptoProviderConfigMapping)
        .WillOnce(Return(core::Result<config::CryptoProviderConfigMapping>::FromValue()));
    EXPECT_CALL(configMock, GetCryptoProviderIdMapping)
        .WillOnce(Return(core::Result<config::CryptoProviderIdMapping>::FromValue()));

    // this makes CertificateContainerFactory::Init return false
    CertFactoryInitFails certFactoryInitFails;

    ASSERT_NE(mSvc.Run(0, nullptr), 0);
}

TEST_F(UtDaemonExeServiceEntrypoint, IpcListenFails)
{
    auto& configMock =
        dynamic_cast<config::test::MockIKeyManagerConfig&>(svc::crypto::config::GetInstance());

    EXPECT_CALL(configMock, parse).WillOnce(Return(core::Result<void>::FromValue()));
    EXPECT_CALL(configMock, GetCryptoProviderConfigMapping)
        .WillOnce(Return(core::Result<config::CryptoProviderConfigMapping>::FromValue()));
    EXPECT_CALL(configMock, GetCryptoProviderIdMapping)
        .WillOnce(Return(core::Result<config::CryptoProviderIdMapping>::FromValue()));

    // this makes ipc::Listen return null
    IpcListenerFactoryWillReturnNull ipcListenFails;

    ASSERT_NE(mSvc.Run(0, nullptr), 0);
}

TEST_F(UtDaemonExeServiceEntrypoint, ExmClientReportFails)
{
    auto& configMock =
        dynamic_cast<config::test::MockIKeyManagerConfig&>(svc::crypto::config::GetInstance());

    EXPECT_CALL(configMock, parse).WillOnce(Return(core::Result<void>::FromValue()));
    EXPECT_CALL(configMock, GetCryptoProviderConfigMapping)
        .WillOnce(Return(core::Result<config::CryptoProviderConfigMapping>::FromValue()));
    EXPECT_CALL(configMock, GetCryptoProviderIdMapping)
        .WillOnce(Return(core::Result<config::CryptoProviderIdMapping>::FromValue()));

    // this makes ExecutionClient::ReportExecutionState fail
    ExmClientReportStateFails exmFails;

    Killer killer{250};

    ASSERT_EQ(mSvc.Run(0, nullptr), 0);
}

TEST_F(UtDaemonExeServiceEntrypoint, TerminateWithSigint)
{
    auto& configMock =
        dynamic_cast<config::test::MockIKeyManagerConfig&>(svc::crypto::config::GetInstance());

    EXPECT_CALL(configMock, parse).WillOnce(Return(core::Result<void>::FromValue()));

    EXPECT_CALL(configMock, GetCryptoProviderConfigMapping)
        .WillOnce(Return(core::Result<config::CryptoProviderConfigMapping>::FromValue(
            config::CryptoProviderConfigMapping{
                {"foo", "bar"},
            })));
    EXPECT_CALL(configMock, GetCryptoProviderIdMapping)
        .WillOnce(Return(core::Result<config::CryptoProviderIdMapping>::FromValue()));

    const size_t n = strlen(config::kEcucfgParser);
    std::unique_ptr<char[]> kFlag = std::make_unique<char[]>(n + 1);
    strncpy(kFlag.get(), config::kEcucfgParser, n);
    kFlag[n] = 0;

    char* argv[] = {kFlag.get()};

    Killer killer{250, SIGINT};

    EXPECT_EQ(mSvc.Run(0, argv), 0);
}

TEST_F(UtDaemonExeServiceEntrypoint, PipeReadFails)
{
    auto& configMock =
        dynamic_cast<config::test::MockIKeyManagerConfig&>(svc::crypto::config::GetInstance());

    EXPECT_CALL(configMock, parse).WillOnce(Return(core::Result<void>::FromValue()));

    EXPECT_CALL(configMock, GetCryptoProviderConfigMapping)
        .WillOnce(Return(core::Result<config::CryptoProviderConfigMapping>::FromValue()));
    EXPECT_CALL(configMock, GetCryptoProviderIdMapping)
        .WillOnce(Return(core::Result<config::CryptoProviderIdMapping>::FromValue()));

    EXPECT_CALL(mSys, Read).WillOnce(Return(-1));

    EXPECT_NE(mSvc.Run(0, nullptr), 0);
}

TEST_F(UtDaemonExeServiceEntrypoint, TerminateSignalReceivedWhenServiceNotRunning)
{
    Killer killer{100};
}

TEST_F(UtDaemonExeServiceEntrypoint, FailToGetCpMapping)
{
    auto& configMock =
        dynamic_cast<config::test::MockIKeyManagerConfig&>(svc::crypto::config::GetInstance());

    EXPECT_CALL(configMock, parse).WillOnce(Return(core::Result<void>::FromValue()));

    EXPECT_CALL(configMock, GetCryptoProviderConfigMapping)
        .WillOnce(Return(core::Result<config::CryptoProviderConfigMapping>::FromError(
            CryptoErrc::kInvalidArgument)));
    EXPECT_CALL(configMock, GetCryptoProviderIdMapping)
        .WillOnce(Return(core::Result<config::CryptoProviderIdMapping>::FromError(
            CryptoErrc::kInvalidArgument)));

    const size_t n = strlen(config::kSeccfgParser);
    std::unique_ptr<char[]> kFlag = std::make_unique<char[]>(n + 1);
    strncpy(kFlag.get(), config::kSeccfgParser, n);
    kFlag[n] = 0;

    char* argv[] = {kFlag.get()};

    Killer killer{250};

    EXPECT_EQ(mSvc.Run(0, argv), 0);
}

} // namespace ut
} // namespace daemon
} // namespace crypto
} // namespace ara
