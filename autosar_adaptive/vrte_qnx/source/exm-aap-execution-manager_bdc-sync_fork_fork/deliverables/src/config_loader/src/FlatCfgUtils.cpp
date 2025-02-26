//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file      FlatCfgUtils.cpp
/// @brief     Implementation for the FlatCfg utils class
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Andreea Matis
//====================================================================================
#include "cfgldr/FlatCfgUtils.hpp"
#include "ara/core/string_view.h"
#include "cfgldr/FlatBufferParser.hpp"
#include "utils/Credentials.hpp"
#include "log/ILog.hpp"

namespace exm
{
namespace cfgldr
{

using namespace EXMFlatBuffer;
using namespace ara::core;

FlatCfgUtils::FlatCfgUtils() : IConfigLoaderDriver(), m_pFlatBufferParser(std::make_unique<cfgldr::FlatBufferParser>())
{
    LoadConfiguration();
}
// TODO: candidate for removal
// coverity[autosar_cpp14_a0_1_3_violation] This function is required for test.
FlatCfgUtils::FlatCfgUtils(cfgldr::IFlatBufferParser* flatBufferParser_p)
        : IConfigLoaderDriver(), m_pFlatBufferParser(std::unique_ptr<cfgldr::IFlatBufferParser>(flatBufferParser_p))
{
    LoadConfiguration();
}

FlatCfgUtils::~FlatCfgUtils()
{
    UnLoadConfiguration();
}

void FlatCfgUtils::LoadConfiguration()
{
    if (m_pFlatBufferParser->reloadConfiguration() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "FlatCfgUtils::getGloblEnvVars() - Could not load the configuration");
    }

    // The method is called right after the initialization of the root node
    // So the global environment will be initialized before any process can start.
    if (getGlobalEnvVars(globalEnvironment) != StdReturnType::OK)
    {
        log::Log(
                Severity::ERROR,
                "FlatCfgUtils::getGloblEnvVars() - Could not retrieve the global environment variables from machine config.");
    }
}

void FlatCfgUtils::UnLoadConfiguration()
{
    if (globalEnvironment.size() != 0U)
    {
        globalEnvironment.clear();
    }
}

bool FlatCfgUtils::isOperational()
{
    return (assertion() == StdReturnType::OK);
}

StdReturnType FlatCfgUtils::assertion()
{
    return m_pFlatBufferParser->isOperational();
}

StdReturnType FlatCfgUtils::getGlobalEnvVars(EnvVars& envVars)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const Machine* machineNode = m_pFlatBufferParser->getMachineNode();

    if (!machineNode)
    {
        // No machine node, no problem
        return StdReturnType::OK;
    }

    auto container = machineNode->environmentVariable();

    if (container != nullptr)
    {
        for (unsigned i = 0U; i < container->size(); i++)
        {
            const EnvironmentVariable* envVar = container->Get(i);

            if (envVar == nullptr)
            {
                return StdReturnType::GENERAL_ERROR;
            }

            TRY(TryPushEnvVarAttr(*envVar, envVars));
        }
    }

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getModeGroupARPaths(FGsArPathList& modeGroupARPaths)
{
    return m_pFlatBufferParser->getModeGroupARPaths(modeGroupARPaths);
}

/* RULECHECKER_comment(2, 1, check_max_control_nesting_depth, "Not so difficult to read the codes now. We will reduce nesting depth after
 * refactoring.", true) */
StdReturnType FlatCfgUtils::getModeDeclarationsOfModeGroup(const AutosarArPath& modeGroupArPath, FGSsArPathList& container)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const ModeGroup* modeGroupNode = m_pFlatBufferParser->getModeGroupNode(modeGroupArPath);
    if ((modeGroupNode == nullptr) || (modeGroupNode->modeDeclaration() == nullptr))
    {
        log::Log(Severity::ERROR, "FlatCfgUtils::getModeDeclarationsOfModeGroup() - Failed getting mode group");
        return StdReturnType::GENERAL_ERROR;
    }

    for (unsigned i = 0U; i < modeGroupNode->modeDeclaration()->size(); i++)
    {
        const ModeDeclaration* modeDeclarationNode = modeGroupNode->modeDeclaration()->Get(i);

        if (modeDeclarationNode != nullptr)
        {
            if (modeDeclarationNode->autosarArPath() != nullptr)
            {
                AutosarArPath modeDeclarationsArPath;
                TRY_MSG(modeDeclarationsArPath.TrySetNonEmptyStr(modeDeclarationNode->autosarArPath()->c_str()),
                        "FlatCfgUtils::getModeDeclarationsOfModeGroup() - Failed setting state ar path");
// clang-format off
                #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
                /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
                #    pragma CTC ANNOTATION <UT can not cover true state as try_push_back is an external functionality and cannot be forced to fail. Uncovered route is reviewed that it matches design>
                #    pragma CTC SKIP
                #endif
                TRY_MSG(container.try_push_back(modeDeclarationsArPath),
                        "FlatCfgUtils::getModeDeclarationsOfModeGroup() - Failed appending mode decl to container.");
                #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
                /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
                #    pragma CTC ENDSKIP
                #endif
                // clang-format on
            }
        }
        else
        {
            log::Log(Severity::ERROR, "FlatCfgUtils::getModeDeclarationsOfModeGroup() - Failed getting mode decl node");
            return StdReturnType::GENERAL_ERROR;
        }
    }

