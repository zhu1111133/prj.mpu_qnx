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

#include "tp_handler.h"

#include <exception>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 */
tp_handler::tp_handler()
    : m_tp_wait_time(0),
      m_max_buffer_size(0),
      m_expiry_count(0),
      m_tx_msg_handler(nullptr),
      m_rx_msg_handler(nullptr),
      m_cancel_overlapped_data(false)
{
}

/**
 * \brief Destructor
 */
tp_handler::~tp_handler()
{
    stop();
}

/**
 * \brief Stops active threads and timer threads
 */
void tp_handler::stop()
{
    {
        std::lock_guard<std::mutex> lock(m_rx_buffer_mutex);
        for (auto& tp_rx_buffer : m_tp_rx_buffer_map)
        {
            if (!tp_rx_buffer.second->thread_ptr.expired())
            {
                tp_rx_buffer.second->thread_ptr.lock()->stop_timer();
                m_tmr_thr_pool.release_timer_thread(tp_rx_buffer.second->thread_ptr);
            }
        }
        m_tp_rx_buffer_map.clear();
    }
}

/**
 * \brief sets TP information from configuration file
 * \param[in] p_udp_max_buffer max receive buffer size
 * \param[in] p_cancel_overlapped True if duplicate data will be cancelled else overwrite
 * \param[in] m_tp_wait_time max TP buffer wait time
 */
void tp_handler::set_tp_config(length_t p_udp_max_buffer, bool p_cancel_overlapped, length_t p_tp_wait_time)
{
    m_max_buffer_size        = static_cast<uint64_t>(p_udp_max_buffer) * SIZEOF_MB_IN_BYTES;
    m_cancel_overlapped_data = p_cancel_overlapped;
    m_tp_wait_time           = p_tp_wait_time;
    /* RULECHECKER_comment(1, 5, check_conditional_as_sub_expression, "since this is not sub expression", false) */
    LOG_DEBUG("setting TP configuration parameters { max_rx_buffer_size:"
              << m_max_buffer_size << "bytes"
              << "cancel_overlapped_data:" << (m_cancel_overlapped_data ? "true" : "false")
              << "rx_wait_timer:" << m_tp_wait_time << "ms"
              << "}")
}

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
void tp_handler::process_tx_tp_message(const service_instance_t p_service_instance,
                                       const uint32_t p_burst_size,
                                       const length_t p_segment_len,
                                       const length_t p_separation_time,
                                       const ip_endpoint_t& p_src,
                                       const ip_endpoint_t& p_dst,
                                       byte_vector_t p_tx_message) const
{
    const length_t offset_base{p_segment_len / TP_OFFSET_BASE};

    length_t start_idx(SOMEIP_HDR_FULL_LEN);
    length_t offset_value(0U);
    byte_vector_t tp_segment;
    bool is_last_segment{false};
    uint32_t burst_counter{0U};

    std::chrono::steady_clock::time_point end_time;
    // check if payload can be split into segments
    if ((p_tx_message.size() - SOMEIP_HDR_FULL_LEN) > TP_OFFSET_BASE)
    {
        /* RULECHECKER_comment(1, 9, check_conditional_as_sub_expression, "since this is not sub expression", false) */
        LOG_DEBUG("segmenting TP message { service:"
                  << HEX_FORMAT(p_service_instance.service_id) << "instance:"
                  << HEX_FORMAT(p_service_instance.instance_id) << "major:" << HEX_FORMAT(p_service_instance.major_ver)
                  << (((p_tx_message[IDX_METHOD_ID] & 0x80U) > 0U) ? "event:" : "method:")
                  << HEX_FORMAT(static_cast<uint16_t>(
                         static_cast<uint16_t>(static_cast<uint16_t>(p_tx_message[IDX_METHOD_ID]) << 8U)
                         | static_cast<uint16_t>(p_tx_message[IDX_METHOD_ID + 1U])))
                  << "delay:" << p_separation_time << "ms"
                  << "}")
        while (!is_last_segment)
        {
            // Allocate memory from the start for performance optimization
            try
            {
                tp_segment.resize(SOMEIP_AND_TP_HDR_FULL_LEN + p_segment_len);
                // All segments will carry the same SOMEIP header
                static_cast<void>(memcpy(tp_segment.data(), p_tx_message.data(), SOMEIP_HDR_FULL_LEN));
                // All segments will carry the same message type, set to TP flag
                tp_segment[IDX_MESSAGE_TYPE] |= TP_FLAG;
            }
            catch (std::exception& e)
            {
                LOG_ERROR("exception occurred:" << e.what())
            }

            set_tx_tp_segment_data(tp_segment, p_tx_message, start_idx, offset_value, is_last_segment, p_segment_len);

            // invoke callback to someip_handler
            if (m_tx_msg_handler)
            {
                /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Enum type used as function parameter can be ignored.", false) */
                m_tx_msg_handler(std::move(tp_segment), p_src, p_dst, e_send_trigger::TP_CALLBACK, p_service_instance);
            }

            // separation time processing
            if ((p_separation_time > 0U) && (!is_last_segment))
            {
                // [SWS_CM_10445]
                // If burst size is set to a value > 1 and the corresponding message is segmented, no separation time
                // shall be applied for this number of segments.
                if (p_burst_size > 1U)
                {
                    // Increase burst counter until burst size is reached
                    burst_counter = ((burst_counter + 1U) % p_burst_size);
                }
                // [SWS_CM_10445]
                // If burst size is configured, SeparationTime will be applied between bursts.
                // If burst size is not configured, SeparationTime will be applied between all frames.
                if (burst_counter == 0U)
                {
                    end_time = std::chrono::steady_clock::now() + std::chrono::milliseconds(p_separation_time);

                    do
                    {
                        std::this_thread::yield();
                    } while (std::chrono::steady_clock::now() < end_time);
                }
            }

            // update offset counter
            offset_value += offset_base;
        }
    }
    else
    {
        /* RULECHECKER_comment(1, 8, check_conditional_as_sub_expression, "since this is not sub expression", false) */
        LOG_DEBUG("segmenting TP message failed : invalid payload length { service:"
                  << HEX_FORMAT(p_service_instance.service_id) << "instance:"
                  << HEX_FORMAT(p_service_instance.instance_id) << "major:" << HEX_FORMAT(p_service_instance.major_ver)
                  << (((p_tx_message[IDX_METHOD_ID] & 0x80U) > 0U) ? "event:" : "method:")
                  << HEX_FORMAT(static_cast<uint16_t>(
                         static_cast<uint16_t>(static_cast<uint16_t>(p_tx_message[IDX_METHOD_ID]) << 8U)
                         | static_cast<uint16_t>(p_tx_message[IDX_METHOD_ID + 1U])))
                  << "payload_length: 0 }")
    }
}
/**
 * \brief sets required properties of a TP segment
 * \param[out] p_segment container for the TP segment
 * \param[in ] p_tx_message the data to be segmented
 * \param[out] p_start_idx start index of the current TP segment
 * \param[out] p_offset_value offset value of the current TP segment
 * \param[in ] p_segment_len length of each TP segment
 */
