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

#ifndef SOMEIP_LIB_SD_TX_OFFER_H
#define SOMEIP_LIB_SD_TX_OFFER_H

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
using send_offer_service_cbk_t = std::function<
    void(service_id_t service_id, instance_id_t instance_id, major_version_t major_ver, minor_version_t minor_ver)>;

class tx_offer_service : public std::enable_shared_from_this<tx_offer_service>
{
public:
    tx_offer_service();
    tx_offer_service(const ara::core::String& server_app_name,
                     service_id_t service_id,
                     instance_id_t instance_id,
                     major_version_t major_ver,
                     minor_version_t minor_ver);
    ~tx_offer_service();
    // rule of five
    tx_offer_service(const tx_offer_service&)            = delete;
    tx_offer_service(tx_offer_service&&)                 = delete;
    tx_offer_service& operator=(const tx_offer_service&) = delete;
    tx_offer_service& operator=(tx_offer_service&&)      = delete;

    void set_server_app_name(const ara::core::String& server_app_name);
    void set_service_id(service_id_t service_id);
    void set_instance_id(instance_id_t instance_id);
    void set_major_ver(major_version_t major_ver);
    void set_minor_ver(minor_version_t minor_ver);
    void set_service_phase(service_phase phase);
    void set_state_handling_cfg(const state_handling_cfg_s& state_handling_cfg);
    void set_cyclic_delay(config_param_s<uint32_t> delay);
    void set_resp_delay_min(config_param_s<delay_t> delay_min);
    void set_resp_delay_max(config_param_s<delay_t> delay_max);
    void set_sd_endpoint_cfg(const service_discovery_config_s& sd_endpoint_cfg);
    void set_eventgroup_list(const ara::core::Vector<eventgroup_id_t>& eventgroup_list);

    service_id_t get_service_id() const;
    instance_id_t get_instance_id() const;
    major_version_t get_major_ver() const;
    minor_version_t get_minor_ver() const;
    service_phase get_service_phase();
    config_param_s<delay_t> get_init_delay_min() const;
    config_param_s<delay_t> get_init_delay_max() const;
    config_param_s<uint32_t> get_rep_base_delay() const;
    config_param_s<uint8_t> get_rep_max() const;
    config_param_s<uint32_t> get_cyclic_delay() const;
    config_param_s<delay_t> get_resp_delay_min() const;
    config_param_s<delay_t> get_resp_delay_max() const;
    ara::core::String get_sd_src_ipv4_addr() const;
    ara::core::String get_sd_dst_ipv4_multicast_addr() const;
    uint16_t get_sd_port() const;
    ara::core::Vector<eventgroup_id_t> get_eventgroup_list() const;
    ara::core::String get_server_app_name() const;

    void start_offer_service();
    void stop_offer_service();
    void set_send_offer_service_cbk(const send_offer_service_cbk_t& callback);

private:
    service_id_t m_service_id;
    instance_id_t m_instance_id;
    major_version_t m_major_ver;
    minor_version_t m_minor_ver;
    service_phase m_service_phase{};
    state_handling_cfg_s m_state_handling_cfg{};
    config_param_s<uint32_t> m_cyclic_delay{};
    config_param_s<delay_t> m_resp_delay_min{};
    config_param_s<delay_t> m_resp_delay_max{};
    service_discovery_config_s m_sd_endpoing_cfg{};
    ara::core::Vector<eventgroup_id_t> m_eventgroup_list{};
    ara::core::String m_server_app_name;

    send_offer_service_cbk_t m_send_offer_service_cbk{};

    std::mutex m_phase_mutex{};
    std::mutex m_service_phase_mutex{};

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

#endif // SOMEIP_LIB_SD_TX_OFFER_H
