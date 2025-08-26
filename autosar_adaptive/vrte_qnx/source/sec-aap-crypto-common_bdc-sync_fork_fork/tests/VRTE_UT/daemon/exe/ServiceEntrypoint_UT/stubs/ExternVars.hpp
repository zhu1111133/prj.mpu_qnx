#ifndef TESTS_UT_DAEMON_EXE_SERVICEENTRYPOINT_STUBS_EXTERNVARS_HPP
#define TESTS_UT_DAEMON_EXE_SERVICEENTRYPOINT_STUBS_EXTERNVARS_HPP

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace ut
{

extern bool ipcListenerFactoryWillReturnNull;

// Declare an object of this type to make ipc::Listen return nullptr
struct IpcListenerFactoryWillReturnNull
{
    IpcListenerFactoryWillReturnNull()
    {
        ipcListenerFactoryWillReturnNull = true;
    }
    ~IpcListenerFactoryWillReturnNull()
    {
        ipcListenerFactoryWillReturnNull = false;
    }
};

extern bool flagParserParseFails;

// Declare an object of this type to make FlagParser::Parse return false
struct FlagParserParseFails
{
    FlagParserParseFails()
    {
        flagParserParseFails = true;
    }
    ~FlagParserParseFails()
    {
        flagParserParseFails = false;
    }
};

extern bool configInitFails;

// Declare an object of this type to make config::Init return false
struct ConfigInitFails
{
    ConfigInitFails()
    {
        configInitFails = true;
    }
    ~ConfigInitFails()
    {
        configInitFails = false;
    }
};

extern bool certconfigInitFails;

// Declare an object of this type to make certstore::Init return false
struct CertConfigInitFails
{
    CertConfigInitFails()
    {
        certconfigInitFails = true;
    }
    ~CertConfigInitFails()
    {
        certconfigInitFails = false;
    }
};

extern bool certFactoryInitFails;

// Declare an object of this type to make CertificateContainerFactory::init return false
struct CertFactoryInitFails
{
    CertFactoryInitFails()
    {
        certFactoryInitFails = true;
    }
    ~CertFactoryInitFails()
    {
        certFactoryInitFails = false;
    }
};

extern bool exmClientReportStateFails;

// Declare an object of this type to make ExecutionClient::ReportExecutionState return error
struct ExmClientReportStateFails
{
    ExmClientReportStateFails()
    {
        exmClientReportStateFails = true;
    }
    ~ExmClientReportStateFails()
    {
        exmClientReportStateFails = false;
    }
};

extern bool cryptoProviderRegistryFactoryInitFails;

// Declare an object of this type to make ExecutionClient::ReportExecutionState return error
struct CryptoProviderRegistryFactoryInitFails
{
    CryptoProviderRegistryFactoryInitFails()
    {
        cryptoProviderRegistryFactoryInitFails = true;
    }
    ~CryptoProviderRegistryFactoryInitFails()
    {
        cryptoProviderRegistryFactoryInitFails = false;
    }
};

} // namespace ut
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
