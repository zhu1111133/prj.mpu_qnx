
// **********   I M P O R T A N T   ! ! ! ! ! **********
//
// THIS IS A ***HAND-CRAFTED*** VARIANT OF THE GENERATED FILE AND THIS MUST CORRESPOND AND MATCH WITH THE DEFINITIONS IN THE
// Mock_ExmFlatCfg.hpp FILE !!!
//
// THIS IS ***NOT*** THE SAME AS THE CHECKED IN COPY OF THE GENERATED FILE THAT APPEARS ELSEWHERE IN THE REPOSITORY !!!
//

#ifndef FLATBUFFERS_GENERATED_EXMFLATCFG_EXMFLATBUFFER_H_
#define FLATBUFFERS_GENERATED_EXMFLATCFG_EXMFLATBUFFER_H_

#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "flatbuffers/flatbuffers.h"
#include "flatbuffers/vrte.h"

extern bool s_mockFlagValidExmEcuCfg;
extern void* s_mockValidExmEcuCfg_p;

namespace flatbuffers
{
namespace vrte
{

#define FLATBUFFERS_VRTE_EXM 1

struct EXM : public FcBase<EXM>
{
private:
    static constexpr int32_t _versionMajor() noexcept
    {
        return static_cast<int32_t>(4L);
    }
    static constexpr int32_t _versionMinor() noexcept
    {
        return static_cast<int32_t>(0L);
    }
    static constexpr const char* _name() noexcept
    {
        return "EXM";
    }
    friend FcBase<EXM>;
};

} // namespace vrte
} // namespace flatbuffers

namespace EXMFlatBuffer
{

template <typename T>
class FlatBufferVector : public ara::core::Vector<T>
{
public:
    virtual ~FlatBufferVector() = default;

    T& Get(std::size_t pos)
    {
        return this->at(pos);
    }