void tp_handler::set_tx_tp_segment_data(byte_vector_t& p_segment,
                                        const byte_vector_t& p_tx_message,
                                        length_t& p_start_idx,
                                        length_t& p_offset_value,
                                        bool& p_is_last_segment,
                                        const length_t p_segment_len)
{
    length_t payload_size = p_segment_len;

    // Only the upper 28 bits will be AND to 1, the lower 4 bits will be AND to 0.
    set_uint_value(p_segment, IDX_TP_OFFSET, ((p_offset_value << 4U) & 0xFFFFFFF0));

    // check if the end index not yet pointed at the end of the tx_msg (more TP segment processing)
    if ((static_cast<size_t>(p_start_idx) + p_segment_len) < p_tx_message.size())
    {
        // Set the more segment flag to 1
        p_segment[IDX_TP_MORE_FLAG] |= TP_MORE_SEGMENTS_FLAG;
    }
    else if ((static_cast<size_t>(p_start_idx) + p_segment_len) > p_tx_message.size())
    {
        // ensure that no excess data are carried over from initialized p_segment
        payload_size = static_cast<length_t>(p_tx_message.size() - p_start_idx);
        static_cast<void>(
            p_segment.erase(p_segment.cbegin()
                                + (static_cast<int64_t>(IDX_TP_PAYLOAD) + static_cast<int64_t>(payload_size)),
                            p_segment.cend()));
        p_segment.shrink_to_fit();

        // Set the more segment flag to 0
        p_segment[IDX_TP_MORE_FLAG] |= TP_LAST_SEGMENT_FLAG;
        p_is_last_segment = true;
    }
    // the end index points the end of the tx_msg (last TP segment processing)
    else
    {
        // Set the more segment flag to 0
        p_segment[IDX_TP_MORE_FLAG] |= TP_LAST_SEGMENT_FLAG;
        p_is_last_segment = true;
    }

    // Update Length field
    set_uint_value(p_segment, IDX_LENGTH, (SOMEIP_AND_TP_HDR_LEN + payload_size));

    // Copy payload to segmented vector
    static_cast<void>(
        memcpy(p_segment.data() + IDX_TP_PAYLOAD, p_tx_message.data() + p_start_idx, static_cast<size_t>(payload_size)));

    p_start_idx += p_segment_len;
}

