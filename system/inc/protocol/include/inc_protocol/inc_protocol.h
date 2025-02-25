#ifndef INC_PROTOCOL_LIB_H
#define INC_PROTOCOL_LIB_H

#include <cstdint>
#include <string>
#include <memory>
#include <functional>

#include "inc_protocol/inc_receiver.h"
#include "inc_protocol/inc_logger.h"

namespace platform {
namespace inc {

class inc_protocol
{
public:
    inc_protocol(const inc_protocol&) = delete;
    inc_protocol& operator=(const inc_protocol&) = delete;

    static inc_protocol& getInstance() {
        static inc_protocol instance;
        return instance;
    }

    int32_t init(std::string& config_file_path, std::shared_ptr<inc_logger> logger, std::shared_ptr<inc_receiver> receiver = nullptr);

    void deinit();

    int32_t sendAsync(uint8_t node_id, uint8_t ch_id, const void* data_buffer, uint32_t data_size);
    int32_t sendSync(uint8_t node_id, uint8_t ch_id, const void* data_buffer, uint32_t data_size);

    void faultInject(uint8_t node_id, uint8_t ch_id, int32_t fault);

private:
    inc_protocol() : _logger(nullptr), _receiver(nullptr){}
    ~inc_protocol() = default;

    std::shared_ptr<inc_logger> _logger;
    std::shared_ptr<inc_receiver> _receiver;
};
}
}

#endif // INC_PROTOCOL_LIB_H
