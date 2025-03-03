/**
* @swcomponent UnitTest_component
* @{
* @file qnx_ipc_interface_mock.h
* @brief mock for qnx_ipc_interface
* @copyright (C) 2021 Robert Bosch GmbH.
*                The reproduction, distribution and utilization of this file as
*                well as the communication of its contents to others without express
*                authorization is prohibited. Offenders will be held liable for the
*                payment of damages. All rights reserved in the event of the grant
*                of a patent, utility model or design.
* @}
*/

#ifndef QNX_IPC_INTERFACE_MACK_H_
#define QNX_IPC_INTERFACE_MACK_H_

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "qnx_ipc_interfaces.h"
namespace bosch {
namespace hwmonitor {
namespace qnxinterface {

class qnx_ipc_interface_mock : public qnx_ipc_interface {
public:
    virtual ~qnx_ipc_interface_mock() = default;

    MOCK_METHOD1(w_ChannelCreate, int32_t (unsigned));
    MOCK_METHOD1(w_ChannelDestroy, int32_t (int32_t));
    MOCK_METHOD5(w_ConnectAttach, int32_t (unsigned, pid_t, int32_t, unsigned, int32_t));
    MOCK_METHOD5(w_ConnectAttach_r, int32_t (unsigned, pid_t, int32_t, unsigned, int32_t));
    MOCK_METHOD1(w_ConnectDetach, int32_t (int32_t));
    MOCK_METHOD1(w_ConnectDetach_r, int32_t (int32_t));
    MOCK_METHOD3(w_name_attach, name_attach_t * (dispatch_t *, const char *, unsigned ));
    MOCK_METHOD2(w_name_detach, int32_t(name_attach_t * attach,unsigned flags ));
    MOCK_METHOD2(w_name_open, int32_t (const char *, int32_t));
    MOCK_METHOD1(w_name_close, int32_t (int32_t));
    MOCK_METHOD2(w_MsgRegisterEvent, int32_t (struct sigevent *,int32_t));
    MOCK_METHOD4(w_MsgReceive, int32_t (int32_t, void *, int32_t, _msg_info * ));
    MOCK_METHOD4(w_MsgReceivePulse, int32_t (int32_t, void *, int32_t, _msg_info * ));
    MOCK_METHOD4(w_MsgReceivePulse_r, int32_t (int32_t, void *, int32_t, _msg_info * ));
    MOCK_METHOD4(w_MsgReply, int32_t (int32_t, int32_t, const void*, int32_t ));
    MOCK_METHOD5(w_MsgSend,  long (int32_t,const void*,size_t,void*,size_t));
    MOCK_METHOD4(w_MsgSendPulse, int32_t (int32_t, int32_t, int32_t, int32_t));
    MOCK_METHOD4(w_MsgSendPulse_r, int32_t (int32_t, int32_t, int32_t, int32_t));
    MOCK_METHOD4(w_mq_open, int32_t(const char*, int32_t, int32_t, struct mq_attr*));
    MOCK_METHOD1(w_mq_close, int32_t(mqd_t));
    MOCK_METHOD1(w_mq_unlink, int32_t(const char *));
    MOCK_METHOD0(w_siginit, int32_t());
    MOCK_METHOD2(w_MsgDeliverEvent, int32_t(int32_t, const struct sigevent*));
    MOCK_METHOD2(w_MsgError, int32_t(int32_t, int32_t));
    MOCK_METHOD4(w_mq_send, int32_t(mqd_t, const char *, size_t, uint32_t));
    MOCK_METHOD5(w_mq_timedsend, int32_t(mqd_t, const char *, size_t, uint32_t, const struct timespec *));
    MOCK_METHOD4(w_mq_receive, ssize_t(mqd_t, char *, size_t, uint32_t*));
    MOCK_METHOD5(w_mq_timedreceive, ssize_t(mqd_t, char*, size_t, uint32_t*, const struct timespec*));
    MOCK_METHOD2(w_mq_getattr, int32_t(mqd_t, struct mq_attr *));
    MOCK_METHOD5(w_MsgSendv_r, long(int32_t, const iov_t*, size_t, const iov_t*, size_t));
    MOCK_METHOD3(w_SETIOV, void(iov_t*, void*, size_t));
    MOCK_METHOD4(w_procmgr_value_notify_add, int32_t(unsigned, int32_t, uint64_t, const struct sigevent*));
    MOCK_METHOD1(w_procmgr_event_notify_delete,int32_t(const int32_t));
    MOCK_METHOD1(w_procmgr_value_current,uint64_t(int32_t));
};
}
}
}
#endif