    return StdReturnType::OK;
}

/* RULECHECKER_comment(2, 1, check_max_control_nesting_depth, "Not so difficult to read the codes now. We will reduce nesting depth after
 * refactoring.", true) */
StdReturnType FlatCfgUtils::getModeDeclarationArPath(
        const AutosarArPath& modeGroupArPath, const AutosarArPath& modeGroupDeclarationArPath, AutosarArPath& modeDeclarationsArPath)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const ModeGroup* modeGroupNode = m_pFlatBufferParser->getModeGroupNode(modeGroupArPath);
    if ((modeGroupNode == nullptr) || (modeGroupNode->modeDeclaration() == nullptr))
    {
        log::Log(Severity::ERROR, "FlatCfgUtils::getModeDeclarationArPath() - Failed getting mode declaration");
        return StdReturnType::GENERAL_ERROR;
    }

    for (unsigned i = 0U; i < modeGroupNode->modeDeclaration()->size(); i++)
    {
        const ModeDeclaration* modeDeclarationNode = modeGroupNode->modeDeclaration()->Get(i);

        if (modeDeclarationNode != nullptr)
        {
            if ((modeDeclarationNode->autosarArPath() != nullptr) && (modeDeclarationNode->autosarArPath()->c_str() != nullptr))
            {
                AutosarArPath path;

                TRY_MSG(path.TrySetNonEmptyStr(modeDeclarationNode->autosarArPath()->c_str()),
                        "FlatCfgUtils::getModeDeclarationArPath() - Failed setting mode decl string.");

                if (path.Eq(modeGroupDeclarationArPath))
                {
                    TRY_MSG(modeDeclarationsArPath.TrySetNonEmptyStr(modeDeclarationNode->autosarArPath()->c_str()),
                            "FlatCfgUtils::getModeDeclarationArPath() - Failed setting ar path");
                }
            }
            else
            {
                log::Log(Severity::ERROR, "FlatCfgUtils::getModeDeclarationArPath() - Failed setting ArPath. ArPath is null.");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        else
        {
            log::Log(Severity::ERROR, "FlatCfgUtils::getModeDeclarationArPath() - Failed getting mode decl node");
            return StdReturnType::GENERAL_ERROR;
        }
    }
    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getProcessShortnames(ShortNames& processShortnames)
{
    return m_pFlatBufferParser->getProcessShortNames(processShortnames);
}

StdReturnType FlatCfgUtils::getProcessConfig(const ShortName& processShortname, ProcessConfig& processConfig)
{
    TRY_MSG(assertion(), "config loader not initialized");

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("Get process config for: %s", processShortname.AsStr()));

    log::Log(Severity::DEBUG, log_message.AsStr());

    const Process* processNode = m_pFlatBufferParser->getProcessNode(processShortname);

    if (processNode == nullptr)
    {
        log::Log(Severity::ERROR, "FlatCfgUtils::getProcessConfig() - No process node found");
        return StdReturnType::INVALID_STATE;
    }

    TRY_MSG(getProcessConfigExecInfo(*processNode, processConfig),
            "FlatCfgUtils::getProcessConfig - Failed reading in process execution config");

    TRY_MSG(getProcessConfigExecClientInfo(*processNode, processConfig),
            "FlatCfgUtils::getProcessConfig - Failed reading in process execution client config");

    TRY_MSG(getProcessConfigSecurity(*processNode, processConfig),
            "FlatCfgUtils::getProcessConfig - Failed reading in process security config");

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getEmProcessConfig(EmProcessConfig& emProcessConfig)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const Process* emProcessNode = m_pFlatBufferParser->getEmProcessNode();

    if (emProcessNode == nullptr)
    {
        log::Log(Severity::WARN, "FlatCfgUtils::getEmProcessConfig() - Execution Management process node not found");
        return StdReturnType::NOT_APPLICABLE;
    }

    emProcessConfig.gracefulTermination = emProcessNode->gracefulTermination();
    if (emProcessNode->maxPollingTime() > 0U)
    {
        emProcessConfig.maxPollingTime = emProcessNode->maxPollingTime();
    }

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("maxPollingTime : %d(ms)", emProcessConfig.maxPollingTime));
    log::Log(Severity::INFO, log_message.AsStr());

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getProcessArPath(const ShortName& processShortname, AutosarArPath& processArPath)
{
    TRY_MSG(assertion(), "config loader not initialized");

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("Get process ar path for: %s", processShortname.AsStr()));

    log::Log(Severity::DEBUG, log_message.AsStr());

    const Process* processNode = m_pFlatBufferParser->getProcessNode(processShortname);

    if (processNode == nullptr)
    {
        log::Log(Severity::ERROR, "FlatCfgUtils::getProcessConfig() - No process node found");
        return StdReturnType::INVALID_STATE;
    }

    auto attribute = processNode->autosarArPath();
    if (attribute != nullptr)
    {
        TRY_MSG(processArPath.TrySetNonEmptyStr(attribute->c_str()), "failed to read AR path; please check the size or the value");
        return StdReturnType::OK;
    }
    return StdReturnType::GENERAL_ERROR;
}

