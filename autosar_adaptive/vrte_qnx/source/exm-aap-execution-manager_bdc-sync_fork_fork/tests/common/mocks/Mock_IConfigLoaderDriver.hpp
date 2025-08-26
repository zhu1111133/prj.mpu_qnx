#ifndef MOCK_ICONFIGLOADERDRIVER_HPP
#define MOCK_ICONFIGLOADERDRIVER_HPP

#include "cfgldr/IConfigLoaderDriver.hpp"
#include "gmock/gmock.h"

namespace exm
{
namespace testing
{

class Mock_IConfigLoaderDriver : public cfgldr::IConfigLoaderDriver
{
public:
    MOCK_METHOD0(LoadConfiguration, void());
    MOCK_METHOD0(UnLoadConfiguration, void());

    MOCK_METHOD2(getModeDeclarationsOfModeGroup, StdReturnType(const AutosarArPath& modeGroupShortname, FGSsArPathList& container));
    MOCK_METHOD1(getModeGroupARPaths, StdReturnType(FGsArPathList& modeGroupARPaths));
    MOCK_METHOD2(getProcessConfig, StdReturnType(const ShortName& processShortname, cfgldr::ProcessConfig& processConfig));
    MOCK_METHOD1(getEmProcessConfig, StdReturnType(cfgldr::EmProcessConfig& emProcessConfig));
    MOCK_METHOD1(getProcessShortnames, StdReturnType(ShortNames& processShortnames));
    MOCK_METHOD3(
            getStartupConfigEnvVars, StdReturnType(const char* processShortname, const char* startupConfigShortname, EnvVars& envVars));
    MOCK_METHOD3(
            getStartupConfigExecutionDependencies,
            StdReturnType(const char* processShortname, const char* startupConfigShortname, Dependencies& deps));
    MOCK_METHOD3(
            getStartupConfigLimits,
            StdReturnType(const ShortName& processShortname, const ShortName& startupConfigShortname, Limits& limits));
    MOCK_METHOD3(
            getStartupConfigModeDependencies,
            StdReturnType(const char* processShortname, const char* startupConfigShortname, FGDependencies& deps));
    MOCK_METHOD3(
            getStartupConfigOptions, StdReturnType(const char* processShortname, const char* startupConfigShortname, Options& options));
    MOCK_METHOD3(
            getStartupConfigScheduling,
            StdReturnType(const ShortName& processShortname, const ShortName& startupConfigShortname, cfgldr::Scheduling& scheduling));
    MOCK_METHOD2(
            getStartupConfigShortnamesOfProcess, StdReturnType(const ShortName& processShortname, ShortNames& startupConfigShortnames));
    MOCK_METHOD3(
            getStartupConfigTimeouts,
            StdReturnType(const ShortName& processShortname, const ShortName& startupConfigShortname, cfgldr::Timeout& timeouts));
    MOCK_METHOD3(
            getStartupConfigExecutionError,
            StdReturnType(const ShortName& processShortname, const ShortName& startupConfigShortname, uint32_t& error));
    MOCK_METHOD3(
            getStartupConfigTerminationBehavior,
            StdReturnType(
                    const ShortName& processShortname,
                    const ShortName& startupConfigShortname,
                    cfgldr::ProcessConfig& processConfigTerminationBhvr));
    MOCK_METHOD2(getNumberOfRestartAttempts, StdReturnType(const ShortName& processShortname, uint32_t& numberOfRestartAttempts));
    MOCK_METHOD0(isOperational, bool());
    MOCK_METHOD2(parseAndSplitArguments, StdReturnType(const char* input, Options& output));
    MOCK_METHOD3(
            getModeDeclarationArPath,
            StdReturnType(
                    const AutosarArPath& modeGroupShortname,
                    const AutosarArPath& modeGroupDeclarationShortname,
                    AutosarArPath& modeDeclarationsArPath));
    MOCK_METHOD2(getProcessArPath, StdReturnType(const ShortName& processShortname, AutosarArPath& processArPath));
};

} // namespace testing
} // namespace exm

#endif