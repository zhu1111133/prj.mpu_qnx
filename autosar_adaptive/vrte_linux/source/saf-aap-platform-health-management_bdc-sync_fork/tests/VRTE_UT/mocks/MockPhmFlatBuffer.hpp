//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#ifndef MOCK_FLAT_BUFFER_HPP_INCLUDED
#define MOCK_FLAT_BUFFER_HPP_INCLUDED

#include <cstdint>

#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "flatc/phm_flatcfg_generated.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace PHMFlatBuffer
{

// Base class constructor definitions
PHMEcuCfg::PHMEcuCfg()
{
}

Process::Process()
{
}

PhmRefProcess::PhmRefProcess()
{
}

PhmRefFunctionGroupStates::PhmRefFunctionGroupStates()
{
}

PhmRefFunctionGroupStatesGlobal::PhmRefFunctionGroupStatesGlobal()
{
}

PhmSupervisedEntityInterface::PhmSupervisedEntityInterface()
{
}

PhmSupervisionCheckpoint::PhmSupervisionCheckpoint()
{
}

PhmIRefSupervisionCheckpoint::PhmIRefSupervisionCheckpoint()
{
}

PhmDeadlineSupervision::PhmDeadlineSupervision()
{
}

PhmLocalSupervision::PhmLocalSupervision()
{
}

PhmAliveSupervision::PhmAliveSupervision()
{
}

PhmLogicalSupervision::PhmLogicalSupervision()
{
}

PhmLogicalCheckpoint::PhmLogicalCheckpoint()
{
}

PhmLogicalTransition::PhmLogicalTransition()
{
}

PhmCheckpointTransition::PhmCheckpointTransition()
{
}

PhmGlobalSupervision::PhmGlobalSupervision()
{
}

PhmRefAliveSupervision::PhmRefAliveSupervision()
{
}

PhmRefDeadlineSupervision::PhmRefDeadlineSupervision()
{
}

PhmRefLogicalSupervision::PhmRefLogicalSupervision()
{
}

PhmHealthChannel::PhmHealthChannel()
{
}

PhmRecoveryNotificationToPPortPrototypeMapping::PhmRecoveryNotificationToPPortPrototypeMapping()
{
}

RecoveryNotification::RecoveryNotification()
{
}

PhmGlobalSupervisionLocalRef::PhmGlobalSupervisionLocalRef()
{
}

// Mock of class PHMFlatBuffer::PHMEcuCfg
class MockPHMEcuCfg : public PHMFlatBuffer::PHMEcuCfg
{
public:
    MockPHMEcuCfg() : PHMFlatBuffer::PHMEcuCfg()
    {
    }
    MOCK_METHOD((int32_t), versionMajor, (), (const));
    MOCK_METHOD((int32_t), versionMinor, (), (const));
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::PhmSupervisionCheckpoint*>*), PhmSupervisionCheckpoint, (),
                (const));
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::Process*>*), Process, (), (const));
    MOCK_METHOD((const PHMFlatBuffer::FlatBufferVector<PHMFlatBuffer::PhmSupervisedEntityInterface*>*),
                PhmSupervisedEntityInterface, (), (const));
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::PhmDeadlineSupervision*>*), PhmDeadlineSupervision, (),
                (const));
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::PhmLocalSupervision*>*), PhmLocalSupervision, (), (const));
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::PhmAliveSupervision*>*), PhmAliveSupervision, (), (const));
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::PhmLogicalSupervision*>*), PhmLogicalSupervision, (), (const));
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::PhmCheckpointTransition*>*), PhmCheckpointTransition, (),
                (const));
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::PhmGlobalSupervision*>*), PhmGlobalSupervision, (), (const));
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::PhmCheckpointTransition*>*), transition, (), (const));
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::PhmIRefSupervisionCheckpoint*>*), irefSupervisionCheckpoint, (),
                (const));
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::PhmHealthChannel*>*), PhmHealthChannel, (), (const));
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::RecoveryNotification*>*), RecoveryNotification, (), (const));
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::PhmRecoveryNotificationToPPortPrototypeMapping*>*),
                PhmRecoveryNotificationToPPortPrototypeMapping, (), (const));
};

static MockPHMEcuCfg* s_mockPHMEcuCfg_p;

int32_t PHMEcuCfg::versionMajor() const
{
    return s_mockPHMEcuCfg_p->versionMajor();
}

int32_t PHMEcuCfg::versionMinor() const
{
    return s_mockPHMEcuCfg_p->versionMinor();
}

const ara::core::Vector<PHMFlatBuffer::PhmSupervisionCheckpoint*>* PHMEcuCfg::PhmSupervisionCheckpoint() const
{
    return s_mockPHMEcuCfg_p->PhmSupervisionCheckpoint();
}

const ara::core::Vector<PHMFlatBuffer::Process*>* PHMEcuCfg::Process() const
{
    return s_mockPHMEcuCfg_p->Process();
}

const PHMFlatBuffer::FlatBufferVector<PHMFlatBuffer::PhmSupervisedEntityInterface*>*
PHMEcuCfg::PhmSupervisedEntityInterface() const
{
    return s_mockPHMEcuCfg_p->PhmSupervisedEntityInterface();
}

const ara::core::Vector<PHMFlatBuffer::PhmDeadlineSupervision*>* PHMEcuCfg::PhmDeadlineSupervision() const
{
    return s_mockPHMEcuCfg_p->PhmDeadlineSupervision();
}

const ara::core::Vector<PHMFlatBuffer::PhmLocalSupervision*>* PHMEcuCfg::PhmLocalSupervision() const
{
    return s_mockPHMEcuCfg_p->PhmLocalSupervision();
}

const ara::core::Vector<PHMFlatBuffer::PhmAliveSupervision*>* PHMEcuCfg::PhmAliveSupervision() const
{
    return s_mockPHMEcuCfg_p->PhmAliveSupervision();
}