StdReturnType FlatCfgUtils::getProcessConfigExecInfo(const Process& processNode, ProcessConfig& processConfig)
{
    auto attribute = processNode.vrte_path();

    if (attribute != nullptr)
    {
        ara::core::StringView processPath{attribute->c_str()};
        uint32_t maxLen = static_cast<uint32_t>(processConfig.exeArPath.MaxLen());

        if (processPath.length() > maxLen)
        {
            log::Log(Severity::ERROR, "The executable path is longer than is allowed.");
            return StdReturnType::GENERAL_ERROR;
        }

        TRY_MSG(processConfig.exeArPath.TrySetNonEmptyStr(attribute->c_str()),
                "failed to read executable path; please check the size or the value");
    }
    else
    {
        log::Log(Severity::WARN, "path attribute not available");
        return StdReturnType::GENERAL_ERROR;
    }

    attribute = processNode.executable_name();
    if (attribute != nullptr)
    {
        TRY(processConfig.exeName.TrySetNonEmptyStr(attribute->c_str()));
    }
    else
    {
        return StdReturnType::GENERAL_ERROR;
    }

    attribute = processNode.executable_version();
    if (attribute != nullptr)
    {
        TRY(processConfig.exeVersion.TrySetStr(attribute->c_str()));
    }

    attribute = processNode.vrte_coremask();
    if (attribute != nullptr)
    {
        uint32_t coremask = static_cast<uint32_t>(std::stoi(attribute->c_str()));
        if (0U >= coremask)
        {
            return StdReturnType::INVALID_STATE;
        }

        processConfig.coreMask = coremask;
    }

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getProcessConfigExecClientInfo(const Process& processNode, ProcessConfig& processConfig)
{
    TRY_MSG(assertion(), "config loader not initialized");

    auto reportingBehavior = processNode.executable_reportingBehavior();

    if (reportingBehavior == ExecutionStateReportingBehaviorEnum::ReportsExecutionState)
    {
        processConfig.reportsProcessState = true;
    }
    else if (reportingBehavior == ExecutionStateReportingBehaviorEnum::DoesNotReportExecutionState)
    {
        processConfig.reportsProcessState = false;
    }
    else
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("unexpected reporting behavior: '%d'", reportingBehavior));

        log::Log(Severity::WARN, log_message.AsStr());
        return StdReturnType::GENERAL_ERROR;
    }

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("reporting behavior: '%d'", reportingBehavior));

    log::Log(Severity::DEBUG, log_message.AsStr());

    auto attribute = processNode.functionClusterAffiliation();
    if (attribute != nullptr)
    {
        TRY(processConfig.processFCAffiliation.TrySetNonEmptyStr(attribute->c_str()));
    }

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getProcessConfigSecurity(const Process& processNode, ProcessConfig& processConfig)
{
    processConfig.isSetUid = processNode.vrte_isSetUid();
    processConfig.isSetGid = processNode.vrte_isSetGid();
    processConfig.uid = utils::Credentials::ConvertUID(processNode.vrte_uid());
    processConfig.gid = utils::Credentials::ConvertGID(processNode.vrte_gid());

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
            "FlatCfgUtils::getProcessConfigSecurity uid = %lu gid = %lu uid is set %s gid is set %s ",
            processConfig.uid,
            processConfig.gid,
            processConfig.isSetUid ? "true" : "false",
            processConfig.isSetGid ? "true" : "false"));

    log::Log(Severity::DEBUG, log_message.AsStr());

    // Security Type
    auto attribute = processNode.vrte_securityPolicyDetails();
    if (attribute != nullptr)
    {
        TRY(processConfig.secPolTypeName.TrySetNonEmptyStr(attribute->c_str()));
    }

    // Security Groups
    TRY_MSG(getProcessConfigSecurityGroups(processNode, processConfig),
            "FlatCfgUtils::getProcessConfigSecurity - Failed reading in process security groups");

    return StdReturnType::OK;
}

/* RULECHECKER_comment(2, 1, check_max_control_nesting_depth, "Not so difficult to read the codes now. We will reduce nesting depth after
 * refactoring.", true) */
StdReturnType FlatCfgUtils::getProcessConfigSecurityGroups(const Process& processNode, ProcessConfig& processConfig)
{
    TRY_MSG(assertion(), "config loader not initialized");

    auto container = processNode.vrte_sgids();

    if (container != nullptr)
    {
        for (unsigned i = 0U; i < container->size(); i++)
        {
            const ProcessSgid* sgidsNode = container->Get(i);

            if (sgidsNode != nullptr)
            {
                gid_t attribute = utils::Credentials::ConvertGID(sgidsNode->vrte_sgid());

                TRY(processConfig.sgids.try_push_back(attribute));
            }
        }
    }

    return StdReturnType::OK;
}