/**
 * \brief sets the value in the buffer starting from the specified offset
 * \param[out] p_buffer the buffer where the value will be set
 * \param[in] p_offset starting index
 * \param[in] p_value value to be set
 */
void tp_handler::set_uint_value(byte_vector_t& p_buffer, const uint32_t p_offset, const uint32_t p_value)
{
    p_buffer[static_cast<size_t>(p_offset)]      = static_cast<uint8_t>((p_value >> 24U) & 0xFFU);
    p_buffer[static_cast<size_t>(p_offset) + 1U] = static_cast<uint8_t>((p_value >> 16U) & 0xFFU);
    p_buffer[static_cast<size_t>(p_offset) + 2U] = static_cast<uint8_t>((p_value >> 8U) & 0xFFU);
    p_buffer[static_cast<size_t>(p_offset) + 3U] = static_cast<uint8_t>(p_value & 0xFFU);
}

/**
 * \brief processes received TP message
 * \param[in] p_src contains source endpoint information
 * \param[in] p_dst contains destination endpoint information
 * \param[in] p_rx_message reference to received TP message
 */
/* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
void tp_handler::process_rx_tp_message(const ip_endpoint_t& p_src,
                                       const ip_endpoint_t& p_dst,
                                       byte_vector_t p_rx_message,
                                       instance_id_t instance_id)
{
    auto weak_ptr_self = std::weak_ptr<tp_handler>(shared_from_this());
    std::unique_lock<std::mutex> lock_expiry(m_rx_expiry_mutex);
    static_cast<void>(m_rx_expiry_cv.wait_for(lock_expiry, std::chrono::milliseconds(1000), [weak_ptr_self]() {
        auto weak_ptr_self_copy{weak_ptr_self.lock()};
        bool ret{true};

        if (weak_ptr_self_copy)
        {
            ret = (weak_ptr_self_copy->m_expiry_count == 0U);
        }
        else
        {
            LOG_ERROR("could not proceed in processing rx tp message, tp_handler already expired")
        }
        return ret;
    }));
    lock_expiry.unlock();

    // Validate received TP message
    if ((weak_ptr_self.lock()) && (p_rx_message.size() > SOMEIP_AND_TP_HDR_FULL_LEN))
    {
        std::lock_guard<std::mutex> lock(m_rx_buffer_mutex);

        buffer_key_s tp_key;
        set_buffer_key(p_rx_message, p_src, p_dst, instance_id, tp_key);
        bool has_valid_session_id{true};

        const length_t msg_len{get_uint_value(p_rx_message, IDX_LENGTH)};
        const bool more_segments{static_cast<bool>(p_rx_message[IDX_TP_MORE_FLAG] & TP_MORE_SEGMENTS_FLAG)};
        const uint32_t msg_offset{get_rx_tp_offset(p_rx_message)};
        const session_id_t session_id{static_cast<session_id_t>(
            static_cast<session_id_t>(static_cast<session_id_t>(p_rx_message[IDX_SESSION_ID]) << 8U)
            | static_cast<session_id_t>(p_rx_message[IDX_SESSION_ID + 1U]))};

        // Get rx buffer from map, create if it does not exist
        if (m_tp_rx_buffer_map.find(tp_key) == m_tp_rx_buffer_map.end())
        {
            m_tp_rx_buffer_map[tp_key] = std::make_shared<buffer_value_s>();
        }
        else
        {
            // Check if the existing buffer has a new session id
            // If it does, reset values in the existing buffer
            if (session_id > m_tp_rx_buffer_map[tp_key]->session_id)
            {
                stop_rx_tp_timer(m_tp_rx_buffer_map[tp_key]);
                m_tp_rx_buffer_map[tp_key]->buffer.clear();
                m_tp_rx_buffer_map[tp_key]->buffer.shrink_to_fit();
                m_tp_rx_buffer_map[tp_key]->unordered_offsets.clear();
                m_tp_rx_buffer_map[tp_key]->segment_len          = 0U;
                m_tp_rx_buffer_map[tp_key]->total_rx_len         = 0U;
                m_tp_rx_buffer_map[tp_key]->next_offset          = 0U;
                m_tp_rx_buffer_map[tp_key]->stopped              = false;
                m_tp_rx_buffer_map[tp_key]->notified             = false;
                m_tp_rx_buffer_map[tp_key]->is_last_segment_rcvd = false;
                m_tp_rx_buffer_map[tp_key]->session_id           = 0U;
            }
            else if (session_id < m_tp_rx_buffer_map[tp_key]->session_id)
            {
                has_valid_session_id = false;
            }
        }
        rx_buffer_ptr_t& tp_base = m_tp_rx_buffer_map[tp_key];

        // Buffer is not discarded and session ID and TP header is valid
        if ((has_valid_session_id) && (has_valid_header(more_segments, msg_len)))
        {
            LOG_DEBUG("received TP message {" << tp_key << " session_id:" << session_id << " offset:" << msg_offset
                                              << "}")

            tp_base->session_id = session_id;

            // Set segment length of rx_buffer
            if (tp_base->segment_len == 0U)
            {
                const length_t payload_len(msg_len - SOMEIP_AND_TP_HDR_LEN);
                if (more_segments)
                {
                    tp_base->segment_len = payload_len;
                }
                else
                {
                    // Get the next number divisible by 16 based on received payload length
                    uint32_t segment_len = ((payload_len - 1U) | 15U) + 1U;

                    // Increment segment_len by 16 until the remainder of msg_offset/segment_len is 0
                    while ((segment_len < MAX_SEGMENT_LEN) && ((msg_offset % segment_len) != 0U))
                    {
                        segment_len += 16U;
                    }
                    tp_base->segment_len = segment_len;
                }
            }

            // if last segment is received, set last segment is received flag
            if (!more_segments)
            {
                tp_base->is_last_segment_rcvd = (!more_segments);
            }

            set_rx_tp_segment_data(tp_key, tp_base, std::move(p_rx_message));
        }
        else
        {
            LOG_DEBUG("receiving TP message failed : invalid session ID or header {"
                      << tp_key << " session_id:" << session_id << " offset:" << msg_offset << "}")
            stop_rx_tp_timer(tp_base);
            del_rx_tp_buffer(tp_key);
        }
    }
    else
    {
        LOG_DEBUG("discarding rx TP message: tp handler already expired or invalid message length { message_length:"
                  << p_rx_message.size() << "}")
    }
}

/**
 * \brief sets the segment data to the rx buffer
 * \param[in ] p_tp_key identifier of each rx buffer
 * \param[out] p_tp_base pointer to rx buffer structure
 * \param[in ] p_rx_message reference to received TP segment
 */
/* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
void tp_handler::set_rx_tp_segment_data(const buffer_key_s& p_tp_key,
                                        rx_buffer_ptr_t& p_tp_base,
                                        byte_vector_t p_rx_message)
{
    const uint8_t return_code{p_rx_message[IDX_RETURN_CODE]};

    if (update_rx_buffer(p_tp_base, std::move(p_rx_message)))
    {
        // check if recv buffer exceeds max buffer size
        if (p_tp_base->total_rx_len > m_max_buffer_size)
        {
            LOG_WARN("total received segment size exceeded max buffer size : TP message incomplete {"
                     << p_tp_key << "total_rx_buffer_size:" << p_tp_base->total_rx_len
                     << "max_rx_buffer_size:" << m_max_buffer_size << "}")
            stop_rx_tp_timer(p_tp_base);
            del_rx_tp_buffer(p_tp_key);
        }
        // check if recv buffer full
        else if (p_tp_base->total_rx_len == m_max_buffer_size)
        {
            // check if all segments are received
            if (is_message_complete(p_tp_base))
            {
                stop_rx_tp_timer(p_tp_base);
                LOG_DEBUG("received complete TP message {" << p_tp_key << "session_id:" << p_tp_base->session_id << "}")

                // Update SOMEIP header (Length)
                const uint32_t payload_len{p_tp_base->total_rx_len - SOMEIP_HDR_LEN};
                set_uint_value(p_tp_base->buffer, IDX_LENGTH, payload_len);

                // Set the return code of the assembled message using the return code of the last segment
                p_tp_base->buffer[IDX_RETURN_CODE] = return_code;

                notify_someip_handler(p_tp_key, std::move(p_tp_base->buffer));
                del_rx_tp_buffer(p_tp_key);
            }
            else
            {
                LOG_DEBUG("total received segment size is equal to max buffer size : TP message incomplete {"
                          << p_tp_key << "session_id:" << p_tp_base->session_id << "}")
                stop_rx_tp_timer(p_tp_base);
                del_rx_tp_buffer(p_tp_key);
            }
        }
        else
        {
            bool restart_timer = true;
            if (p_tp_base->is_last_segment_rcvd)
            {
                // check if all segments are received
                if (is_message_complete(p_tp_base))
                {
                    restart_timer = false;
                    stop_rx_tp_timer(p_tp_base);
                    LOG_DEBUG("received complete TP message {" << p_tp_key << "session_id:" << p_tp_base->session_id
                                                               << "}")

                    // Update SOMEIP header (Length)
                    const uint32_t payload_len{p_tp_base->total_rx_len - SOMEIP_HDR_LEN};
                    set_uint_value(p_tp_base->buffer, IDX_LENGTH, payload_len);

                    // Set the return code of the assembled message using the return code of the last segment
                    p_tp_base->buffer[IDX_RETURN_CODE] = return_code;

                    notify_someip_handler(p_tp_key, std::move(p_tp_base->buffer));
                    del_rx_tp_buffer(p_tp_key);
                }
            }

            if (restart_timer)
            {
                auto weak_ptr_self = std::weak_ptr<tp_handler>(shared_from_this());
                if (p_tp_base->thread_ptr.expired())
                {
                    std::weak_ptr<timer_thread_impl> timer_ptr = m_tmr_thr_pool.get_timer_thread();
                    if (!timer_ptr.expired())
                    {
                        LOG_DEBUG("starting timer {" << p_tp_key << "session_id:" << p_tp_base->session_id << "timeout:"
                                                     << m_tp_wait_time << "ms offset:" << p_tp_base->next_offset << "}")
                        timer_ptr.lock()->set_timer(std::chrono::milliseconds(m_tp_wait_time), false);
                        timer_ptr.lock()->start_timer([weak_ptr_self, p_tp_key, &p_tp_base]() {
                            auto weak_ptr_self_copy = weak_ptr_self.lock();
                            if (weak_ptr_self_copy)
                            {
                                weak_ptr_self_copy->timer_cbk(p_tp_key, p_tp_base);
                            }
                            else
                            {
                                LOG_ERROR("could not proceed TP segment timer : tp_handler object already expired")
                            }
                        });
                    }
                    else
                    {
                        LOG_DEBUG("could not start timer : no available timer { offset:"
                                  << p_tp_base->next_offset << "buffer:" << p_tp_key
                                  << "session_id:" << p_tp_base->session_id << "}")
                    }
                    p_tp_base->thread_ptr = timer_ptr;
                }
                else
                {
                    if (p_tp_base->thread_ptr.lock()->is_running())
                    {
                        LOG_DEBUG("restarting timer {" << p_tp_key << "session_id:" << p_tp_base->session_id
                                                       << "timeout:" << m_tp_wait_time
                                                       << "ms offset:" << p_tp_base->next_offset << "}")
                        p_tp_base->thread_ptr.lock()->restart_timer();
                    }
                    else
                    {
                        LOG_DEBUG("starting timer {" << p_tp_key << "session_id:" << p_tp_base->session_id << "timeout:"
                                                     << m_tp_wait_time << "ms offset:" << p_tp_base->next_offset << "}")
                        p_tp_base->thread_ptr.lock()->set_timer(std::chrono::milliseconds(m_tp_wait_time), false);
                        p_tp_base->thread_ptr.lock()->start_timer([weak_ptr_self, p_tp_key, &p_tp_base]() {
                            auto weak_ptr_self_copy = weak_ptr_self.lock();
                            if (weak_ptr_self_copy)
                            {
                                weak_ptr_self_copy->timer_cbk(p_tp_key, p_tp_base);
                            }
                            else
                            {
                                LOG_ERROR("could not proceed TP segment timer : tp_handler object already expired")
                            }
                        });
                    }
                }
            }
        }
    }
    else
    {
        stop_rx_tp_timer(p_tp_base);
        del_rx_tp_buffer(p_tp_key);
    }
}

/**
 * \brief gets the offset of a TP segment
 * \param[in] p_segment reference to received TP segment
 * \return offset
 */
