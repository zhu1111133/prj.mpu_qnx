//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/**
 * \file
 */

#ifndef SOMEIP_ACCUMULATION_HANDLER_H
#define SOMEIP_ACCUMULATION_HANDLER_H

#include "ara/core/map.h"
#include "ara/core/vector.h"
#include "defines.h"
#include "log_manager.h"
#include "primitive_types.h"
#include "someip_constants.h"
#include "thread_pool.h"
#include "timer_thread_pool.h"

#include <list>
#include <memory>
#include <mutex>
#include <stdint.h>
#include <tuple>
#include <utility>

#include <queue>

#define D_UDP_TRIGGER_ALWAYS (0U)
#define D_UDP_TRIGGER_NEVER (1U)

namespace ara
{
namespace com
{
namespace someip
{
using buffer_key_t          = std::tuple<ip_endpoint_t, ip_endpoint_t, service_instance_t>;
using accumulation_buffer_t = ara::core::Map<buffer_key_t, byte_vector_ptr_t>;
using accumulation_timers_t = ara::core::Map<buffer_key_t, std::weak_ptr<timer_thread_impl>>;

struct udp_msg_data_s
{
    udp_msg_data_s(const service_instance_t p_service_instance,
                   const ip_endpoint_t& p_src,
                   const ip_endpoint_t& p_dst,
                   const byte_vector_t& p_message,
                   uint16_t p_threshold,
                   uint8_t p_trigger,
                   uint32_t p_timeout)

        : service_instance(p_service_instance),
          src(p_src),
          dst(p_dst),
          threshold(p_threshold),
          trigger(p_trigger),
          timeout(p_timeout),
          message(std::make_shared<byte_vector_t>(p_message))
    {
    }

    /* RULECHECKER_comment(1, 7, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    service_instance_t service_instance;
    ip_endpoint_t src;
    ip_endpoint_t dst;
    uint16_t threshold;
    uint8_t trigger;
    uint32_t timeout;
    byte_vector_ptr_t message;
};

/**
 * \brief  Overload of operator << for logging
 * \param[out] out Log stream
 * \param[in] value Message shared ptr
 * \return Log stream value
 */
inline ara::log::LogStream& operator<<(ara::log::LogStream& out, const buffer_key_t& value)
{
    out << "service:" << HEX_FORMAT(service_id_t((std::get<2>(value)).service_id))
        << "instance:" << HEX_FORMAT(instance_id_t((std::get<2>(value)).instance_id))
        << "major:" << HEX_FORMAT(major_version_t((std::get<2>(value)).major_ver))
        << "src:" << ara::core::String(std::get<0>(value).first) << ":" << port_t(std::get<0>(value).second)
        << "dst:" << ara::core::String(std::get<1>(value).first) << ":" << port_t(std::get<1>(value).second);
    return out;
}

using accumulation_msg_queue_t = std::queue<udp_msg_data_s>;

class accumulation_handler : public std::enable_shared_from_this<accumulation_handler>
{
public:
    accumulation_handler();
    virtual ~accumulation_handler();
    // rule of five
    accumulation_handler(const accumulation_handler&)            = delete;
    accumulation_handler(accumulation_handler&&)                 = delete;
    accumulation_handler& operator=(const accumulation_handler&) = delete;
    accumulation_handler& operator=(accumulation_handler&&)      = delete;

    void init();
    void stop();
    void accumulation_send_thread();
    void set_send_callback(const udp_send_cbk_t& p_callback);
    /* RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
    void queue_for_accumulation(const service_instance_t p_service_instance,
                                const ip_endpoint_t& p_src,
                                const ip_endpoint_t& p_dst,
                                byte_vector_t p_message,
                                uint16_t p_threshold,
                                uint8_t p_trigger,
                                uint32_t p_timeout);
    static std::list<byte_vector_t> parse_accumulated_data(byte_vector_t& p_main_vec);

private:
    void process_accumulation(const service_instance_t p_service_instance,
                              const ip_endpoint_t& p_src,
                              const ip_endpoint_t& p_dst,
                              const byte_vector_ptr_t& p_message,
                              uint16_t p_threshold,
                              uint8_t p_trigger,
                              uint32_t p_timeout);
    void buffer_timeout(const buffer_key_t& p_buffer_key);
    void send_buffer(const buffer_key_t& p_buffer_key, const byte_vector_ptr_t& p_buffer) const;
    void stop_timer(const buffer_key_t& p_buffer_key);
    bool start_timer(const buffer_key_t& p_buffer_key, uint32_t p_timeout);
    static uint32_t get_someip_header_len(byte_vector_t& p_someip_ptr, uint32_t offset);

    bool m_stop_loop = false;
    accumulation_buffer_t m_buffer_map{};
    accumulation_timers_t m_timer_map{};
    accumulation_msg_queue_t m_msg_queue{};
    udp_send_cbk_t m_tx_msg_handler{};
    std::mutex m_buffer_mutex{};
    std::mutex m_send_mutex{};
    std::mutex m_timer_mutex{};
    static std::unique_ptr<std::recursive_mutex> m_rw_mutex;
    std::condition_variable m_send_cv{};
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
