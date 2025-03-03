#ifndef SRC_SHUTDOWN_HANDLER_INC_ISHUTDOWN_RECEIVER_HPP_INCLUDED
#define SRC_SHUTDOWN_HANDLER_INC_ISHUTDOWN_RECEIVER_HPP_INCLUDED

namespace prd
{
namespace sh
{

class IShutdownReceiver
{
public:
    ~IShutdownReceiver() = default;
    virtual void wait_completion_notify() = 0;
};

}  // namespace sh
}  // namespace prd

#endif // SRC_SHUTDOWN_HANDLER_INC_ISHUTDOWN_RECEIVER_HPP_INCLUDED

