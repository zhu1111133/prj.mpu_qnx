#include "ServiceEntrypoint.hpp"

#include <thread>

#include "MockIKeyManagerConfig.hpp"
#include "MockSyscaller.hpp"
#include "config/ConfigFactory.hpp"
#include "stubs/ExternVars.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace ara
{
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
    std::thread T;

    Killer(int waitMs, int sig = SIGTERM)
    {
        T = std::thread([waitMs, sig]() {
            std::this_thread::sleep_for(std::chrono::milliseconds(waitMs));
            kill(getpid(), sig);
        });
    }

    ~Killer()
    {
        T.join();
    }
};

} // namespace

class UtDaemonExeServiceEntrypoint : public ::testing::Test
{
protected:
    NiceMock<MockSyscaller> mSys;
    ServiceEntrypoint mSvc{mSys};
};

TEST_F(UtDaemonExeServiceEntrypoint, WithEcucfgKeyConfig)
{
    auto& configMock =
        static_cast<config::test::MockIKeyManagerConfig&>(svc::crypto::config::GetInstance());

    EXPECT_CALL(configMock, parse).WillOnce(Return(core::Result<void>::FromValue()));

    EXPECT_CALL(configMock, GetCryptoProviderConfigMapping)
        .WillOnce(Return(core::Result<config::CryptoProviderConfigMapping>::FromValue(
            config::CryptoProviderConfigMapping{
                {"foo", "bar"},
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
        static_cast<config::test::MockIKeyManagerConfig&>(svc::crypto::config::GetInstance());

    EXPECT_CALL(configMock, parse).WillOnce(Return(core::Result<void>::FromValue()));

    EXPECT_CALL(configMock, GetCryptoProviderConfigMapping)
        .WillOnce(Return(core::Result<config::CryptoProviderConfigMapping>::FromValue(
            config::CryptoProviderConfigMapping{
                {"foo", "bar"},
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

TEST_F(UtDaemonExeServiceEntrypoint, KspFactoryInitFails)
{
    // this makes KeyStorageProviderFactory::Init return false
    KspFactoryInitFails kspFactoryInitFails;

    ASSERT_NE(mSvc.Run(0, nullptr), 0);
}

TEST_F(UtDaemonExeServiceEntrypoint, ConfigParseFails)
{
    auto& configMock =
        static_cast<config::test::MockIKeyManagerConfig&>(svc::crypto::config::GetInstance());

    EXPECT_CALL(configMock, parse)
        .WillOnce(Return(core::Result<void>::FromError(CryptoErrc::kRuntimeFault)));

    ASSERT_NE(mSvc.Run(0, nullptr), 0);
}

TEST_F(UtDaemonExeServiceEntrypoint, CertFactoryInitFails)
{
    auto& configMock =
        static_cast<config::test::MockIKeyManagerConfig&>(svc::crypto::config::GetInstance());

    EXPECT_CALL(configMock, parse).WillOnce(Return(core::Result<void>::FromValue()));
    EXPECT_CALL(configMock, GetCryptoProviderConfigMapping)
        .WillOnce(Return(core::Result<config::CryptoProviderConfigMapping>::FromValue()));

    // this makes CertificateContainerFactory::Init return false
    CertFactoryInitFails certFactoryInitFails;

    ASSERT_NE(mSvc.Run(0, nullptr), 0);
}

TEST_F(UtDaemonExeServiceEntrypoint, IpcListenFails)
{
    auto& configMock =
        static_cast<config::test::MockIKeyManagerConfig&>(svc::crypto::config::GetInstance());

    EXPECT_CALL(configMock, parse).WillOnce(Return(core::Result<void>::FromValue()));
    EXPECT_CALL(configMock, GetCryptoProviderConfigMapping)
        .WillOnce(Return(core::Result<config::CryptoProviderConfigMapping>::FromValue()));

    // this makes ipc::Listen return null
    IpcListenerFactoryWillReturnNull ipcListenFails;

    ASSERT_NE(mSvc.Run(0, nullptr), 0);
}

TEST_F(UtDaemonExeServiceEntrypoint, ExmClientReportFails)
{
    auto& configMock =
        static_cast<config::test::MockIKeyManagerConfig&>(svc::crypto::config::GetInstance());

    EXPECT_CALL(configMock, parse).WillOnce(Return(core::Result<void>::FromValue()));
    EXPECT_CALL(configMock, GetCryptoProviderConfigMapping)
        .WillOnce(Return(core::Result<config::CryptoProviderConfigMapping>::FromValue()));

    // this makes ExecutionClient::ReportExecutionState fail
    ExmClientReportStateFails exmFails;

    Killer killer{250};

    ASSERT_EQ(mSvc.Run(0, nullptr), 0);
}

TEST_F(UtDaemonExeServiceEntrypoint, TerminateWithSigint)
{
    auto& configMock =
        static_cast<config::test::MockIKeyManagerConfig&>(svc::crypto::config::GetInstance());

    EXPECT_CALL(configMock, parse).WillOnce(Return(core::Result<void>::FromValue()));

    EXPECT_CALL(configMock, GetCryptoProviderConfigMapping)
        .WillOnce(Return(core::Result<config::CryptoProviderConfigMapping>::FromValue(
            config::CryptoProviderConfigMapping{
                {"foo", "bar"},
            })));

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
        static_cast<config::test::MockIKeyManagerConfig&>(svc::crypto::config::GetInstance());

    EXPECT_CALL(configMock, parse).WillOnce(Return(core::Result<void>::FromValue()));

    EXPECT_CALL(configMock, GetCryptoProviderConfigMapping)
        .WillOnce(Return(core::Result<config::CryptoProviderConfigMapping>::FromValue()));

    EXPECT_CALL(mSys, Read).WillOnce(Return(-1));

    EXPECT_NE(mSvc.Run(0, nullptr), 0);
}

TEST_F(UtDaemonExeServiceEntrypoint, TerminateSignalReceivedWhenServiceNotRunning)
{
    Killer killer{100};
}

} // namespace ut
} // namespace daemon
} // namespace crypto
} // namespace ara
