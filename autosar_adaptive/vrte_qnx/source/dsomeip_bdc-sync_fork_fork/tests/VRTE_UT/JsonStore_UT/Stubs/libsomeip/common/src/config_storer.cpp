//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "config_storer.h"

#include "config_validator.h"
#include "log_manager.h"

#include <ara/core/string.h>
#include <errno.h>
#include <stdlib.h>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 * \param[out] aa_config_local AA configuration values
 * \param[out] sd_config_local SD configuration values
 */
config_storer::config_storer(std::shared_ptr<someip_config_s> config_local) : m_config(config_local)
{
}

/**
 * \brief Loads the 'applications' parameter
 *
 * \param[in] m_config_type Configuration type (AA or SD)
 */
void config_storer::init_configuration(e_config_app& p_config_type)
{
}

void config_storer::init_application()
{
}

void config_storer::init_client_defs()
{
}

bool config_storer::add_application_value(ara::core::StringView& name, const char* value) const
{
    return true;
}

bool config_storer::add_application_client_def() const
{
    return true;
}

/**
 * \brief Loads the 'applications' parameter
 *
 * \param[in] m_config_type Configuration type (AA or SD)
 */
void config_storer::store_application() const
{
}

void config_storer::init_services(service_type p_service_type)
{
}

bool config_storer::add_services_value(ara::core::StringView& name, const char* value) const
{
    return true;
}

void config_storer::init_services_initial_offer_find()
{
}

bool config_storer::add_services_initial_offer_find_value(ara::core::StringView& name, const char* value) const
{
    return true;
}

bool config_storer::store_services_initial_offer_find() const
{
    return true;
}

bool config_storer::add_services_request_response_value(ara::core::StringView& name, const char* value) const
{
    return true;
}

bool config_storer::add_services_src_address(const char* value) const
{
    return true;
}

bool config_storer::add_services_src_port_value(ara::core::StringView& name, const char* value) const
{
    return true;
}

bool config_storer::add_services_keep_alive_value(ara::core::StringView& name, const char* value) const
{
    return true;
}

bool config_storer::add_services_sd_value(ara::core::StringView& name, const char* value)
{
    called[__func__]++;
    return true;
}

void config_storer::init_services_static_sd_dst_list()
{
}

bool config_storer::add_services_static_sd_dst_list_value(ara::core::StringView& name, const char* value) const
{
    return true;
}

bool config_storer::store_services_static_sd_dst_list() const
{
    return true;
}

void config_storer::init_services_tls_props()
{
}

bool config_storer::add_services_static_tls_props_value(ara::core::StringView& name, const char* value) const
{
    return true;
}

bool config_storer::store_services_static_tls_props() const
{
    return true;
}

bool config_storer::add_services_static_sd_value(ara::core::StringView& name, const char* value) const
{
    return true;
}

bool config_storer::add_services_so_rcv_value(ara::core::StringView& name, const char* value) const
{
    return true;
}

bool config_storer::add_services_ipv4_ttl_value(ara::core::StringView& name, const char* value) const
{
    return true;
}

void config_storer::set_aa_ipv4_ttl() const
{
}

void config_storer::set_aa_keep_alive() const
{
}

void config_storer::set_sd_ipv4_ttl() const
{
}

bool config_storer::add_services_vlan_priority(ara::core::StringView& name, const char* value)
{
    last_param = name.data();
    return true;
}

void config_storer::set_aa_vlan_priority() const
{
}

void config_storer::set_sd_vlan_priority() const
{
}

bool config_storer::init_services_event()
{
    return true;
}

bool config_storer::add_services_event_value(ara::core::StringView& name, const char* value) const
{
    return true;
}

bool config_storer::store_services_event() const
{
    return true;
}

bool config_storer::init_services_method()
{
    return true;
}

bool config_storer::add_services_method_value(ara::core::StringView& name, const char* value) const
{
    return true;
}

bool config_storer::store_services_method() const
{
    return true;
}

bool config_storer::init_services_eventgroup()
{
    return true;
}

bool config_storer::add_services_eventgroup_value(ara::core::StringView& name, const char* value) const
{
    return true;
}

bool config_storer::add_services_eventgroup_event(const char* value) const
{
    return true;
}

bool config_storer::store_services_eventgroup() const
{
    return true;
}

/**
 * \brief Loads the 'services' parameter
 *
 * \param[in] m_config_type Configuration type (AA or SD)
 */
bool config_storer::store_services()
{
    store_services_is_invoked = true;
    return true;
}

bool config_storer::add_thread_config_value(ara::core::StringView& name, const char* value) const
{
    return true;
}

bool config_storer::add_received_tp_value(ara::core::StringView& name, const char* value) const
{
    return true;
}

bool config_storer::add_max_msg_buffer_size_value(ara::core::StringView& name, const char* value) const
{
    return true;
}

bool config_storer::add_method_response_timeout_value(ara::core::StringView& name, const char* value) const
{
    return true;
}


bool config_storer::add_sd_collection_timeout_value(ara::core::StringView& name, const char* value) const
{
    return true;
}