StdReturnType
FlatCfgUtils::getStartupConfigEnvVars(const char* const processShortname, const char* const startupConfigShortname, EnvVars& envVars)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const ProcessStartupConfig* processStartupConfigNode = nullptr;
    TRY_MSG(getStartupConfigNodeFromStrings(processShortname, startupConfigShortname, processStartupConfigNode),
            "FlatCfgUtils - Couldn't receive startup config node");

    const auto container = processStartupConfigNode->environmentVariable();

    if (container != nullptr)
    {
        for (unsigned i = 0U; i < container->size(); i++)
        {
            const EnvironmentVariable* envVar = container->Get(i);

            if (envVar == nullptr)
            {
                return StdReturnType::GENERAL_ERROR;
            }

            TRY(TryPushEnvVarAttr(*envVar, envVars));
        }
    }

    TRY(buildStartupConfigEnvVars(envVars));

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getStartupConfigNodeFromStrings(
        const char* const processShortname, const char* const startupConfigShortname, const ProcessStartupConfig*& startupConfig)
{
    ShortName processShortnameInternal;
    TRY(processShortnameInternal.TrySetNonEmptyStr(processShortname));
    ShortName startupConfigShortnameInternal;
    TRY(startupConfigShortnameInternal.TrySetNonEmptyStr(startupConfigShortname));

    TRY(getStartupConfigNodeFromShortnames(processShortnameInternal, startupConfigShortnameInternal, startupConfig));

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getStartupConfigNodeFromShortnames(
        const ShortName& processShortName, const ShortName& startupConfigShortname, const ProcessStartupConfig*& startupConfig)
{
    // we assume rootNode was checked by the caller!
    if (processShortName.IsEmpty() || startupConfigShortname.IsEmpty())
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    const Process* processNode = m_pFlatBufferParser->getProcessNode(processShortName);

    if (processNode == nullptr)
    {
        log::Log(Severity::ERROR, "FlatCfgUtils::getStartupConfigNodeFromShortnames() - No process node found");
        return StdReturnType::INVALID_STATE;
    }

    auto container = processNode->startupConfig();

    if (container != nullptr)
    {
        for (unsigned i = 0U; i < container->size(); i++)
        {
            const ProcessStartupConfig* startupConfigNode = container->Get(i);

            if (startupConfigNode != nullptr)
            {
                auto attribute = startupConfigNode->shortName();
                if (attribute == nullptr)
                {
                    exm::log::MessageString log_message;
                    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                            "FlatCfgUtils::getStartupConfigNodeFromShortnames() - Failed getting ProcessStartupConfig(%d).shortName. ", i));

                    log::Log(Severity::ERROR, log_message.AsStr());
                    return StdReturnType::GENERAL_ERROR;
                }

                IConfigLoaderDriver::ShortName name;
                if (name.TrySetNonEmptyStr(attribute->c_str()) != StdReturnType::OK)
                {
                    // Could not convert short name, skip process.
                    continue;
                }

                if (name.Compare(startupConfigShortname) == 0)
                {
                    startupConfig = startupConfigNode;
                    return StdReturnType::OK;
                }
            }
            else
            {
                return StdReturnType::GENERAL_ERROR;
            }
        }
    }
    else
    {
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::GENERAL_ERROR;
}

