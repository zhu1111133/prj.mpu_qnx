#ifndef NETWORKREQUESTEDSTATE_H_INCLUDED
#define NETWORKREQUESTEDSTATE_H_INCLUDED

#include "gmock/gmock.h"
#include <ara/core/future.h>
#include <ara/core/promise.h>
#include <ara/com/com_error_domain.h>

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
    MOCK_METHOD1(Update, ara::core::Result<void>(const NetworkStateType&));
    ara::core::Result<void> RegisterSetHandler(std::function<Future<NetworkStateType>(const NetworkStateType&)> f_callback)
    {
        ara::core::Result<void> ret;
        if(m_errorSetFlag == 0)
        {
            m_registerSetHandlerCallback = f_callback;
            ret = ara::core::Result<void>::FromValue();
        }
        else
        {
            ret = ara::core::Result<void>::FromError(ComErrc::kServiceNotAvailable);
        }
        return ret;
    }
    void SetTriggerCallback(const NetworkStateType& newState)
    {
        if(m_registerSetHandlerCallback)
        {
            m_registerSetHandlerCallback(newState);
        }
    }
    ara::core::Result<void> RegisterGetHandler(std::function<Future<NetworkStateType>()> f_callback)
    {
        ara::core::Result<void> ret;
        if(m_errorGetFlag == 0)
        {
            m_registerGetHandlerCallback = f_callback;
            ret = ara::core::Result<void>::FromValue();
        }
        else
        {
            ret = ara::core::Result<void>::FromError(ComErrc::kServiceNotAvailable);
        }
        return ret;
    }
    void GetTriggerCallback()
    {
        if(m_registerGetHandlerCallback)
        {
            m_registerGetHandlerCallback();
        }
    }
    void setErrorSetFlag(uint32_t errFlag)
    {
        m_errorSetFlag = errFlag;
    }
    void setErrorGetFlag(uint32_t errFlag)
    {
        m_errorGetFlag = errFlag;
    }

private:
    std::function<Future<NetworkStateType>(const NetworkStateType&)> m_registerSetHandlerCallback;
    std::function<Future<NetworkStateType>()> m_registerGetHandlerCallback;
    uint32_t m_errorSetFlag{0};
    uint32_t m_errorGetFlag{0};
};
} // namespace com
} // namespace ara

#endif // NETWORKREQUESTEDSTATE_H_INCLUDED