bool config_storer::init_services_vlan()
{
    return true;
}
bool config_storer::add_services_vlan_value(ara::core::StringView& name, const char* value) const
{
    return true;
}
bool config_storer::store_services_vlan() const
{
    store_services_is_invoked = true;
    return true;
}
bool config_storer::verify_static_sd_enable() const
{
    bool static_enable = m_srv_cfg->static_sd_enabled;
    for (auto& ep : m_srv_cfg->static_sd_config.dst_addresses)
    {
        if (static_enable)
        {
            if ((ep.tcp_port == 0U) && (ep.udp_port == 0U))
            {
                LOG_ERROR("It's mandatory to set at least one of the ports, when static sd is enabled")
                return false;
            }      
        }
    }
    return true;
}
bool config_storer:: add_multicast_loop_value(ara::core::StringView& name, const char* value) const
{
    return true;
}
bool config_storer:: add_socket_polling_timeout_value(ara::core::StringView& name, const char* value) const
{
    return true;
}
bool config_storer:: add_monitor_link_state_period_value(ara::core::StringView& name, const char* value) const
{
    return true;
}


/**
 * \brief Loads the 'protocol' parameter
 *
 * \param key parameter key
 * \param obj parameter container
 * \param value retrived value
 * \return E_Error_Code E_OK if value is retrieved, otherwise specific error code is returned
 */
E_Error_Code config_storer::load_protocol(const char* str_value, protocol_type& value)
{
    return E_Error_Code::E_OK;
}

/**
 * \brief Converts passed numeric string into 4 byte integer value
 * \param[in] p_id_str numeric string parameter
 * \param[in] p_id_type can be undefined, hex or int datatype
 * \return converted integer value
 */
template<typename T>
T config_storer::convert_string_to_num(const ara::core::String& p_id_str, e_config_id_type p_id_type)
{
    return true;
}

/**
 * \brief Loads the 'segment_length' parameter
 *
 * \param str_value string value
 * \param value retrived value
 * \return E_Error_Code E_OK if value is retrieved, otherwise specific error code is returned
 */
E_Error_Code config_storer::load_segment_length(const char* str_value, uint16_t& value)
{
    return E_Error_Code::E_OK;
}

/**
 * \brief Loads the 'session_handling' parameter
 *
 * \param str_value string value
 * \param value retrived value
 * \return E_Error_Code E_OK if value is retrieved, otherwise specific error code is returned
 */
E_Error_Code config_storer::load_session_handling(const char* str_value, bool& value)
{
    return E_Error_Code::E_OK;
}

/**
 * \brief Loads the 'serializer' parameter
 *
 * \param str_value string value
 * \param value retrived value
 * \return E_Error_Code E_OK if value is retrieved, otherwise specific error code is returned
 */
E_Error_Code config_storer::load_serializer(const char* str_value, e_serializer& value)
{
    return E_Error_Code::E_OK;
}

/**
 * \brief Retrieves the value of the specified key from the container as time
 *
 * \param str_value string value
 * \param value retrieved string value
 * \return E_Error_Code E_OK if value is retrieved, otherwise specific error code is returned
 */
E_Error_Code config_storer::get_string_value(const char* str_value, ara::core::String& value)
{
    return E_Error_Code::E_OK;
}

/**
 * \brief Retrieves the value of the specified key from the container as num
 *
 * \param str_value string value
 * \param min minimum value
 * \param max maximum value
 * \param default default value
 * \param value retrieved num value
 * \return E_Error_Code E_OK if value is retrieved, otherwise specific error code is returned
 */
template<typename T>
E_Error_Code config_storer::get_num_value(const char* str_value, T min, T max, T def_value, T& value)
{
    return E_Error_Code::E_OK;
}

/**
 * \brief Retrieves the value of the specified key from the container as time
 *
 * \param str_value string value
 * \param def_value default value
 * \param value retrieved time value
 * \return E_Error_Code E_OK if value is retrieved, otherwise specific error code is returned
 */
template<typename T>
E_Error_Code config_storer::get_time_value(const char* str_value, T def_value, config_param_s<T>& value)
{
    return E_Error_Code::E_OK;
}

/**
 * \brief Retrieves the value of the specified key from the container as boolean
 *
 * \param str_value string value
 * \param[out] value retrieved boolean value
 * \return E_Error_Code E_OK if value is retrieved, otherwise specific error code is returned
 */
E_Error_Code config_storer::get_bool_value(const char* str_value, bool& value)
{
    return E_Error_Code::E_OK;
}

/**
 * \brief Retrieves the value of the specified key from the container as IPv4 address
 *
 * \param str_value string value
 * \param[out] value retrieved IPv4 address value
 * \param[in] ipv4_type IPv4 transmission type
 * \return E_Error_Code E_OK if value is retrieved, otherwise specific error code is returned
 */
E_Error_Code config_storer::get_addr_value(const char* str_value, ara::core::String& value, e_config_ipv4 ipv4_type)
{
    return E_Error_Code::E_OK;
}

/**
 * \brief Returns the corresponding error message for the specified code
 *
 * \param[in] error_code error code
 * \return ara::core::String error message
 */
ara::core::String config_storer::get_error_string(E_Error_Code error_code)
{
    ara::core::String error_message = "";
    return error_message;
}

} // namespace someip
} // namespace com
} // namespace ara
