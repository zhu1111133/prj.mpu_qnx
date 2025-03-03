#ifndef SOMEIP_SD_MANAGER_H
#define SOMEIP_SD_MANAGER_H

#include <ara/core/string.h>
#include <iostream>
#include <primitive_types.h>

namespace ara
{
namespace com
{
namespace someip
{
enum class class_state : uint8_t
{
    UNKNOWN     = 0,
    INITIALIZED = 1,
    STARTED     = 2,
    STOPPED     = 3
};

enum class sd_message : uint8_t
{
    UNKNOWN            = 0,
    FIND_SERVICE       = 1,
    STOP_FIND_SERVICE  = 2,
    OFFER_SERVICE      = 3,
    STOP_OFFER_SERVICE = 4,
    SUBSCRIBE          = 5,
    UNSUBSCRIBE        = 6,
    SUBSCRIBE_ACK      = 7,
    SUBSCRIBE_NACK     = 8
};

class service_discovery_manager
{
public:
    static service_discovery_manager& get();

    class_state m_state{class_state::UNKNOWN};
    sd_message m_sd_message{sd_message::UNKNOWN};
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