const ara::core::Vector<PHMFlatBuffer::PhmLogicalSupervision*>* PHMEcuCfg::PhmLogicalSupervision() const
{
    return s_mockPHMEcuCfg_p->PhmLogicalSupervision();
}

const ara::core::Vector<PHMFlatBuffer::PhmCheckpointTransition*>* PHMEcuCfg::PhmCheckpointTransition() const
{
    return s_mockPHMEcuCfg_p->PhmCheckpointTransition();
}

const ara::core::Vector<PHMFlatBuffer::PhmGlobalSupervision*>* PHMEcuCfg::PhmGlobalSupervision() const
{
    return s_mockPHMEcuCfg_p->PhmGlobalSupervision();
}

const ara::core::Vector<PHMFlatBuffer::PhmCheckpointTransition*>* PHMEcuCfg::transition() const
{
    return s_mockPHMEcuCfg_p->transition();
}

const ara::core::Vector<PHMFlatBuffer::PhmIRefSupervisionCheckpoint*>* PHMEcuCfg::irefSupervisionCheckpoint() const
{
    return s_mockPHMEcuCfg_p->irefSupervisionCheckpoint();
}

const ara::core::Vector<PHMFlatBuffer::PhmHealthChannel*>* PHMEcuCfg::PhmHealthChannel() const
{
    return s_mockPHMEcuCfg_p->PhmHealthChannel();
}

const ara::core::Vector<PHMFlatBuffer::RecoveryNotification*>* PHMEcuCfg::RecoveryNotification() const
{
    return s_mockPHMEcuCfg_p->RecoveryNotification();
}

const ara::core::Vector<PHMFlatBuffer::PhmRecoveryNotificationToPPortPrototypeMapping*>*
PHMEcuCfg::PhmRecoveryNotificationToPPortPrototypeMapping() const
{
    return s_mockPHMEcuCfg_p->PhmRecoveryNotificationToPPortPrototypeMapping();
}

// Mock of class PHMFlatBuffer::PHMEcuCfg

class MockProcess : public PHMFlatBuffer::Process
{
public:
    MockProcess() : PHMFlatBuffer::Process()
    {
    }
    MOCK_METHOD((const ara::core::String*), shortName, (), (const));
    MOCK_METHOD((const ara::core::String*), autosarPath, (), (const));
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::PhmRefFunctionGroupStates*>*), refFunctionGroupStates, (),
                (const));
};

static MockProcess* s_mockProcess_p;

const ara::core::String* Process::shortName() const
{
    return s_mockProcess_p->shortName();
}

const ara::core::String* Process::autosarPath() const
{
    return s_mockProcess_p->autosarPath();
}

const ara::core::Vector<PHMFlatBuffer::PhmRefFunctionGroupStates*>* Process::refFunctionGroupStates() const
{
    return s_mockProcess_p->refFunctionGroupStates();
}

// Mock of class PHMFlatBuffer::PhmRefProcess

class MockPhmRefProcess : public PhmRefProcess
{
public:
    MockPhmRefProcess() : PHMFlatBuffer::PhmRefProcess()
    {
    }
    MOCK_METHOD((uint32_t), index, (), (const));
};

static MockPhmRefProcess* s_mockPhmRefProcess_p;

uint32_t PhmRefProcess::index() const
{
    return s_mockPhmRefProcess_p->index();
}

// Mock of class PHMFlatBuffer::PhmRefFunctionGroupStates
class MockPhmRefFunctionGroupStates : public PHMFlatBuffer::PhmRefFunctionGroupStates
{
public:
    MockPhmRefFunctionGroupStates() : PHMFlatBuffer::PhmRefFunctionGroupStates()
    {
    }
    MOCK_METHOD((const ara::core::String*), autosarPath, (), (const));
};

static MockPhmRefFunctionGroupStates* s_mockPhmRefFunctionGroupStates_p;

const ara::core::String* PhmRefFunctionGroupStates::autosarPath() const
{
    return s_mockPhmRefFunctionGroupStates_p->autosarPath();
}

// Mock of class PHMFlatBuffer::PhmRefFunctionGroupStatesGlobal
class MockPhmRefFunctionGroupStatesGlobal : public PHMFlatBuffer::PhmRefFunctionGroupStatesGlobal
{
public:
    MockPhmRefFunctionGroupStatesGlobal() : PHMFlatBuffer::PhmRefFunctionGroupStatesGlobal()
    {
    }
    MOCK_METHOD((const ara::core::String*), autosarPath, (), (const));
    MOCK_METHOD((double), expiredSupervisionTolerance, (), (const));
};

static MockPhmRefFunctionGroupStatesGlobal* s_mockPhmRefFunctionGroupStatesGlobal_p;

const ara::core::String* PhmRefFunctionGroupStatesGlobal::autosarPath() const
{
    return s_mockPhmRefFunctionGroupStatesGlobal_p->autosarPath();
}

double PhmRefFunctionGroupStatesGlobal::expiredSupervisionTolerance() const
{
    return s_mockPhmRefFunctionGroupStatesGlobal_p->expiredSupervisionTolerance();
}

// Mock of class PHMFlatBuffer::PhmSupervisedEntityInterface

class MockPhmSupervisedEntityInterface : public PHMFlatBuffer::PhmSupervisedEntityInterface
{
public:
    MockPhmSupervisedEntityInterface() : PHMFlatBuffer::PhmSupervisedEntityInterface()
    {
    }
    MOCK_METHOD((const ara::core::String*), ruleContextKey, (), (const));
    MOCK_METHOD((const ara::core::String*), instanceSpecifier, (), (const));
    MOCK_METHOD((const ara::core::String*), processShortName, (), (const));
    MOCK_METHOD((uint32_t), supervisedEntityId, (), (const));
    MOCK_METHOD((const ara::core::String*), portPrototype, (), (const));
    MOCK_METHOD((const ara::core::String*), interfacePath, (), (const));
    MOCK_METHOD((uint32_t), refProcessIndex, (), (const));
};

