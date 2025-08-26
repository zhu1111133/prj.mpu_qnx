// Mocks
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

#include "mocks/pipc/qnx/sys/Mock_Qnx.hpp"

#include <memory>

static pipc::qnx::mock::Mock_Qnx* MockQnx;

// sys/dispatch.h
inline name_attach_t* Stub_name_attach(dispatch_t* dpp, const char* path, unsigned flags)
{
    return MockQnx->name_attach(dpp, path, flags);
}

inline int Stub_name_detach(name_attach_t* attach, unsigned flags)
{
    return MockQnx->name_detach(attach, flags);
}

inline int Stub_name_open(const char* name, int flags)
{
    return MockQnx->name_open(name, flags);
}

inline int Stub_name_close(int fd)
{
    return MockQnx->name_close(fd);
}

// sys/neutrino.h
inline int Stub_ConnectAttach_r(_Uint32t __nd, pid_t __pid, int __chid, unsigned __index, int __flags)
{
    return MockQnx->ConnectAttach_r(__nd, __pid, __chid, __index, __flags);
}

inline int Stub_ConnectDetach(int __coid)
{
    return MockQnx->ConnectDetach(__coid);
}

inline long Stub_MsgSend_r(int __coid, const void* __smsg, _Sizet __sbytes, void* __rmsg, _Sizet __rbytes)
{
    return MockQnx->MsgSend_r(__coid, __smsg, __sbytes, __rmsg, __rbytes);
}

inline int Stub_MsgReceive_r(int __chid, void* __msg, _Sizet __bytes, struct _msg_info* __info)
{
    return MockQnx->MsgReceive_r(__chid, __msg, __bytes, __info);
}

inline int Stub_MsgReply(int __rcvid, long __status, const void* __msg, _Sizet __bytes)
{
    return MockQnx->MsgReply(__rcvid, __status, __msg, __bytes);
}

inline int Stub_MsgError(int __rcvid, int __err)
{
    return MockQnx->MsgError(__rcvid, __err);
}