inline length_t tp_handler::get_rx_tp_offset(const byte_vector_t& p_segment)
{
    return ((static_cast<length_t>(p_segment[IDX_TP_OFFSET]) << 24U)
            | (static_cast<length_t>(p_segment[IDX_TP_OFFSET + 1U]) << 16U)
            | (static_cast<length_t>(p_segment[IDX_TP_OFFSET + 2U]) << 8U)
            | (static_cast<length_t>(p_segment[IDX_TP_OFFSET + 3U]) & 0xF0U));
}

/**
 * \brief updates the rx buffer
 * \param[out] p_tp_base pointer to rx buffer structure
 * \param[in] p_rx_message reference to received TP segment
 * \return True if update is successful
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
bool tp_handler::update_rx_buffer(rx_buffer_ptr_t& p_tp_base, byte_vector_t p_rx_message) const
{
    bool success{true};
    const uint32_t msg_offset{get_rx_tp_offset(p_rx_message)};
    const uint32_t buf_offset{msg_offset + SOMEIP_HDR_FULL_LEN};
    const size_t payload_len(p_rx_message.size() - SOMEIP_AND_TP_HDR_FULL_LEN);

    if (is_within_reorder_range(p_tp_base, msg_offset))
    {
        // Initialize buffer
        if (p_tp_base->buffer.capacity() == 0U)
        {
            init_rx_buffer(p_tp_base, p_rx_message);
        }

        if (!is_duplicate_segment(p_tp_base, msg_offset))
        {
            // Copy payload to buffer
            if (p_tp_base->buffer.size() < (buf_offset + payload_len))
            {
                try
                {
                    p_tp_base->buffer.resize(buf_offset + payload_len);
                }
                catch (std::exception& e)
                {
                    success = false;
                    LOG_ERROR("exception occurred:" << e.what())
                }
            }
            if (success)
            {
                static_cast<void>(
                    memcpy(p_tp_base->buffer.data() + buf_offset, p_rx_message.data() + IDX_TP_PAYLOAD, payload_len));
                p_tp_base->total_rx_len = static_cast<length_t>(p_tp_base->total_rx_len + payload_len);

                update_rx_next_offset(p_tp_base, msg_offset);
                LOG_DEBUG("updated rx TP buffer { total_rx_buffer_size:" << p_tp_base->total_rx_len << "}")
            }
        }
        else
        {
            if (!m_cancel_overlapped_data)
            {
                LOG_DEBUG("overwriting rx buffer : duplicate data detected { offset:" << msg_offset << "}")
                static_cast<void>(
                    memcpy(p_tp_base->buffer.data() + buf_offset, p_rx_message.data() + IDX_TP_PAYLOAD, payload_len));
            }
            else
            {
                success = false;
                LOG_DEBUG("cancelling rx buffer reassembly : duplicate data detected { offset:" << msg_offset << "}")
            }
        }
    }
    else
    {
        success = false;
        LOG_DEBUG("cancelling rx buffer reassembly : next offset is outside reassembly range { offset:"
                  << msg_offset << "next_offset:" << p_tp_base->next_offset << "}")
    }

    return success;
}

/**
 * \brief invokes callback to someip_handler to notify the received TP message
 * \param[in] p_tp_key identifier of each rx buffer
 * \param[in] p_assembled_message complete TP message
 */
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
void tp_handler::notify_someip_handler(const buffer_key_s& p_tp_key, byte_vector_t p_assembled_message) const
{
    if (m_rx_msg_handler)
    {
        m_rx_msg_handler(p_tp_key.src, p_tp_key.dst, std::move(p_assembled_message), false, p_tp_key.instance_id);
    }
}

