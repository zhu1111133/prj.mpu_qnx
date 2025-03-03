#ifndef NETWORKCURRENTSTATE_H_INCLUDED
#define NETWORKCURRENTSTATE_H_INCLUDED

#include "gmock/gmock.h"
#include <ara/core/future.h>
#include <ara/core/promise.h>
#include <ara/com/com_error_domain.h>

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
    MOCK_METHOD1(Update, ara::core::Result<void>(const NetworkStateType&));
    ara::core::Result<void> RegisterGetHandler(std::function<Future<NetworkStateType>()> f_callback)
    {
        ara::core::Result<void> ret;
        if(m_errorFlag == 0)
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
    void TriggerCallback()
    {
        if(m_registerGetHandlerCallback)
        {
            m_registerGetHandlerCallback();
        }
    }
    void setErrorFlag(uint32_t errFlag)
    {
        m_errorFlag = errFlag;
    }

private:
    std::function<Future<NetworkStateType>()> m_registerGetHandlerCallback;
    uint32_t m_errorFlag{0};

};
} // namespace com
} // namespace ara
#endif
