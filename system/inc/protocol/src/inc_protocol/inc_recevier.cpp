#include "inc_protocol/inc_receiver.h"
#include "log/logger.h"

namespace platform {
namespace inc {


inc_receiver::inc_receiver()
{

}

inc_receiver::~inc_receiver()
{

}

void inc_receiver::onReceive(uint8_t ch_id, int32_t data_status, const void* data_buffer, uint32_t data_size)
{
    INC_LOGI << "Recevice Data from channel : " << HexFormat(ch_id);
    INC_LOGI << "data_status : " << data_status;
    INC_LOGI << "Data size " << data_size;
    IncLogUtil::getInstance().traceMsgData(reinterpret_cast<const uint8_t*>(data_buffer), data_size);
}

void inc_receiver::onReceive(uint8_t node_id, uint8_t ch_id, int32_t data_status, const void* data_buffer, uint32_t data_size)
{
    INC_LOGI << "Recevice Data from Node : " << HexFormat(node_id);
    INC_LOGI << "Recevice Data from channel : " << HexFormat(ch_id);
    INC_LOGI << "data_status : " << data_status;
    INC_LOGI << "Data size " << data_size;
    IncLogUtil::getInstance().traceMsgData(reinterpret_cast<const uint8_t*>(data_buffer), data_size);
}

}
}