/**
 * \brief Callback registered to use notify_message functionality of udp_handler
 * \param[in] p_callback callback function registered from udp_handler
 */
void tp_handler::set_recv_callback(const udp_recv_cbk_t& p_callback)
{
    m_rx_msg_handler = p_callback;
}

/**
 * \brief Callback registered to use send_message functionality of udp_handler
 * \param[in] p_callback callback function registered from udp_handler
 */
void tp_handler::set_send_callback(const udp_send_cbk_t& p_callback)
{
    m_tx_msg_handler = p_callback;
}

/**
 * \brief Determines whether the received TP segment has a valid header
 * \param[in] p_more_flag more segments flag defined from the TP header
 * \param[in] p_length length of received TP segment from the SOMEIP header
 * \return True if more flag = false or more flag = true and message length is divisible by 16, otherwise False
 */
bool tp_handler::has_valid_header(bool p_more_flag, const length_t p_length)
{
    bool retVal = true;

    if (p_length > SOMEIP_AND_TP_HDR_LEN)
    {
        if ((p_more_flag)
            && ((static_cast<int>(p_length) - static_cast<int>(SOMEIP_AND_TP_HDR_LEN)) % static_cast<int>(TP_OFFSET_BASE)
                != 0))
        {
            retVal = false;
            LOG_DEBUG("invalid TP header : payload length is not divisible by 16 { payload_length:" << p_length << "}")
        }
    }
    else
    {
        retVal = false;
        LOG_DEBUG("invalid TP header : payload length is invalid { payload_length:" << p_length << "}")
    }

    return retVal;
}