StdReturnType FlatCfgUtils::TryPushEnvVarAttr(const EnvironmentVariable& envVarNode, EnvVars& envVars)
{
    if (envVarNode.key() != nullptr)
    {
        EnvVar var;
        TRY(var.TrySetNonEmptyStr(envVarNode.key()->c_str()));
        TRY(var.TryAppendChar('='));

        if (envVarNode.value() != nullptr)
        {
            TRY(var.TryAppendStr(envVarNode.value()->c_str()));
        }

        bool uniqueVar{true};
        // As the machine variables are found both in SOTA and PLATFORM manifests
        // this is necessary as to ensure there are no duplicates.
        for (const EnvVar& Evar : envVars)
        {
            if (Evar.Eq(var))
            {
                uniqueVar = false;
                break;
            }
        }

        if (uniqueVar)
        {
            TRY(envVars.try_push_back(var));
        }
    }
    else
    {
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::buildStartupConfigEnvVars(EnvVars& envVars)
{
    size_t index = 0U;
    EnvVar globalKey;
    EnvVar localKey;

    for (EnvVar env : globalEnvironment)
    {
        TRY_MSG(env.TryGetCharIndex('=', index), "FlatCfgUtils::buildStartupConfigEnv Encountered an invalid environment variable.");

// clang-format off
        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ANNOTATION <UT cannot cover true state as utils::String::TryGetSubString is an external functionality and cannot be forced to fail. Uncovered route is reviewed to match the method design.>
        #    pragma CTC SKIP
        #endif

        TRY_MSG(env.TryGetSubString(0U, index, globalKey), "FlatCfgUtils::buildStartupConfigEnv Couldn't get key of environment variable.");

        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ENDSKIP
        #endif
        // clang-format on

        bool varFound{false};

        for (EnvVar var : envVars)
        {
            TRY_MSG(var.TryGetCharIndex('=', index), "FlatCfgUtils::buildStartupConfigEnv Encountered an invalid environment variable.");

// clang-format off
            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ANNOTATION <UT cannot cover true state as utils::String::TryGetSubString is an external functionality and cannot be forced to fail. Uncovered route is reviewed to match the method design.>
            #    pragma CTC SKIP
            #endif

            TRY_MSG(var.TryGetSubString(0U, index, localKey),
                    "FlatCfgUtils::buildStartupConfigEnv Couldn't get key of environment variable.");

            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ENDSKIP
            #endif
            // clang-format on

            if (localKey.Eq(globalKey))
            {
                varFound = true;
                break;
            }
        }

        if (!varFound)
        {
            TRY(envVars.try_push_back(env));
        }
    }

    return StdReturnType::OK;
}

/* RULECHECKER_comment(2, 1, check_max_control_nesting_depth, "Not so difficult to read the codes now. We will reduce nesting depth after
 * refactoring.", true) */
StdReturnType FlatCfgUtils::getStartupConfigExecutionDependencies(
        const char* const processShortname, const char* const startupConfigShortname, Dependencies& deps)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const ProcessStartupConfig* startupConfigNode = nullptr;
    TRY_MSG(getStartupConfigNodeFromStrings(processShortname, startupConfigShortname, startupConfigNode),
            "FLatCfgUtils - Couldn't receive startup config node");

    auto container = startupConfigNode->executionDependency();

    if (container != nullptr)
    {
        for (unsigned i = 0U; i < container->size(); i++)
        {
            const ProcessExecutionDependency* dep = container->Get(i);

            if (dep != nullptr)
            {
                TRY(TryPushExecDepAttr(*dep, deps));
            }
        }
    }
    else
    {
        // If the container is NULL, then we have no dependencies
        // Therefore no problem.
        return StdReturnType::OK;
    }

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::TryPushExecDepAttr(const ProcessExecutionDependency& depNode, Dependencies& execDeps)
{
    if ((depNode.stateName() == nullptr) || (depNode.targetProcess() == nullptr) || (depNode.stateName()->c_str() == nullptr))
    {
        return StdReturnType::GENERAL_ERROR;
    }

    ShortName processName;

    const Process* processNode = depNode.targetProcess();

    // coverity[cert_exp34_c_violation:FALSE] nullptr is already checked.
    // coverity[NULL_RETURNS:FALSE] nullptr is already checked.
    auto shortNameAttribute = processNode->shortName();

    if (shortNameAttribute == nullptr)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    TRY(processName.TrySetNonEmptyStr(shortNameAttribute->c_str()));

    utils::String<10> runDepString;
    utils::String<10> termDepString;
    (void)runDepString.TrySetNonEmptyStr("Running");
    (void)termDepString.TrySetNonEmptyStr("Terminated");

    // coverity[autosar_cpp14_a0_1_1_violation] It is possible to comply by removing the assignment of the same value within the if statement, but it is not desirable from the perspective of maintainability and readability.
    ldr::Dependency::Type depType{ldr::Dependency::Type::RUNNING};

    if (runDepString.Eq(depNode.stateName()->c_str()))
    {
        depType = ldr::Dependency::Type::RUNNING;
    }
    else if (termDepString.Eq(depNode.stateName()->c_str()))
    {
        depType = ldr::Dependency::Type::TERMINATED;
    }
    else
    {
        return StdReturnType::GENERAL_ERROR;
    }

    Dependency dependency = {processName, depType};

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as try_push_back is an external functionality and cannot be forced to fail. Uncovered route is reviewed that it matches design>
    #    pragma CTC SKIP
    #endif
    TRY(execDeps.try_push_back(dependency));
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on 

    return StdReturnType::OK;
}

StdReturnType
FlatCfgUtils::getStartupConfigLimits(const ShortName& processShortname, const ShortName& startupConfigShortname, Limits& limits)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const ProcessStartupConfig* startupConfig = nullptr;
    TRY_MSG(getStartupConfigNodeFromShortnames(processShortname, startupConfigShortname, startupConfig),
            "FLatCfgUtils - Couldn't receive startup config node");

    auto containerCHU = startupConfig->heapUsage();

    if (containerCHU != nullptr)
    {
        const ProcessStartupConfigHeapUsage* heapUsage = containerCHU->Get(0U);

        if (heapUsage != nullptr)
        {
            Integer heapSize = static_cast<Integer>(heapUsage->memoryConsumption());
            if (heapSize < 0)
            {
                exm::log::MessageString log_message;
                static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                        "Invalid heap memory limit configured for process %s", processShortname.AsStr()));

                log::Log(Severity::WARN, log_message.AsStr());
            }
            else
            {
                limits.heap = heapSize;
            }
        }
        else
        {
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                    "FlatCfgUtils::getStartupConfigLimits heap usage nullptr returned %s", processShortname.AsStr()));

            log::Log(Severity::WARN, log_message.AsStr());
        }
    }

    auto containerSMU = startupConfig->systemMemoryUsage();

    if (containerSMU != nullptr)
    {
        const ProcessStartupConfigSysMemUsage* sysMemUsage = containerSMU->Get(0U);

        if (sysMemUsage != nullptr)
        {
            Integer memSize = static_cast<Integer>(sysMemUsage->memoryConsumption());
            if (memSize < 0)
            {
                exm::log::MessageString log_message;
                static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                        "Invalid system memory limit configured for process %s", processShortname.AsStr()));

                log::Log(Severity::WARN, log_message.AsStr());
            }
            else
            {
                limits.memory = memSize;
            }
        }
        else
        {
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                    "FlatCfgUtils::getStartupConfigLimits sysMemUsage nullptr returned %s", processShortname.AsStr()));

            log::Log(Severity::WARN, log_message.AsStr());
        }
    }

    const ResourceGroup* resourceGroup = startupConfig->resourceGroup();

    if (resourceGroup != nullptr)
    {
        Integer stackSize = static_cast<Integer>(resourceGroup->memUsage());
        Integer cpuSize = static_cast<Integer>(resourceGroup->cpuUsage());
        if (stackSize < 0)
        {
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                    "Invalid stack memory limit configured for process %s", processShortname.AsStr()));

            log::Log(Severity::WARN, log_message.AsStr());
        }
        else
        {
            limits.stack = stackSize;
        }

        if (cpuSize < 0)
        {
            exm::log::MessageString log_message;
            static_cast<void>(
                    log_message.TryPrintIntoAsFarAsPossible("Invalid cpu limit configured for process %s", processShortname.AsStr()));

            log::Log(Severity::WARN, log_message.AsStr());
        }
        else
        {
            limits.cpu = cpuSize;
        }
    }
    else
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "FlatCfgUtils::getStartupConfigLimits resource group nullptr returned %s", processShortname.AsStr()));

        log::Log(Severity::WARN, log_message.AsStr());
    }

    return StdReturnType::OK;
}

