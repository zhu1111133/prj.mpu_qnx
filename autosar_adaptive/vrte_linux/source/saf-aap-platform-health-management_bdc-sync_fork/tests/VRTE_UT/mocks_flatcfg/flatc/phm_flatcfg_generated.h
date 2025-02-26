//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef FLATBUFFERS_GENERATED_PHMFLATCFG_PHMFLATBUFFER_H_
#define FLATBUFFERS_GENERATED_PHMFLATCFG_PHMFLATBUFFER_H_

#include <cstdint>

#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "flatbuffers/flatbuffers.h"
#include "flatbuffers/vrte.h"

namespace flatbuffers
{
namespace vrte
{

#define FLATBUFFERS_VRTE_PHM 1

struct PHM : public FcBase<PHM>
{
private:
    static constexpr int32_t _versionMajor() noexcept
    {
        return static_cast<int32_t>(4L);
    }
    static constexpr int32_t _versionMinor() noexcept
    {
        return static_cast<int32_t>(6L);
    }
    static constexpr const char* _name() noexcept
    {
        return "PHM";
    }
    friend FcBase<PHM>;
};
}  // namespace vrte
}  // namespace flatbuffers

namespace PHMFlatBuffer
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

struct PhmRefFunctionGroupStates
{
    PhmRefFunctionGroupStates();
    const ara::core::String* autosarPath() const;
};

struct Process
{
    Process();
    const ara::core::String* shortName() const;
    const ara::core::String* autosarPath() const;
    const ara::core::String* ruleContextKey() const;
    const ara::core::String* executableName() const;
    uint32_t processIndex() const;
    const ara::core::Vector<PHMFlatBuffer::PhmRefFunctionGroupStates*>* refFunctionGroupStates() const;
};

struct PhmRefProcess
{
    PhmRefProcess();
    uint32_t index() const;
};

struct PhmRefFunctionGroupStatesGlobal
{
    PhmRefFunctionGroupStatesGlobal();
    const ara::core::String* autosarPath() const;
    double expiredSupervisionTolerance() const;
};

struct PhmIRefSupervisionCheckpoint
{
    PhmIRefSupervisionCheckpoint();
    uint32_t checkpointId() const;
    uint32_t supervisedEntityId() const;
    const ara::core::String* portPrototype() const;
    const ara::core::String* ruleContextKey() const;
    const ara::core::String* processShortName() const;
};

struct PhmSupervisionCheckpoint
{
    PhmSupervisionCheckpoint();
    const ara::core::String* shortName() const;
    const PHMFlatBuffer::Process* process() const;
    const PHMFlatBuffer::PhmIRefSupervisionCheckpoint* iref() const;
};

struct PhmCheckpoint
{
    PhmCheckpoint();
    const ara::core::String* ruleContextKey() const;
    uint32_t checkpointId() const;
};

struct PhmSupervisedEntityInterface
{
    PhmSupervisedEntityInterface();
    const ara::core::String* ruleContextKey() const;
    const ara::core::String* instanceSpecifier() const;
    const ara::core::String* processShortName() const;
    uint32_t supervisedEntityId() const;
    const ara::core::String* portPrototype() const;
    const ara::core::String* interfacePath() const;
    uint32_t refProcessIndex() const;

    // Obsolete elements

    uint32_t supervisedEntityInterfaceIndex() const;
    const ara::core::String* shortName() const;
    const ara::core::Vector<PHMFlatBuffer::PhmCheckpoint*>* checkpoint() const;
};

struct PhmCheckpointTransition
{
    PhmCheckpointTransition();
    const ara::core::String* ruleContextKey() const;
    uint32_t refSourceCPIndex() const;
    uint32_t refTargetCPIndex() const;
    uint32_t refLocalSupervisionIndex() const;
    uint32_t checkpointTransitionIndex() const;
    const PHMFlatBuffer::PhmSupervisionCheckpoint* source() const;
    const PHMFlatBuffer::PhmSupervisionCheckpoint* target() const;
};

struct PhmDeadlineSupervision
{
    PhmDeadlineSupervision();
    const ara::core::String* ruleContextKey() const;
    uint32_t localDeadlineSupervisionIndex() const;
    double maxDeadline() const;
    double minDeadline() const;
    uint32_t refLocalSupervisionIndex() const;
    const ara::core::String* localSupervisionShortname() const;
    uint32_t refCheckpointTransitionIndex() const;
    const PHMFlatBuffer::PhmCheckpointTransition* checkpointTransition() const;
    const ara::core::Vector<PHMFlatBuffer::PhmRefProcess*>* refProcesses() const;
    const ara::core::Vector<PHMFlatBuffer::PhmRefFunctionGroupStates*>* refFunctionGroupStates() const;
};