    const T& Get(std::size_t pos) const
    {
        return this->at(pos);
    }
};

enum TrustedPlatformExecutableLaunchBehaviorEnum
{
    TrustedPlatformExecutableLaunchBehaviorEnum_StrictMode = 0,
    TrustedPlatformExecutableLaunchBehaviorEnum_MonitorMode = 1,
    TrustedPlatformExecutableLaunchBehaviorEnum_NoTrustedPlatformSupport = 2,
    TrustedPlatformExecutableLaunchBehaviorEnum_MIN = TrustedPlatformExecutableLaunchBehaviorEnum_StrictMode,
    TrustedPlatformExecutableLaunchBehaviorEnum_MAX = TrustedPlatformExecutableLaunchBehaviorEnum_NoTrustedPlatformSupport
};

inline const TrustedPlatformExecutableLaunchBehaviorEnum (&EnumValuesTrustedPlatformExecutableLaunchBehaviorEnum())[3]
{
    static const TrustedPlatformExecutableLaunchBehaviorEnum values[] = {
            TrustedPlatformExecutableLaunchBehaviorEnum_StrictMode,
            TrustedPlatformExecutableLaunchBehaviorEnum_MonitorMode,
            TrustedPlatformExecutableLaunchBehaviorEnum_NoTrustedPlatformSupport};
    return values;
}

inline const char* const* EnumNamesTrustedPlatformExecutableLaunchBehaviorEnum()
{
    static const char* const names[4] = {"StrictMode", "MonitorMode", "NoTrustedPlatformSupport", nullptr};
    return names;
}

inline const char* EnumNameTrustedPlatformExecutableLaunchBehaviorEnum(TrustedPlatformExecutableLaunchBehaviorEnum e)
{
    if (flatbuffers::IsOutRange(
                e,
                TrustedPlatformExecutableLaunchBehaviorEnum_StrictMode,
                TrustedPlatformExecutableLaunchBehaviorEnum_NoTrustedPlatformSupport))
        return "";
    const size_t index = static_cast<size_t>(e);
    return EnumNamesTrustedPlatformExecutableLaunchBehaviorEnum()[index];
}

enum LoggingBehaviorEnum
{
    LoggingBehaviorEnum_UsesLogging = 0,
    LoggingBehaviorEnum_DoesNotUseLogging = 1,
    LoggingBehaviorEnum_MIN = LoggingBehaviorEnum_UsesLogging,
    LoggingBehaviorEnum_MAX = LoggingBehaviorEnum_DoesNotUseLogging
};

inline const LoggingBehaviorEnum (&EnumValuesLoggingBehaviorEnum())[2]
{
    static const LoggingBehaviorEnum values[] = {LoggingBehaviorEnum_UsesLogging, LoggingBehaviorEnum_DoesNotUseLogging};
    return values;
}

inline const char* const* EnumNamesLoggingBehaviorEnum()
{
    static const char* const names[3] = {"UsesLogging", "DoesNotUseLogging", nullptr};
    return names;
}

inline const char* EnumNameLoggingBehaviorEnum(LoggingBehaviorEnum e)
{
    if (flatbuffers::IsOutRange(e, LoggingBehaviorEnum_UsesLogging, LoggingBehaviorEnum_DoesNotUseLogging))
        return "";
    const size_t index = static_cast<size_t>(e);
    return EnumNamesLoggingBehaviorEnum()[index];
}

enum class ExecutionStateReportingBehaviorEnum : int8_t
{
    ReportsExecutionState = 0,
    DoesNotReportExecutionState = 1,
    MIN = ReportsExecutionState,
    MAX = DoesNotReportExecutionState
};

inline const ExecutionStateReportingBehaviorEnum (&EnumValuesExecutionStateReportingBehaviorEnum())[2]
{
    static const ExecutionStateReportingBehaviorEnum values[] = {
            ExecutionStateReportingBehaviorEnum::ReportsExecutionState, ExecutionStateReportingBehaviorEnum::DoesNotReportExecutionState};
    return values;
}

inline const char* const* EnumNamesExecutionStateReportingBehaviorEnum()
{
    static const char* const names[3] = {"ReportsExecutionState", "DoesNotReportExecutionState", nullptr};
    return names;
}

inline const char* EnumNameExecutionStateReportingBehaviorEnum(ExecutionStateReportingBehaviorEnum e)
{
    if (flatbuffers::IsOutRange(
                e,
                ExecutionStateReportingBehaviorEnum::ReportsExecutionState,
                ExecutionStateReportingBehaviorEnum::DoesNotReportExecutionState))
        return "";
    const size_t index = static_cast<size_t>(e);
    return EnumNamesExecutionStateReportingBehaviorEnum()[index];
}

enum class TerminationBehaviorEnum : int8_t
{
    ProcessIsNotSelfTerminating = 0,
    ProcessIsSelfTerminating = 1,
    MIN = ProcessIsNotSelfTerminating,
    MAX = ProcessIsSelfTerminating
};

inline const TerminationBehaviorEnum (&EnumValuesTerminationBehaviorEnum())[2]
{
    static const TerminationBehaviorEnum values[] = {
            TerminationBehaviorEnum::ProcessIsNotSelfTerminating, TerminationBehaviorEnum::ProcessIsSelfTerminating};
    return values;
}

inline const char* const* EnumNamesTerminationBehaviorEnum()
{
    static const char* const names[3] = {"ProcessIsNotSelfTerminating", "ProcessIsSelfTerminating", nullptr};
    return names;
}

inline const char* EnumNameTerminationBehaviorEnum(TerminationBehaviorEnum e)
{
    if (flatbuffers::IsOutRange(e, TerminationBehaviorEnum::ProcessIsNotSelfTerminating, TerminationBehaviorEnum::ProcessIsSelfTerminating))
        return "";
    const size_t index = static_cast<size_t>(e);
    return EnumNamesTerminationBehaviorEnum()[index];
}

struct ModeGroup;
struct ModeDeclaration;
struct Process;
struct ProcessStartupConfig;

struct ProcessFunctionGroupStateDependency
{
    ProcessFunctionGroupStateDependency();
    int32_t ruleContextKey() const;
    const ara::core::String* functionGroupSetName() const;
    const ara::core::String* stateMachine_prototypeName() const;
    const ara::core::String* stateMachine_name() const;
    const ara::core::String* stateName() const;
    const ara::core::String* stateValue() const;
    const EXMFlatBuffer::ModeGroup* stateMachine() const;
    const EXMFlatBuffer::ModeDeclaration* stateDeclaration() const;
};

struct ProcessExecutionDependency
{
    ProcessExecutionDependency();
    int32_t ruleContextKey() const;
    const ara::core::String* stateName() const;
    const ara::core::String* stateValue() const;
    const ara::core::String* stateMachine_prototypeName() const;
    const ara::core::String* stateMachine_name() const;
    const EXMFlatBuffer::Process* targetProcess() const;
    const EXMFlatBuffer::ModeGroup* stateMachine() const;
    const EXMFlatBuffer::ModeDeclaration* stateDeclaration() const;
};

struct EnvironmentVariable
{
    EnvironmentVariable();
    int32_t ruleContextKey() const;
    const ara::core::String* key() const;
    const ara::core::String* value() const;
};

struct ProcessArgument
{
    ProcessArgument();
    int32_t ruleContextKey() const;
    const ara::core::String* argument() const;
};

struct ProcessSgid
{
    ProcessSgid();
    int32_t ruleContextKey() const;
    uint32_t vrte_sgid() const;
};

struct ProcessStartupConfigHeapUsage
{
    ProcessStartupConfigHeapUsage();
    const ara::core::String* ruleContextKey() const;
    uint32_t memoryConsumption() const;
};

struct ProcessStartupConfigSysMemUsage
{
    ProcessStartupConfigSysMemUsage();
    const ara::core::String* ruleContextKey() const;
    uint32_t memoryConsumption() const;
};

struct ResourceGroup
{
    ResourceGroup();
    const ara::core::String* ruleContextKey() const;
    uint32_t cpuUsage() const;
    uint32_t memUsage() const;
};

struct OsModuleInstantiation
{
    OsModuleInstantiation();
    const ara::core::String* ruleContextKey() const;
    uint32_t supportedTimerGranularity() const;
    const FlatBufferVector<EXMFlatBuffer::ResourceGroup*>* resourceGroup() const;
};

struct ProcessResourceNeeds
{
    ProcessResourceNeeds();
    const ara::core::String* ruleContextKey() const;
    const ara::core::String* hardwarePlatform() const;
    uint32_t init_numberOfInstructions() const;
    uint32_t init_sequentialInstructionsBegin() const;
    uint32_t init_sequentialInstructionsEnd() const;
    float init_speedup() const;
    uint32_t run_numberOfInstructions() const;
    uint32_t run_sequentialInstructionsBegin() const;
    uint32_t run_sequentialInstructionsEnd() const;
    float run_speedup() const;
};

struct ModeDeclaration
{
    ModeDeclaration();
    const ara::core::String* ruleContextKey() const;
    const ara::core::String* modeValue() const;
    const ara::core::String* autosarArPath() const;
};
struct ModeGroup
{
    ModeGroup();
    const ara::core::String* ruleContextKey() const;
    const ara::core::String* shortName() const;
    const ara::core::String* initialMode_name() const;
    const ara::core::String* initialMode_value() const;
    const FlatBufferVector<EXMFlatBuffer::ModeDeclaration*>* modeDeclaration() const;
};
struct Machine
{
    Machine();
    const ara::core::String* ruleContextKey() const;
    const ara::core::String* shortName() const;
    uint32_t defaultEnterTimeoutValue() const;
    uint32_t defaultExitTimeoutValue() const;
    const ara::core::String* vrte_securityPolicy() const;
    EXMFlatBuffer::TrustedPlatformExecutableLaunchBehaviorEnum trustedPlatformExecutableLaunchBehavior() const;
    const FlatBufferVector<EXMFlatBuffer::OsModuleInstantiation*>* osModuleInstantiation() const;
    const FlatBufferVector<EXMFlatBuffer::EnvironmentVariable*>* environmentVariable() const;
};

struct Process
{
    Process();
    const ara::core::String* ruleContextKey() const;
    const ara::core::String* shortName() const;
    const ara::core::String* stateMachine_name() const;
    const ara::core::String* executable_name() const;
    const ara::core::String* stateMachine_prototypeName() const;
    uint32_t numberOfRestartAttempts() const;
    bool preMapping() const;
    uint32_t deterministicClient_cycleTimeValue() const;
    uint32_t deterministicClient_numberOfWorkers() const;
    const ara::core::String* functionClusterAffiliation() const;
    const ara::core::String* vrte_coremask() const;
    uint32_t vrte_uid() const;
    uint32_t vrte_gid() const;
    const ara::core::String* vrte_hashValue() const;
    const ara::core::String* vrte_hashAlgorithm() const;
    bool vrte_qnxOnly() const;
    bool vrte_linuxOnly() const;
    const ara::core::String* vrte_path() const;
    bool vrte_isOneShot() const;
    uint32_t executable_minimumTimerGranularity() const;
    const ara::core::String* executable_version() const;
    uint32_t vrte_logTraceMaxFileSize() const;
    const ara::core::String* vrte_securityPolicyDetails() const;
    const ara::core::String* autosarArPath() const;
    const EXMFlatBuffer::ModeGroup* stateMachine() const;
    EXMFlatBuffer::LoggingBehaviorEnum executable_loggingBehavior() const;
    EXMFlatBuffer::ExecutionStateReportingBehaviorEnum executable_reportingBehavior() const;
    bool gracefulTermination() const;
    const FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>* startupConfig() const;
    const FlatBufferVector<EXMFlatBuffer::ProcessSgid*>* vrte_sgids() const;
    const FlatBufferVector<EXMFlatBuffer::ProcessResourceNeeds*>* deterministicClientResourceNeeds() const;
    bool vrte_isSetUid() const;
    bool vrte_isSetGid() const;
    uint32_t maxPollingTime() const;
};

struct ProcessStartupConfig
{
    ProcessStartupConfig();
    int32_t ruleContextKey() const;
    const ara::core::String* shortName() const;
    uint32_t enterTimeoutValue() const;
    uint32_t exitTimeoutValue() const;
    const ara::core::String* schedulingPriority() const;
    const ara::core::String* schedulingPolicy() const;
    const ara::core::String* executionError() const;
    const EXMFlatBuffer::ResourceGroup* resourceGroup() const;
    EXMFlatBuffer::TerminationBehaviorEnum terminationBehavior() const;
    const FlatBufferVector<EXMFlatBuffer::ProcessExecutionDependency*>* executionDependency() const;
    const FlatBufferVector<EXMFlatBuffer::ProcessFunctionGroupStateDependency*>* functionGroupStateDependency() const;
    const FlatBufferVector<EXMFlatBuffer::EnvironmentVariable*>* environmentVariable() const;
    const FlatBufferVector<EXMFlatBuffer::ProcessArgument*>* processArgument() const;
    const FlatBufferVector<EXMFlatBuffer::ProcessStartupConfigHeapUsage*>* heapUsage() const;
    const FlatBufferVector<EXMFlatBuffer::ProcessStartupConfigSysMemUsage*>* systemMemoryUsage() const;
    bool vrte_isSetEnterTimeout() const;
    bool vrte_isSetExitTimeout() const;
};

struct EXMEcuCfg
{
    EXMEcuCfg();
    const ara::core::String* functionCluster() const;
    int32_t versionMajor() const;
    int32_t versionMinor() const;
    const FlatBufferVector<EXMFlatBuffer::ModeGroup*>* ModeGroup() const;
    const FlatBufferVector<EXMFlatBuffer::Process*>* Process() const;
    const FlatBufferVector<EXMFlatBuffer::Machine*>* Machine() const;
};

inline const EXMFlatBuffer::EXMEcuCfg* GetEXMEcuCfg(const void* buf)
{
    (void)buf;
    if (s_mockFlagValidExmEcuCfg)
    {
        return static_cast<EXMFlatBuffer::EXMEcuCfg*>(s_mockValidExmEcuCfg_p);
    }
    else
    {
        return nullptr;
    }
}

} // namespace EXMFlatBuffer

#endif // FLATBUFFERS_GENERATED_EXMFLATCFG_EXMFLATBUFFER_H_
