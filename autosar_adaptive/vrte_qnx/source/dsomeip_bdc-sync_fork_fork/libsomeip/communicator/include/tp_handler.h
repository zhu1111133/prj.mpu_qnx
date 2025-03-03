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

#ifndef SOMEIP_TP_HANDLER_H
#define SOMEIP_TP_HANDLER_H

#include "ara/core/map.h"
#include "ara/core/vector.h"
#include "defines.h"
#include "log_manager.h"
#include "primitive_types.h"
#include "timer_thread_pool.h"

#include <algorithm>
#include <chrono>
#include <iterator>
#include <memory>
#include <set>
#include <utility>

namespace ara
{
namespace com
{
namespace someip
{
constexpr uint32_t MAX_SEGMENT_LEN = 1392U; // unit: bytes
/**
 * \brief Struct used for keeping information of the endpoint and key (message_id, client_id and instance_id)
 */
struct buffer_key_s
{
    /* RULECHECKER_comment(1, 5, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    ip_endpoint_t src;
    ip_endpoint_t dst;
    message_id_t msg_id;
    client_id_t client_id;
    instance_id_t instance_id;

    inline bool operator==(const buffer_key_s& value) const
    {
        return ((src == value.src) && (dst == value.dst) && (msg_id == value.msg_id) && (client_id == value.client_id)
                && (instance_id == value.instance_id));
    }

    inline bool operator<(const buffer_key_s& value) const
    {
        return (std::tie(src, dst, msg_id, client_id, instance_id)
                < std::tie(value.src, value.dst, value.msg_id, value.client_id, value.instance_id));
    }
};

/**
 * \brief  Overload of operator << for logging
 * \param[out] out Log stream
 * \param[in] value Message shared ptr
 * \return Log stream value
 */
inline ara::log::LogStream& operator<<(ara::log::LogStream& out, const buffer_key_s& value)
{
    out << "message id:" << HEX_FORMAT(value.msg_id) << "client id:" << HEX_FORMAT(value.client_id);
    return out;
}
/**
 * \brief Struct used for keeping information of the information needs tp buffer
 */
struct buffer_value_s
{
    /* RULECHECKER_comment(1, 10, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    length_t segment_len{0U};
    length_t total_rx_len{0U};
    uint32_t next_offset{0U};
    std::weak_ptr<timer_thread_impl> thread_ptr{};
    ara::core::Vector<uint8_t> buffer{};
    std::set<uint32_t> unordered_offsets{}; // contains offsets for reordering
    bool stopped{false};                    // flag to determine if thread is stopped
    bool notified{false};                   // flag to determine if thread is notified
    bool is_last_segment_rcvd{false};       // flag to determine if last segment is received in buffer
    session_id_t session_id{0U};
};

using byte_vector_t = ara::core::Vector<uint8_t>;
/* RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
using udp_recv_cbk_t
    = std::function<void(const ip_endpoint_t&, const ip_endpoint_t&, byte_vector_t, bool, instance_id_t)>;
using rx_buffer_ptr_t     = std::shared_ptr<buffer_value_s>;
using rx_buffer_map_t     = std::map<buffer_key_s, rx_buffer_ptr_t>;
using rx_buffer_map_itr_t = std::map<buffer_key_s, rx_buffer_ptr_t>::iterator;

/**
 * \brief Message class used for methods and variables from tp_handler
 */
class tp_handler : public std::enable_shared_from_this<tp_handler>
{
public:
    /**
     * \brief Constructor
     */
    tp_handler();
    /**
     * \brief Destructor
     */
    ~tp_handler();
    // rule of five
    tp_handler(const tp_handler&) = delete;
    tp_handler(tp_handler&&)      = delete;
    tp_handler& operator=(const tp_handler&) = delete;
    tp_handler& operator=(tp_handler&&) = delete;
    /**
     * \brief Stops active threads and timer threads
     */
    void stop();
    /**
     * \brief sets TP information from configuration file
     * \param[in] p_udp_max_buffer max receive buffer size
     * \param[in] p_cancel_overlapped True if duplicate data will be cancelled else overwrite
     * \param[in] m_tp_wait_time max TP buffer wait time
     */
    void set_tp_config(length_t p_udp_max_buffer, bool p_cancel_overlapped, length_t p_tp_wait_time);
    /**
     * \brief processing for UDP messages which are judged to be segmented
     * \param[in] p_service_instance Service ID and Instance ID associated with the message
     * \param[in] p_burst_size number of segments transmitted in a burst ignoring separation time
     * \param[in] p_segment_len length of each TP segment
     * \param[in] p_separation_time separation time between sending of TP segments
     * \param[in] p_src contains source endpoint information
     * \param[in] p_dst contains destination endpoint information
     * \param[in] p_tx_message the data to be segmented
     */
    /* RULECHECKER_comment(7, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
    void process_tx_tp_message(const service_instance_t p_service_instance,
                               const uint32_t p_burst_size,
                               const length_t p_segment_len,
                               const length_t p_separation_time,
                               const ip_endpoint_t& p_src,
                               const ip_endpoint_t& p_dst,
                               byte_vector_t p_tx_message) const;
    /* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
    /**
     * \brief processes received TP message
     * \param[in] p_src contains source endpoint information
     * \param[in] p_dst contains destination endpoint information
     * \param[in] p_rx_message reference to received TP message
     * \param[in] instance_id Instance ID
     */
    void process_rx_tp_message(const ip_endpoint_t& p_src,
                               const ip_endpoint_t& p_dst,
                               byte_vector_t p_rx_message,
                               instance_id_t instance_id);
    /**
     * \brief Callback registered to use notify_message functionality of udp_handler
     * \param[in] p_callback callback function registered from udp_handler
     */
    void set_recv_callback(const udp_recv_cbk_t& p_callback);
    /**
     * \brief Callback registered to use send_message functionality of udp_handler
     * \param[in] p_callback callback function registered from udp_handler
     */
    void set_send_callback(const udp_send_cbk_t& p_callback);

private:
    uint32_t m_tp_wait_time;
    uint64_t m_max_buffer_size;
    uint8_t m_expiry_count;
    udp_send_cbk_t m_tx_msg_handler;
    udp_recv_cbk_t m_rx_msg_handler;
    rx_buffer_map_t m_tp_rx_buffer_map{};
    bool m_cancel_overlapped_data;

