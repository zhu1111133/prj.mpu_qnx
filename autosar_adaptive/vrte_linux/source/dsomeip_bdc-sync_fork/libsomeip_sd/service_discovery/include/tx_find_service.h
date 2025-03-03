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

#ifndef SOMEIP_LIB_SD_TX_FIND_H
#define SOMEIP_LIB_SD_TX_FIND_H

#include "ara/core/string.h"
#include "defines.h"
#include "log_manager.h"
#include "primitive_types.h"
#include "sd_defines.h"
#include "someip_utility.h"
#include "thread_pool.h"

#include <ara/core/vector.h>
#include <condition_variable>
#include <map>
#include <math.h>
#include <memory>
#include <mutex>
#include <stdlib.h>

namespace ara
{
namespace com
{
namespace someip
{
using find_service_cbk_t = std::function<
    void(service_id_t service_id, instance_id_t instance_id, major_version_t major_ver, minor_version_t minor_ver)>;

class tx_find_service : public std::enable_shared_from_this<tx_find_service>
{
public:
    tx_find_service();
    tx_find_service(service_id_t service_id,
                    instance_id_t instance_id,
                    major_version_t major_ver,
                    minor_version_t minor_ver);
    ~tx_find_service();
    // rule of five
    tx_find_service(const tx_find_service&)            = delete;
    tx_find_service(tx_find_service&&)                 = delete;
    tx_find_service& operator=(const tx_find_service&) = delete;
    tx_find_service& operator=(tx_find_service&&)      = delete;

    void set_service_id(service_id_t service_id);
    void set_instance_id(instance_id_t instance_id);
    void set_major_ver(major_version_t major_ver);
    void set_minor_ver(minor_version_t minor_ver);
    void set_sd_endpoint_cfg_list(const ara::core::Vector<service_discovery_config_s>& sd_endpoint_cfg_list);
    void set_state_handling_cfg(const state_handling_cfg_s& state_handling_cfg);
    void set_find_ttl(config_param_s<ttl_t> find_ttl);
    void add_to_client_list(const ara::core::String& client_name);
    void set_server_endpoint(const ip_endpoint_t& server_endpoint);

    service_id_t get_service_id() const;
    instance_id_t get_instance_id() const;
    major_version_t get_major_ver() const;
    minor_version_t get_minor_ver() const;
    config_param_s<delay_t> get_init_delay_min() const;
    config_param_s<delay_t> get_init_delay_max() const;
    config_param_s<uint32_t> get_rep_base_delay() const;
    config_param_s<uint8_t> get_rep_max() const;
    config_param_s<ttl_t> get_find_ttl() const;
    ara::core::Vector<service_discovery_config_s> get_sd_endpoint_list() const;
    ara::core::Vector<ara::core::String> get_client_list() const;
    size_t get_client_count() const;
    ip_endpoint_t get_server_endpoint() const;

    void start_find_service();
    void stop_find_service();
    void find_service_seen();
    void set_send_find_service_cbk(const find_service_cbk_t& callback);
    void set_find_ttl_expire_cbk(const find_service_cbk_t& callback);

    bool del_from_client_list(const ara::core::String& client_name);

private:
    service_id_t m_service_id;
    instance_id_t m_instance_id;
    major_version_t m_major_ver;
    minor_version_t m_minor_ver;
    state_handling_cfg_s m_state_handling_cfg{};
    config_param_s<ttl_t> m_find_ttl{};
    ara::core::Vector<service_discovery_config_s> m_src_dst_endpoint_list{};
    ara::core::Vector<ara::core::String> m_client_name_list{};
    ip_endpoint_t m_server_endpoint{};

    find_service_cbk_t m_send_find_service_cbk;
    find_service_cbk_t m_find_ttl_expire_cbk;

    std::mutex m_phase_mutex{};

    std::condition_variable m_phase_condition{};

    std::atomic<bool> m_stop_state_machine_flag{false};

    void initial_wait_phase();
    void repetition_phase();
    void main_phase();

    void state_machine();
    void stop_state_machine();
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_TX_FIND_H