static MockPhmSupervisedEntityInterface* s_mockPhmSupervisedEntityInterface_p;

const ara::core::String* PhmSupervisedEntityInterface::ruleContextKey(void) const
{
    return s_mockPhmSupervisedEntityInterface_p->ruleContextKey();
}

const ara::core::String* PhmSupervisedEntityInterface::instanceSpecifier(void) const
{
    return s_mockPhmSupervisedEntityInterface_p->instanceSpecifier();
}

const ara::core::String* PhmSupervisedEntityInterface::processShortName(void) const
{
    return s_mockPhmSupervisedEntityInterface_p->processShortName();
}

uint32_t PhmSupervisedEntityInterface::supervisedEntityId(void) const
{
    return s_mockPhmSupervisedEntityInterface_p->supervisedEntityId();
}

const ara::core::String* PhmSupervisedEntityInterface::portPrototype(void) const
{
    return s_mockPhmSupervisedEntityInterface_p->portPrototype();
}

const ara::core::String* PhmSupervisedEntityInterface::interfacePath(void) const
{
    return s_mockPhmSupervisedEntityInterface_p->interfacePath();
}

uint32_t PhmSupervisedEntityInterface::refProcessIndex(void) const
{
    return s_mockPhmSupervisedEntityInterface_p->refProcessIndex();
}

// Mock of class PHMFlatBuffer::PhmIRefSupervisionCheckpoint

class MockPhmIRefSupervisionCheckpoint : public PHMFlatBuffer::PhmIRefSupervisionCheckpoint
{
public:
    MockPhmIRefSupervisionCheckpoint() : PHMFlatBuffer::PhmIRefSupervisionCheckpoint()
    {
    }
    MOCK_METHOD((const ara::core::String*), portPrototype, (), (const));
    MOCK_METHOD((uint32_t), supervisedEntityId, (), (const));
    MOCK_METHOD((uint32_t), checkpointId, (), (const));
    MOCK_METHOD((const ara::core::String*), ruleContextKey, (), (const));
    MOCK_METHOD((const ara::core::String*), processShortName, (), (const));
};

static MockPhmIRefSupervisionCheckpoint* s_mockPhmIRefSupervisionCheckpoint_p;

const ara::core::String* PhmIRefSupervisionCheckpoint::portPrototype() const
{
    return s_mockPhmIRefSupervisionCheckpoint_p->portPrototype();
}

uint32_t PhmIRefSupervisionCheckpoint::supervisedEntityId() const
{
    return s_mockPhmIRefSupervisionCheckpoint_p->supervisedEntityId();
}

uint32_t PhmIRefSupervisionCheckpoint::checkpointId() const
{
    return s_mockPhmIRefSupervisionCheckpoint_p->checkpointId();
}

const ara::core::String* PhmIRefSupervisionCheckpoint::ruleContextKey() const
{
    return s_mockPhmIRefSupervisionCheckpoint_p->ruleContextKey();
}

const ara::core::String* PhmIRefSupervisionCheckpoint::processShortName() const
{
    return s_mockPhmIRefSupervisionCheckpoint_p->processShortName();
}

// Mock of class PHMFlatBuffer::PhmSupervisionCheckpoint

class MockPhmSupervisionCheckpoint : public PHMFlatBuffer::PhmSupervisionCheckpoint
{
public:
    MockPhmSupervisionCheckpoint() : PHMFlatBuffer::PhmSupervisionCheckpoint()
    {
    }
    MOCK_METHOD((const ara::core::String*), shortName, (), (const));
    MOCK_METHOD((const PHMFlatBuffer::Process*), process, (), (const));
    MOCK_METHOD((const PHMFlatBuffer::PhmIRefSupervisionCheckpoint*), iref, (), (const));
};

static MockPhmSupervisionCheckpoint* s_mockPhmSupervisionCheckpoint_p;

const ara::core::String* PhmSupervisionCheckpoint::shortName() const
{
    return s_mockPhmSupervisionCheckpoint_p->shortName();
}

const PHMFlatBuffer::Process* PhmSupervisionCheckpoint::process() const
{
    return s_mockPhmSupervisionCheckpoint_p->process();
}

const PHMFlatBuffer::PhmIRefSupervisionCheckpoint* PhmSupervisionCheckpoint::iref() const
{
    return s_mockPhmSupervisionCheckpoint_p->iref();
}

// Mock of class PHMFlatBuffer::PhmAliveSupervision

class MockPhmAliveSupervision : public PHMFlatBuffer::PhmAliveSupervision
{
public:
    MockPhmAliveSupervision() : PHMFlatBuffer::PhmAliveSupervision()
    {
    }
    MOCK_METHOD((const ara::core::String*), ruleContextKey, (), (const));
    MOCK_METHOD((double), aliveReferenceCycle, (), (const));
    MOCK_METHOD((uint32_t), minAliveIndications, (), (const));
    MOCK_METHOD((uint32_t), maxAliveIndications, (), (const));
    MOCK_METHOD((uint32_t), isMinCheckDisabled, (), (const));
    MOCK_METHOD((uint32_t), isMaxCheckDisabled, (), (const));
    MOCK_METHOD((uint32_t), refCheckPointIndex, (), (const));
    MOCK_METHOD((uint32_t), failedSupervisionCyclesTolerance, (), (const));
    MOCK_METHOD((uint32_t), refProcessIndex, (), (const));
    MOCK_METHOD((const PHMFlatBuffer::PhmSupervisionCheckpoint*), infoCheckpoint, (), (const));
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::PhmRefFunctionGroupStates*>*), refFunctionGroupStates, (),
                (const));
};

static MockPhmAliveSupervision* s_MockPhmAliveSupervision_p;

