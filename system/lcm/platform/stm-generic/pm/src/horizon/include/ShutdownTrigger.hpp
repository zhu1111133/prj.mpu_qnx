#ifndef INCLUDE_PM_SHUTDOWN_TRIGGER
#define INCLUDE_PM_SHUTDOWN_TRIGGER


#include "inc/IMessage.hpp"

namespace stm
{
namespace pm
{

class IShutdownSignalReceiver;
class ShutdownTrigger
{
public:
    explicit ShutdownTrigger(IShutdownSignalReceiver &notifier);

    bool Init() const;
    void Run() const;
    bool Deinit() const;

    ~ShutdownTrigger();
    ShutdownTrigger(const ShutdownTrigger&) = delete;
    ShutdownTrigger(const ShutdownTrigger&&) = delete;
    ShutdownTrigger& operator=(const ShutdownTrigger&) = delete;
    ShutdownTrigger& operator=(ShutdownTrigger&&) = delete;
    void IPC_shutdownMsgHandler();
private:
    IShutdownSignalReceiver &_notifier;
};

}  // namespace eh
}  // namespace stm

#endif
