#include <iostream>
#include <chrono>
#include <thread>
#include "inc_protocol/inc_protocol.h"
#include "log/logger.h"
#include "inc_protocol/inc_router.h"


namespace platform {
namespace inc {
int32_t inc_protocol::init(std::string& config_file_path, std::shared_ptr<inc_logger> logger, std::shared_ptr<inc_receiver> receiver)
{
    int32_t ret = ERR_NONE;
    if (nullptr == logger)
    {
        return ERR_INVALID_PARAM;
    }
    else
    {
        LogContextCapturer::setLogger(logger);
    }

    if (nullptr != receiver)
    {
        DataPassage::setIncReceiver(receiver);
    }
    else
    {
        DataPassage::setIncReceiver(std::make_shared<inc_receiver>());
    }

    ret = IncRouter::getInstance()->init(config_file_path);
    return ret;
}

void inc_protocol::deinit() {
    std::cout << "Deinitializing..." << std::endl;
    IncRouter::getInstance()->deinit();
    LogContextCapturer::setLogger(nullptr);
    DataPassage::setIncReceiver(nullptr);
}

int32_t inc_protocol::sendAsync(uint8_t node_id, uint8_t ch_id, const void* data_buffer, uint32_t data_size)
{
    if (data_buffer != nullptr)
    {
        return IncRouter::getInstance()->handleDownlinkMsg(node_id, false, ch_id, reinterpret_cast<const uint8_t*>(data_buffer), data_size);
    }
    else
    {
        return ERR_INVALID_PARAM;
    }
}

int32_t inc_protocol::sendSync(uint8_t node_id, uint8_t ch_id, const void* data_buffer, uint32_t data_size)
{
    if (data_buffer != nullptr)
    {
        return IncRouter::getInstance()->handleDownlinkMsg(node_id, true, ch_id, reinterpret_cast<const uint8_t*>(data_buffer), data_size);
    }
    else
    {
        return ERR_INVALID_PARAM;
    }
}

#ifdef INJECT_FAULT
void inc_protocol::faultInject(uint8_t node_id, uint8_t ch_id, bool trans_direction, bool sync_status, int32_t fault)
{
    IncRouter::getInstance()->faultInject(node_id, ch_id, trans_direction, sync_status, fault);
}
#endif


}
}
