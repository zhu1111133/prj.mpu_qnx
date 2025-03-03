/**
* @swcomponent qnxinterface_Component
* @{
* @file qnx_ipc_interfaces.h
* @brief This header file declares interface (abstract class) qnx_ipc_interface,
*        class qnx_ipc_interface_impl. Public methods of
*        class qnx_ipc_interface_impl are wrappers of QNX IPC related APIs
* @copyright (C) 2021 Robert Bosch GmbH.
*                The reproduction, distribution and utilization of this file as
*                well as the communication of its contents to others without express
*                authorization is prohibited. Offenders will be held liable for the
*                payment of damages. All rights reserved in the event of the grant
*                of a patent, utility model or design.
* @}
*/

#ifndef H_QNX_IPC_INTERFACES_H
#define H_QNX_IPC_INTERFACES_H /*PRQA S 5003 EOF*/

//#include <ctime> /*PRQA S 1014 ++*/
#include <stdint.h>
#ifndef UNITTEST
#include <sys/netmgr.h>
#include <sys/neutrino.h>
#include <sys/dispatch.h>
#include <sys/iomsg.h>
#include <mqueue.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/procmgr.h>
/* Defined to avoid the conflict in declaring ifr_name structure */
#define ifr_name_ ifr_name

#else
#include "qnx_ipc_types.h"
#endif
namespace bosch {
namespace hwmonitor {
namespace qnxinterface {

class qnx_ipc_interface {
    public:
    virtual ~qnx_ipc_interface() = default;
    virtual int32_t w_ChannelCreate(uint32_t flags) = 0;
    virtual int32_t w_ChannelDestroy(int32_t chid) = 0;
    virtual int32_t w_ConnectAttach(uint32_t nd, pid_t pid, int32_t chid, uint32_t index, int32_t flags) = 0;
    virtual int32_t w_ConnectAttach_r(uint32_t nd, pid_t pid, int32_t chid, uint32_t index, int32_t flags) = 0;
    virtual int32_t w_ConnectDetach(int32_t coid) = 0;
    virtual int32_t w_ConnectDetach_r(int32_t coid) = 0;
    virtual name_attach_t * w_name_attach ( dispatch_t * dpp,const char * path,uint32_t flags ) = 0;
    virtual int32_t w_name_detach(name_attach_t * attach,uint32_t flags ) = 0;
    virtual int32_t w_name_open(const char * name, int32_t flags) = 0;
    virtual int32_t w_MsgRegisterEvent(struct sigevent *event,int32_t coid) = 0;
    virtual int32_t w_MsgReceive( int32_t chid,void * msg,int32_t bytes,_msg_info * info ) = 0;
    virtual int32_t w_MsgReceivePulse(int32_t chid, void* pulse, int32_t bytes, _msg_info* info) = 0;
    virtual int32_t w_MsgReceivePulse_r(int32_t chid, void* pulse, int32_t bytes, _msg_info* info) = 0;
    virtual int32_t w_MsgReply( int32_t rcvid,int32_t status,const void* msg,int32_t size ) = 0;
    virtual int64_t w_MsgSend(int32_t coid,const void* smsg,size_t sbytes,void* rmsg,size_t rbytes)=0;
    virtual int32_t w_MsgSendPulse(int32_t coid, int32_t priority, int32_t code, int32_t value) = 0;
    virtual int32_t w_MsgSendPulse_r(int32_t coid, int32_t priority, int32_t code, int32_t value) = 0;
    virtual int32_t w_mq_open(const char* name, int32_t flag, int32_t permission, struct mq_attr* attr) = 0;
    virtual int32_t w_mq_close(mqd_t mqdes) = 0;
    virtual int32_t w_mq_unlink(const char *name) = 0;
    virtual int32_t w_MsgDeliverEvent(int32_t rcvid, const struct sigevent* event) = 0;
    virtual int32_t w_MsgError(int32_t rcvid, int32_t error) = 0;
    virtual int32_t w_mq_send(mqd_t mqdes, const char *msg_ptr, size_t msg_len, uint32_t msg_prio) = 0;
    virtual int32_t w_mq_timedsend(mqd_t mqdes, const char * msg_ptr, size_t msg_len,
                                        uint32_t msg_prio, const struct timespec * abs_timeout) = 0;
    virtual ssize_t w_mq_receive(mqd_t mqdes, char *msg_ptr, size_t msg_len, uint32_t *msg_prio) = 0;
    virtual ssize_t w_mq_timedreceive( mqd_t mqdes, char * msg_ptr, size_t msg_len, uint32_t * msg_prio,
                                        const struct timespec * abs_timeout) = 0;
    virtual int32_t w_mq_getattr(mqd_t mqdes, struct mq_attr *attr) = 0;
    virtual int32_t w_name_close(int32_t coid)=0;
    virtual int64_t w_MsgSendv_r(int32_t coid, const iov_t* siov, size_t sparts, const iov_t* riov, size_t rparts) = 0;
    virtual void w_SETIOV(iov_t* msg, void* addr, size_t len) = 0;
    virtual int32_t w_procmgr_value_notify_add(uint32_t type, int32_t sub_id, uint64_t value, const struct sigevent *event) = 0;
    virtual int32_t w_procmgr_event_notify_delete(const int32_t handle) = 0;
    virtual uint64_t w_procmgr_value_current(int32_t id) = 0;
};

class qnx_ipc_interface_impl : public qnx_ipc_interface {
    public:
    int32_t w_ChannelCreate(uint32_t flags) override;
    int32_t w_ChannelDestroy(int32_t chid) override;
    int32_t w_ConnectAttach(uint32_t nd, pid_t pid, int32_t chid, uint32_t index, int32_t flags) override;
    int32_t w_ConnectAttach_r(uint32_t nd, pid_t pid, int32_t chid, uint32_t index, int32_t flags) override;
    int32_t w_ConnectDetach(int32_t coid) override;
    int32_t w_ConnectDetach_r(int32_t coid) override;
    name_attach_t * w_name_attach ( dispatch_t * dpp,const char * path,uint32_t flags ) override;
    int32_t w_name_detach(name_attach_t * attach,uint32_t flags ) override;
    int32_t w_name_open(const char * name, int32_t flags) override;
    int32_t w_MsgRegisterEvent(struct sigevent *event,int32_t coid) override;
    int32_t w_MsgReceive( int32_t chid,void * msg,int32_t bytes,_msg_info * info ) override;
    int32_t w_MsgReceivePulse(int32_t chid, void* pulse, int32_t bytes, _msg_info* info) override;
    int32_t w_MsgReceivePulse_r(int32_t chid, void* pulse, int32_t bytes, _msg_info* info) override;
    int32_t w_MsgReply( int32_t rcvid,int32_t status,const void* msg,int32_t size ) override;
    int64_t w_MsgSend(int32_t coid,const void* smsg,size_t sbytes,void* rmsg,size_t rbytes) override;
    int32_t w_MsgSendPulse(int32_t coid, int32_t priority, int32_t code, int32_t value) override;
    int32_t w_MsgSendPulse_r(int32_t coid, int32_t priority, int32_t code, int32_t value) override;
    int32_t w_mq_open(const char* name,int32_t flag, int32_t permission, struct mq_attr* attr) override;
    int32_t w_mq_close(mqd_t mqdes) override;
    int32_t w_mq_unlink(const char *name) override;
    int32_t w_MsgDeliverEvent(int32_t rcvid, const struct sigevent* event) override;
    int32_t w_MsgError(int32_t rcvid, int32_t error) override;
    int32_t w_mq_send(mqd_t mqdes, const char *msg_ptr, size_t msg_len, uint32_t msg_prio) override;
    int32_t w_mq_timedsend(mqd_t mqdes, const char * msg_ptr, size_t msg_len,
                                uint32_t msg_prio, const struct timespec * abs_timeout) override;
    ssize_t w_mq_receive(mqd_t mqdes, char *msg_ptr, size_t msg_len, uint32_t *msg_prio) override;
    ssize_t w_mq_timedreceive( mqd_t mqdes, char * msg_ptr, size_t msg_len,
                                uint32_t * msg_prio, const struct timespec * abs_timeout) override;
    int32_t w_mq_getattr(mqd_t mqdes, struct mq_attr *attr) override;
    int32_t w_name_close(int32_t coid) override;
    int64_t w_MsgSendv_r(int32_t coid, const iov_t* siov, size_t sparts, const iov_t* riov, size_t rparts) override;
    void w_SETIOV(iov_t* msg, void* addr, size_t len) override;
    int32_t w_procmgr_value_notify_add(uint32_t type, int32_t sub_id, uint64_t value, const struct sigevent *event) override;
    int32_t w_procmgr_event_notify_delete(const int32_t handle) override;
    uint64_t w_procmgr_value_current(int32_t id) override;
};
}
}
}

#endif