/* RULECHECKER_comment(2, 1, check_max_control_nesting_depth, "Not so difficult to read the codes now. We will reduce nesting depth after
 * refactoring.", true) */
StdReturnType FlatCfgUtils::getStartupConfigModeDependencies(
        const char* const processShortname, const char* const startupConfigShortname, FGDependencies& deps)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const ProcessStartupConfig* startupConfigNode = nullptr;
    TRY_MSG(getStartupConfigNodeFromStrings(processShortname, startupConfigShortname, startupConfigNode),
            "FlatCfgUtils - Couldn't receive startup config node");

    auto container = startupConfigNode->functionGroupStateDependency();

    if (container != nullptr)
    {
        for (unsigned i = 0U; i < container->size(); i++)
        {
            const ProcessFunctionGroupStateDependency* fgsDependency = container->Get(i);

            if (fgsDependency != nullptr)
            {
                const ModeGroup* modeGroup = fgsDependency->stateMachine();
                const ModeDeclaration* modeDeclaration = fgsDependency->stateDeclaration();
                TRY(TryPushFgDepNode(modeGroup, modeDeclaration, deps));
            }
        }
    }

    return StdReturnType::OK;
}

/* RULECHECKER_comment(2, 1, check_max_control_nesting_depth, "Not so difficult to read the codes now. We will reduce nesting depth after
 * refactoring.", true) */
