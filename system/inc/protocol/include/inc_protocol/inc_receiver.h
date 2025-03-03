#ifndef INC_RECEIVER_H
#define INC_RECEIVER_H

#include <cstdint>

namespace platform {
namespace inc {
class inc_receiver
{   public:
    inc_receiver();

    ~inc_receiver();

    // default node_id = MASTER_SOC
    virtual void onReceive(uint8_t ch_id, int32_t data_status, const void* data_buffer, uint32_t data_size);
    virtual void onReceive(uint8_t node_id, uint8_t ch_id, int32_t data_status, const void* data_buffer, uint32_t data_size);
};


}
}
#endif
