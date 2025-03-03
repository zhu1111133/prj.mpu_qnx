#ifndef NETWORKREQUESTEDSTATE_H_INCLUDED
#define NETWORKREQUESTEDSTATE_H_INCLUDED

#include "gmock/gmock.h"
#include <ara/core/future.h>
#include <ara/core/promise.h>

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
    MOCK_METHOD1(Update, void(const NetworkStateType&));
    void RegisterSetHandler(std::function<Future<NetworkStateType>(const NetworkStateType&)> f_callback)
    {
        m_registerSetHandlerCallback = f_callback;
    }
    void SetTriggerCallback(const NetworkStateType& newState)
    {
        if(m_registerSetHandlerCallback)
        {
            m_registerSetHandlerCallback(newState);
        }
    }
    void RegisterGetHandler(std::function<Future<NetworkStateType>()> f_callback)
    {
        m_registerGetHandlerCallback = f_callback;
    }
    void GetTriggerCallback()
    {
        if(m_registerGetHandlerCallback)
        {
            m_registerGetHandlerCallback();
        }
    }

private:
    std::function<Future<NetworkStateType>(const NetworkStateType&)> m_registerSetHandlerCallback;
    std::function<Future<NetworkStateType>()> m_registerGetHandlerCallback;
};
} // namespace com
} // namespace ara

#endif // NETWORKREQUESTEDSTATE_H_INCLUDED
