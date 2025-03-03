/**
* @swcomponent SUSDControllerProxy_Component
* @{
* @file qnx_ipc_interfaces_impl.cpp
* @brief Implementation of class qnx_ipc_interfaces_impl
* @copyright (C) 2021 Robert Bosch GmbH.
*                The reproduction, distribution and utilization of this file as
*                well as the communication of its contents to others without express
*                authorization is prohibited. Offenders will be held liable for the
*                payment of damages. All rights reserved in the event of the grant
*                of a patent, utility model or design.
* @}
*/

#include "qnx_ipc_interfaces.h"
//using namespace bosch::hwmonitor::qnxinterface;
namespace bosch {
namespace hwmonitor {
namespace qnxinterface {

/* wrapper for ChannelCreate */
int32_t qnx_ipc_interface_impl::w_ChannelCreate(uint32_t flags) {
    return ChannelCreate(flags);
}

/* wrapper for ChannelDestroy */
int32_t qnx_ipc_interface_impl::w_ChannelDestroy(int32_t chid) {
    return ChannelDestroy(chid);
}

/* wrapper for ConnectAttach */
int32_t qnx_ipc_interface_impl::w_ConnectAttach(uint32_t nd,
                                        pid_t pid,
                                        int32_t chid,
                                        uint32_t index,
                                        int32_t flags) {
    return ConnectAttach(nd, pid, chid, index, flags);
}

/* wrapper for ConnectAttach_r */
int32_t qnx_ipc_interface_impl::w_ConnectAttach_r(uint32_t nd,
                                        pid_t pid,
                                        int32_t chid,
                                        uint32_t index,
                                        int32_t flags) {
    return ConnectAttach_r(nd, pid, chid, index, flags);
}

/* wrapper for ConnectDetach */
int32_t qnx_ipc_interface_impl::w_ConnectDetach(int32_t coid) {
    return ConnectDetach(coid);
}

/* wrapper for ConnectDetach_r */
int32_t qnx_ipc_interface_impl::w_ConnectDetach_r(int32_t coid) {
    return ConnectDetach_r(coid);
}

/*wrapper for name_attach*/
name_attach_t * qnx_ipc_interface_impl::w_name_attach (dispatch_t * dpp,const char * path,uint32_t flags)  {
    return name_attach ( dpp,path,flags ); /* PRQA S 4741 ++*/
}

/* wrapper for name_detach */
int32_t qnx_ipc_interface_impl::w_name_detach(name_attach_t * attach,uint32_t flags ){
    return name_detach(attach,flags );
}

/* wrapper for name_open */
int32_t qnx_ipc_interface_impl::w_name_open(const char * name, int32_t flags) {
    return name_open(name, flags);
}

/* wrapper for name_close */
int32_t qnx_ipc_interface_impl::w_name_close(int32_t coid) {
    return name_close(coid);
}

/*wrapper for MsgRegisterEvent*/
int32_t qnx_ipc_interface_impl::w_MsgRegisterEvent(struct sigevent *event,int32_t coid)
{
   return MsgRegisterEvent(event, coid);
}

/*wrapper for MsgReceive*/
int32_t qnx_ipc_interface_impl::w_MsgReceive(int32_t chid,void * msg,int32_t bytes,_msg_info * info) {
    return MsgReceive(chid, msg, static_cast<size_t>(bytes), info);
}

/*wrapper for MsgReceivePulse */
int32_t qnx_ipc_interface_impl::w_MsgReceivePulse(int32_t chid, void* pulse, int32_t bytes, _msg_info* info) {
    return MsgReceivePulse(chid, pulse, static_cast<size_t>(bytes), info);
}

/*wrapper for MsgReceivePulse */
int32_t qnx_ipc_interface_impl::w_MsgReceivePulse_r(int32_t chid, void* pulse, int32_t bytes, _msg_info* info) {
    return MsgReceivePulse_r(chid, pulse, static_cast<size_t>(bytes), info);
}

/*wrapper for MsgReply*/
int32_t qnx_ipc_interface_impl::w_MsgReply(int32_t rcvid,int32_t status,const void* msg,int32_t size) {
    return MsgReply(rcvid,status,msg,static_cast<size_t>(size));
}

/*wrapper for Msgsend*/
int64_t qnx_ipc_interface_impl::w_MsgSend(int32_t coid,const void* smsg,size_t sbytes,void* rmsg,size_t rbytes) {
    return MsgSend(coid,smsg,sbytes,rmsg,rbytes);
}

/* wrapper for MsgSendPulse */
int32_t qnx_ipc_interface_impl::w_MsgSendPulse(int32_t coid, int32_t priority, int32_t code, int32_t value) {
   return MsgSendPulse(coid, priority, code, value);
}

/* wrapper for MsgSendPulse */
int32_t qnx_ipc_interface_impl::w_MsgSendPulse_r(int32_t coid, int32_t priority, int32_t code, int32_t value) {
   return MsgSendPulse_r(coid, priority, code, value);
}

/* wrapper for mq_open */
int32_t qnx_ipc_interface_impl::w_mq_open(const char* name, int32_t flag, int32_t permission, struct mq_attr* attr)
{
   return mq_open(name, flag, permission, attr);
}

/* wrapper for mq_close */
int32_t qnx_ipc_interface_impl::w_mq_close(mqd_t mqdes)
{
   return mq_close(mqdes);
}

/* wrapper for mq_unlink */
int32_t qnx_ipc_interface_impl::w_mq_unlink(const char *name)
{
   return mq_unlink(name);
}

/* wrapper for MsgDeliverEvent */
int32_t qnx_ipc_interface_impl::w_MsgDeliverEvent(int32_t rcvid, const struct sigevent* event)
{
   return MsgDeliverEvent(rcvid, event);
}

/* wrapper for MsgError */
int32_t qnx_ipc_interface_impl::w_MsgError(int32_t rcvid, int32_t error)
{
   return MsgError(rcvid, error);
}

/* wrapper for mq_send */
int32_t qnx_ipc_interface_impl::w_mq_send(mqd_t mqdes, const char *msg_ptr, size_t msg_len, uint32_t msg_prio)
{
   return mq_send(mqdes, msg_ptr, msg_len, msg_prio);
}

/* wrapper for mq_timedsend */
int32_t qnx_ipc_interface_impl::w_mq_timedsend(mqd_t mqdes, const char * msg_ptr, size_t msg_len, uint32_t msg_prio,
                                                   const struct timespec * abs_timeout)
{
   return mq_timedsend(mqdes, msg_ptr, msg_len, msg_prio, abs_timeout);
}

/* wrapper for mq_receive */
ssize_t qnx_ipc_interface_impl::w_mq_receive(mqd_t mqdes, char *msg_ptr, size_t msg_len, uint32_t *msg_prio)
{
   return mq_receive(mqdes, msg_ptr, msg_len, msg_prio);
}

/* wrapper for mq_timedreceive */
ssize_t qnx_ipc_interface_impl::w_mq_timedreceive( mqd_t mqdes, char * msg_ptr, size_t msg_len, uint32_t * msg_prio,
                                                    const struct timespec * abs_timeout)
{
   return mq_timedreceive(mqdes, msg_ptr, msg_len, msg_prio, abs_timeout);
}

/* wrapper for mq_getattr */
int32_t qnx_ipc_interface_impl::w_mq_getattr(mqd_t mqdes, struct mq_attr *attr)
{
   return mq_getattr(mqdes, attr);
}

/* wrapper for MsgSendv_r */
int64_t qnx_ipc_interface_impl::w_MsgSendv_r(int32_t coid, const iov_t* siov, size_t sparts, const iov_t* riov, size_t rparts)
{
   return MsgSendv_r(coid, siov, sparts, riov, rparts);
}

/* wrapper for SETIOV */
void qnx_ipc_interface_impl::w_SETIOV(iov_t* msg, void* addr, size_t len)
{
   SETIOV(msg, addr, len); /*PRQA S 0621, 3080 EOF*/
}

/* wrapper for procmgr_value_notify_add */
int32_t qnx_ipc_interface_impl::w_procmgr_value_notify_add(uint32_t type, int32_t sub_id, uint64_t value, const struct sigevent *event)
{
   return procmgr_value_notify_add(type, sub_id, value, event);
}

/* wrapper for procmgr_event_notify_delete */
int32_t qnx_ipc_interface_impl::w_procmgr_event_notify_delete(const int32_t handle)
{
   return procmgr_event_notify_delete(handle);
}

uint64_t qnx_ipc_interface_impl::w_procmgr_value_current(int32_t id)
{
   return procmgr_value_current(id);
}
}
}
}
