#ifndef SRC_SHUTDOWN_HANDLER_INC_ISHUTDOWN_SENDER_HPP_INCLUDED
#define SRC_SHUTDOWN_HANDLER_INC_ISHUTDOWN_SENDER_HPP_INCLUDED

namespace prd
{
namespace sh
{

class IShutdownSender
{
public:
    ~IShutdownSender() = default;
    virtual void wakeup_shutdown_wait() = 0;
    virtual void wakeup_launch_completion() = 0;
};

}  // namespace sh
}  // namespace prd

#endif // SRC_SHUTDOWN_HANDLER_INC_ISHUTDOWN_SENDER_HPP_INCLUDED

