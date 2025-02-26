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
    MOCK_METHOD1(Update, void(const NetworkStateType&));
    void RegisterGetHandler(std::function<Future<NetworkStateType>()> f_callback)
    {
        m_registerGetHandlerCallback = f_callback;
    }
    void TriggerCallback()
    {
        if(m_registerGetHandlerCallback)
        {
            m_registerGetHandlerCallback();
        }
    }

private:
    std::function<Future<NetworkStateType>()> m_registerGetHandlerCallback;

};
} // namespace com
} // namespace ara
#endif