const ara::core::String* PHMFlatBuffer::PhmAliveSupervision::ruleContextKey() const
{
    return s_MockPhmAliveSupervision_p->ruleContextKey();
}

double PHMFlatBuffer::PhmAliveSupervision::aliveReferenceCycle() const
{
    return s_MockPhmAliveSupervision_p->aliveReferenceCycle();
}

uint32_t PHMFlatBuffer::PhmAliveSupervision::minAliveIndications() const
{
    return s_MockPhmAliveSupervision_p->minAliveIndications();
}

uint32_t PHMFlatBuffer::PhmAliveSupervision::maxAliveIndications() const
{
    return s_MockPhmAliveSupervision_p->maxAliveIndications();
}

bool PHMFlatBuffer::PhmAliveSupervision::isMinCheckDisabled() const
{
    return s_MockPhmAliveSupervision_p->isMinCheckDisabled();
}

bool PHMFlatBuffer::PhmAliveSupervision::isMaxCheckDisabled() const
{
    return s_MockPhmAliveSupervision_p->isMaxCheckDisabled();
}

uint32_t PHMFlatBuffer::PhmAliveSupervision::refCheckPointIndex() const
{
    return s_MockPhmAliveSupervision_p->refCheckPointIndex();
}

uint32_t PHMFlatBuffer::PhmAliveSupervision::failedSupervisionCyclesTolerance() const
{
    return s_MockPhmAliveSupervision_p->failedSupervisionCyclesTolerance();
}

uint32_t PHMFlatBuffer::PhmAliveSupervision::refProcessIndex() const
{
    return s_MockPhmAliveSupervision_p->refProcessIndex();
}

const PHMFlatBuffer::PhmSupervisionCheckpoint* PHMFlatBuffer::PhmAliveSupervision::infoCheckpoint() const
{
    return s_MockPhmAliveSupervision_p->infoCheckpoint();
}

const ara::core::Vector<PHMFlatBuffer::PhmRefFunctionGroupStates*>*
PHMFlatBuffer::PhmAliveSupervision::refFunctionGroupStates() const
{
    return s_MockPhmAliveSupervision_p->refFunctionGroupStates();
}

// Mock of class PHMFlatBuffer::PhmLogicalSupervision

class MockPhmLogicalSupervision : public PHMFlatBuffer::PhmLogicalSupervision
{
public:
    MockPhmLogicalSupervision() : PHMFlatBuffer::PhmLogicalSupervision()
    {
    }
    MOCK_METHOD((const ara::core::String*), ruleContextKey, (), (const));
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::PhmLogicalCheckpoint*>*), checkpoints, (), (const));
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::PhmLogicalTransition*>*), transitions, (), (const));
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::PhmRefProcess*>*), refProcesses, (), (const));
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::PhmRefFunctionGroupStates*>*), refFunctionGroupStates, (),
                (const));
};

static MockPhmLogicalSupervision* s_MockPhmLogicalSupervision_p;

const ara::core::String* PHMFlatBuffer::PhmLogicalSupervision::ruleContextKey() const
{
    return s_MockPhmLogicalSupervision_p->ruleContextKey();
}

const ara::core::Vector<PHMFlatBuffer::PhmLogicalCheckpoint*>* PHMFlatBuffer::PhmLogicalSupervision::checkpoints() const
{
    return s_MockPhmLogicalSupervision_p->checkpoints();
}

const ara::core::Vector<PHMFlatBuffer::PhmLogicalTransition*>* PHMFlatBuffer::PhmLogicalSupervision::transitions() const
{
    return s_MockPhmLogicalSupervision_p->transitions();
}

const ara::core::Vector<PHMFlatBuffer::PhmRefProcess*>* PHMFlatBuffer::PhmLogicalSupervision::refProcesses() const
{
    return s_MockPhmLogicalSupervision_p->refProcesses();
}

const ara::core::Vector<PHMFlatBuffer::PhmRefFunctionGroupStates*>*
PHMFlatBuffer::PhmLogicalSupervision::refFunctionGroupStates() const
{
    return s_MockPhmLogicalSupervision_p->refFunctionGroupStates();
}

// Mock of class PHMFlatBuffer::PhmLogicalCheckpoint

class MockPhmLogicalCheckpoint : public PHMFlatBuffer::PhmLogicalCheckpoint
{
public:
    MockPhmLogicalCheckpoint() : PHMFlatBuffer::PhmLogicalCheckpoint()
    {
    }
    MOCK_METHOD((int32_t), ruleContextKey, (), (const));
    MOCK_METHOD((uint32_t), refCheckPointIndex, (), (const));
    MOCK_METHOD((bool), isInitial, (), (const));
    MOCK_METHOD((bool), isFinal, (), (const));
};

static MockPhmLogicalCheckpoint* s_MockPhmLogicalCheckpoint_p;

int32_t PHMFlatBuffer::PhmLogicalCheckpoint::ruleContextKey() const
{
    return s_MockPhmLogicalCheckpoint_p->ruleContextKey();
}

uint32_t PHMFlatBuffer::PhmLogicalCheckpoint::refCheckPointIndex() const
{
    return s_MockPhmLogicalCheckpoint_p->refCheckPointIndex();
}

bool PHMFlatBuffer::PhmLogicalCheckpoint::isInitial() const
{
    return s_MockPhmLogicalCheckpoint_p->isInitial();
}

bool PHMFlatBuffer::PhmLogicalCheckpoint::isFinal() const
{
    return s_MockPhmLogicalCheckpoint_p->isFinal();
}

// Mock of class PHMFlatBuffer::PhmLogicalTransition

class MockPhmLogicalTransition : public PHMFlatBuffer::PhmLogicalTransition
{
public:
    MockPhmLogicalTransition() : PHMFlatBuffer::PhmLogicalTransition()
    {
    }
    MOCK_METHOD((int32_t), ruleContextKey, (), (const));
    MOCK_METHOD((uint32_t), checkpointSourceIdx, (), (const));
    MOCK_METHOD((uint32_t), checkpointTargetIdx, (), (const));
};