/**
 * \brief notifies the thread to stop
 * \param[in] p_tp_base pointer to rx buffer structure
 */
void tp_handler::stop_rx_tp_timer(rx_buffer_ptr_t& p_tp_base)
{
    if (p_tp_base != nullptr)
    {
        if (!p_tp_base->thread_ptr.expired())
        {
            p_tp_base->thread_ptr.lock()->stop_timer();
            m_tmr_thr_pool.release_timer_thread(p_tp_base->thread_ptr);
        }
    }
}

/**
 * \brief deletes the rx buffer from the map
 * \param[in] p_tp_key identifier of each rx buffer
 */
void tp_handler::del_rx_tp_buffer(const buffer_key_s& p_tp_key)
{
    LOG_DEBUG("discarding rx TP buffer {" << p_tp_key << "}")
    rx_buffer_map_itr_t itr = m_tp_rx_buffer_map.find(p_tp_key);
    if (itr != m_tp_rx_buffer_map.end())
    {
        itr->second->buffer.clear();
        itr->second->buffer.shrink_to_fit();
        static_cast<void>(m_tp_rx_buffer_map.erase(itr));
    }
}

/**
 * \brief determines whether the received TP segment was already received
 * \param[in] p_tp_base pointer to rx buffer structure
 * \param[in] p_rx_offset offset of message received
 * \return True if message had already been received, otherwise False
 */
inline bool tp_handler::is_duplicate_segment(rx_buffer_ptr_t& p_tp_base, const length_t p_rx_offset)
{
    // Segment is considered duplicate if:
    // rx segment's offset is less than the expected offset OR
    // rx segment's offset exists in the list of unordered segments
    return ((p_tp_base->next_offset > p_rx_offset)
            || (p_tp_base->unordered_offsets.find(p_rx_offset) != p_tp_base->unordered_offsets.end()));
}

/**
 * \brief determines whether the received TP segment is within reassemble range
 * \param[in] p_tp_base pointer to rx buffer structure
 * \param[in] p_rx_offset offset of segment received
 * \return True if segment can still be reassembled, otherwise False
 */
inline bool tp_handler::is_within_reorder_range(rx_buffer_ptr_t& p_tp_base, const length_t p_rx_offset)
{
    // Segment is considered within reassemble range if:
    // rx segment's offset is less than the max reorder offset
    const uint32_t max_reorder{p_tp_base->next_offset + (p_tp_base->segment_len * TP_REORDER_MAX_DISTANCE)};
    return p_rx_offset <= max_reorder;
}

/**
 * \brief updates the next expected offset
 * \param[in] p_tp_base pointer to rx buffer structure
 * \param[in] p_rx_offset offset of segment received
 */
void tp_handler::update_rx_next_offset(rx_buffer_ptr_t& p_tp_base, const length_t p_rx_offset)
{
    if (p_tp_base->next_offset == p_rx_offset)
    {
        // Update next offset
        p_tp_base->next_offset += p_tp_base->segment_len;

        // Update next offset (again) if it is already received
        while (p_tp_base->unordered_offsets.find(p_tp_base->next_offset) != p_tp_base->unordered_offsets.end())
        {
            static_cast<void>(p_tp_base->unordered_offsets.erase(p_tp_base->next_offset));
            p_tp_base->next_offset += p_tp_base->segment_len;
        }
    }
    else
    {
        // Add offset to set of offsets within reorder range
        static_cast<void>(p_tp_base->unordered_offsets.emplace(p_rx_offset));
    }
}

/**
 * \brief determines whether the TP message is complete
 * \param[in] p_tp_base pointer to rx buffer structure
 * \return true if TP message is complete, otherwise false
 */
inline bool tp_handler::is_message_complete(rx_buffer_ptr_t& p_tp_base)
{
    // Message is considered complete if:
    // total rx payload length is greater than the last rx offset AND
    // total rx payload length is less than or equal to next expected offset AND
    // unordered offsets list is empty
    // if last segment is already received
    const uint32_t last_offset(p_tp_base->next_offset - p_tp_base->segment_len);
    const uint32_t total_payload_len(p_tp_base->total_rx_len - SOMEIP_HDR_FULL_LEN);
    return ((total_payload_len > last_offset) && (total_payload_len <= p_tp_base->next_offset)
            && (p_tp_base->unordered_offsets.empty()) && (p_tp_base->is_last_segment_rcvd));
}

