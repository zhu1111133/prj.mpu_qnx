//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_UT_DAEMON_COMMON_HPP
#define PIPC_UT_DAEMON_COMMON_HPP

// Mockins
// clang-format off
// order of mockins is important
#include "mockins/pipc/network/Listener.hpp"
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/utils/ErrorHandler.hpp"
#include "mockins/pipc/proc_reg/Server.hpp"
#include "mockins/pipc/psx/AccessControlList_Static.hpp"
#include "mockins/pipc/shmem/File.hpp"
#include "mockins/pipc/transport/MsgDispatcher.hpp"
// clang-format on
// More mockins
#include "agents/pipc/transport/Runtime.hpp"
#include "pipc/ReturnCode.hpp"

#include <cstdint>
#include <string>

#define private public
#define protected public
#include "pipc/daemon/Daemon.hpp"
#undef protected
#undef private

#include <gtest/gtest.h>

using namespace pipc;
using namespace daemon;
using namespace ::testing;

namespace test
{
namespace daemon_ut
{
class DaemonFailingGrant final : public DaemonBase
{
    using DaemonBase::DaemonBase;

    bool checkRegisterProviderRequestGranted(uid_t, pipc::session::ProviderId) override
    {
        return false;
    }

    bool checkRegisterUserRequestGranted(uid_t, pipc::session::ProviderId) override
    {
        return false;
    }
};

struct RegisterProviderSettings
{
    SdEntry::State expectedInitialState{SdEntry::State::kFree};
    SdEntry::State expectedFinalState{SdEntry::State::kRegistered};
    size_t segmentSize{0UL};
    uint16_t expectedInitialSegmentIdx{InvalidSegmentIdx};
    uint16_t expectedSegmentIdx{InvalidSegmentIdx};
    bool segmentCreateSuccess{true};
    bool addPermissionSuccess{true};
    uint32_t expectedNumberOfTrySends{1U};
};

struct UnregisterProviderSettings
{
    std::vector<ProcEntry*> expectedRegisteredUsers{};
    bool isRegistered{true};
    bool isOffering{false};
    uint16_t segmentIdx = InvalidSegmentIdx;
};

struct RegisterUserSettings
{
    SdEntry::State expectedInitialState{SdEntry::State::kFree};
    SdEntry::State expectedFinalState{SdEntry::State::kReserved};
    size_t segmentSize{0UL};
    uint16_t segmentSuffix{0U};
    bool initialIsRegistered{false};
    bool initialIsPending{false};
    bool finalIsRegistered{true};
    bool finalIsPending{true};
    uint16_t expectedInitialSegmentIdx{InvalidSegmentIdx};
    uint16_t expectedSegmentIdx{InvalidSegmentIdx};
    uint16_t expectUserIndex{0};
    bool segmentCreateSuccess{true};
    bool addPermissionSuccess{true};
    uint32_t expectedNumberOfTrySends{1U};
    int16_t procPairIndex{-1};
    bool txIsDirty{false};
    bool rxIsDirty{false};
};

struct TestProcPairSettings
{
    size_t providerSegmentSize{0UL};
    size_t userSegmentSize{0UL};
    bool startOffer{false};
    bool userPermissionShouldFail{false};
    bool providerPermissionShouldFail{false};
};

template<typename RetType, typename ListType, typename KeyType>
RetType* findEntry(ListType& entryList, const KeyType& key)
{
    RetType* entry = entryList.find(key);
    if (entry == nullptr)
    {
        entry = entryList.end();
    }
    return entry;
}

inline void registerProc(DaemonBase& daemon, const char* procName, uid_t procUid)
{
    proc_reg::ClientMsg msg;
    strcpy(msg.procIdentifier, procName);
    static_cast<void>(procUid);
    // msg.uid = procUid;

    auto* procEntry = daemon.procRegistry_.begin();

    for (; procEntry != daemon.procRegistry_.end(); procEntry++)
    {
        if (procEntry->name == procName)
        {
            break;
        }
    }

    proc_reg::ClientInfo clientInfo{msg.procIdentifier, procUid, static_cast<int>(procUid)};
    proc_reg::ServerMsg reply;

    EXPECT_CALL(procEntry->listener, start);

    daemon.onConnectionRequest(clientInfo, reply);
    ASSERT_EQ(reply.id, proc_reg::ServerMsg::Id::kRegisterAck);

    EXPECT_EQ(procEntry->state, ProcEntry::State::kRunning);
}

inline void fillSDRegistry(DaemonBase& daemon)
{
    for (auto i = 0U; i < PIPC_DAEMON_MAX_SERVICE_COMPONENTS; ++i)
    {
        session::ProviderId dummyId{i, 0, 0};
        EXPECT_NE(daemon.sdRegistry_.get(dummyId), nullptr);
    }
}

inline void sendRegisterProviderRequest(DaemonBase& daemon,
                                        ProcEntry* proc,
                                        session::ProviderId providerId,
                                        transport::Port providerPort,
                                        const RegisterProviderSettings& settings = {})
{
    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::RegisterProviderRequest>(providerId,
                                                                                             providerPort,
                                                                                             settings.segmentSize);

    auto* sdEntry = findEntry<SdEntry>(daemon.sdRegistry_, providerId);

    EXPECT_EQ(sdEntry->state, settings.expectedInitialState);
    EXPECT_EQ(sdEntry->provider.isOffering, false);
    EXPECT_EQ(sdEntry->provider.segmentIdx, settings.expectedInitialSegmentIdx);
    if (settings.segmentSize > 0UL)
    {
        if (!settings.addPermissionSuccess)
        {
            EXPECT_CALL(daemon.segments_[settings.expectedSegmentIdx].file_, close());
            EXPECT_CALL(daemon.segments_[settings.expectedSegmentIdx].file_, unlink());
        }
        EXPECT_CALL(daemon.segments_[settings.expectedSegmentIdx].file_, create_(_, _, settings.segmentSize, _))
            .WillOnce(Return(settings.segmentCreateSuccess));
        EXPECT_CALL(daemon.segments_[settings.expectedSegmentIdx].file_, getFd).Times(settings.segmentCreateSuccess);
    }

    EXPECT_CALL(proc->socket, trySend_).Times(settings.expectedNumberOfTrySends);
    daemon.receiveSdMessage(proc->socket, clientMsg);

    EXPECT_EQ(sdEntry->state, settings.expectedFinalState);
    EXPECT_EQ(sdEntry->provider.isOffering, false);
    if (settings.segmentCreateSuccess && settings.addPermissionSuccess && settings.segmentSize > 0UL)
    {
        EXPECT_EQ(sdEntry->provider.segmentIdx, settings.expectedSegmentIdx);
    }
    else
    {
        EXPECT_EQ(sdEntry->provider.segmentIdx, InvalidSegmentIdx);
    }

    if (!settings.segmentCreateSuccess || !settings.addPermissionSuccess)
    {
        EXPECT_EQ(sdEntry->provider.port, 0);
        EXPECT_EQ(sdEntry->provider.proc, nullptr);
    }
    else
    {
        EXPECT_EQ(sdEntry->provider.port, providerPort);
        EXPECT_EQ(sdEntry->provider.proc, proc);
    }
}

inline void sendUnregisterProviderNotification(DaemonBase& daemon,
                                               ProcEntry* proc,
                                               session::ProviderId providerId,
                                               const UnregisterProviderSettings& settings = {})
{
    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::UnregisterProviderNotification>(providerId);

    auto* sdEntry = findEntry<SdEntry>(daemon.sdRegistry_, providerId);

    EXPECT_EQ(sdEntry->state, settings.isRegistered ? SdEntry::State::kRegistered : SdEntry::State::kFree);
    EXPECT_EQ(sdEntry->provider.isOffering, settings.isOffering);
    if (settings.segmentIdx != InvalidSegmentIdx)
    {
        EXPECT_CALL(daemon.segments_[settings.segmentIdx].file_, close);
        EXPECT_CALL(daemon.segments_[settings.segmentIdx].file_, unlink);
    }

    for (auto* userProc : settings.expectedRegisteredUsers)
    {
        EXPECT_CALL(userProc->socket, trySend_).Times(1);
    }

    daemon.receiveSdMessage(proc->socket, clientMsg);

    EXPECT_EQ(sdEntry->state, settings.isRegistered ? SdEntry::State::kReserved : SdEntry::State::kFree);
    EXPECT_EQ(sdEntry->provider.isOffering, false);
    if (settings.segmentIdx != InvalidSegmentIdx)
    {
        EXPECT_EQ(sdEntry->provider.segmentIdx, InvalidSegmentIdx);
    }
}

inline void sendRegisterUserRequest(DaemonBase& daemon,
                                    ProcEntry* proc,
                                    session::ProviderId providerId,
                                    const RegisterUserSettings& settings = {})
{
    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::RegisterUserRequest>(providerId,
                                                                                         settings.segmentSize,
                                                                                         settings.segmentSuffix);

    auto* sdEntry   = findEntry<SdEntry>(daemon.sdRegistry_, providerId);
    auto* userEntry = findEntry<SdUserEntry>(sdEntry->userProcs, proc);

    EXPECT_EQ(sdEntry->state, settings.expectedInitialState);
    EXPECT_EQ(userEntry->isRegistered, settings.initialIsRegistered);
    EXPECT_EQ(userEntry->isPending, settings.initialIsPending);
    if (settings.segmentSize > 0UL)
    {
        if (!settings.addPermissionSuccess)
        {
            EXPECT_CALL(daemon.segments_[settings.expectedSegmentIdx].file_, close());
            EXPECT_CALL(daemon.segments_[settings.expectedSegmentIdx].file_, unlink());
        }
        EXPECT_CALL(daemon.segments_[settings.expectedSegmentIdx].file_, create_(_, _, settings.segmentSize, _))
            .WillOnce(Return(settings.segmentCreateSuccess));
        EXPECT_CALL(daemon.segments_[settings.expectedSegmentIdx].file_, getFd).Times(settings.segmentCreateSuccess);
    }

    EXPECT_CALL(proc->socket, trySend_).Times(settings.expectedNumberOfTrySends).RetiresOnSaturation();

    if (settings.procPairIndex != -1)
    {
        if (daemon.procSocketRegistry_.entries_[settings.procPairIndex].procs.p0ConnectionState
            == ProcEntryPair::ConnectionState::kNotConnected)
        {
            EXPECT_CALL(daemon.procSocketRegistry_.entries_[settings.procPairIndex].socket, isTxDirty)
                .WillOnce(Return(settings.txIsDirty));
            if (!settings.txIsDirty)
            {
                EXPECT_CALL(daemon.procSocketRegistry_.entries_[settings.procPairIndex].socket, resetTxChannel);
            }
        }

        if (daemon.procSocketRegistry_.entries_[settings.procPairIndex].procs.p1ConnectionState
                == ProcEntryPair::ConnectionState::kNotConnected
            && !settings.txIsDirty)
        {
            EXPECT_CALL(daemon.procSocketRegistry_.entries_[settings.procPairIndex].socket, isRxDirty)
                .WillOnce(Return(settings.rxIsDirty));
            if (!settings.rxIsDirty)
            {
                EXPECT_CALL(daemon.procSocketRegistry_.entries_[settings.procPairIndex].socket, resetRxChannel);
            }
        }
    }

    daemon.receiveSdMessage(proc->socket, clientMsg);

    if (settings.segmentCreateSuccess && settings.addPermissionSuccess && settings.segmentSize > 0UL)
    {
        EXPECT_EQ(sdEntry->userSegments.entries_[settings.expectUserIndex].segmentIdx, settings.expectedSegmentIdx);
        EXPECT_EQ(sdEntry->userSegments.entries_[settings.expectUserIndex].proc, proc);
    }
    else
    {
        EXPECT_EQ(sdEntry->userSegments.entries_[settings.expectUserIndex].segmentIdx, InvalidSegmentIdx);
    }

    EXPECT_EQ(sdEntry->state, settings.expectedFinalState);
    EXPECT_EQ(userEntry->isRegistered, settings.finalIsRegistered);
    EXPECT_EQ(userEntry->isPending, settings.finalIsPending);
}

inline void sendStopFindProviderNotification(DaemonBase& daemon,
                                             ProcEntry* proc,
                                             session::ProviderId providerId,
                                             bool startIsRegistered = true)
{
    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::StopFindProviderNotification>(providerId);

    auto* sdEntry   = findEntry<SdEntry>(daemon.sdRegistry_, providerId);
    auto* userEntry = findEntry<SdUserEntry>(sdEntry->userProcs, proc);

    EXPECT_EQ(userEntry->isRegistered, startIsRegistered);

    daemon.receiveSdMessage(proc->socket, clientMsg);

    EXPECT_EQ(userEntry->isRegistered, false);
    EXPECT_EQ(userEntry->isPending, false);
}

inline void sendStartOfferNotification(DaemonBase& daemon,
                                       ProcEntry* proc,
                                       session::ProviderId providerId,
                                       std::vector<ProcEntry*> expectedRegisteredUsers = {},
                                       bool initialState                               = false,
                                       bool afterState                                 = true,
                                       bool socketConnectSuccess                       = true)
{
    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::StartOfferNotification>(providerId);

    auto* sdEntry = findEntry<SdEntry>(daemon.sdRegistry_, providerId);

    EXPECT_EQ(sdEntry->provider.isOffering, initialState);

    if (socketConnectSuccess)
    {
        for (auto* userProc : expectedRegisteredUsers)
        {
            EXPECT_CALL(userProc->socket, trySend_).Times(1);
        }
    }

    daemon.receiveSdMessage(proc->socket, clientMsg);

    EXPECT_EQ(sdEntry->provider.isOffering, afterState);
}

inline void sendStopOfferNotification(DaemonBase& daemon,
                                      ProcEntry* proc,
                                      session::ProviderId providerId,
                                      std::vector<ProcEntry*> expectedRegisteredUsers = {},
                                      bool initialState                               = true,
                                      bool afterState                                 = false)
{
    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::StopOfferNotification>(providerId);

    auto* sdEntry = findEntry<SdEntry>(daemon.sdRegistry_, providerId);

    EXPECT_EQ(sdEntry->provider.isOffering, initialState);

    for (auto* userProc : expectedRegisteredUsers)
    {
        EXPECT_CALL(userProc->socket, trySend_).Times(1);
    }

    daemon.receiveSdMessage(proc->socket, clientMsg);

    EXPECT_EQ(sdEntry->provider.isOffering, afterState);
}

inline void sendShutDownNotification(DaemonBase& daemon,
                                     ProcEntry* proc,
                                     std::vector<ProcEntry*> expectedRegisteredUsers = {})
{
    EXPECT_EQ(proc->state, ProcEntry::State::kRunning);

    for (auto* userProc : expectedRegisteredUsers)
    {
        EXPECT_CALL(userProc->socket, trySend_).Times(1);
    }

    daemon.onDisconnectNotification(proc->pid);

    EXPECT_EQ(proc->state, ProcEntry::State::kTerminated);
}

inline void sendThreadPoolSizeNotification(DaemonBase& daemon, ProcEntry* proc, uint8_t threadPoolSize)
{
    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::ThreadPoolSizeNotification>(threadPoolSize);
    daemon.receiveSdMessage(proc->socket, clientMsg);

    EXPECT_EQ(proc->threadPoolSize, threadPoolSize);
}
} // namespace daemon_ut
} // namespace test

#endif