static MockPhmLogicalTransition* s_MockPhmLogicalTransition_p;

int32_t PHMFlatBuffer::PhmLogicalTransition::ruleContextKey() const
{
    return s_MockPhmLogicalTransition_p->ruleContextKey();
}

uint32_t PHMFlatBuffer::PhmLogicalTransition::checkpointSourceIdx() const
{
    return s_MockPhmLogicalTransition_p->checkpointSourceIdx();
}

uint32_t PHMFlatBuffer::PhmLogicalTransition::checkpointTargetIdx() const
{
    return s_MockPhmLogicalTransition_p->checkpointTargetIdx();
}

// Mock of class PHMFlatBuffer::PhmDeadlineSupervision

class MockPhmDeadlineSupervision : public PHMFlatBuffer::PhmDeadlineSupervision
{
public:
    MockPhmDeadlineSupervision() : PHMFlatBuffer::PhmDeadlineSupervision()
    {
    }
    MOCK_METHOD((const ara::core::String*), ruleContextKey, (), (const));
    MOCK_METHOD((uint32_t), localDeadlineSupervisionIndex, (), (const));
    MOCK_METHOD((double), maxDeadline, (), (const));
    MOCK_METHOD((double), minDeadline, (), (const));
    MOCK_METHOD((uint32_t), refLocalSupervisionIndex, (), (const));
    MOCK_METHOD((const ara::core::String*), localSupervisionShortname, (), (const));
    MOCK_METHOD((uint32_t), refCheckpointTransitionIndex, (), (const));
    MOCK_METHOD((const PHMFlatBuffer::PhmCheckpointTransition*), checkpointTransition, (), (const));
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::PhmRefProcess*>*), refProcesses, (), (const));
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::PhmRefFunctionGroupStates*>*), refFunctionGroupStates, (),
                (const));
};

static MockPhmDeadlineSupervision* s_MockPhmDeadlineSupervision_p;

const ara::core::String* PHMFlatBuffer::PhmDeadlineSupervision::ruleContextKey() const
{
    return s_MockPhmDeadlineSupervision_p->ruleContextKey();
}

uint32_t PHMFlatBuffer::PhmDeadlineSupervision::localDeadlineSupervisionIndex() const
{
    return s_MockPhmDeadlineSupervision_p->localDeadlineSupervisionIndex();
}

double PHMFlatBuffer::PhmDeadlineSupervision::maxDeadline() const
{
    return s_MockPhmDeadlineSupervision_p->maxDeadline();
}

double PHMFlatBuffer::PhmDeadlineSupervision::minDeadline() const
{
    return s_MockPhmDeadlineSupervision_p->minDeadline();
}

uint32_t PHMFlatBuffer::PhmDeadlineSupervision::refLocalSupervisionIndex() const
{
    return s_MockPhmDeadlineSupervision_p->refLocalSupervisionIndex();
}

const ara::core::String* PHMFlatBuffer::PhmDeadlineSupervision::localSupervisionShortname() const
{
    return s_MockPhmDeadlineSupervision_p->localSupervisionShortname();
}

uint32_t PHMFlatBuffer::PhmDeadlineSupervision::refCheckpointTransitionIndex() const
{
    return s_MockPhmDeadlineSupervision_p->refCheckpointTransitionIndex();
}

const PHMFlatBuffer::PhmCheckpointTransition* PHMFlatBuffer::PhmDeadlineSupervision::checkpointTransition() const
{
    return s_MockPhmDeadlineSupervision_p->checkpointTransition();
}

const ara::core::Vector<PHMFlatBuffer::PhmRefProcess*>* PHMFlatBuffer::PhmDeadlineSupervision::refProcesses() const
{
    return s_MockPhmDeadlineSupervision_p->refProcesses();
}

const ara::core::Vector<PHMFlatBuffer::PhmRefFunctionGroupStates*>*
PHMFlatBuffer::PhmDeadlineSupervision::refFunctionGroupStates() const
{
    return s_MockPhmDeadlineSupervision_p->refFunctionGroupStates();
}

// Mock of class PHMFlatBuffer::PhmCheckpointTransition

class MockPhmCheckpointTransition : public PHMFlatBuffer::PhmCheckpointTransition
{
public:
    MockPhmCheckpointTransition() : PHMFlatBuffer::PhmCheckpointTransition()
    {
    }
    MOCK_METHOD((const ara::core::String*), ruleContextKey, (), (const));
    MOCK_METHOD((uint32_t), refSourceCPIndex, (), (const));
    MOCK_METHOD((uint32_t), refTargetCPIndex, (), (const));
    MOCK_METHOD((uint32_t), refLocalSupervisionIndex, (), (const));
    MOCK_METHOD((uint32_t), checkpointTransitionIndex, (), (const));
    MOCK_METHOD((const PHMFlatBuffer::PhmSupervisionCheckpoint*), source, (), (const));
    MOCK_METHOD((const PHMFlatBuffer::PhmSupervisionCheckpoint*), target, (), (const));
};

static MockPhmCheckpointTransition* s_MockPhmCheckpointTransition_p;

const ara::core::String* PHMFlatBuffer::PhmCheckpointTransition::ruleContextKey() const
{
    return s_MockPhmCheckpointTransition_p->ruleContextKey();
}

uint32_t PHMFlatBuffer::PhmCheckpointTransition::refSourceCPIndex() const
{
    return s_MockPhmCheckpointTransition_p->refSourceCPIndex();
}

uint32_t PHMFlatBuffer::PhmCheckpointTransition::refTargetCPIndex() const
{
    return s_MockPhmCheckpointTransition_p->refTargetCPIndex();
}

uint32_t PHMFlatBuffer::PhmCheckpointTransition::refLocalSupervisionIndex() const
{
    return s_MockPhmCheckpointTransition_p->refLocalSupervisionIndex();
}

