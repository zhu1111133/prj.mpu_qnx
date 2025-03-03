#ifndef SOMEIP_ACCUMULATION_HANDLER_H
#define SOMEIP_ACCUMULATION_HANDLER_H

#include "ara/core/map.h"
#include "ara/core/vector.h"
#include "defines.h"
#include "primitive_types.h"
#include "someip_constants.h"

#include <list>
#include <memory>
#include <mutex>
#include <stdint.h>
#include <tuple>
#include <utility>

#include <queue>

#define D_UDP_TRIGGER_ALWAYS (0U)
#define D_UDP_TRIGGER_NEVER (1U)

#define D_UDP_ACCU_NOT_SET (0)
#define D_UDP_ACCU_INSERT (1)
#define D_UDP_ACCU_DELETE (2)

namespace ara
{
namespace com
{
namespace someip
{
using udp_send_cbk_t = std::function<
    void(ara::core::Vector<uint8_t>, const ip_endpoint_t&, const ip_endpoint_t&, e_send_trigger, const service_instance_t)>;

class accumulation_handler : public std::enable_shared_from_this<accumulation_handler>
{
public:
    accumulation_handler();
    virtual ~accumulation_handler();

    void init();
    void stop();

    void queue_for_accumulation(const service_instance_t p_svc_key,
                                const ip_endpoint_t& p_src,
                                const ip_endpoint_t& p_dst,
                                byte_vector_t p_message,
                                uint16_t p_buffer_size,
                                uint8_t p_trigger,
                                uint32_t p_timer_value);

    void set_send_callback(const udp_send_cbk_t& p_callback);

    static std::list<byte_vector_t> parse_accumulated_data(byte_vector_t& p_main_vec);

    void process_udp_message_stub(ara::core::Vector<uint8_t> tx_message,
                                  ip_endpoint_t src_endpoint,
                                  ip_endpoint_t dst_endpoint,
                                  e_send_trigger trigger,
                                  service_instance_t instance);

    static udp_send_cbk_t m_tx_msg_handler;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
