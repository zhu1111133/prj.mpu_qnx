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

#ifndef PIPC_QNX_MOCK_MOCK_QNX_HPP
#define PIPC_QNX_MOCK_MOCK_QNX_HPP
#include <gmock/gmock.h>
#include <sys/dispatch.h>
#include <sys/neutrino.h>

namespace pipc
{
namespace qnx
{
namespace mock
{
class Mock_Qnx
{
public:
    // sys/dispatch.h
    MOCK_METHOD(name_attach_t*, name_attach, (dispatch_t * dpp, const char* path, unsigned flags));
    MOCK_METHOD(int, name_detach, (name_attach_t * attach, unsigned flags));
    MOCK_METHOD(int, name_open, (const char* name, int flags));
    MOCK_METHOD(int, name_close, (int fd));

    // sys/neutrino.h
    MOCK_METHOD(int, ConnectAttach_r, (_Uint32t __nd, pid_t __pid, int __chid, unsigned __index, int __flags));
    MOCK_METHOD(int, ConnectDetach, (int __coid));
    MOCK_METHOD(long, MsgSend_r, (int __coid, const void* __smsg, _Sizet __sbytes, void* __rmsg, _Sizet __rbytes));
    MOCK_METHOD(int, MsgReceive_r, (int __chid, void* __msg, _Sizet __bytes, struct _msg_info* __info));
    MOCK_METHOD(int, MsgReply, (int __rcvid, long __status, const void* __msg, _Sizet __bytes));
    MOCK_METHOD(int, MsgError, (int __rcvid, int __err));
};

} // namespace mock
} // namespace qnx
} // namespace pipc

#endif