uint32_t PHMFlatBuffer::PhmCheckpointTransition::checkpointTransitionIndex() const
{
    return s_MockPhmCheckpointTransition_p->checkpointTransitionIndex();
}

const PHMFlatBuffer::PhmSupervisionCheckpoint* PHMFlatBuffer::PhmCheckpointTransition::source() const
{
    return s_MockPhmCheckpointTransition_p->source();
}

const PHMFlatBuffer::PhmSupervisionCheckpoint* PHMFlatBuffer::PhmCheckpointTransition::target() const
{
    return s_MockPhmCheckpointTransition_p->target();
}

// Mock of class PHMFlatBuffer::PhmRefAliveSupervision

class MockPhmRefAliveSupervision : public PHMFlatBuffer::PhmRefAliveSupervision
{
public:
    MockPhmRefAliveSupervision() : PHMFlatBuffer::PhmRefAliveSupervision()
    {
    }
    MOCK_METHOD((int32_t), ruleContextKey, (), (const));
    MOCK_METHOD((uint32_t), refAliveSupervisionIdx, (), (const));
    MOCK_METHOD((const PHMFlatBuffer::PhmAliveSupervision*), refPhmAliveSupervision, (), (const));
};

static MockPhmRefAliveSupervision* s_MockPhmRefAliveSupervision_p;

int32_t PHMFlatBuffer::PhmRefAliveSupervision::ruleContextKey() const
{
    return s_MockPhmRefAliveSupervision_p->ruleContextKey();
}

uint32_t PHMFlatBuffer::PhmRefAliveSupervision::refAliveSupervisionIdx() const
{
    return s_MockPhmRefAliveSupervision_p->refAliveSupervisionIdx();
}

const PHMFlatBuffer::PhmAliveSupervision* PHMFlatBuffer::PhmRefAliveSupervision::refPhmAliveSupervision() const
{
    return s_MockPhmRefAliveSupervision_p->refPhmAliveSupervision();
}

// Mock of class PHMFlatBuffer::PhmRefDeadlineSupervision

class MockPhmRefDeadlineSupervision : public PHMFlatBuffer::PhmRefDeadlineSupervision
{
public:
    MockPhmRefDeadlineSupervision() : PHMFlatBuffer::PhmRefDeadlineSupervision()
    {
    }
    MOCK_METHOD((int32_t), ruleContextKey, (), (const));
    MOCK_METHOD((uint32_t), refDeadlineSupervisionIdx, (), (const));
    MOCK_METHOD((const PHMFlatBuffer::PhmDeadlineSupervision*), refPhmDeadlineSupervision, (), (const));
};

static MockPhmRefDeadlineSupervision* s_MockPhmRefDeadlineSupervision_p;

int32_t PHMFlatBuffer::PhmRefDeadlineSupervision::ruleContextKey() const
{
    return s_MockPhmRefDeadlineSupervision_p->ruleContextKey();
}

uint32_t PHMFlatBuffer::PhmRefDeadlineSupervision::refDeadlineSupervisionIdx() const
{
    return s_MockPhmRefDeadlineSupervision_p->refDeadlineSupervisionIdx();
}

const PHMFlatBuffer::PhmDeadlineSupervision* PHMFlatBuffer::PhmRefDeadlineSupervision::refPhmDeadlineSupervision() const
{
    return s_MockPhmRefDeadlineSupervision_p->refPhmDeadlineSupervision();
}

// Mock of class PHMFlatBuffer::PhmRefLogicalSupervision

class MockPhmRefLogicalSupervision : public PHMFlatBuffer::PhmRefLogicalSupervision
{
public:
    MockPhmRefLogicalSupervision() : PHMFlatBuffer::PhmRefLogicalSupervision()
    {
    }
    MOCK_METHOD((int32_t), ruleContextKey, (), (const));
    MOCK_METHOD((uint32_t), refLogicalSupervisionIdx, (), (const));
    MOCK_METHOD((const PHMFlatBuffer::PhmLogicalSupervision*), refPhmLogicalSupervision, (), (const));
};

static MockPhmRefLogicalSupervision* s_MockPhmRefLogicalSupervision_p;

int32_t PHMFlatBuffer::PhmRefLogicalSupervision::ruleContextKey() const
{
    return s_MockPhmRefLogicalSupervision_p->ruleContextKey();
}

uint32_t PHMFlatBuffer::PhmRefLogicalSupervision::refLogicalSupervisionIdx() const
{
    return s_MockPhmRefLogicalSupervision_p->refLogicalSupervisionIdx();
}

const PHMFlatBuffer::PhmLogicalSupervision* PHMFlatBuffer::PhmRefLogicalSupervision::refPhmLogicalSupervision() const
{
    return s_MockPhmRefLogicalSupervision_p->refPhmLogicalSupervision();
}

// Mock of class PHMFlatBuffer::PhmLocalSupervision

class MockPhmLocalSupervision : public PHMFlatBuffer::PhmLocalSupervision
{
public:
    MockPhmLocalSupervision() : PHMFlatBuffer::PhmLocalSupervision()
    {
    }
    MOCK_METHOD((const ara::core::String*), ruleContextKey, (), (const));
    MOCK_METHOD((uint32_t), localSupervisionIndex, (), (const));
    MOCK_METHOD((uint32_t), failedSupervisionCyclesTolerance, (), (const));
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::PhmRefAliveSupervision*>*), PhmRefAliveSupervision, (),
                (const));
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::PhmRefDeadlineSupervision*>*), PhmRefDeadlineSupervision, (),
                (const));
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::PhmRefLogicalSupervision*>*), PhmRefLogicalSupervision, (),
                (const));
};

static MockPhmLocalSupervision* s_MockPhmLocalSupervision_p;