/**
 * \brief Thread callback function for executing timer
 * \param[in] p_tp_key identifier of each rx buffer
 * \param[in] p_tp_base pointer to rx buffer structure
 */
void tp_handler::timer_cbk(const buffer_key_s& p_tp_key, rx_buffer_ptr_t& p_tp_base)
{
    std::unique_lock<std::mutex> lock_expiry(m_rx_expiry_mutex);
    m_expiry_count++;
    lock_expiry.unlock();
    {
        // Mutex is used to ensure that timer is accessed 1 thread at a time
        std::lock_guard<std::mutex> lock(m_rx_buffer_mutex);
        LOG_DEBUG("wait timer has expired {" << p_tp_key << "offset:" << p_tp_base->next_offset << "}")
        if (!p_tp_base->thread_ptr.expired())
        {
            m_tmr_thr_pool.release_timer_thread(p_tp_base->thread_ptr);
            del_rx_tp_buffer(p_tp_key);
        }
    }

    lock_expiry.lock();
    m_expiry_count--;
    lock_expiry.unlock();

    m_rx_expiry_cv.notify_one();
}

/**
 * \brief gets the value from the buffer starting from the specified offset
 * \param[in] p_buffer the buffer where the value will be retrieved
 * \param[in] p_offset starting index
 * \return retrieved value
 */
uint32_t tp_handler::get_uint_value(const byte_vector_t& p_buffer, const uint32_t p_offset)
{
    return (static_cast<uint32_t>(p_buffer[static_cast<size_t>(p_offset)]) << 24U)
           | (static_cast<uint32_t>(p_buffer[static_cast<size_t>(p_offset) + 1U]) << 16U)
           | (static_cast<uint32_t>(p_buffer[static_cast<size_t>(p_offset) + 2U]) << 8U)
           | static_cast<uint32_t>(p_buffer[static_cast<size_t>(p_offset) + 3U]);
}

/**
 * \brief sets the key based on the specified values
 * \param[in] p_rx_message reference to received TP segment
 * \param[in] p_src contains source endpoint information
 * \param[in] p_dst contains destination endpoint information
 * \param[out] key buffer key
 */
void tp_handler::set_buffer_key(const byte_vector_t& p_rx_message,
                                const ip_endpoint_t& p_src,
                                const ip_endpoint_t& p_dst,
                                instance_id_t instance_id,
                                buffer_key_s& key)
{
    key.src       = p_src;
    key.dst       = p_dst;
    key.msg_id    = get_uint_value(p_rx_message, IDX_MESSAGE_ID);
    key.client_id = static_cast<client_id_t>(
        static_cast<client_id_t>(static_cast<client_id_t>(p_rx_message[IDX_CLIENT_ID]) << 8U)
        | static_cast<client_id_t>(p_rx_message[IDX_CLIENT_ID + 1U]));
    key.instance_id = instance_id;
}

/**
 * \brief allocates memory to the rx buffer and copies the SOMEIP header
 * \param[out] p_tp_base pointer to rx buffer structure
 * \param[in] p_rx_message reference to received TP segment
 */
void tp_handler::init_rx_buffer(rx_buffer_ptr_t& p_tp_base, const byte_vector_t& p_rx_message) const
{
    // Allocate memory and copy SOMEIP Header
    try
    {
        p_tp_base->buffer.reserve(m_max_buffer_size);

        p_tp_base->buffer.resize(SOMEIP_HDR_FULL_LEN);
        static_cast<void>(memcpy(p_tp_base->buffer.data(), p_rx_message.data(), SOMEIP_HDR_FULL_LEN));
    }
    catch (std::exception& e)
    {
        LOG_ERROR("exception occurred:" << e.what())
    }

    // Reset TP-Flag
    p_tp_base->buffer[IDX_MESSAGE_TYPE] = static_cast<uint8_t>(p_tp_base->buffer[IDX_MESSAGE_TYPE]
                                                               & static_cast<uint8_t>(~TP_FLAG));

    // Update total receive length
    p_tp_base->total_rx_len = SOMEIP_HDR_FULL_LEN;
}

} // namespace someip
} // namespace com
} // namespace ara
