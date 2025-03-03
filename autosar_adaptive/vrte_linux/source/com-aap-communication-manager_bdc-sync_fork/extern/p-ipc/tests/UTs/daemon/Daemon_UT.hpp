#ifndef PIPC_UT_DAEMON_COMMON_HPP
#define PIPC_UT_DAEMON_COMMON_HPP

// Mockins
#include "mockins/pipc/network/Listener.hpp"
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/proc_reg/Server.hpp"
#include "mockins/pipc/psx/AccessControlList_Static.hpp"
#include "mockins/pipc/shmem/File.hpp"
#include "mockins/pipc/transport/MsgDispatcher.hpp"
// More mockins
#include "agents/pipc/transport/Runtime.hpp"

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

inline void registerProc(Daemon& daemon, const char* procName, uid_t procUid)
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

inline void sendRegisterProviderRequest(Daemon& daemon,
                                        ProcEntry* proc,
                                        session::ProviderId providerId,
                                        transport::Port providerPort,
                                        size_t segmentSize = 0UL)
{
    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::RegisterProviderRequest>(providerId,
                                                                                             providerPort,
                                                                                             segmentSize);

    auto* sdEntry = findEntry<SdEntry>(daemon.sdRegistry_, providerId);

    EXPECT_EQ(sdEntry->state, SdEntry::State::kFree);
    EXPECT_EQ(sdEntry->provider.isOffering, false);
    EXPECT_EQ(sdEntry->provider.segment.hasValue_, false);
    if (segmentSize > 0UL)
    {
        EXPECT_CALL(sdEntry->provider.segment.file_, create_(_, _, segmentSize, _)).WillOnce(Return(true));
    }

    daemon.receiveSdMessage(proc->socket, clientMsg);

    EXPECT_EQ(sdEntry->state, SdEntry::State::kRegistered);
    EXPECT_EQ(sdEntry->provider.isOffering, false);
    EXPECT_EQ(sdEntry->provider.segment.hasValue_, static_cast<bool>(segmentSize));
    EXPECT_EQ(sdEntry->provider.port, providerPort);
    EXPECT_EQ(sdEntry->provider.proc, proc);
}

inline void sendUnregisterProviderNotification(Daemon& daemon,
                                               ProcEntry* proc,
                                               session::ProviderId providerId,
                                               bool isOffering = false)
{
    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::UnregisterProviderNotification>(providerId);

    auto* sdEntry = findEntry<SdEntry>(daemon.sdRegistry_, providerId);

    EXPECT_EQ(sdEntry->state, SdEntry::State::kRegistered);
    EXPECT_EQ(sdEntry->provider.isOffering, isOffering);

    daemon.receiveSdMessage(proc->socket, clientMsg);

    EXPECT_EQ(sdEntry->state, SdEntry::State::kReserved);
    EXPECT_EQ(sdEntry->provider.isOffering, false);
}

inline void sendRegisterUserRequest(Daemon& daemon,
                                    ProcEntry* proc,
                                    session::ProviderId providerId,
                                    size_t segmentSize        = 0UL,
                                    uint16_t segmentSuffix    = 0,
                                    bool providerIsRegistered = false)
{
    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::RegisterUserRequest>(providerId,
                                                                                         segmentSize,
                                                                                         segmentSuffix);

    auto* sdEntry   = findEntry<SdEntry>(daemon.sdRegistry_, providerId);
    auto* userEntry = findEntry<SdUserEntry>(sdEntry->users, proc);

    if (providerIsRegistered)
    {
        EXPECT_EQ(sdEntry->state, SdEntry::State::kRegistered);
    }
    else
    {
        EXPECT_EQ(sdEntry->state, SdEntry::State::kFree);
    }
    EXPECT_EQ(userEntry->isRegistered, false);
    EXPECT_EQ(userEntry->isPending, false);
    EXPECT_EQ(sdEntry->userSegments.entries_[0].segment.hasValue_, false);
    if (segmentSize > 0UL)
    {
        EXPECT_CALL(sdEntry->userSegments.entries_[0].segment.file_, create_(_, _, segmentSize, _))
            .WillOnce(Return(true));
    }

    daemon.receiveSdMessage(proc->socket, clientMsg);

    if (providerIsRegistered)
    {
        EXPECT_EQ(sdEntry->state, SdEntry::State::kRegistered);
    }
    else
    {
        EXPECT_EQ(sdEntry->state, SdEntry::State::kReserved);
    }
    EXPECT_EQ(userEntry->isRegistered, true);
    EXPECT_EQ(sdEntry->userSegments.entries_[0].segment.hasValue_, static_cast<bool>(segmentSize));
}

inline void sendStopFindProviderNotification(Daemon& daemon,
                                             ProcEntry* proc,
                                             session::ProviderId providerId,
                                             bool startIsRegistered = true)
{
    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::StopFindProviderNotification>(providerId);

    auto* sdEntry   = findEntry<SdEntry>(daemon.sdRegistry_, providerId);
    auto* userEntry = findEntry<SdUserEntry>(sdEntry->users, proc);

    EXPECT_EQ(userEntry->isRegistered, startIsRegistered);

    daemon.receiveSdMessage(proc->socket, clientMsg);

    EXPECT_EQ(userEntry->isRegistered, false);
    EXPECT_EQ(userEntry->isPending, false);
}

inline void sendStartOfferNotification(Daemon& daemon,
                                       ProcEntry* proc,
                                       session::ProviderId providerId,
                                       bool initialState = false,
                                       bool afterState   = true)
{
    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::StartOfferNotification>(providerId);

    auto* sdEntry = findEntry<SdEntry>(daemon.sdRegistry_, providerId);

    EXPECT_EQ(sdEntry->provider.isOffering, initialState);

    daemon.receiveSdMessage(proc->socket, clientMsg);

    EXPECT_EQ(sdEntry->provider.isOffering, afterState);
}

inline void sendStopOfferNotification(Daemon& daemon,
                                      ProcEntry* proc,
                                      session::ProviderId providerId,
                                      bool initialState = true,
                                      bool afterState   = false)
{
    auto clientMsg = sd::ClientMsgs::CreateDatagram<sd::ClientMsgs::StopOfferNotification>(providerId);

    auto* sdEntry = findEntry<SdEntry>(daemon.sdRegistry_, providerId);

    EXPECT_EQ(sdEntry->provider.isOffering, initialState);

    daemon.receiveSdMessage(proc->socket, clientMsg);

    EXPECT_EQ(sdEntry->provider.isOffering, afterState);
}

inline void sendShutDownNotification(Daemon& daemon, ProcEntry* proc)
{
    EXPECT_EQ(proc->state, ProcEntry::State::kRunning);

    daemon.onDisconnectNotification(proc->pid);

    EXPECT_EQ(proc->state, ProcEntry::State::kTerminated);
}
} // namespace daemon_ut
} // namespace test

#endif
