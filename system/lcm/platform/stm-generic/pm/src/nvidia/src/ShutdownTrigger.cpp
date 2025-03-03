#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include <thread>

#include "ShutdownTrigger.hpp"
#include "pm/IShutdownStateReceiver.hpp"

#include "inc/msg_router/MessageRouter.h"
#include "inc/Messages.h"

#include "nvgpio_lib.h"
#include "nvgpio_types.h"

namespace stm
{
namespace pm
{
constexpr uint8_t k_ShutdownGpioLowTolerance{3u};

const std::string GPIO_SHUTDOWN_NAME = "/dev/nvgpio/3/soc1_mcu1_inc";

ShutdownTrigger::ShutdownTrigger(IShutdownSignalReceiver &notifier)
  : m_notifier(notifier)
  , m_GpSts{false,false,false}
  , m_gpio_handler{{'0'},0,0,0,nullptr}
  , m_bStop{false}
  , m_pmControlThread{0}
{
}

void ShutdownTrigger::IPC_shutdownMsgHandler()
{
    LOG_DEBUG;

    m_notifier.ShutdownSignalReceived();

    ipc::ShutdownP1RspMsg msg;
    ipc::MessageRouter::getInstance()->SendMessage(msg);
}

bool ShutdownTrigger::Init()
{
    bool ret{false};

    ret = openShutdownGpio();
    if (true == ret) {
        ret = setShutdownGpioIrqMode();
        if (true == ret) {
            LOG_INFO << "ShutdownTrigger Init success";
            m_GpSts.gpio_init_sts = true;
        } else {
            ret = false;
            LOG_ERROR << "ShutdownTrigger Init failed";
        }
    } else {
        ret = false;
        LOG_ERROR << "ShutdownTrigger Open Port failed";
    }

    return ret;
}

void ShutdownTrigger::Run()
{
    if (true == isShutdownGpioInited()) {
        static_cast<void>(pthread_create(&m_pmControlThread, nullptr, &pmControlThread, this)); /*PRQA S 4741, 0228*/
    } else {
        LOG_ERROR << "ShutdownTrigger Run failed";
    }
}       /*PRQA S 0228*/

void ShutdownTrigger::Deinit()
{
    m_bStop = true;

    static_cast<void>(pthread_cancel(m_pmControlThread));
    void* temp = nullptr;
    static_cast<void>(pthread_join(m_pmControlThread, &temp));
    static_cast<void>(closeShutDownGpio());
}

void* ShutdownTrigger::pmControlThread(void* f_arg)
{
    auto ptr_Ctr = reinterpret_cast<ShutdownTrigger *>(f_arg);
    while (false == ptr_Ctr->m_bStop)
    {
        ptr_Ctr->pmControlMgr();
    }
    return nullptr;
}

void ShutdownTrigger::pmControlMgr()
{
    NvGpio_ArmMode arm_mode;
    if ((NvGpio_Success == NvGpioGetIrqMode(&m_gpio_handler, &arm_mode)) && (arm_mode == E_ARM_EDGE_FALLING))
    {
        evaluateShutdownGpioLow();
    }
    else
    {
        LOG_ERROR << "irq mode cannot be set, irq thread will exit";
    }
}

bool ShutdownTrigger::openShutdownGpio()
{
    LOG_DEBUG;

    const char* devNode = GPIO_SHUTDOWN_NAME.c_str();

    auto ret = NvGpioOpen(&m_gpio_handler, devNode);
    if (ret != NvGpio_Success) {
        LOG_ERROR << "openShutdownGpio: open device failed, errcode:" << std::to_string(static_cast<uint16_t>(ret));
        return false;
    } else {
        m_GpSts.gpio_opened = true;
    }

    return true;
}

bool ShutdownTrigger::isShutdownGpioInited() const
{
    return (m_GpSts.gpio_init_sts == true);
}

bool ShutdownTrigger::closeShutDownGpio()
{
    LOG_DEBUG;

    auto ret = NvGpioClose(&m_gpio_handler);
    if(ret != NvGpio_Success) {
        LOG_ERROR << "CloseShutDownGpio: failed";
        return false;
    } else {
        m_GpSts.gpio_opened   = false;
        m_GpSts.gpio_init_sts = false;
        LOG_INFO << "CloseShutDownGpio: successed";
    }

    return true;
}

bool ShutdownTrigger::setShutdownGpioIrqMode()
{
    m_gpio_handler.ts_enable = NVGPIO_FALSE;    /*PRQA S 3080*/
    m_gpio_handler.ts = 0;
    m_gpio_handler.intr_pulse_prio = 0; /* 0 is the MIN prio and 63 is the MAX prio, you can change it if needed */
    /* E_ARM_EDGE_FALLING or E_ARM_LEVEL_LOW according to your requirement */
    auto ret = NvGpioSetIrqMode(&m_gpio_handler, E_ARM_EDGE_FALLING);
    if (ret != NvGpio_Success) {
        LOG_ERROR << "Failed set irq mode";
        static_cast<void>(NvGpioClose(&m_gpio_handler));    /*PRQA S 4895*/
        return false;
    } else {
        LOG_INFO << "setShutdownGpioIrqMode: successed";
    }

    return true;
}

void ShutdownTrigger::evaluateShutdownGpioLow()
{
    LOG_DEBUG << "start waiting for interrupt event";
    auto ret = NvGpioWaitforInterruptEvent(&m_gpio_handler, 0, 1);
    if (ret != NvGpio_Success)
    {
        LOG_DEBUG << "Failed wait for interrupt event";
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
    else
    {
        m_bStop = true;
        m_notifier.ShutdownSignalReceived();
        LOG_INFO << "irq is triggered and received successfully!";
    }
}


}  // namespace pm
}  // namespace stm
