#ifndef NETWORKCURRENTSTATE_H_INCLUDED
#define NETWORKCURRENTSTATE_H_INCLUDED

#include "gmock/gmock.h"
#include <ara/core/future.h>
#include <ara/core/promise.h>

enum class NetworkStateType : uint8_t
{
    kNoCom,
    kFullCom
};

namespace nm
{
extern uint32_t Called_NetworkCurrentState_RegisterGetHandler;   // Number of times called
extern uint32_t Called_NetworkCurrentState_Update;               // kFullCom:0x03, kNoCom:0x01
}
namespace ara
{
namespace com
{
template<typename T>
using Future = ara::core::Future<T, ara::core::ErrorCode>;
template<typename T>
using Promise = ara::core::Promise<T, ara::core::ErrorCode>;

class NetworkCurrentState
{
public:
    NetworkCurrentState(const ara::com::InstanceIdentifier& f_instance){
        m_Id = f_instance.m_Id;
    }
    ara::core::Result<void> Update(const NetworkStateType& f_type){
        nm::Called_NetworkCurrentState_Update = (f_type == NetworkStateType::kFullCom)?(0x03):(0x01);
        ara::core::Result<void> ret;
        ret = ara::core::Result<void>::FromValue();
        return ret;
    }
    ara::core::Result<void> RegisterGetHandler(std::function<Future<NetworkStateType>()> f_callback)
    {
        ara::core::Result<void> ret;
        ret = ara::core::Result<void>::FromValue();
        ++nm::Called_NetworkCurrentState_RegisterGetHandler;
        m_registerGetHandlerCallback = f_callback;
        return ret;
    }

private:
    std::function<Future<NetworkStateType>()> m_registerGetHandlerCallback;
    uint32_t m_Id{0};

};
} // namespace com
} // namespace ara
#endif
