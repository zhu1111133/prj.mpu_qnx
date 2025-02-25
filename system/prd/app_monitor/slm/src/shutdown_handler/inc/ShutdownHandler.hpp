#ifndef SRC_SHUTDOWN_HANDLER_INC_HPP_INCLUDED
#define SRC_SHUTDOWN_HANDLER_INC_HPP_INCLUDED

#include "utils/Expectations.hpp"

#include "IShutdownSender.hpp"
#include "IShutdownReceiver.hpp"

namespace prd
{
namespace sm { class IReStarter; }
namespace sh
{

class ShutdownHandler : public IShutdownSender, public IShutdownReceiver
{
public:
    explicit ShutdownHandler() = default;
    virtual ~ShutdownHandler() = default;
    ShutdownHandler(ShutdownHandler&) = delete;
    ShutdownHandler(const ShutdownHandler&) = delete;
    ShutdownHandler& operator=(const ShutdownHandler&) = delete;

    void wait_completion_notify() override;

    void wakeup_shutdown_wait() override;
    void wakeup_launch_completion() override;

private:
    void wait_launch_process_completion();

    utils::Expectations shutdown_exp_;
    utils::Expectations launch_completion_exp_;
};

}  // namespace sh
}  // namespace prd

#endif // SRC_SHUTDOWN_HANDLER_INC_HPP_INCLUDED