struct PhmLogicalSupervisionTransition
{
    PhmLogicalSupervisionTransition();
    int32_t ruleContextKey() const;
    uint32_t refTransitionIdx() const;
    const PHMFlatBuffer::PhmCheckpointTransition* transition() const;
};

struct PhmRefDeadlineSupervision
{
    PhmRefDeadlineSupervision();
    int32_t ruleContextKey() const;
    uint32_t refDeadlineSupervisionIdx() const;
    const PHMFlatBuffer::PhmDeadlineSupervision* refPhmDeadlineSupervision() const;
};

struct PhmAliveSupervision
{
    PhmAliveSupervision();
    const ara::core::String* ruleContextKey() const;
    double aliveReferenceCycle() const;
    uint32_t minAliveIndications() const;
    uint32_t maxAliveIndications() const;
    bool isMinCheckDisabled() const;
    bool isMaxCheckDisabled() const;
    uint32_t refCheckPointIndex() const;
    uint32_t failedSupervisionCyclesTolerance() const;
    uint32_t refProcessIndex() const;
    const PHMFlatBuffer::PhmSupervisionCheckpoint* infoCheckpoint() const;
    const ara::core::Vector<PHMFlatBuffer::PhmRefFunctionGroupStates*>* refFunctionGroupStates() const;
};

struct PhmLogicalCheckpoint
{
    PhmLogicalCheckpoint();
    int32_t ruleContextKey() const;
    uint32_t refCheckPointIndex() const;
    bool isInitial() const;
    bool isFinal() const;
};

struct PhmLogicalTransition
{
    PhmLogicalTransition();
    int32_t ruleContextKey() const;
    uint32_t checkpointSourceIdx() const;
    uint32_t checkpointTargetIdx() const;
};

struct PhmLogicalSupervision
{
    PhmLogicalSupervision();
    const ara::core::String* ruleContextKey() const;
    const ara::core::Vector<PHMFlatBuffer::PhmLogicalCheckpoint*>* checkpoints() const;
    const ara::core::Vector<PHMFlatBuffer::PhmLogicalTransition*>* transitions() const;
    const ara::core::Vector<PHMFlatBuffer::PhmRefProcess*>* refProcesses() const;
    const ara::core::Vector<PHMFlatBuffer::PhmRefFunctionGroupStates*>* refFunctionGroupStates() const;
};

struct PhmRefAliveSupervision
{
    PhmRefAliveSupervision();
    int32_t ruleContextKey() const;
    uint32_t refAliveSupervisionIdx() const;
    const PHMFlatBuffer::PhmAliveSupervision* refPhmAliveSupervision() const;
};

struct PhmRefLogicalSupervision
{
    PhmRefLogicalSupervision();
    int32_t ruleContextKey() const;
    uint32_t refLogicalSupervisionIdx() const;
    const PHMFlatBuffer::PhmLogicalSupervision* refPhmLogicalSupervision() const;
};

struct PhmLocalSupervision
{
    PhmLocalSupervision();
    const ara::core::String* ruleContextKey() const;
    uint32_t localSupervisionIndex() const;
    uint32_t failedSupervisionCyclesTolerance() const;
    const ara::core::Vector<PHMFlatBuffer::PhmLogicalSupervisionTransition*>* transition() const;
    const ara::core::Vector<PHMFlatBuffer::PhmRefDeadlineSupervision*>* PhmRefDeadlineSupervision() const;
    const ara::core::Vector<PHMFlatBuffer::PhmRefAliveSupervision*>* PhmRefAliveSupervision() const;
    const ara::core::Vector<PHMFlatBuffer::PhmRefLogicalSupervision*>* PhmRefLogicalSupervision() const;
};

struct PhmGlobalSupervisionLocalRef
{
    PhmGlobalSupervisionLocalRef();
    int32_t ruleContextKey() const;
    uint32_t refLocalSupervisionIndex() const;
    const PHMFlatBuffer::PhmLocalSupervision* localSupervision() const;
};