StdReturnType FlatCfgUtils::TryPushFgDepNode(const ModeGroup* modeGroup, const ModeDeclaration* modeDeclaration, FGDependencies& fgDeps)
{
    if ((modeGroup != nullptr) && (modeDeclaration != nullptr))
    {
        auto attrModeGroupNode = modeGroup->ruleContextKey();

        if (attrModeGroupNode != nullptr)
        {
            AutosarArPath fgArPath;
            AutosarArPath fgStateArPath;
            TRY(fgArPath.TrySetNonEmptyStr(attrModeGroupNode->c_str()));
            if (modeDeclaration->autosarArPath() != nullptr)
            {
                TRY(fgStateArPath.TrySetNonEmptyStr(modeDeclaration->autosarArPath()->c_str()));
            }
            else
            {
                log::Log(Severity::ERROR, "FlatCfgUtils::TryPushFgDepNode() - Failed getting mode decl string.");
                return StdReturnType::GENERAL_ERROR;
            }
            // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
            FGDependency dependency = {fgArPath, fgStateArPath};
            TRY(fgDeps.try_push_back(dependency));
        }
        else
        {
            log::Log(Severity::WARN, "FlatCfgUtils::TryPushFgDepNode() - Failed getting mode group attribute");
        }
    }
    else
    {
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

/* RULECHECKER_comment(3, 1, check_max_control_nesting_depth, "Not so difficult to read the codes now. We will reduce nesting depth after
 * refactoring.", true) */
StdReturnType
FlatCfgUtils::getStartupConfigOptions(const char* const processShortname, const char* const startupConfigShortname, Options& options)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const ProcessStartupConfig* startupConfigNode = nullptr;
    TRY_MSG(getStartupConfigNodeFromStrings(processShortname, startupConfigShortname, startupConfigNode),
            "FlatCfgUtils - Couldn't receive startup config node");

    auto container = startupConfigNode->processArgument();

    if (container != nullptr)
    {
        for (unsigned i = 0U; i < container->size(); i++)
        {
            const ProcessArgument* option = container->Get(i);

            if (option != nullptr)
            {
                auto attribute = option->argument();
                if (attribute != nullptr)
                {
                    Option buffer;
                    // improve return value handling.
                    static_cast<void>(buffer.TrySetNonEmptyStr(attribute->c_str()));
                    TRY(options.try_push_back(buffer));
                }
            }
        }
    }

    return StdReturnType::OK;
}

StdReturnType
FlatCfgUtils::getStartupConfigScheduling(const ShortName& processShortname, const ShortName& startupConfigShortname, Scheduling& scheduling)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const ProcessStartupConfig* startupConfig = nullptr;
    TRY(getStartupConfigNodeFromShortnames(processShortname, startupConfigShortname, startupConfig));

    auto attribute = startupConfig->schedulingPriority();

    if (attribute != nullptr)
    {
        const Integer prio = std::stoi(attribute->c_str());
        scheduling.isSetPrio = true;
        scheduling.prio = prio;
    }
    else
    {
        // default value
        log::Log(Severity::WARN, "Scheduling priority could not be retrieved, default value will be used");
    }

    ShortName policyString;
    attribute = startupConfig->schedulingPolicy();

    if (!attribute)
    {
        log::Log(Severity::WARN, "Scheduling policy could not be retrieved, default value will be used");
        return StdReturnType::OK;
    }

    // improve return value handling.
    static_cast<void>(policyString.TrySetStr(attribute->c_str()));

    if (!policyString.IsEmpty())
    {
        scheduling.isSetPolicy = true;
        if (policyString.Eq("SCHED_FIFO"))
        {
            scheduling.policy = SCHED_FIFO;
        }
        else if (policyString.Eq("SCHED_RR"))
        {
            scheduling.policy = SCHED_RR;
        }
        else if (policyString.Eq("SCHED_OTHER"))
        {
            scheduling.policy = SCHED_OTHER;
        }
        else
        {
            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("scheduling policy '%s' not supported", policyString.AsStr()));

            log::Log(Severity::WARN, log_message.AsStr());
            // set invalid value
            scheduling.policy = -1;
        }
    }

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getStartupConfigTerminationBehavior(
        const ShortName& processShortname, const ShortName& startupConfigShortname, ProcessConfig& processConfig)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const ProcessStartupConfig* startupConfigNode = nullptr;
    TRY(getStartupConfigNodeFromShortnames(processShortname, startupConfigShortname, startupConfigNode));

    TerminationBehaviorEnum terminationBehavior = startupConfigNode->terminationBehavior();
    if (terminationBehavior == TerminationBehaviorEnum::ProcessIsNotSelfTerminating)
    {
        processConfig.isOneShot = false;
    }
    else if (terminationBehavior == TerminationBehaviorEnum::ProcessIsSelfTerminating)
    {
        processConfig.isOneShot = true;
    }
    else
    {
        exm::log::MessageString log_message;
        static_cast<void>(
                log_message.TryPrintIntoAsFarAsPossible("terminationBehavior '%d' not supported.", static_cast<int>(terminationBehavior)));

        log::Log(Severity::WARN, log_message.AsStr());
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

/* RULECHECKER_comment(2, 1, check_max_control_nesting_depth, "Not so difficult to read the codes now. We will reduce nesting depth after
 * refactoring.", true) */
StdReturnType FlatCfgUtils::getStartupConfigShortnamesOfProcess(const ShortName& processShortname, ShortNames& startupConfigShortnames)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const Process* processNode = m_pFlatBufferParser->getProcessNode(processShortname);

    if (processNode != nullptr)
    {
        auto container = processNode->startupConfig();

        if (container != nullptr)
        {
            for (unsigned i = 0U; i < container->size(); i++)
            {
                const ProcessStartupConfig* startupConfigNode = container->Get(i);

                if (startupConfigNode != nullptr)
                {
                    TRY_MSG(TryPushShortNameAttr(*startupConfigNode, startupConfigShortnames),
                            "FlatCfgUtils::getStartupConfigShortnamesOfProcess() - Failed to add StartupConfig short name");
                }
                else
                {
                    return StdReturnType::GENERAL_ERROR;
                }
            }
        }
    }
    else
    {
        log::Log(Severity::ERROR, "FlatCfgUtils::getStartupConfigShortnamesOfProcess() - Failed to get the process node.");
        return StdReturnType::GENERAL_ERROR;
    }
    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::TryPushShortNameAttr(const ProcessStartupConfig& startupConfigNode, ShortNames& shortnames)
{

    auto stringAttribute = startupConfigNode.shortName();
    TRY_MSG(assertion(), "config loader not initialized");

    if (stringAttribute != nullptr)
    {
        ShortName name;
        TRY_MSG(name.TrySetNonEmptyStr(stringAttribute->c_str()), "failed to initialize function group name");
        TRY(shortnames.try_push_back(name));
    }
    else
    {
        log::Log(Severity::WARN, "node attribute is null");
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType
FlatCfgUtils::getStartupConfigTimeouts(const ShortName& processShortname, const ShortName& startupConfigShortname, Timeout& timeouts)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const ProcessStartupConfig* startupConfig = nullptr;
    TRY_MSG(getStartupConfigNodeFromShortnames(processShortname, startupConfigShortname, startupConfig),
            "FlatCfgUtils - Couldn't receive startup config node");

    bool isSetEnterTimeout = startupConfig->vrte_isSetEnterTimeout();
    bool isSetExitTimeout = startupConfig->vrte_isSetExitTimeout();
    if (isSetEnterTimeout)
    {
        timeouts.enterTimeoutMs = startupConfig->enterTimeoutValue();
    }
    else
    {
        timeouts.enterTimeoutMs = ldr::DEFAULT_PROCESS_ENTER_TIMEOUT_MS;
    }
    if (isSetExitTimeout)
    {
        timeouts.exitTimeoutMs = startupConfig->exitTimeoutValue();
    }
    else
    {
        timeouts.exitTimeoutMs = ldr::DEFAULT_PROCESS_EXIT_TIMEOUT_MS;
    }

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
            "timeout (%lu, %lu) EnterTimeout is set %s , ExitTimeout is set %s",
            timeouts.enterTimeoutMs,
            timeouts.exitTimeoutMs,
            isSetEnterTimeout ? "true" : "false",
            isSetExitTimeout ? "true" : "false"));

    log::Log(Severity::DEBUG, log_message.AsStr());

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getNumberOfRestartAttempts(const ShortName& processShortname, uint32_t& numberOfRestartAttempts)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const Process* processNode = m_pFlatBufferParser->getProcessNode(processShortname);

    if (processNode != nullptr)
    {
        numberOfRestartAttempts = processNode->numberOfRestartAttempts();
    }
    else
    {
        log::Log(Severity::ERROR, "FlatCfgUtils::getNumberOfRestartAttempts - Failed to get the process node.");
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getStartupConfigExecutionError(
        const ShortName& processShortname, const ShortName& startupConfigShortname, uint32_t& executionError)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const ProcessStartupConfig* startupConfigNode = nullptr;
    TRY_MSG(getStartupConfigNodeFromShortnames(processShortname, startupConfigShortname, startupConfigNode),
            "FlatCfgUtils - Couldn't receive startup config node");

    auto attribute = startupConfigNode->executionError();

    if (attribute != nullptr)
    {
        executionError = static_cast<uint32_t>(std::stoi(attribute->c_str()));
    }
    else
    {
        executionError = 1U;
        log::Log(Severity::DEBUG, "executionError not set"); // set default value
    }

    return StdReturnType::OK;
}

/* RULECHECKER_comment(6, 1, check_max_instructions, "Not so difficult to read the codes now. We will reduce number of instructions
 * after refactoring.", true) */
/* RULECHECKER_comment(4, 1, check_max_cyclomatic_complexity, "Not so difficult to read the codes now. We will reduce cyclomatic complexity
 * after refactoring.", true) */
/* RULECHECKER_comment(2, 1, check_max_control_nesting_depth, "Not so difficult to read the codes now. We will reduce nesting depth after
 * refactoring.", true) */
StdReturnType FlatCfgUtils::parseAndSplitArguments(const char input[], Options& output)
{
    int size = 0;

    if (input == nullptr)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    enum class parse_state
    {
        NO_ARG,
        QUOTED,
        UNQUOTED
    };

    parse_state ps = parse_state::NO_ARG;
    Option buffer;

    bool escaped = false;
    while (input[size] != '\0')
    {
        if ((input[size] == '\\') && !escaped)
        {
            escaped = true;
        }
        else
        {
            switch (ps)
            {
                case parse_state::NO_ARG:
                    if ((input[size] == '"') && !escaped)
                    {
                        ps = parse_state::QUOTED;
                    }
                    else if (input[size] != ' ')
                    {
                        // clang-format off
                        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
                        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
                        #    pragma CTC ANNOTATION <UT cannot cover true state as utils::String::TryAppendChar is an external functionality and cannot be forced to fail. Uncovered route is reviewed to match the method design.>
                        #    pragma CTC SKIP
                        #endif

                        TRY(buffer.TryAppendChar(input[size]));

                        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
                        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
                        #    pragma CTC ENDSKIP
                        #endif
                        // clang-format on

                        ps = parse_state::UNQUOTED;
                    }
                    break;
                case parse_state::QUOTED:
                    if ((input[size] == '"') && !escaped)
                    {
                        ps = parse_state::NO_ARG;
                        TRY(output.try_push_back(buffer));
                        buffer.Clear();
                    }
                    else
                    {
                        TRY(buffer.TryAppendChar(input[size]));
                    }
                    break;

                case parse_state::UNQUOTED:
                    if (input[size] == ' ')
                    {
                        ps = parse_state::NO_ARG;
                        TRY(output.try_push_back(buffer));
                        buffer.Clear();
                    }

// clang-format off
                    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
                    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
                    #    pragma CTC ANNOTATION <UT cannot cover true state as it is logically unreachable. Uncovered route is reviewed to match the method design..>
                    #    pragma CTC SKIP
                    #endif

                    else if ((input[size] == ' ') && !escaped)
                    {
                        ps = parse_state::QUOTED;
                        TRY(output.try_push_back(buffer));
                        buffer.Clear();
                    }
                    
                    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
                    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
                    #    pragma CTC ENDSKIP
                    #endif
                    // clang-format on

                    else
                    {
                        TRY(buffer.TryAppendChar(input[size]));
                    }
                    break;

// clang-format off
                    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
                    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
                    #    pragma CTC ANNOTATION <UT cannot cover default state as it is logically unreachable. Uncovered route is reviewed to match the method design..>
                    #    pragma CTC SKIP
                    #endif

                    default:
                        break;

                    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
                    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
                    #    pragma CTC ENDSKIP
                    #endif
                    // clang-format on
            }

            escaped = false;
        }
        size++;
    }

    if (!buffer.IsEmpty())
    {
        TRY(output.try_push_back(buffer));
    }

    return StdReturnType::OK;
}

void FlatCfgUtils::preCleanup()
{
    m_pFlatBufferParser.reset(nullptr);
}

} // namespace cfgldr
} // namespace exm