const ara::core::String* PHMFlatBuffer::PhmLocalSupervision::ruleContextKey() const
{
    return s_MockPhmLocalSupervision_p->ruleContextKey();
}

uint32_t PHMFlatBuffer::PhmLocalSupervision::localSupervisionIndex() const
{
    return s_MockPhmLocalSupervision_p->localSupervisionIndex();
}

uint32_t PHMFlatBuffer::PhmLocalSupervision::failedSupervisionCyclesTolerance() const
{
    return s_MockPhmLocalSupervision_p->failedSupervisionCyclesTolerance();
}

const ara::core::Vector<PHMFlatBuffer::PhmRefAliveSupervision*>*
PHMFlatBuffer::PhmLocalSupervision::PhmRefAliveSupervision() const
{
    return s_MockPhmLocalSupervision_p->PhmRefAliveSupervision();
}

const ara::core::Vector<PHMFlatBuffer::PhmRefDeadlineSupervision*>*
PHMFlatBuffer::PhmLocalSupervision::PhmRefDeadlineSupervision() const
{
    return s_MockPhmLocalSupervision_p->PhmRefDeadlineSupervision();
}

const ara::core::Vector<PHMFlatBuffer::PhmRefLogicalSupervision*>*
PHMFlatBuffer::PhmLocalSupervision::PhmRefLogicalSupervision() const
{
    return s_MockPhmLocalSupervision_p->PhmRefLogicalSupervision();
}

// Mock of class PHMFlatBuffer::PhmGlobalSupervisionLocalRef

class MockPhmGlobalSupervisionLocalRef : public PHMFlatBuffer::PhmGlobalSupervisionLocalRef
{
public:
    MockPhmGlobalSupervisionLocalRef() : PHMFlatBuffer::PhmGlobalSupervisionLocalRef()
    {
    }
    MOCK_METHOD((int32_t), ruleContextKey, (), (const));
    MOCK_METHOD((uint32_t), refLocalSupervisionIndex, (), (const));
    MOCK_METHOD((const PHMFlatBuffer::PhmLocalSupervision*), localSupervision, (), (const));
};

static MockPhmGlobalSupervisionLocalRef* s_MockPhmGlobalSupervisionLocalRef_p;

int32_t PHMFlatBuffer::PhmGlobalSupervisionLocalRef::ruleContextKey() const
{
    return s_MockPhmGlobalSupervisionLocalRef_p->ruleContextKey();
}

uint32_t PHMFlatBuffer::PhmGlobalSupervisionLocalRef::refLocalSupervisionIndex() const
{
    return s_MockPhmGlobalSupervisionLocalRef_p->refLocalSupervisionIndex();
}

const PHMFlatBuffer::PhmLocalSupervision* PHMFlatBuffer::PhmGlobalSupervisionLocalRef::localSupervision() const
{
    return s_MockPhmGlobalSupervisionLocalRef_p->localSupervision();
}

// Mock of class PHMFlatBuffer::PhmGlobalSupervision

class MockPhmGlobalSupervision : public PHMFlatBuffer::PhmGlobalSupervision
{
public:
    MockPhmGlobalSupervision() : PHMFlatBuffer::PhmGlobalSupervision()
    {
    }
    MOCK_METHOD((const ara::core::String*), ruleContextKey, (), (const));
    MOCK_METHOD((uint32_t), globalSupervisionIndex, (), (const));
    MOCK_METHOD((uint32_t), expiredSupervisionCyclesTolerance, (), (const));
    MOCK_METHOD((double), supervisionCycle, (), (const));
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::PhmGlobalSupervisionLocalRef*>*), localSupervision, (),
                (const));
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::PhmRefProcess*>*), refProcesses, (), (const));
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::PhmRefFunctionGroupStatesGlobal*>*), refFunctionGroupStates, (),
                (const));
};

static MockPhmGlobalSupervision* s_MockPhmGlobalSupervision_p;

const ara::core::String* PHMFlatBuffer::PhmGlobalSupervision::ruleContextKey() const
{
    return s_MockPhmGlobalSupervision_p->ruleContextKey();
}

uint32_t PHMFlatBuffer::PhmGlobalSupervision::globalSupervisionIndex() const
{
    return s_MockPhmGlobalSupervision_p->globalSupervisionIndex();
}

uint32_t PHMFlatBuffer::PhmGlobalSupervision::expiredSupervisionCyclesTolerance() const
{
    return s_MockPhmGlobalSupervision_p->expiredSupervisionCyclesTolerance();
}

double PHMFlatBuffer::PhmGlobalSupervision::supervisionCycle() const
{
    return s_MockPhmGlobalSupervision_p->supervisionCycle();
}

const ara::core::Vector<PHMFlatBuffer::PhmGlobalSupervisionLocalRef*>*
PHMFlatBuffer::PhmGlobalSupervision::localSupervision() const
{
    return s_MockPhmGlobalSupervision_p->localSupervision();
}

const ara::core::Vector<PHMFlatBuffer::PhmRefProcess*>* PHMFlatBuffer::PhmGlobalSupervision::refProcesses() const
{
    return s_MockPhmGlobalSupervision_p->refProcesses();
}

const ara::core::Vector<PHMFlatBuffer::PhmRefFunctionGroupStatesGlobal*>*
PHMFlatBuffer::PhmGlobalSupervision::refFunctionGroupStates() const
{
    return s_MockPhmGlobalSupervision_p->refFunctionGroupStates();
}

// Mock of class PHMFlatBuffer::RecoveryNotification

