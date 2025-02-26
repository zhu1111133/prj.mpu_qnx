//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
#include "accumulation_handler.h"

/**
 * \file
 */

namespace ara
{
namespace com
{
namespace someip
{
std::unique_ptr<std::recursive_mutex> accumulation_handler::m_rw_mutex{nullptr};

/**
 * \brief Constructor
 */
accumulation_handler::accumulation_handler()
{
    m_rw_mutex = std::make_unique<std::recursive_mutex>();
}

/**
 * \brief Destructor
 */
accumulation_handler::~accumulation_handler()
{
    stop();
}

/**
 * \brief Initializes accumulation_handler
 */
void accumulation_handler::init()
{
    std::weak_ptr<thread_impl> accumulation_send_ptr{m_thr_pool.get_thread()};
    auto weak_ptr_self = std::weak_ptr<accumulation_handler>(shared_from_this());
    if (!accumulation_send_ptr.expired())
    {
        accumulation_send_ptr.lock()->run([weak_ptr_self]() {
            auto weak_ptr_self_copy = weak_ptr_self.lock();
            if (weak_ptr_self_copy)
            {
                weak_ptr_self_copy->accumulation_send_thread();
            }
            else
            {
                LOG_ERROR("could not proceed accumulation send thread : accumulation_handler object already expired")
            }
        });
    }
    else
    {
        LOG_ERROR("could not start accumulation send thread : no available thread")
    }
}

/**
 * \brief stop active threads and timer threads
 */
void accumulation_handler::stop()
{
    {
        std::lock_guard<std::mutex> lock(m_send_mutex);
        m_stop_loop = true;
    }
    m_send_cv.notify_one();
    {
        std::lock_guard<std::mutex> timers_lock(m_timer_mutex);
        accumulation_timers_t::iterator it;
        for (it = m_timer_map.begin(); it != m_timer_map.end(); ++it)
        {
            if (!it->second.expired())
            {
                it->second.lock()->stop_timer();
                m_tmr_thr_pool.release_timer_thread(it->second);
            }
        }
        m_timer_map.clear();
    }
    {
        std::lock_guard<std::mutex> buffer_lock(m_buffer_mutex);
        m_buffer_map.clear();
    }
}

/**
 * \brief Callback registered to use send_message functionality of udp_handler
 * \param[in] p_callback callback of send_message function from udp_handler
 */
void accumulation_handler::set_send_callback(const udp_send_cbk_t& p_callback)
{
    m_tx_msg_handler = p_callback;
}

/**
 * \brief pushes data to be accumulated in accumulation queue before being processed
 * \param[in] p_service_instance unique service-instance ID combination of message
 * \param[in] p_src source address and port endpoint information
 * \param[in] p_dst destination address and port endpoint information
 * \param[in] p_message message to be accumulated in byte vector format
 * \param[in] p_threshold buffer size of specific event/method based on config file
 * \param[in] p_trigger  udp trigger of specific event/method based on config file
 * \param[in] p_timeout timeout value of specific event/method based on config file
 */
/* RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter, "since the move constructor is executed and it's not an expensive copy", false) */
void accumulation_handler::queue_for_accumulation(const service_instance_t p_service_instance,
                                                  const ip_endpoint_t& p_src,
                                                  const ip_endpoint_t& p_dst,
                                                  byte_vector_t p_message,
                                                  uint16_t p_threshold,
                                                  uint8_t p_trigger,
                                                  uint32_t p_timeout)
{
    udp_msg_data_s msg_info(p_service_instance, p_src, p_dst, p_message, p_threshold, p_trigger, p_timeout);

    bool was_empty(false);

    {
        std::lock_guard<std::mutex> mutex_lock(m_send_mutex);
        was_empty = m_msg_queue.empty();
        m_msg_queue.push(msg_info);
    }

    if (was_empty)
    {
        m_send_cv.notify_one();
    }
}

/**
 * \brief accumulates messages pushed into accumulation queue
 */
void accumulation_handler::accumulation_send_thread()
{
    while (!m_stop_loop)
    {
        std::unique_lock<std::mutex> lock(m_send_mutex);
        auto weak_ptr_self = std::weak_ptr<accumulation_handler>(shared_from_this());
        m_send_cv.wait(lock, [weak_ptr_self]() {
            bool ret                = true;
            auto weak_ptr_self_copy = weak_ptr_self.lock();
            if (weak_ptr_self_copy)
            {
                ret = ((weak_ptr_self_copy->m_stop_loop) || (!weak_ptr_self_copy->m_msg_queue.empty()));
            }
            else
            {
                LOG_DEBUG("could not proceed accumulation send wait() : accumulation_handler object already expired")
            }
            return ret;
        });

        if ((!m_stop_loop) && (!m_msg_queue.empty()))
        {
            udp_msg_data_s msg_info = m_msg_queue.front();
            m_msg_queue.pop();
            lock.unlock();

            process_accumulation(msg_info.service_instance,
                                 msg_info.src,
                                 msg_info.dst,
                                 msg_info.message,
                                 msg_info.threshold,
                                 msg_info.trigger,
                                 msg_info.timeout);
        }
    }
}

/**
 * \brief processing for message that was queued for accumulation
 * \param[in] p_service_instance unique service-instance ID combination of message
 * \param[in] p_src source address and port endpoint information
 * \param[in] p_dst destination address and port endpoint information
 * \param[in] p_message message to be accumulated in byte vector format
 * \param[in] p_threshold buffer size of specific event/method based on config file
 * \param[in] p_trigger  udp trigger of specific event/method based on config file
 * \param[in] p_timeout timeout value of specific event/method based on config file
 */
void accumulation_handler::process_accumulation(const service_instance_t p_service_instance,
                                                const ip_endpoint_t& p_src,
                                                const ip_endpoint_t& p_dst,
                                                const byte_vector_ptr_t& p_message,
                                                uint16_t p_threshold,
                                                uint8_t p_trigger,
                                                uint32_t p_timeout)
{
    std::unique_lock<std::recursive_mutex> lock(*m_rw_mutex);
    if ((p_message != nullptr) && (p_message->size() > 0U))
    {
        byte_vector_ptr_t buffer;
        buffer_key_t key = std::make_tuple(p_src, p_dst, p_service_instance);

        std::unique_lock<std::mutex> buffer_lock(m_buffer_mutex);
        auto key_itr = m_buffer_map.find(key);
        if (key_itr != m_buffer_map.end())
        {
            buffer = key_itr->second;
        }
        else
        {
            buffer            = std::make_shared<byte_vector_t>();
            m_buffer_map[key] = buffer;
        }
        buffer_lock.unlock();

        // [SWS_CM_10389] [SWS_CM_10390] [SWS_CM_80019] [SWS_CM_80020]
        // If adding the method response or event to the buffer would lead to a message larger than the maximum possible
        // size. In this case the actual buffer shall be triggered before handling the new event or method response.
        if ((!buffer->empty()) && ((buffer->size() + p_message->size()) > p_threshold))
        {
            stop_timer(key);
            LOG_DEBUG(
                "sending accumulated message : buffer + message size is greater than buffer threshold { buffer size:"
                << buffer->size() << "message size:" << p_message->size() << "buffer threshold:" << p_threshold << key
                << "}")
            send_buffer(key, buffer);
        }

        // Insert new msg to a new/existing buffer
        buffer_lock.lock();
        static_cast<void>(buffer->insert(buffer->cend(), p_message->begin(), p_message->end()));
        buffer_lock.unlock();

        // [SWS_CM_10389] [SWS_CM_10390] [SWS_CM_80019] [SWS_CM_80020]
        // When the buffer size defined by the attribute udpCollectionBufferSizeThreshold is reached, start data transmission
        if (buffer->size() >= p_threshold)
        {
            stop_timer(key);
            LOG_DEBUG("sending accumulated message : buffer threshold reached { buffer size:"
                      << buffer->size() << "buffer threshold:" << p_threshold << key << "}")
            send_buffer(key, buffer);
        }
        else
        {
            // [SWS_CM_10389] [SWS_CM_10390] [SWS_CM_80019] [SWS_CM_80020]
            // When a SOME/IP message needs to be transmitted for which the udpCollectionTrigger is set to always, start
            // data transmission
            if ((p_trigger == D_UDP_TRIGGER_ALWAYS) ||
                // [SWS_CM_10389] [SWS_CM_10390] [SWS_CM_80019] [SWS_CM_80020]
                // When the udpCollectionBufferTimeout is reached for one of the SOME/IP message already aggregated in
                // the buffer, start data transmission
                ((p_trigger == D_UDP_TRIGGER_NEVER) && (p_timeout == 0U)))
            {
                stop_timer(key);
                LOG_DEBUG("sending accumulated message { collection trigger:" << p_trigger << "timer value:"
                                                                              << p_timeout << key << "}")
                send_buffer(key, buffer);
            }
            else
            {
                LOG_DEBUG("accumulating SOMEIP messages { collection trigger:"
                          << p_trigger << "timer value:" << p_timeout << "buffer size:" << buffer->size() << key << "}")
                bool is_started = start_timer(key, p_timeout);
                if (!is_started)
                {
                    LOG_DEBUG("sending accumulated message : timer was not started {" << key << "}")
                    send_buffer(key, buffer);
                }
            }
        }
    }
    lock.unlock();
}

/**
 * \brief Send accumulated buffer upon timeout and deletes the buffer key from the map
 * \param[in] p_buffer_key unique combination of values used to differentiate accumulation buffers
 */
void accumulation_handler::buffer_timeout(const buffer_key_t& p_buffer_key)
{
    LOG_TRACE("START")
    std::unique_lock<std::recursive_mutex> lock(*m_rw_mutex);
    LOG_DEBUG("accumulation timer has expired for {" << p_buffer_key << "}")

    byte_vector_ptr_t buffer;
    {
        std::lock_guard<std::mutex> buffer_lock(m_buffer_mutex);
        auto key_itr = m_buffer_map.find(p_buffer_key);
        if (key_itr != m_buffer_map.end())
        {
            buffer = key_itr->second;
        }
    }
    if ((buffer != nullptr) && (buffer->size() > 0U))
    {
        // [SWS_CM_10389] [SWS_CM_10390] [SWS_CM_80019] [SWS_CM_80020]
        // When the udpCollectionBufferTimeout is reached for one of the SOME/IP message already aggregated in
        // the buffer, start data transmission
        LOG_DEBUG("sending accumulated message : timeout reached {" << p_buffer_key << "}")
        send_buffer(p_buffer_key, buffer);
    }

    stop_timer(p_buffer_key);
    lock.unlock();
    LOG_TRACE("END")
}

/**
 * \brief Processes sending of buffer
 * \param[in] p_buffer_key unique combination of values used to differentiate accumulation buffers
 * \param[in] p_buffer message to be accumulated in byte vector format
 */
void accumulation_handler::send_buffer(const buffer_key_t& p_buffer_key, const byte_vector_ptr_t& p_buffer) const
{
    if ((m_tx_msg_handler) && (p_buffer))
    {
        /* RULECHECKER_comment(4, 1, check_enum_usage_overloaded_operator, "Enum type used as function parameter can be ignored.", false) */
        m_tx_msg_handler(std::move(*p_buffer),
                         std::get<0>(p_buffer_key),
                         std::get<1>(p_buffer_key),
                         e_send_trigger::ACCUMULATION_CALLBACK,
                         std::get<2>(p_buffer_key));
    }
    else
    {
        LOG_WARN("could not send accumulated message : message handler not set or message is null {" << p_buffer_key
                                                                                                     << "}")
    }
}

/**
 * \brief Stops the running timer and deletes the information from the timer map
 * \param[in] p_buffer_key unique combination of values used to differentiate accumulation buffers
 */
void accumulation_handler::stop_timer(const buffer_key_t& p_buffer_key)
{
    std::lock_guard<std::mutex> timers_lock(m_timer_mutex);
    auto key_itr = m_timer_map.find(p_buffer_key);
    if (key_itr != m_timer_map.end())
    {
        if (!key_itr->second.expired())
        {
            key_itr->second.lock()->stop_timer();
            m_tmr_thr_pool.release_timer_thread(key_itr->second);
        }
        static_cast<void>(m_timer_map.erase(p_buffer_key));
    }
}

/**
 * \brief Starts or restarts the timer based on the timer value
 * \param[in] p_buffer_key unique combination of values used to differentiate accumulation buffers
 * \param[in] p_timeout timeout value of specific event/method based on config file
 * \return True if timer is started/restarted otherwise, False
 */
bool accumulation_handler::start_timer(const buffer_key_t& p_buffer_key, uint32_t p_timeout)
{
    bool is_started{false};
    std::weak_ptr<timer_thread_impl> timer_ptr;
    std::lock_guard<std::mutex> timers_lock(m_timer_mutex);
    auto key_itr = m_timer_map.find(p_buffer_key);
    if (key_itr != m_timer_map.end())
    {
        timer_ptr = key_itr->second;
    }
    else
    {
        timer_ptr                 = m_tmr_thr_pool.get_timer_thread();
        m_timer_map[p_buffer_key] = timer_ptr;
    }
    if (!timer_ptr.expired())
    {
        is_started = true;
        if (timer_ptr.lock()->is_running())
        {
            time_t running_time(timer_ptr.lock()->get_remaining_time() / TIME_ONE_SECOND_IN_MS_VAL);
            if (p_timeout < running_time)
            {
                LOG_DEBUG("restarting accumulation timer : remaining time is greater than new message timeout {"
                          "remaining_time:"
                          << running_time << "ms new_timeout:" << p_timeout << "ms" << p_buffer_key << "}")
                timer_ptr.lock()->set_timer(std::chrono::milliseconds(p_timeout));
                timer_ptr.lock()->restart_timer();
            }
        }
        else
        {
            LOG_DEBUG("starting accumulation timer { timeout:" << p_timeout << "ms" << p_buffer_key << "}")
            timer_ptr.lock()->set_timer(std::chrono::milliseconds(p_timeout));
            auto weak_ptr_self = std::weak_ptr<accumulation_handler>(shared_from_this());
            timer_ptr.lock()->start_timer([weak_ptr_self, p_buffer_key]() {
                auto weak_ptr_self_copy = weak_ptr_self.lock();
                if (weak_ptr_self_copy)
                {
                    weak_ptr_self_copy->buffer_timeout(p_buffer_key);
                }
                else
                {
                    LOG_DEBUG("could not proceed accumulation timer: accumulation_handler object already expired {"
                              << p_buffer_key << "}")
                }
            });
        }
    }
    else
    {
        LOG_DEBUG("could not start accumulation timer: no available timer {" << p_buffer_key << "}")
        static_cast<void>(m_timer_map.erase(p_buffer_key));
    }
    return is_started;
}

/**
 * \brief Retrieves length defined in accumulated SOME/IP message based on offset
 * \param[in] p_someip_ptr SOME/IP message in byte vector format
 * \param[in] offset start index of SOME/IP header to be checked
 * \return length field value of SOME/IP header being checked
 */
uint32_t accumulation_handler::get_someip_header_len(byte_vector_t& p_someip_ptr, uint32_t offset)
{
    return (static_cast<uint32_t>(p_someip_ptr[static_cast<size_t>(offset) + 4U]) << 24U)
           | (static_cast<uint32_t>(p_someip_ptr[static_cast<size_t>(offset) + 5U]) << 16U)
           | (static_cast<uint32_t>(p_someip_ptr[static_cast<size_t>(offset) + 6U]) << 8U)
           | static_cast<uint32_t>(p_someip_ptr[static_cast<size_t>(offset) + 7U]);
}

/**
 * \brief Parses accumulated data and returns a list of vectors(messages)
 * \param[in] p_main_vec vector containing accumulated messages
 * \return std::list<byte_vector_t> list of vectors from parsed accumulated message
 */
std::list<byte_vector_t> accumulation_handler::parse_accumulated_data(byte_vector_t& p_main_vec)
{
    std::list<byte_vector_t> accumulated_data;

    uint32_t offset(0U);

    while (offset < p_main_vec.size())
    {
        uint32_t accu_vec_size = get_someip_header_len(p_main_vec, offset) + MSG_ID_HEADER_SIZE + LEN_HEADER_SIZE;

        if ((static_cast<size_t>(offset) + accu_vec_size) <= p_main_vec.size())
        {
            byte_vector_t::const_iterator vec_start = std::next(p_main_vec.cbegin(), static_cast<int64_t>(offset));
            byte_vector_t::const_iterator vec_end   = std::next(p_main_vec.cbegin(),
                                                              static_cast<int64_t>(offset)
                                                                  + static_cast<int64_t>(
                                                                      get_someip_header_len(p_main_vec, offset))
                                                                  + static_cast<int32_t>(MSG_ID_HEADER_SIZE)
                                                                  + static_cast<int32_t>(LEN_HEADER_SIZE));
            byte_vector_t accumulated_vec(vec_start, vec_end);
            static_cast<void>(accumulated_data.emplace(accumulated_data.cend(), accumulated_vec));

            offset += static_cast<uint32_t>(accumulated_vec.size());
        }
        else
        {
            LOG_DEBUG("parsing accumulated messages failed : message is incomplete")
            break;
        }
    }

    if (accumulated_data.size() > 0U)
    {
        LOG_DEBUG("parsed accumulated messages { count:" << accumulated_data.size() << "}")
    }
    else
    {
        LOG_DEBUG("parsing accumulated messages failed : incorrect message size { count:" << accumulated_data.size()
                                                                                          << "}")
    }

    return accumulated_data;
}

} // namespace someip
} // namespace com
} // namespace ara
