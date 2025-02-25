#ifndef INCLUDE_PM_NVIDIA_SHUTDOWN_TRIGGER
#define INCLUDE_PM_NVIDIA_SHUTDOWN_TRIGGER

#include "nvgpio_lib.h"
#include <pthread.h>

#include "inc/IMessage.hpp"

namespace stm
{
namespace pm
{

struct EGpioSts
{
    bool            gpio_opened;
    bool            gpio_low;
    bool            gpio_init_sts;
};

class IShutdownSignalReceiver;
class ShutdownTrigger
{
public:
    explicit ShutdownTrigger(IShutdownSignalReceiver &notifier);

    bool Init();
    void Run();
    void Deinit();
    void IPC_shutdownMsgHandler();

    ~ShutdownTrigger() noexcept = default;
    ShutdownTrigger(const ShutdownTrigger&) = delete;
    ShutdownTrigger(const ShutdownTrigger&&) = delete;
    ShutdownTrigger& operator=(const ShutdownTrigger&) = delete;
    ShutdownTrigger& operator=(ShutdownTrigger&&) = delete;

private:
    bool openShutdownGpio();
    bool closeShutDownGpio();
    void pmControlMgr();
    bool isShutdownGpioInited() const;

    bool setShutdownGpioIrqMode();
    void evaluateShutdownGpioLow();
    static void* pmControlThread(void* f_arg);
private:
    IShutdownSignalReceiver&   m_notifier;
    EGpioSts            m_GpSts;
    NvGpio_Handler      m_gpio_handler;
    bool                m_bStop;
    pthread_t           m_pmControlThread;
};

}  // namespace eh
}  // namespace stm

#endif
