#ifndef NETWORKREQUESTEDSTATE_H_INCLUDED
#define NETWORKREQUESTEDSTATE_H_INCLUDED

#include "gmock/gmock.h"
#include <ara/core/future.h>
#include <ara/core/promise.h>
#include "UtilTask.h"

namespace nm
{
extern uint32_t Call_NetworkRequestedState_kFullCom;             // 0x00000001 << InstanceId
extern uint32_t Call_NetworkRequestedState_kNoCom;               // 0x00000001 << InstanceId
extern uint32_t Called_NetworkRequestedState_RegisterSetHandler; // Number of times called
extern uint32_t Called_NetworkRequestedState_RegisterGetHandler; // Number of times called
extern uint32_t Called_NetworkRequestedState_Update;             // kFullCom:0x03, kNoCom:0x01
}
namespace ara
{
namespace com
{
template<typename T>
using Future = ara::core::Future<T, ara::core::ErrorCode>;
template<typename T>
using Promise = ara::core::Promise<T, ara::core::ErrorCode>;

class NetworkRequestedState
{
public:
    NetworkRequestedState(const ara::com::InstanceIdentifier& f_instance){
        m_Id = f_instance.m_Id;
    }
    ~NetworkRequestedState(){
        if(sendRequestTask){
            sendRequestTask->stop();
        }
    }
    ara::core::Result<void> Update(const NetworkStateType& f_type){
        nm::Called_NetworkRequestedState_Update = (f_type == NetworkStateType::kFullCom)?(0x03):(0x01);
        ara::core::Result<void> ret;
        ret = ara::core::Result<void>::FromValue();
        return ret;
    }
    ara::core::Result<void> RegisterSetHandler(std::function<Future<NetworkStateType>(const NetworkStateType&)> f_callback)
    {
        ara::core::Result<void> ret;
        ret = ara::core::Result<void>::FromValue();
        ++nm::Called_NetworkRequestedState_RegisterSetHandler;
        m_registerSetHandlerCallback = f_callback;
        createSendRequestTask();
        return ret;
    }
    ara::core::Result<void> RegisterGetHandler(std::function<Future<NetworkStateType>()> f_callback)
    {
        ara::core::Result<void> ret;
        ret = ara::core::Result<void>::FromValue();
        ++nm::Called_NetworkRequestedState_RegisterGetHandler;
        m_registerGetHandlerCallback = f_callback;
        return ret;
    }

private:
    std::shared_ptr<nm::UtilTask> sendRequestTask{};
    std::function<Future<NetworkStateType>(const NetworkStateType&)> m_registerSetHandlerCallback;
    std::function<Future<NetworkStateType>()> m_registerGetHandlerCallback;
    uint32_t m_Id{0};

    void createSendRequestTask(){
        if(!sendRequestTask)
        {
            sendRequestTask = std::make_shared<nm::UtilTask>([this](){
                if(m_registerSetHandlerCallback)
                {
                    if(nm::Call_NetworkRequestedState_kFullCom & (0x00000001 << m_Id))
                    {
                        m_registerSetHandlerCallback(NetworkStateType::kFullCom);
                        nm::Call_NetworkRequestedState_kFullCom ^= (0x00000001 << m_Id);
                    }
                    if(nm::Call_NetworkRequestedState_kNoCom & (0x00000001 << m_Id))
                    {
                        m_registerSetHandlerCallback(NetworkStateType::kNoCom);
                        nm::Call_NetworkRequestedState_kNoCom ^= (0x00000001 << m_Id);
                    }
                }
            });
            sendRequestTask->start();
        }
    }
};

} // namespace com
} // namespace ara

#endif // NETWORKREQUESTEDSTATE_H_INCLUDED