class MockRecoveryNotification : public PHMFlatBuffer::RecoveryNotification
{
public:
    MockRecoveryNotification() : PHMFlatBuffer::RecoveryNotification()
    {
    }
    MOCK_METHOD((const ara::core::String*), ruleContextKey, (), (const));
    MOCK_METHOD((uint32_t), recoveryNotificationIndex, (), (const));
    MOCK_METHOD((const ara::core::String*), shortName, (), (const));
    MOCK_METHOD((uint32_t), recoveryNotificationRetry, (), (const));
    MOCK_METHOD((double), recoveryNotificationTimeout, (), (const));
    MOCK_METHOD((const ara::core::String*), functionGroupMetaModelIdentifier, (), (const));
    MOCK_METHOD((uint32_t), refHealthChannelIdx, (), (const));
    MOCK_METHOD((uint32_t), refGlobalSupervisionIndex, (), (const));
    MOCK_METHOD((const ara::core::String*), contextkeyIref, (), (const));
    MOCK_METHOD((bool), shouldFireWatchdog, (), (const));
};

static MockRecoveryNotification* s_MockRecoveryNotification_p;

const ara::core::String* PHMFlatBuffer::RecoveryNotification::ruleContextKey() const
{
    return s_MockRecoveryNotification_p->ruleContextKey();
}

uint32_t PHMFlatBuffer::RecoveryNotification::recoveryNotificationIndex() const
{
    return s_MockRecoveryNotification_p->recoveryNotificationIndex();
}

const ara::core::String* PHMFlatBuffer::RecoveryNotification::shortName() const
{
    return s_MockRecoveryNotification_p->shortName();
}

uint32_t PHMFlatBuffer::RecoveryNotification::recoveryNotificationRetry() const
{
    return s_MockRecoveryNotification_p->recoveryNotificationRetry();
}

double PHMFlatBuffer::RecoveryNotification::recoveryNotificationTimeout() const
{
    return s_MockRecoveryNotification_p->recoveryNotificationTimeout();
}

const ara::core::String* PHMFlatBuffer::RecoveryNotification::functionGroupMetaModelIdentifier() const
{
    return s_MockRecoveryNotification_p->functionGroupMetaModelIdentifier();
}

uint32_t PHMFlatBuffer::RecoveryNotification::refHealthChannelIdx() const
{
    return s_MockRecoveryNotification_p->refHealthChannelIdx();
}

uint32_t PHMFlatBuffer::RecoveryNotification::refGlobalSupervisionIndex() const
{
    return s_MockRecoveryNotification_p->refGlobalSupervisionIndex();
}

const ara::core::String* PHMFlatBuffer::RecoveryNotification::contextkeyIref() const
{
    return s_MockRecoveryNotification_p->contextkeyIref();
}

bool PHMFlatBuffer::RecoveryNotification::shouldFireWatchdog() const
{
    return s_MockRecoveryNotification_p->shouldFireWatchdog();
}

// Mock of class PHMFlatBuffer::PhmHealthChannel

class MockPhmHealthChannel : public PHMFlatBuffer::PhmHealthChannel
{
public:
    MockPhmHealthChannel() : PHMFlatBuffer::PhmHealthChannel()
    {
    }
    MOCK_METHOD((const ara::core::String*), ruleContextKey, (), (const));
    MOCK_METHOD((const ara::core::String*), kind, (), (const));
    MOCK_METHOD((const ara::core::String*), shortName, (), (const));
    MOCK_METHOD((bool), triggerWatchdogTimeout, (), (const));
    MOCK_METHOD((uint32_t), refGlobalSupervisionIndex, (), (const));
    MOCK_METHOD((uint32_t), healthChannelIndex, (), (const));
    MOCK_METHOD((const PHMFlatBuffer::RecoveryNotification*), recoveryNotification, (), (const));
};

static MockPhmHealthChannel* s_MockPhmHealthChannel_p;

const ara::core::String* PHMFlatBuffer::PhmHealthChannel::ruleContextKey() const
{
    return s_MockPhmHealthChannel_p->ruleContextKey();
}

const ara::core::String* PHMFlatBuffer::PhmHealthChannel::kind() const
{
    return s_MockPhmHealthChannel_p->kind();
}

const ara::core::String* PHMFlatBuffer::PhmHealthChannel::shortName() const
{
    return s_MockPhmHealthChannel_p->shortName();
}

bool PHMFlatBuffer::PhmHealthChannel::triggerWatchdogTimeout() const
{
    return s_MockPhmHealthChannel_p->triggerWatchdogTimeout();
}

uint32_t PHMFlatBuffer::PhmHealthChannel::refGlobalSupervisionIndex() const
{
    return s_MockPhmHealthChannel_p->refGlobalSupervisionIndex();
}

uint32_t PHMFlatBuffer::PhmHealthChannel::healthChannelIndex() const
{
    return s_MockPhmHealthChannel_p->healthChannelIndex();
}

const PHMFlatBuffer::RecoveryNotification* PHMFlatBuffer::PhmHealthChannel::recoveryNotification() const
{
    return s_MockPhmHealthChannel_p->recoveryNotification();
}

// Mock of class PHMFlatBuffer::PhmRecoveryNotificationToPPortPrototypeMapping

class MockPhmRecoveryNotificationToPPortPrototypeMapping
    : public PHMFlatBuffer::PhmRecoveryNotificationToPPortPrototypeMapping
{
public:
    MockPhmRecoveryNotificationToPPortPrototypeMapping() :
        PHMFlatBuffer::PhmRecoveryNotificationToPPortPrototypeMapping()
    {
    }
    MOCK_METHOD((const ara::core::Vector<PHMFlatBuffer::RecoveryNotification*>*), recoveryNotification, (), (const));
};

static MockPhmRecoveryNotificationToPPortPrototypeMapping* s_MockPhmRecoveryNotificationToPPortPrototypeMapping_p;

const ara::core::Vector<PHMFlatBuffer::RecoveryNotification*>*
PHMFlatBuffer::PhmRecoveryNotificationToPPortPrototypeMapping::recoveryNotification() const
{
    return s_MockPhmRecoveryNotificationToPPortPrototypeMapping_p->recoveryNotification();
}

}  // namespace PHMFlatBuffer

#endif  // MOCK_FLAT_BUFFER_HPP_INCLUDED
