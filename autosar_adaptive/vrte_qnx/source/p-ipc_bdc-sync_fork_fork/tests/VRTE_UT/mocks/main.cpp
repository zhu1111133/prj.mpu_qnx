//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023-2024, ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "UserMappedPtr.hpp"
#include "UserSocket.hpp"

int main()
{
    // Functions for pimp::Socket
    UserSocket socket;

    socket.user_getFdConst();
    socket.user_getFdNonConst();
    socket.user_getNameConst();
    socket.user_getNameNonConst();
    socket.user_getConnectionModeConst();
    socket.user_getConnectionModeNonConst();
    socket.user_isHalfFullConst();
    socket.user_isHalfFullNonConst();
    socket.user_getOverflowFlagDefault();
    socket.user_getOverflowFlagNonDefault(true);
    socket.user_createDefault("MySocket");
    socket.user_createNonDefault("MySocket", 0);
    socket.user_connectDefault("MySocket");
    socket.user_connectNonDefault("MySocket", ConnectionMode::kStraight);
    socket.user_close();
    socket.user_tryReceive();
    socket.user_tryPeek();
    socket.user_tryPop();
    socket.user_trySendConst();
    socket.user_trySendNonConst();
    socket.user_isHalfFullConst();
    socket.user_isHalfFullNonConst();
    socket.user_trySendEmplace();
    socket.user_wait();
    socket.user_notifySelf();

    // Functions for shmem::MappedPtr
    UserMappedPtr usermappedPtr;
    usermappedPtr.user_createNameFlagSize();
    usermappedPtr.user_createNameFlag();
    usermappedPtr.user_getConst();
    usermappedPtr.user_getNonConst();
    usermappedPtr.user_getFdConst();
    usermappedPtr.user_getFdNonConst();
    usermappedPtr.user_init(static_cast<utils::StringView>("MyPointer"));
    usermappedPtr.user_open();
    usermappedPtr.user_operatorArrowConst();
    usermappedPtr.user_operatorArrowNonConst();
    usermappedPtr.user_operatorStarConst();
    usermappedPtr.user_operatorStarNonConst();

    return 0;
}
