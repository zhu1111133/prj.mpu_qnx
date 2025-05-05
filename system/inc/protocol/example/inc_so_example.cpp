#include <iostream>
#include <string>
#include <cstring>
#include <memory>

#include "inc_protocol/inc_protocol.h"
#include "inc_protocol/inc_receiver.h"
#include "config/inc_config.h"
#include "inc_so_logger.hpp"

/*PRQA S 1509 EOF #The is false positive rcma-4.2.0:1509.*/
int main(int32_t argc, char *argv[])
{
    std::cout << "platform::inc::libinc.so example run with argc : " << argc << std::endl;
    int32_t ret = 0;
    constexpr uint8_t ch_id = 0x29;
    std::string input_data;
    std::string configFile = argv[1];
    std::cout << "platform::inc::init configFile : " << configFile << std::endl;
    const std::shared_ptr<platform::inc::inc_logger> tLogger = std::make_shared<logger>();
    ret = platform::inc::inc_protocol::getInstance().init(configFile, tLogger);

    std::cout << "platform::inc::init ret : " << ret << std::endl;
    std::cout << "Please input data_buffer" << std::endl;
    std::cin >> input_data;
    ret = platform::inc::inc_protocol::getInstance().sendAsync(platform::inc::TARGET_NODE_MASTER_MCU, ch_id, input_data.data(), static_cast<uint32_t>(input_data.size()));
    std::cout << "platform::inc::sendAsync data_size : " << input_data.size() << " send_num : " << ret << std::endl;
    ret = platform::inc::inc_protocol::getInstance().sendSync(platform::inc::TARGET_NODE_MASTER_MCU, ch_id, input_data.data(), static_cast<uint32_t>(input_data.size()));
    std::cout << "platform::inc::sendSync data_size : " << input_data.size() << " send_num : " << ret << std::endl;

    platform::inc::inc_protocol::getInstance().deinit();
    std::cout << "Exit main thread " << std::endl;
}
