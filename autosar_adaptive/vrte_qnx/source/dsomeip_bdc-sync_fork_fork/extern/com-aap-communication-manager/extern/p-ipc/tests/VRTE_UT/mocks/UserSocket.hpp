//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#define private public
#define protected public
#include "pipc/pimp/Socket.hpp"
#undef private
#undef protected

using namespace pipc;
using namespace pimp;

using SocketNotifier   = pimp::Socket<PIPC_NETWORK_MAX_PAYLOAD_SIZE, PIPC_NETWORK_QUEUE_SIZE, true>;
using SocketNoNotifier = pimp::Socket<PIPC_NETWORK_MAX_PAYLOAD_SIZE, PIPC_NETWORK_QUEUE_SIZE, false>;
class UserSocket
{
public:
    const char* name{"MySocket"};
    uint64_t tmp;
    uint64_t val;
    const uint64_t val_ = 0;
    SocketNotifier trueNotifierSocket;
    SocketNoNotifier falseNotifierSocket;

    UserSocket()
    {
    }

    size_t user_capacity()
    {
        return trueNotifierSocket.capacity();
    }

    // Functions for pimp::SOcket with HasNotifier==true
    int user_getFdConst() const
    {
        return trueNotifierSocket.getFd();
    }

    int user_getFdNonConst()
    {
        return trueNotifierSocket.getFd();
    }

    utils::StringView user_getNameConst() const
    {
        return trueNotifierSocket.getName();
    }

    utils::StringView user_getNameNonConst()
    {
        return trueNotifierSocket.getName();
    }

    ConnectionMode user_getConnectionModeConst() const
    {
        return trueNotifierSocket.getConnectionMode();
    }

    ConnectionMode user_getConnectionModeNonConst()
    {
        return trueNotifierSocket.getConnectionMode();
    }

    bool user_getOverflowFlagDefault()
    {
        return trueNotifierSocket.getOverflowFlag();
    }

    bool user_getOverflowFlagNonDefault(bool reset)
    {
        return trueNotifierSocket.getOverflowFlag(reset);
    }

    ReturnCode user_createDefault(const char* name)
    {
        return trueNotifierSocket.create(name);
    }

    ReturnCode user_createNonDefault(const char* name, mode_t mode)
    {
        return trueNotifierSocket.create(name, mode);
    }

    ReturnCode user_connectDefault(const char* name)
    {
        return trueNotifierSocket.connect(name);
    }

    ReturnCode user_connectNonDefault(const char* name, ConnectionMode mode)
    {
        return trueNotifierSocket.connect(name, mode);
    }

    ReturnCode user_close()
    {
        return trueNotifierSocket.close();
    }

    ReturnCode user_tryReceive()
    {
        return trueNotifierSocket.tryReceive(tmp);
    }

    ReturnCode user_tryPeek()
    {
        auto valPtr = &val;
        return trueNotifierSocket.tryPeek(valPtr);
    }

    ReturnCode user_tryPop()
    {
        return trueNotifierSocket.tryPop();
    }

    bool user_isHalfFullConst() const
    {
        return trueNotifierSocket.isHalfFull();
    }

    bool user_isHalfFullNonConst()
    {
        return trueNotifierSocket.isHalfFull();
    }

    ReturnCode user_trySendConst()
    {
        return trueNotifierSocket.trySend(val_);
    }

    ReturnCode user_trySendNonConst()
    {
        return trueNotifierSocket.trySend(val);
    }

    ReturnCode user_trySendEmplace()
    {
        return trueNotifierSocket.trySendEmplace<size_t>(42U);
    }

    void user_wait()
    {
        trueNotifierSocket.wait();
    }

    void user_notifySelf()
    {
        trueNotifierSocket.notifySelf();
    }

    // Functions for pimp::Socket with HasNotifier==false
    int user_getFdConst_false() const
    {
        return falseNotifierSocket.getFd();
    }

    int user_getFdNonConst_false()
    {
        return falseNotifierSocket.getFd();
    }

    utils::StringView user_getNameConst_false() const
    {
        return falseNotifierSocket.getName();
    }

    utils::StringView user_getNameNonConst_false()
    {
        return falseNotifierSocket.getName();
    }

    ConnectionMode user_getConnectionModeConst_false() const
    {
        return falseNotifierSocket.getConnectionMode();
    }

    ConnectionMode user_getConnectionModeNonConst_false()
    {
        return falseNotifierSocket.getConnectionMode();
    }

    bool user_getOverflowFlagDefault_false()
    {
        return falseNotifierSocket.getOverflowFlag();
    }

    bool user_getOverflowFlagNonDefault_false(bool reset)
    {
        return falseNotifierSocket.getOverflowFlag(reset);
    }

    ReturnCode user_createDefault_false(const char* name)
    {
        return falseNotifierSocket.create(name);
    }

    ReturnCode user_createNonDefault_false(const char* name, mode_t mode)
    {
        return falseNotifierSocket.create(name, mode);
    }

    ReturnCode user_connectDefault_false(const char* name)
    {
        return falseNotifierSocket.connect(name);
    }

    ReturnCode user_connectNonDefault_false(const char* name, ConnectionMode mode)
    {
        return falseNotifierSocket.connect(name, mode);
    }

    ReturnCode user_close_false()
    {
        return falseNotifierSocket.close();
    }

    ReturnCode user_tryReceive_false()
    {
        return falseNotifierSocket.tryReceive(tmp);
    }

    ReturnCode user_tryPeek_false()
    {
        auto valPtr = &val;
        return falseNotifierSocket.tryPeek(valPtr);
    }

    ReturnCode user_tryPop_false()
    {
        return falseNotifierSocket.tryPop();
    }

    bool user_isHalfFullConst_false() const
    {
        return falseNotifierSocket.isHalfFull();
    }

    bool user_isHalfFullNonConst_false()
    {
        return falseNotifierSocket.isHalfFull();
    }

    ReturnCode user_trySendConst_false()
    {
        return falseNotifierSocket.trySend(val_);
    }

    ReturnCode user_trySendNonConst_false()
    {
        return falseNotifierSocket.trySend(val);
    }

    ReturnCode user_trySendEmplace_false()
    {
        return falseNotifierSocket.trySendEmplace<size_t>(42U);
    }
};
