#ifndef LCM_CLIENT_INC_SIGNAL_CLIENT_ISHUTDOWN_PREPARE_LISTENER_HPP_
#define LCM_CLIENT_INC_SIGNAL_CLIENT_ISHUTDOWN_PREPARE_LISTENER_HPP_
#include <memory>

namespace prd
{

class IShutdownPrepareNotifier
{
public:
    virtual ~IShutdownPrepareNotifier() noexcept = default;
    virtual void shutdownPrepare() = 0;
};


class IShutdownPrepareListener
{
public:
    virtual ~IShutdownPrepareListener() noexcept = default;
    virtual void Register(IShutdownPrepareNotifier &notifier) = 0;
    virtual void UnRegister() = 0;
};

}  // namespace prd

#endif /* LCM_CLIENT_INC_SIGNAL_CLIENT_ISHUTDOWN_PREPARE_LISTENER_HPP_ */