    std::mutex m_rx_buffer_mutex{};
    std::mutex m_rx_expiry_mutex{};
    std::condition_variable m_rx_expiry_cv{};

    static void set_tx_tp_segment_data(byte_vector_t& p_segment,
                                       const byte_vector_t& p_tx_message,
                                       length_t& p_start_idx,
                                       length_t& p_offset_value,
                                       bool& p_is_last_segment,
                                       const length_t p_segment_len);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
    void set_rx_tp_segment_data(const buffer_key_s& p_tp_key, rx_buffer_ptr_t& p_tp_base, byte_vector_t p_rx_message);
    static void set_uint_value(byte_vector_t& p_buffer, const uint32_t p_offset, const uint32_t p_value);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
    void notify_someip_handler(const buffer_key_s& p_tp_key, byte_vector_t p_assembled_message) const;
    static void update_rx_next_offset(rx_buffer_ptr_t& p_tp_base, const length_t p_rx_offset);
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
    bool update_rx_buffer(rx_buffer_ptr_t& p_tp_base, byte_vector_t p_rx_message) const;

    static void stop_rx_tp_timer(rx_buffer_ptr_t& p_tp_base);
    void del_rx_tp_buffer(const buffer_key_s& p_tp_key);

    static bool has_valid_header(bool p_more_flag, const length_t p_length);
    static bool is_within_reorder_range(rx_buffer_ptr_t& p_tp_base, const length_t p_rx_offset);
    static bool is_duplicate_segment(rx_buffer_ptr_t& p_tp_base, const length_t p_rx_offset);
    static bool is_message_complete(rx_buffer_ptr_t& p_tp_base);

    static uint32_t get_uint_value(const byte_vector_t& p_buffer, const uint32_t p_offset);
    static length_t get_rx_tp_offset(const byte_vector_t& p_segment);

    void timer_cbk(const buffer_key_s& p_tp_key, rx_buffer_ptr_t& p_tp_base);

    static void set_buffer_key(const byte_vector_t& p_rx_message,
                               const ip_endpoint_t& p_src,
                               const ip_endpoint_t& p_dst,
                               instance_id_t instance_id,
                               buffer_key_s& key);
    void init_rx_buffer(rx_buffer_ptr_t& p_tp_base, const byte_vector_t& p_rx_message) const;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