struct PhmGlobalSupervision
{
    PhmGlobalSupervision();
    const ara::core::String* ruleContextKey() const;
    uint32_t globalSupervisionIndex() const;
    uint32_t expiredSupervisionCyclesTolerance() const;
    double supervisionCycle() const;
    const ara::core::Vector<PHMFlatBuffer::PhmGlobalSupervisionLocalRef*>* localSupervision() const;
    const ara::core::Vector<PHMFlatBuffer::PhmRefProcess*>* refProcesses() const;
    const ara::core::Vector<PHMFlatBuffer::PhmRefFunctionGroupStatesGlobal*>* refFunctionGroupStates() const;
};

struct RecoveryNotification
{
    RecoveryNotification();
    const ara::core::String* ruleContextKey() const;
    uint32_t recoveryNotificationIndex() const;
    const ara::core::String* shortName() const;
    uint32_t recoveryNotificationRetry() const;
    double recoveryNotificationTimeout() const;
    const ara::core::String* functionGroupMetaModelIdentifier() const;
    uint32_t refHealthChannelIdx() const;
    uint32_t refGlobalSupervisionIndex() const;
    const ara::core::String* contextkeyIref() const;
    bool shouldFireWatchdog() const;
};

struct PhmHealthChannel
{
    PhmHealthChannel();
    const ara::core::String* ruleContextKey() const;
    const ara::core::String* kind() const;
    const ara::core::String* shortName() const;
    bool triggerWatchdogTimeout() const;
    uint32_t refGlobalSupervisionIndex() const;
    uint32_t healthChannelIndex() const;
    const PHMFlatBuffer::RecoveryNotification* recoveryNotification() const;
};

struct PhmRecoveryNotificationToPPortPrototypeMapping
{
    PhmRecoveryNotificationToPPortPrototypeMapping();
    const ara::core::Vector<PHMFlatBuffer::RecoveryNotification*>* recoveryNotification() const;
};

struct PHMEcuCfg
{
    PHMEcuCfg();
    int32_t versionMajor() const;
    int32_t versionMinor() const;
    const ara::core::Vector<PHMFlatBuffer::PhmSupervisionCheckpoint*>* PhmSupervisionCheckpoint() const;
    const ara::core::Vector<PHMFlatBuffer::Process*>* Process() const;
    const FlatBufferVector<PHMFlatBuffer::PhmSupervisedEntityInterface*>* PhmSupervisedEntityInterface() const;
    const ara::core::Vector<PHMFlatBuffer::PhmDeadlineSupervision*>* PhmDeadlineSupervision() const;
    const ara::core::Vector<PHMFlatBuffer::PhmLocalSupervision*>* PhmLocalSupervision() const;
    const ara::core::Vector<PHMFlatBuffer::PhmAliveSupervision*>* PhmAliveSupervision() const;
    const ara::core::Vector<PHMFlatBuffer::PhmLogicalSupervision*>* PhmLogicalSupervision() const;
    const ara::core::Vector<PHMFlatBuffer::PhmCheckpointTransition*>* PhmCheckpointTransition() const;
    const ara::core::Vector<PHMFlatBuffer::PhmGlobalSupervision*>* PhmGlobalSupervision() const;
    const ara::core::Vector<PHMFlatBuffer::PhmCheckpointTransition*>* transition() const;
    const ara::core::Vector<PHMFlatBuffer::PhmIRefSupervisionCheckpoint*>* irefSupervisionCheckpoint() const;
    const ara::core::Vector<PHMFlatBuffer::PhmHealthChannel*>* PhmHealthChannel() const;
    const ara::core::Vector<PHMFlatBuffer::RecoveryNotification*>* RecoveryNotification() const;
    const ara::core::Vector<PHMFlatBuffer::PhmRecoveryNotificationToPPortPrototypeMapping*>*
    PhmRecoveryNotificationToPPortPrototypeMapping() const;
};

// NOTE: Not defined here because header file is included in multiple source files of the same
//       UT executable!
extern bool s_mockFlagValidPhmEcuCfg;
// NOTE: Not defined here because header file is included in multiple source files of the same
//       UT executable!
extern PHMEcuCfg* s_mockValidPhmEcuCfg_p;

inline const PHMEcuCfg* GetPHMEcuCfg(const void* buf)
{
    (void)buf;
    if (s_mockFlagValidPhmEcuCfg)
    {
        return s_mockValidPhmEcuCfg_p;
    }
    else
    {
        return nullptr;
    }
}

}  // namespace PHMFlatBuffer

#endif  // FLATBUFFERS_GENERATED_PHMFLATCFG_PHMFLATBUFFER_H_
