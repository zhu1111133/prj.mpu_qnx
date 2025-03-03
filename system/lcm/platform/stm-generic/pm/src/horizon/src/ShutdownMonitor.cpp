#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "ShutdownMonitor.hpp"
#include "pm/IShutdownStateReceiver.hpp"

#include "inc/msg_router/MessageRouter.h"
#include "inc/Messages.h"

namespace stm
{
namespace pm
{

ShutdownMonitor::ShutdownMonitor(msg_loop::EventHelper &event_helper,IShutdownSignalReceiver &notifier)
: _notifier{notifier}
, _sram_share_FD{-1}
{
    LOG_DEBUG;
    _event_helper.RegisterEventCallback(
        MsgId::kPmShutdownPrepare,
        std::bind(&EcuModeMgrInternal::handlePrepareShutdown, this, std::placeholders::_1));
}

ShutdownMonitor::~ShutdownMonitor()
{
    constexpr uint32_t unused = 0;
    if (unused >= 0)
    {
    }
}

void ShutdownMonitor::Init() const
{
    int _sram_share_FD = open(kDevicePath, O_RDWR); // 打开设备节点，读写模式

    if (_sram_share_FD == -1) {
        LOG_DEBUG << "Failed to open device " << kDevicePath << ": " << strerror(errno);
        return;
    }

    LOG_DEBUG << "sram_share device opened successfully!";

    _shutdown_monitor_timer = std::make_unique<RepeatedTimer>(_heartbeat_interval_ms, *this, &ShutdownMonitor::performCyclicMonitor); 
    _event_helper.AttachTimer(*_shutdown_monitor_timer);
}

void ShutdownMonitor::Run() const
{
    // sys mode received means that the connection is built
    if (not _shutdown_monitor_timer->IsRunning()) {
        std::ignore = _shutdown_monitor_timer->Enable();
        LOG_DEBUG << " shutdown monitor timer start";
    }
}

void ShutdownMonitor::handlePrepareShutdown(Message &msg) const
{
    std::ignore = static_cast<evt::PrepareShutdownMsg&>(msg);    /*PRQA S  3076*/

    // prepare_shutdown received means that mcu is ready to shutdown,
    if (not _shutdown_monitor_timer->IsRunning()) {
        std::ignore = _shutdown_monitor_timer->Disable();
        LOG_DEBUG << " shutdown monitor timer stop";
    }
}

bool ShutdownMonitor::Deinit() const
{
    _event_helper.DeattachTimer(*_shutdown_monitor_timer);
    return false;
}

void ShutdownMonitor::performCyclicMonitor()
{

    const char* dataToWrite = "Hello, device! This is a test.";
    char buffer[32]; // 用于读取数据

    // 写入数据
    ssize_t bytesWritten = write(fd, dataToWrite, 32); // 写入32个字节
    if (bytesWritten < 0) {
        std::cerr << "Failed to write to device: " << strerror(errno) << std::endl;
        close(fd);
        return;
    } else {
        std::cout << "Written " << bytesWritten << " bytes to device." << std::endl;
    }

    // 从设备读取数据
    ssize_t bytesRead = read(fd, buffer, sizeof(buffer));
    if (bytesRead < 0) {
        std::cerr << "Failed to read from device: " << strerror(errno) << std::endl;
        close(fd);
        return;
    } else {
        std::cout << "Read " << bytesRead << " bytes from device: " << std::string(buffer, bytesRead) << std::endl;
    }

    // 关闭设备节点
    
    std::cout << "Device closed." << std::endl;
}

}  // namespace pm
}  // namespace stm
