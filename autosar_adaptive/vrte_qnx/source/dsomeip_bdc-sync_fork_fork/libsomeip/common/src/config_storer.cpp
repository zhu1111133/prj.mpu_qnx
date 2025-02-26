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

/**
 * \file
 */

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
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
config_storer::config_storer(std::shared_ptr<someip_config_s> config_local)
    : m_config(config_local), m_socket_option(std::make_shared<socket_options>())
{
}

void config_storer::add_config_default_values() const
{
    if (m_config_type == e_config_app::AA)
    {
        m_config->m_method_response_timeout = D_CONFIG_METHOD_RESPONSE_TIMEOUT_DEF;
    }
    else
    {
        m_config->m_monitor_link_state_period = D_CONFIG_MONITOR_LINK_STATE_PERIOD_DEF;
    }
    m_config->m_sock_polling_timeout = {
        std::chrono::milliseconds(D_CONFIG_SOCKET_POLLING_TIMEOUT_DEF),
        std::chrono::milliseconds(D_CONFIG_SOCKET_POLLING_PERIOD_DEF)
    };
}

/**
 * \brief Loads the 'applications' parameter
 *
 * \param[in] m_config_type Configuration type (AA or SD)
 */
void config_storer::init_configuration(e_config_app& p_config_type)
{
    m_config_type = p_config_type;

    m_config->m_applications.clear();
    m_config->m_services.clear();
    m_config->m_required_services.clear();

    add_config_default_values();
}

void config_storer::init_application()
{
    m_app_cfg = std::make_shared<application_s>();
}

void config_storer::init_client_defs()
{
    m_client_def = std::make_shared<client_defs_t>();
}

bool config_storer::add_application_value(ara::core::StringView& name, const char* value) const
{
    E_Error_Code err_code = E_Error_Code::E_OK;

    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    if (name == D_CONFIG_NAME)
    {
        m_app_cfg->name = value;
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_CLIENT_ID)
    {
        err_code = get_num_value(value, D_UINT16_ZERO, D_UINT16_MAX_RANGE, D_UINT16_ZERO, m_client_def->client_id);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_SERVICE_ID)
    {
        err_code = get_num_value(value, D_SERVICE_ID_MIN, D_SERVICE_ID_MAX, D_UINT16_ZERO, m_client_def->service_id);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_INSTANCE_ID)
    {
        err_code = get_num_value(value, D_INSTANCE_ID_MIN, D_INSTANCE_ID_MAX, D_UINT16_ZERO, m_client_def->instance_id);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_SERVICES_MAJOR)
    {
        err_code = get_num_value(value, D_UINT8_ZERO, D_MAJOR_MAX, D_UINT8_ONE, m_client_def->major_version);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_SERVICES_MINOR)
    {
        err_code = get_num_value(value, D_UINT32_ZERO, D_MINOR_MAX, D_MINOR_MAX, m_client_def->minor_version);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_METHOD_ID)
    {
        uint16_t method_id;
        err_code = get_num_value(value, D_METHOD_ID_MIN, D_METHOD_ID_MAX, D_UINT16_ZERO, method_id);
        m_client_def->method_ids.push_back(method_id);
    }
    else
    {
        return false;
    }

    if ((err_code == E_Error_Code::E_OK) || (err_code == E_Error_Code::E_OUT_OF_RANGE))
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool config_storer::add_application_client_def() const
{
    for (auto& method_id : m_client_def->method_ids)
    {
        static_cast<void>(m_app_cfg
                              ->client_ids[std::make_tuple(m_client_def->service_id,
                                                           m_client_def->instance_id,
                                                           m_client_def->major_version)]
                              .emplace(method_id, m_client_def->client_id));
        LOG_DEBUG("add client def { service:"
                  << HEX_FORMAT(m_client_def->service_id) << " instance:" << HEX_FORMAT(m_client_def->instance_id)
                  << " } [ major:" << HEX_FORMAT(m_client_def->major_version)
                  << " minor:" << HEX_FORMAT(m_client_def->minor_version) << " } [ method:" << HEX_FORMAT(method_id)
                  << " client:" << HEX_FORMAT(m_client_def->client_id))
    }

    if (m_app_cfg->client_ids.size() == 0U)
    {
        return false;
    }

    return true;
}

/**
 * \brief Loads the 'applications' parameter
 *
 * \param[in] m_config_type Configuration type (AA or SD)
 */
void config_storer::store_application() const
{
    static_cast<void>(m_config->m_applications.emplace(m_app_cfg->name, m_app_cfg));
}

void config_storer::init_services(service_type p_service_type)
{
    m_service_type                           = p_service_type;
    m_srv_cfg                                = std::make_shared<service_instance_config_s>();
    m_socket_option->service_instance_config = m_srv_cfg;
}

bool config_storer::add_services_value(ara::core::StringView& name, const char* value) const
{
    E_Error_Code err_code = E_Error_Code::E_OK;

    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    if (name == D_CONFIG_SERVICE_ID)
    {
        err_code = get_num_value(value, D_SERVICE_ID_MIN, D_SERVICE_ID_MAX, D_UINT16_ZERO, m_srv_cfg->service_id);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_INSTANCE_ID)
    {
        err_code = get_num_value(value, D_INSTANCE_ID_MIN, D_INSTANCE_ID_MAX, D_UINT16_ZERO, m_srv_cfg->instance_id);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_SERVICES_MAJOR)
    {
        err_code = get_num_value(value, D_UINT8_ZERO, D_MAJOR_MAX, D_UINT8_ONE, m_srv_cfg->major_version.value);
        if (err_code == E_Error_Code::E_OK)
        {
            m_srv_cfg->major_version.is_set = true;
        }
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_SERVICES_MINOR)
    {
        err_code = get_num_value(value, D_UINT32_ZERO, D_MINOR_MAX, D_MINOR_MAX, m_srv_cfg->minor_version.value);
        if (err_code == E_Error_Code::E_OK)
        {
            m_srv_cfg->minor_version.is_set = true;
        }
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if ((name == D_CONFIG_TTL_OFFER) && (m_config_type == e_config_app::SD))
    {
        err_code = get_num_value(value, D_TTL_MIN, D_UMEDIUMINT_MAX_RANGE, D_CONFIG_TTL_OFFER_DEF, m_srv_cfg->ttl.value);
        if (err_code == E_Error_Code::E_OK)
        {
            m_srv_cfg->ttl.is_set = true;
        }
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_TTL_FIND)
    {
        err_code = get_num_value(value, D_TTL_MIN, D_UMEDIUMINT_MAX_RANGE, D_CONFIG_TTL_FIND_DEF, m_srv_cfg->ttl.value);
        if (err_code == E_Error_Code::E_OK)
        {
            m_srv_cfg->ttl.is_set = true;
        }
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if ((name == D_CONFIG_CYCLIC_OFFER) && (m_config_type == e_config_app::SD))
    {
        err_code = get_time_value(value, static_cast<delay_t>(0), m_srv_cfg->cyclic_offer_delay);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if ((name == D_CONFIG_STATIC_SD_ENABLE) && (m_config_type == e_config_app::AA))
    {
        err_code = get_bool_value(value, m_srv_cfg->static_sd_enabled);
    }
    else
    {
        LOG_ERROR("Cannot add service parameter " << name << "; Parameter not valid")
        return false;
    }

    if (err_code != E_Error_Code::E_OK)
    {
        LOG_DEBUG("Cannot add service parameter " << name << "; Error code: " << get_error_string(err_code))
        return false;
    }

    return true;
}

bool config_storer::add_services_vlan_value(ara::core::StringView& name, const char* value) const
{
    E_Error_Code err_code = E_Error_Code::E_OK;

    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    if ((name == D_CONFIG_UDP_BUFFER_SIZE_TRESH) && (m_config_type == e_config_app::AA))
    {
        err_code = get_num_value(value,
                                 D_UINT16_ZERO,
                                 D_CONFIG_UDP_BUFFER_SIZE_TRESH_DEF,
                                 D_CONFIG_UDP_BUFFER_SIZE_TRESH_DEF,
                                 m_vlan->accumulation_buffer_size);
    }
    else
    {
        LOG_ERROR("Cannot add service parameter " << name << "; Parameter not valid")
        return false;
    }

    if (err_code != E_Error_Code::E_OK)
    {
        LOG_DEBUG("Cannot add service parameter " << name << "; Error code: " << get_error_string(err_code))
        return false;
    }

    return true;
}

bool config_storer::store_services_vlan() const
{
    static_cast<void>(m_srv_cfg->vlans.emplace_back(*m_vlan));

    return true;
}

void config_storer::init_services_initial_offer_find()
{
    m_delay_cfg = std::make_shared<initial_delay_s>();
}

bool config_storer::add_services_initial_offer_find_value(ara::core::StringView& name, const char* value) const
{
    E_Error_Code err_code = E_Error_Code::E_OK;

    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    if (name == D_CONFIG_DELAY_MIN)
    {
        err_code = get_time_value(value, static_cast<delay_t>(0), m_delay_cfg->minimum_delay);
        if (err_code != E_Error_Code::E_OK)
        {
            LOG_ERROR("Cannot add service - initial offer/find parameter "
                      << name << "; Error code: " << get_error_string(err_code))
            return false;
        }
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_DELAY_MAX)
    {
        err_code = get_time_value(value, static_cast<delay_t>(0), m_delay_cfg->maximum_delay);
        if (err_code != E_Error_Code::E_OK)
        {
            LOG_ERROR("Cannot add service - initial offer/find parameter "
                      << name << "; Error code: " << get_error_string(err_code))
            return false;
        }
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_REPETITION_BASE)
    {
        err_code = get_time_value(value, static_cast<uint32_t>(0), m_delay_cfg->repetitions_base);
        if (err_code == E_Error_Code::E_EMPTY)
        {
            m_delay_cfg->repetitions_base.is_set = true;
        }
        else if (err_code != E_Error_Code::E_OK)
        {
            LOG_ERROR("Cannot add service - initial offer/find parameter "
                      << name << "; Error code: " << get_error_string(err_code))
            return false;
        }
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_REPETITION_MAX)
    {
        err_code = get_num_value(value,
                                 D_UINT8_ZERO,
                                 D_UINT8_MAX_RANGE,
                                 D_UINT8_ZERO,
                                 m_delay_cfg->repetitions_max.value);
        if ((err_code != E_Error_Code::E_OK) && (err_code != E_Error_Code::E_EMPTY))
        {
            LOG_ERROR("Cannot add service - initial offer/find parameter "
                      << name << "; Error code: " << get_error_string(err_code))
            return false;
        }
        else
        {
            m_delay_cfg->repetitions_max.is_set = true;
        }
    }
    else
    {
        LOG_ERROR("Cannot add service - initial offer/find parameter " << name << "; Parameter not valid")
        return false;
    }
    return true;
}

bool config_storer::store_services_initial_offer_find() const
{
    if (m_delay_cfg->minimum_delay.value > m_delay_cfg->maximum_delay.value)
    {
        LOG_ERROR("could not load '" << D_CONFIG_REQUEST_RESPONSE_MIN << "' and '" << D_CONFIG_REQUEST_RESPONSE_MAX
                                     << "': minimum value is greater than maximum value , default value ( 0 ms ) is set"
                                     << "{ service:" << HEX_FORMAT(m_srv_cfg->service_id)
                                     << "instance:" << HEX_FORMAT(m_srv_cfg->instance_id) << "}")
        m_delay_cfg->minimum_delay.value = static_cast<delay_t>(0);
        m_delay_cfg->maximum_delay.value = static_cast<delay_t>(0);
    }

    m_srv_cfg->initial_delay = *m_delay_cfg;

    return true;
}

bool config_storer::add_services_request_response_value(ara::core::StringView& name, const char* value) const
{
    E_Error_Code err_code = E_Error_Code::E_OK;

    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    if (name == D_CONFIG_REQUEST_RESPONSE_MIN)
    {
        err_code = get_time_value(value, static_cast<delay_t>(0), m_srv_cfg->response_delay.minimum_delay);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_REQUEST_RESPONSE_MAX)
    {
        err_code = get_time_value(value, static_cast<delay_t>(0), m_srv_cfg->response_delay.maximum_delay);
    }
    else
    {
        LOG_ERROR("Cannot add service parameter - request response parameter " << name << "; Parameter not valid")
        return false;
    }

    if (err_code != E_Error_Code::E_OK)
    {
        LOG_ERROR("Cannot add service parameter - request response parameter "
                  << name << "; Error code: " << get_error_string(err_code))
        return false;
    }

    return true;
}

bool config_storer::add_services_src_address(const char* value) const
{
    ara::core::String addr = value;

    if (config_validator::is_valid_ipv4_address(addr, e_config_ipv4::E_UNICAST) == E_Error_Code::E_OK)
    {
        m_vlan->src_address = std::move(addr);
    }
    else
    {
        LOG_ERROR("could not load '" << D_CONFIG_SRC_IPV4_ADDRESS << "': invalid value (" << addr << ")"
                                     << "{ service:" << HEX_FORMAT(m_srv_cfg->service_id)
                                     << "instance:" << HEX_FORMAT(m_srv_cfg->instance_id) << "}")
        return false;
    }

    return true;
}

bool config_storer::add_services_src_port_value(ara::core::StringView& name, const char* value) const
{
    E_Error_Code err_code = E_Error_Code::E_OK;

    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    if (name == D_CONFIG_SRC_UNRELIABLE_PORT)
    {
        err_code = get_num_value(value, D_UINT16_ZERO, D_UINT16_MAX_RANGE, D_UINT16_ZERO, m_vlan->src_ports.udp_port);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_SRC_RELIABLE_PORT)
    {
        err_code = get_num_value(value, D_UINT16_ZERO, D_UINT16_MAX_RANGE, D_UINT16_ZERO, m_vlan->src_ports.tcp_port);
    }
    else
    {
        LOG_ERROR("Cannot add service parameter - src port " << name << "; Parameter not valid")
        return false;
    }

    if (err_code != E_Error_Code::E_OK)
    {
        LOG_DEBUG("Cannot add service parameter - src port " << name << "; Error code: " << get_error_string(err_code))
    }

    return true;
}

bool config_storer::add_services_keep_alive_value(ara::core::StringView& name, const char* value) const
{
    E_Error_Code err_code = E_Error_Code::E_OK;

    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    if (name == D_CONFIG_KEEP_ALIVE_INTERVAL)
    {
        err_code = get_num_value(value, D_UINT16_ONE, D_UINT16_MAX_RANGE, D_UINT16_ZERO, m_vlan->keep_alive.interval);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_KEEP_ALIVE_PROBES_MAX)
    {
        err_code = get_num_value(value, D_UINT16_ONE, D_UINT16_MAX_RANGE, D_UINT16_ZERO, m_vlan->keep_alive.probes_max);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_KEEP_ALIVE_ENABLE)
    {
        err_code = get_bool_value(value, m_vlan->keep_alive.enable);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_KEEP_ALIVE_TIME)
    {
        err_code = get_num_value(value, D_UINT16_ONE, D_UINT16_MAX_RANGE, D_UINT16_ZERO, m_vlan->keep_alive.time);
    }
    else
    {
        LOG_ERROR("Cannot add service parameter - keep alive " << name << "; Parameter not valid")
        return false;
    }

    if (err_code != E_Error_Code::E_OK)
    {
        LOG_DEBUG("Cannot add service parameter - keep alive " << name << "; Error code: " << get_error_string(err_code))
        return false;
    }
    return true;
}

bool config_storer::add_services_sd_value(ara::core::StringView& name, const char* value) const
{
    E_Error_Code err_code = E_Error_Code::E_OK;

    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    if (name == D_CONFIG_SD_SRC_IPV4_ADDRESS)
    {
        err_code = get_addr_value(value, m_vlan->sd_config.src_ipv4_address);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_SD_DST_IPV4_MULTICAST_ADDRESS)
    {
        err_code = get_addr_value(value, m_vlan->sd_config.dst_ipv4_multicast_address, e_config_ipv4::E_MULTICAST);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_SD_PORT)
    {
        err_code = get_num_value(value, D_UINT16_ZERO, D_UINT16_MAX_RANGE, D_CONFIG_SD_PORT_DEF, m_vlan->sd_config.port);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_SD_NETWORK_MASK)
    {
        err_code = get_addr_value(value, m_vlan->sd_config.network_mask, e_config_ipv4::E_NETMASK);
        if (err_code == E_Error_Code::E_OK)
        {
            if (!config_validator::is_ipv4_netmask(m_vlan->sd_config.network_mask))
            {
                err_code = E_Error_Code::E_INVALID_VALUE;
            }
        }
        else
        {
            m_vlan->sd_config.network_mask = D_CONFIG_SD_NETWORK_MASK_DEF;
            LOG_DEBUG("could not load '" << D_CONFIG_SD_NETWORK_MASK << "':" << get_error_string(err_code)
                                         << ", default value (" << D_CONFIG_SD_NETWORK_MASK_DEF << ") is set"
                                         << "{ service:" << HEX_FORMAT(m_srv_cfg->service_id)
                                         << "instance:" << HEX_FORMAT(m_srv_cfg->instance_id) << "}")

            // Reset err_code, netmask is an optional parameter
            err_code = E_Error_Code::E_OK;
        }
    }
    else
    {
        LOG_ERROR("Cannot add service parameter " << name << "; Parameter not valid")
        return false;
    }

    if (err_code != E_Error_Code::E_OK)
    {
        LOG_ERROR("Cannot add service parameter " << name << "; Error code: " << get_error_string(err_code))
        return false;
    }

    return true;
}

void config_storer::init_services_static_sd_dst_list()
{
    m_endpoint = std::make_shared<source_endpoint_s>();
}

bool config_storer::add_services_static_sd_dst_list_value(ara::core::StringView& name, const char* value) const
{
    E_Error_Code err_code = E_Error_Code::E_OK;

    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    if ((name == D_CONFIG_STATIC_DST_IPV4_ADDRESS) && (m_config_type == e_config_app::AA))
    {
        err_code = get_addr_value(value, m_endpoint->ip_addr);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if ((name == D_CONFIG_STATIC_DST_UNRELIABLE_PORT) && (m_config_type == e_config_app::AA))
    {
        err_code = get_num_value(value, D_UINT16_ZERO, D_UINT16_MAX_RANGE, D_UINT16_ZERO, m_endpoint->udp_port);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if ((name == D_CONFIG_STATIC_DST_RELIABLE_PORT) && (m_config_type == e_config_app::AA))
    {
        err_code = get_num_value(value, D_UINT16_ZERO, D_UINT16_MAX_RANGE, D_UINT16_ZERO, m_endpoint->tcp_port);
    }
    else
    {
        LOG_ERROR("Cannot add static parameter " << name << "; Parameter not valid")
        return false;
    }

    if ((err_code != E_Error_Code::E_OK) && (err_code != E_Error_Code::E_EMPTY))
    {
        LOG_ERROR("Cannot add static parameter " << name << "; Error code: " << get_error_string(err_code))
        return false;
    }

    return true;
}

bool config_storer::store_services_static_sd_dst_list() const
{
    m_srv_cfg->static_sd_config.dst_addresses.emplace_back(*m_endpoint);

    return true;
}

void config_storer::init_services_tls_props()
{
    m_tls = std::make_shared<tls_values>();
}

bool config_storer::add_services_static_tls_props_value(ara::core::StringView& name, const char* value) const
{
    E_Error_Code err_code = E_Error_Code::E_OK;

    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    if ((name == D_CONFIG_PROTOCOL) && (m_config_type == e_config_app::AA))
    {
        m_tls->protocol = value;
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if ((name == D_CONFIG_TLS_VERSION) && (m_config_type == e_config_app::AA))
    {
        m_tls->version = value;
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if ((name == D_CONFIG_CIPHER_SUITE_NAME) && (m_config_type == e_config_app::AA))
    {
        m_tls->cipher_suite = value;
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if ((name == D_CONFIG_KEY_EXCHANGE) && (m_config_type == e_config_app::AA))
    {
        m_tls->key_exchange = value;
    }
    else
    {
        LOG_ERROR("Cannot add service - initial offer parameter " << name << "; Parameter not valid")
        return false;
    }

    if (err_code != E_Error_Code::E_OK)
    {
        LOG_ERROR("Cannot add service - initial offer parameter " << name
                                                                  << "; Error code: " << get_error_string(err_code))
        return false;
    }

    return true;
}

bool config_storer::store_services_static_tls_props() const
{
    std::shared_ptr<tls_dtls_config_s> tls = std::make_shared<tls_dtls_config_s>();
    E_Error_Code err_code                  = E_Error_Code::E_OK;

    err_code = load_protocol(m_tls->protocol.c_str(), tls->protocol);
    if (err_code != E_Error_Code::E_OK)
    {
        LOG_ERROR("could not load '" << D_CONFIG_PROTOCOL << "':" << get_error_string(err_code)
                                     << "{ service:" << HEX_FORMAT(m_srv_cfg->service_id)
                                     << "instance:" << HEX_FORMAT(m_srv_cfg->instance_id) << "}")
        return false;
    }

    err_code = get_string_value(m_tls->version.c_str(), tls->version);
    if (err_code != E_Error_Code::E_OK)
    {
        tls->version = D_CONFIG_TLS_VERSION_12;
        LOG_DEBUG("could not load '" << D_CONFIG_TLS_VERSION << "':" << get_error_string(err_code)
                                     << ", default value (" << D_CONFIG_TLS_VERSION_12 << ") is set"
                                     << "{ service:" << HEX_FORMAT(m_srv_cfg->service_id)
                                     << "instance:" << HEX_FORMAT(m_srv_cfg->instance_id) << "}")
        err_code = E_Error_Code::E_OK; // move on with default
    }

    err_code = get_string_value(m_tls->cipher_suite.c_str(), tls->cipher);
    if (err_code != E_Error_Code::E_OK)
    {
        LOG_ERROR("could not load '" << D_CONFIG_CIPHER_SUITE_NAME << "':" << get_error_string(err_code)
                                     << "{ service:" << HEX_FORMAT(m_srv_cfg->service_id)
                                     << "instance:" << HEX_FORMAT(m_srv_cfg->instance_id) << "}")
        return false;
    }

    err_code = get_string_value(m_tls->key_exchange.c_str(), tls->key);
    if (err_code != E_Error_Code::E_OK)
    {
        if (tls->version == D_CONFIG_TLS_VERSION_13)
        {
            LOG_ERROR("could not load '" << D_CONFIG_KEY_EXCHANGE << "':" << get_error_string(err_code)
                                         << "{ service:" << HEX_FORMAT(m_srv_cfg->service_id)
                                         << "instance:" << HEX_FORMAT(m_srv_cfg->instance_id) << "}")
            // This parameter is mandatory for tls13,
            // should not add to valid options
            return false;
        }
        else
        {
            LOG_DEBUG("could not load '" << D_CONFIG_KEY_EXCHANGE << "':" << get_error_string(err_code)
                                         << "{ service:" << HEX_FORMAT(m_srv_cfg->service_id)
                                         << "instance:" << HEX_FORMAT(m_srv_cfg->instance_id) << "}")
        }
    }

    m_srv_cfg->security_config.emplace_back(*tls);

    return true;
}

bool config_storer::add_services_static_sd_value(ara::core::StringView& name, const char* value) const
{
    E_Error_Code err_code = E_Error_Code::E_OK;
    static source_endpoint_s dst_ip; // TODO

    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    if (name == D_CONFIG_STATIC_SRC_IPV4_ADDRESS)
    {
        err_code = get_addr_value(value, m_srv_cfg->static_sd_config.src_ip_addr.ip_addr);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_STATIC_SRC_UNRELIABLE_PORT)
    {
        err_code = get_num_value(value,
                                 D_UINT16_ZERO,
                                 D_UINT16_MAX_RANGE,
                                 D_UINT16_ZERO,
                                 m_srv_cfg->static_sd_config.src_ip_addr.udp_port);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_STATIC_SRC_RELIABLE_PORT)
    {
        err_code = get_num_value(value,
                                 D_UINT16_ZERO,
                                 D_UINT16_MAX_RANGE,
                                 D_UINT16_ZERO,
                                 m_srv_cfg->static_sd_config.src_ip_addr.tcp_port);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_STATIC_SRC_MULTICAST_IPV4_ADDRESS)
    {
        err_code = get_addr_value(value,
                                  m_srv_cfg->static_sd_config.src_multicast_ip_addr.first,
                                  e_config_ipv4::E_MULTICAST);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_STATIC_SRC_MULTICAST_PORT)
    {
        uint16_t port = 0U;
        err_code      = get_num_value(value, D_UINT16_ZERO, D_UINT16_MAX_RANGE, D_UINT16_ZERO, port);
        if (err_code == E_Error_Code::E_OK)
        {
            m_srv_cfg->static_sd_config.src_multicast_ip_addr.second = port;
        }
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_STATIC_DST_IPV4_ADDRESS)
    {
        err_code = get_addr_value(value, dst_ip.ip_addr);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_STATIC_DST_UNRELIABLE_PORT)
    {
        err_code = get_num_value(value, D_UINT16_ZERO, D_UINT16_MAX_RANGE, D_UINT16_ZERO, dst_ip.udp_port);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_STATIC_DST_RELIABLE_PORT)
    {
        err_code = get_num_value(value, D_UINT16_ZERO, D_UINT16_MAX_RANGE, D_UINT16_ZERO, dst_ip.tcp_port);
        // TODO we assume for now that all parameters come
        m_srv_cfg->static_sd_config.dst_addresses.emplace_back(dst_ip);
    }
    else
    {
        LOG_DEBUG("Cannot add service parameter " << name << "; Parameter not valid")
        return false;
    }

    if (err_code != E_Error_Code::E_OK)
    {
        LOG_DEBUG("Cannot add service parameter " << name << "; Error code: " << get_error_string(err_code))
        return false;
    }

    return true;
}

bool config_storer::add_services_so_rcv_value(ara::core::StringView& name, const char* value) const
{
    E_Error_Code err_code  = E_Error_Code::E_OK;
    ara::core::String addr = "";
    port_t tcp_port        = 0U;
    port_t udp_port        = 0U;
    uint32_t so_rcvbuf     = D_CONFIG_SO_RCVBUF_DEF;
    err_code               = get_num_value(value, D_UINT32_ZERO, D_UINT32_MAX_RANGE, D_CONFIG_SO_RCVBUF_DEF, so_rcvbuf);

    if (err_code != E_Error_Code::E_OK)
    {
        LOG_DEBUG("Cannot add service parameter " << name << "; Error code: " << get_error_string(err_code))
        return false;
    }

    if (m_srv_cfg->static_sd_enabled)
    {
        addr     = m_srv_cfg->static_sd_config.src_ip_addr.ip_addr;
        tcp_port = m_srv_cfg->static_sd_config.src_ip_addr.tcp_port;
        udp_port = m_srv_cfg->static_sd_config.src_ip_addr.udp_port;
    }
    else
    {
        addr     = m_vlan->src_address;
        tcp_port = m_vlan->src_ports.tcp_port;
        udp_port = m_vlan->src_ports.udp_port;
    }

    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    if (name == D_CONFIG_SO_RCVBUF_UDP)
    {
        if (udp_port > 0U)
        {
            so_addr_info key{false, static_cast<int>(udp_port), addr, e_socket_type::UNKNOWN};

            auto itr = m_config->m_so_config.find(key);
            if ((itr == m_config->m_so_config.end()) || (itr->second.rcv_buffer < so_rcvbuf))
            {
                m_config->m_so_config[key].rcv_buffer = so_rcvbuf;
            }
            else
            {
                LOG_DEBUG("Cannot add service parameter " << name << "; Current value is greater than parameter value")
                return false;
            }
        }
        else
        {
            LOG_DEBUG("Cannot add service parameter " << name << "; src_unreliable_port not set")
            return false;
        }
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_SO_RCVBUF_TCP)
    {
        if (tcp_port > 0U)
        {
            so_addr_info key{true, static_cast<int>(tcp_port), addr, e_socket_type::UNKNOWN};

            auto itr = m_config->m_so_config.find(key);
            if ((itr == m_config->m_so_config.end()) || (itr->second.rcv_buffer < so_rcvbuf))
            {
                m_config->m_so_config[key].rcv_buffer = so_rcvbuf;
            }
            else
            {
                LOG_DEBUG("Cannot add service parameter " << name << "; Current value is greater than parameter value")
                return false;
            }
        }
        else
        {
            LOG_DEBUG("Cannot add service parameter " << name << "; src_reliable_port not set")
            return false;
        }
    }
    else
    {
        LOG_DEBUG("Cannot add service parameter " << name << "; Parameter not valid")
        return false;
    }

    return true;
}

/**
 * \brief Store value read from JSON to container storing IPv4 TTL for the service
 *
 * \param[in] name JSON parameter member name
 * \param[in] value JSON parameter value
 * \return True if value was stored successfully, otherwise False
 */
bool config_storer::add_services_ipv4_ttl_value(ara::core::StringView& name, const char* value) const
{
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    if (name == D_CONFIG_IPV4_TTL)
    {
        uint8_t ipv4_ttl;
        E_Error_Code err_code = E_Error_Code::E_OK;
        err_code              = get_num_value(value, D_UINT8_ZERO, D_UINT8_MAX_RANGE, D_UINT8_ZERO, ipv4_ttl);

        if (err_code != E_Error_Code::E_OK)
        {
            LOG_DEBUG("Cannot add service parameter" << name << "; Error code:" << get_error_string(err_code))
            return false;
        }

        m_socket_option->ttl.value  = ipv4_ttl;
        m_socket_option->ttl.is_set = true;
    }
    else
    {
        LOG_DEBUG("Cannot add service parameter" << name << "; Parameter not valid")
        return false;
    }

    return true;
}

/**
 * \brief Sets the IPv4 TTL for the socket in AA based on values stored from JSON
 *
 */
void config_storer::set_aa_ipv4_ttl() const
{
    if (m_socket_option->ttl.is_set)
    {
        ara::core::String addr = "";
        port_t tcp_port        = 0U;
        port_t udp_port        = 0U;

        if (m_srv_cfg->static_sd_enabled)
        {
            addr     = m_srv_cfg->static_sd_config.src_ip_addr.ip_addr;
            tcp_port = m_srv_cfg->static_sd_config.src_ip_addr.tcp_port;
            udp_port = m_srv_cfg->static_sd_config.src_ip_addr.udp_port;
        }
        else
        {
            addr     = m_vlan->src_address;
            tcp_port = m_vlan->src_ports.tcp_port;
            udp_port = m_vlan->src_ports.udp_port;
        }

        if ((tcp_port > 0U) || (udp_port > 0U))
        {
            if (tcp_port)
            {
                so_addr_info key{true, static_cast<int>(tcp_port), addr, e_socket_type::UNKNOWN};
                m_config->m_so_config[key].ipv4_ttl.value  = m_socket_option->ttl.value;
                m_config->m_so_config[key].ipv4_ttl.is_set = true;
            }
            if (udp_port)
            {
                so_addr_info key{false, static_cast<int>(udp_port), addr, e_socket_type::UNKNOWN};
                m_config->m_so_config[key].ipv4_ttl.value  = m_socket_option->ttl.value;
                m_config->m_so_config[key].ipv4_ttl.is_set = true;
            }
        }
        else
        {
            LOG_DEBUG("Cannot set ipv4_ttl port not set")
        }

        // reset to default values
        m_socket_option->ttl.value  = 0U;
        m_socket_option->ttl.is_set = false;
    }
}

/**
 * \brief Sets the IPv4 TTL for the socket in SD based on values stored from JSON
 *
 */
void config_storer::set_sd_ipv4_ttl() const
{
    if (m_socket_option->ttl.is_set)
    {
        ara::core::String addr = m_vlan->src_address;
        port_t port            = m_vlan->sd_config.port;

        so_addr_info key{false, static_cast<int>(port), addr, e_socket_type::UNKNOWN};
        m_config->m_so_config[key].ipv4_ttl.value  = m_socket_option->ttl.value;
        m_config->m_so_config[key].ipv4_ttl.is_set = true;

        // reset to default values
        m_socket_option->ttl.value  = 0U;
        m_socket_option->ttl.is_set = false;
    }
}

/**
 * \brief Sets the IPv4 TTL for the socket in SD based on values stored from JSON
 *
 */
void config_storer::set_aa_keep_alive() const
{
    m_vlan->keep_alive.interval = D_UINT16_ZERO;
    m_vlan->keep_alive.probes_max = D_UINT16_ZERO;
    m_vlan->keep_alive.enable = false;
    m_vlan->keep_alive.time = D_UINT16_ZERO;
}

/**
 * \brief Store value read from JSON to container storing vlan priority for the service
 *
 * \param[in] name JSON parameter member name
 * \param[in] value JSON parameter value
 * \return True if value was stored successfully, otherwise False
 */
bool config_storer::add_services_vlan_priority(ara::core::StringView& name, const char* value) const
{
    if (strcmp(value, D_EMPTY_STRING) == 0)
    {
        LOG_DEBUG("Cannot add service parameter" << name << "; value is not set")
        return false;
    }

    uint8_t priority;
    E_Error_Code err_code = E_Error_Code::E_OK;
    err_code = get_num_value(value, D_CONFIG_MIN_VLAN_PRIORITY, D_CONFIG_MAX_VLAN_PRIORITY, D_UINT8_ZERO, priority);

    if (err_code != E_Error_Code::E_OK)
    {
        LOG_WARN("Cannot add service parameter" << name << "; Error code:" << get_error_string(err_code))
        return false;
    }

    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    if (name == D_CONFIG_SERVICE_INSTANCE_PRIO)
    {
        m_socket_option->service_instance_priority.value  = priority;
        m_socket_option->service_instance_priority.is_set = true;
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_SD_PRIO)
    {
        m_vlan->sd_priority.value  = priority;
        m_vlan->sd_priority.is_set = true;
    }
    /* RULECHECKER_comment(1, 2, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (((!m_srv_cfg->static_sd_enabled) && (name == D_CONFIG_SRC_IPV4_ADDRESS_PRIO))
             || ((m_srv_cfg->static_sd_enabled) && (name == D_CONFIG_STATIC_SRC_IPV4_ADDRESS_PRIO)))
    {
        m_vlan->src_ipv4_address_priority.value  = priority;
        m_vlan->src_ipv4_address_priority.is_set = true;
    }
    /* RULECHECKER_comment(1, 2, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (((!m_srv_cfg->static_sd_enabled) && (name == D_CONFIG_SRC_UNRELIABLE_PORT_PRIO))
             || ((m_srv_cfg->static_sd_enabled) && (name == D_CONFIG_STATIC_SRC_UNRELIABLE_PORT_PRIO)))
    {
        m_vlan->src_unreliable_port_priority.value  = priority;
        m_vlan->src_unreliable_port_priority.is_set = true;
    }
    /* RULECHECKER_comment(1, 2, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (((!m_srv_cfg->static_sd_enabled) && (name == D_CONFIG_SRC_RELIABLE_PORT_PRIO))
             || ((m_srv_cfg->static_sd_enabled) && (name == D_CONFIG_STATIC_SRC_RELIABLE_PORT_PRIO)))
    {
        m_vlan->src_reliable_port_priority.value  = priority;
        m_vlan->src_reliable_port_priority.is_set = true;
    }
    else
    {
        LOG_DEBUG("Cannot add service parameter" << name << "; Parameter not valid")
        return false;
    }

    return true;
}

/**
 * \brief Verify if at least one of the static ports is set when static_sd_enable is true
 */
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

/**
 * \brief Sets the priority level for the socket in AA based on values stored from JSON
 *
 */
void config_storer::set_aa_vlan_priority() const
{
    ara::core::String addr = "";
    port_t tcp_port        = 0U;
    port_t udp_port        = 0U;

    if (m_srv_cfg->static_sd_enabled)
    {
        addr     = m_srv_cfg->static_sd_config.src_ip_addr.ip_addr;
        tcp_port = m_srv_cfg->static_sd_config.src_ip_addr.tcp_port;
        udp_port = m_srv_cfg->static_sd_config.src_ip_addr.udp_port;
    }
    else
    {
        addr     = m_vlan->src_address;
        tcp_port = m_vlan->src_ports.tcp_port;
        udp_port = m_vlan->src_ports.udp_port;
    }

    if ((tcp_port > 0U) || (udp_port > 0U))
    {
        if (tcp_port)
        {
            so_addr_info key{true, static_cast<int>(tcp_port), addr, e_socket_type::UNKNOWN};
            m_config->m_so_config[key].priority = config_validator::validate_vlan_priority(m_socket_option, true);
        }
        if (udp_port)
        {
            so_addr_info key{false, static_cast<int>(udp_port), addr, e_socket_type::UNKNOWN};
            m_config->m_so_config[key].priority = config_validator::validate_vlan_priority(m_socket_option, false);
        }
    }
    else
    {
        LOG_DEBUG("Cannot set vlan priority port not set")
    }

    // reset to default values
    m_socket_option->service_instance_priority.value  = 0U;
    m_socket_option->service_instance_priority.is_set = false;
    m_vlan->src_ipv4_address_priority.value           = 0U;
    m_vlan->src_ipv4_address_priority.is_set          = false;
    m_vlan->src_unreliable_port_priority.value        = 0U;
    m_vlan->src_unreliable_port_priority.is_set       = false;
    m_vlan->src_reliable_port_priority.value          = 0U;
    m_vlan->src_reliable_port_priority.is_set         = false;
}

/**
 * \brief Sets the priority level for the socket in SD based on values stored from JSON
 *
 */
void config_storer::set_sd_vlan_priority() const
{
    if (m_vlan->sd_priority.is_set)
    {
        ara::core::String addr = m_vlan->sd_config.src_ipv4_address;
        port_t port            = m_vlan->sd_config.port;

        so_addr_info key{false, static_cast<int>(port), addr, e_socket_type::UNKNOWN};
        m_config->m_so_config[key].priority = m_vlan->sd_priority;

        // reset to default values
        m_vlan->sd_priority.value  = 0U;
        m_vlan->sd_priority.is_set = false;
    }
}

bool config_storer::init_services_event()
{
    m_event = std::make_shared<event_config_s>();

    return true;
}

bool config_storer::add_services_event_value(ara::core::StringView& name, const char* value) const
{
    E_Error_Code err_code = E_Error_Code::E_OK;

    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    if (name == D_CONFIG_EVENT_ID)
    {
        err_code = get_num_value(value, D_EVENT_ID_MIN, D_EVENT_ID_MAX, D_UINT16_ZERO, m_event->event_id);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_IS_FIELD)
    {
        err_code = get_bool_value(value, m_event->is_field);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_IS_RELIABLE)
    {
        err_code = get_bool_value(value, m_event->is_reliable);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_EVENT_BURST_SIZE)
    {
        err_code = get_num_value(value,
                                 D_CONFIG_EVENT_BURST_SIZE_MIN,
                                 D_CONFIG_EVENT_BURST_SIZE_MAX,
                                 D_CONFIG_EVENT_BURST_SIZE_DEF,
                                 m_event->tp_burst_size);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_EVENT_MAX_SEG_LEN)
    {
        err_code = load_segment_length(value, m_event->tp_max_segment_len);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_EVENT_SEPARATION_TIME)
    {
        err_code = get_time_value(value, D_UINT32_ZERO, m_event->tp_separation_time);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_EVENT_SESSION_HANDLING)
    {
        err_code = load_session_handling(value, m_event->session_handling);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_UDP_COLLECTION_TRIGGER)
    {
        err_code = get_num_value(value, D_UINT8_ZERO, D_UINT8_ONE, D_UINT8_ZERO, m_event->accumulation_trigger);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_UDP_COLLECTION_BUFFER_TIMEOUT)
    {
        err_code = get_time_value(value, D_UINT32_ZERO, m_event->accumulation_timeout);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_SERIALIZER)
    {
        err_code = load_serializer(value, m_event->serializer);
    }
    else
    {
        LOG_DEBUG("Cannot add service parameter " << name << "; Parameter not valid")
        return false;
    }

    if (err_code != E_Error_Code::E_OK)
    {
        LOG_DEBUG("Cannot add service parameter " << name << "; Error code: " << get_error_string(err_code))
    }

    return true;
}

bool config_storer::store_services_event() const
{
    static_cast<void>(m_srv_cfg->evt_id_container.emplace(m_event->event_id));

    static_cast<void>(m_srv_cfg->events.emplace(m_event->event_id, m_event));

    return true;
}

bool config_storer::init_services_method()
{
    m_method = std::make_shared<method_config_s>();

    return true;
}

bool config_storer::add_services_method_value(ara::core::StringView& name, const char* value) const
{
    E_Error_Code err_code = E_Error_Code::E_OK;

    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    if (name == D_CONFIG_METHOD_ID)
    {
        err_code = get_num_value(value, D_METHOD_ID_MIN, D_METHOD_ID_MAX, D_UINT16_ZERO, m_method->method_id);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_IS_FIELD)
    {
        err_code = get_bool_value(value, m_method->is_field);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_IS_RELIABLE)
    {
        err_code = get_bool_value(value, m_method->is_reliable);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if ((name == D_CONFIG_METHOD_BURST_SIZE_RESPONSE) || (name == D_CONFIG_METHOD_BURST_SIZE_REQUEST))
    {
        err_code = get_num_value(value,
                                 D_CONFIG_METHOD_BURST_SIZE_MIN,
                                 D_CONFIG_METHOD_BURST_SIZE_MAX,
                                 D_CONFIG_METHOD_BURST_SIZE_DEF,
                                 m_method->tp_burst_size);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_METHOD_MAX_SEG_LEN_RESPONSE)
    {
        err_code = load_segment_length(value, m_method->tp_max_segment_len);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_METHOD_MAX_SEG_LEN_REQUEST)
    {
        err_code = load_segment_length(value, m_method->tp_max_segment_len);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if ((name == D_CONFIG_METHOD_SEPARATION_TIME_RESPONSE) || (name == D_CONFIG_METHOD_SEPARATION_TIME_REQUEST))
    {
        err_code = get_time_value(value, D_UINT32_ZERO, m_method->tp_separation_time);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_UDP_COLLECTION_TRIGGER)
    {
        err_code = get_num_value(value, D_UINT8_ZERO, D_UINT8_ONE, D_UINT8_ZERO, m_method->accumulation_trigger);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_UDP_COLLECTION_BUFFER_TIMEOUT)
    {
        err_code = get_time_value(value, D_UINT32_ZERO, m_method->accumulation_timeout);
    }
    else
    {
        LOG_DEBUG("Cannot add service parameter " << name << "; Parameter not valid")
        return false;
    }

    if (err_code != E_Error_Code::E_OK)
    {
        LOG_DEBUG("Cannot add service parameter " << name << "; Error code: " << get_error_string(err_code))
        return false;
    }

    return true;
}

bool config_storer::store_services_method() const
{
    static_cast<void>(m_srv_cfg->methods.emplace(m_method->method_id, m_method));

    return true;
}

bool config_storer::init_services_vlan()
{
    m_vlan              = std::make_shared<vlans_element_s>();
    m_vlan->src_address = "";
    return true;
}

bool config_storer::init_services_eventgroup()
{
    m_eventgroup                            = std::make_shared<eventgroup_config_s>();
    m_eventgroup->multicast_endpoint.first  = "";
    m_eventgroup->multicast_endpoint.second = 0U;
    m_eventgroup->multicast_threshold       = 0U;

    return true;
}

bool config_storer::add_services_eventgroup_value(ara::core::StringView& name, const char* value) const
{
    E_Error_Code err_code = E_Error_Code::E_OK;

    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    if (name == D_CONFIG_EVENTGROUP_ID)
    {
        err_code = get_num_value(value,
                                 D_EVENTGROUP_ID_MIN,
                                 D_EVENTGROUP_ID_MAX,
                                 D_UINT16_ZERO,
                                 m_eventgroup->eventgroup_id);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_REQUEST_RESPONSE_MIN)
    {
        err_code = get_time_value(value, static_cast<delay_t>(0), m_eventgroup->request_delay.minimum_delay);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_REQUEST_RESPONSE_MAX)
    {
        err_code = get_time_value(value, static_cast<delay_t>(0), m_eventgroup->request_delay.maximum_delay);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_MULTICAST_THRESHOLD)
    {
        err_code = get_num_value(value, D_UINT8_ZERO, D_UINT8_MAX_RANGE, D_UINT8_ZERO, m_eventgroup->multicast_threshold);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_SUBSCRIBE_RETRY_DELAY)
    {
        uint32_t subscribe_delay_default = (m_config_type == e_config_app::AA) ? D_CONFIG_SUBSCRIBE_RETRY_DELAY_DEF
                                                                               : 0U;
        err_code = get_time_value(value, subscribe_delay_default, m_eventgroup->subscribe_retry_delay);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_SUBSCRIBE_RETRY_MAX)
    {
        err_code = get_num_value(value,
                                 D_UINT8_ZERO,
                                 D_UINT8_MAX_RANGE,
                                 D_UINT8_ZERO,
                                 m_eventgroup->subscribe_retry_max.value);
        if (err_code == E_Error_Code::E_OK)
        {
            m_eventgroup->subscribe_retry_max.is_set = true;
        }
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_MULTICAST_DST_IPV4_ADDR)
    {
        err_code = get_addr_value(value, m_eventgroup->multicast_endpoint.first, e_config_ipv4::E_MULTICAST);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_MULTICAST_DST_PORT)
    {
        err_code = get_num_value(value,
                                 D_UINT16_ZERO,
                                 D_UINT16_MAX_RANGE,
                                 D_UINT16_ZERO,
                                 m_eventgroup->multicast_endpoint.second);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_TTL)
    {
        err_code = get_num_value(value, D_TTL_MIN, D_UMEDIUMINT_MAX_RANGE, D_CONFIG_TTL_DEF, m_eventgroup->ttl.value);
        if (err_code == E_Error_Code::E_OK)
        {
            m_eventgroup->ttl.is_set = true;
        }
    }
    else
    {
        LOG_ERROR("Cannot add service parameter " << name << "; Parameter not valid")
        return false;
    }

    if (err_code != E_Error_Code::E_OK)
    {
        LOG_DEBUG("Cannot add service parameter " << name << "; Error code: " << get_error_string(err_code))
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D_CONFIG_EVENTGROUP_ID)
        {
            return false;
        }
    }

    return true;
}

bool config_storer::add_services_eventgroup_event(const char* value) const
{
    event_id_t evt_id = 0U;
    ara::core::String evt_str(value);
    e_config_id_type num_type = e_config_id_type::E_UNDEFINED;

    // Check if value is a valid hex or integer
    E_Error_Code err_code = config_validator::is_valid_num(evt_str, num_type);
    if (err_code != E_Error_Code::E_OK)
    {
        LOG_DEBUG("could not load '" << D_CONFIG_EVENTS << "':" << get_error_string(err_code) << "(" << evt_str << ")"
                                     << "{ service:" << HEX_FORMAT(m_srv_cfg->service_id)
                                     << "instance:" << HEX_FORMAT(m_srv_cfg->instance_id)
                                     << "eventgroup:" << HEX_FORMAT(m_eventgroup->eventgroup_id) << "}")
        return false;
    }

    // Check if value is within range
    evt_id = convert_string_to_num<event_id_t>(evt_str, num_type);
    if ((evt_id < D_EVENT_ID_MIN) || (evt_id > D_EVENT_ID_MAX))
    {
        err_code = E_Error_Code::E_OUT_OF_RANGE;
        LOG_DEBUG("could not load '" << D_CONFIG_EVENTS << "':" << get_error_string(err_code) << "(" << evt_str << ")"
                                     << "{ service:" << HEX_FORMAT(m_srv_cfg->service_id)
                                     << "instance:" << HEX_FORMAT(m_srv_cfg->instance_id)
                                     << "eventgroup:" << HEX_FORMAT(m_eventgroup->eventgroup_id) << "}")
        return false;
    }

    // Check if value is unique
    if ((m_srv_cfg->evt_id_container.find(evt_id) != m_srv_cfg->evt_id_container.end())
        || (m_srv_cfg->evt_id_exist_container.find(evt_id) != m_srv_cfg->evt_id_exist_container.end()))
    {
        static_cast<void>(m_srv_cfg->evt_id_exist_container.emplace(evt_id));
        static_cast<void>(m_srv_cfg->evt_id_container.erase(evt_id));
        static_cast<void>(m_eventgroup->events.emplace(evt_id));
    }

    return true;
}

bool config_storer::store_services_eventgroup() const
{
    static_cast<void>(m_srv_cfg->eventgroups.emplace(m_eventgroup->eventgroup_id, m_eventgroup));

    return true;
}

/**
 * \brief Loads the 'services' parameter
 *
 * \param[in] m_config_type Configuration type (AA or SD)
 */
bool config_storer::store_services()
{
    service_instance_t svc_key{m_srv_cfg->service_id, m_srv_cfg->instance_id, m_srv_cfg->major_version.value};

    // parsing the eventgroups & events to check if they exist
    for (const auto event : m_srv_cfg->evt_id_container)
    {
        bool eventFound = false;
        for (const auto& eventgroup : m_srv_cfg->eventgroups)
        {
            if ((eventgroup.second->events.count(event)) != 0U)
            {
                eventFound = true;
                break;
            }
        }
        if (!eventFound)
        {
            return false;
        }
    }
    if (m_service_type == service_type::SERVICES)
    {
        static_cast<void>(m_config->m_services.emplace(svc_key, std::move(m_srv_cfg)));
    }
    else
    {
        static_cast<void>(m_config->m_required_services.emplace(svc_key, std::move(m_srv_cfg)));
    }
    return true;
}

bool config_storer::add_thread_config_value(ara::core::StringView& name, const char* value) const
{
    E_Error_Code err_code = E_Error_Code::E_OK;

    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    if (name == D_CONFIG_MAX_THREADS)
    {
        err_code = get_num_value(value,
                                 D_CONFIG_MIN_THREAD_COUNT,
                                 D_CONFIG_MAX_THREAD_COUNT,
                                 D_CONFIG_DEF_THREAD_COUNT_AA,
                                 m_config->m_thread_config.max_threads);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_MAX_TIMERS)
    {
        err_code = get_num_value(value,
                                 D_CONFIG_MIN_TIMER_COUNT,
                                 D_CONFIG_MAX_TIMER_COUNT,
                                 D_CONFIG_DEF_TIMER_COUNT_AA,
                                 m_config->m_thread_config.max_timers);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if ((name == D_CONFIG_MAX_DISPATCHERS) && (m_config_type == e_config_app::AA))
    {
        err_code = get_num_value(value,
                                 D_CONFIG_MIN_DISPATCHER_COUNT,
                                 D_CONFIG_MAX_DISPATCHER_COUNT,
                                 D_CONFIG_DEF_DISPATCHER_COUNT,
                                 m_config->m_thread_config.max_dispatchers);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if ((name == D_CONFIG_DISPATCH_QUEUE_LIMIT) && (m_config_type == e_config_app::AA))
    {
        err_code = get_num_value(value,
                                 D_CONFIG_MIN_DISPATCH_QUEUE_LIMIT,
                                 D_CONFIG_MAX_DISPATCH_QUEUE_LIMIT,
                                 D_CONFIG_DEF_DISPATCH_QUEUE_LIMIT,
                                 m_config->m_thread_config.dispatch_queue_limit);
    }
    else
    {
        LOG_ERROR("Cannot add thread config parameter " << name << "; Parameter not valid")
        return false;
    }

    if (err_code != E_Error_Code::E_OK)
    {
        if (err_code == E_Error_Code::E_OUT_OF_RANGE)
        {
            LOG_ERROR("could not load '" << name << "':" << get_error_string(err_code) << ", default value is set")
        }
        else
        {
            LOG_DEBUG("could not load '" << name << "':" << get_error_string(err_code))
        }
    }

    return true;
}

bool config_storer::add_method_response_timeout_value(ara::core::StringView& name, const char* value) const
{
    E_Error_Code err_code{E_Error_Code::E_OK};

    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    if ((name == D_CONFIG_METHOD_RESPONSE_TIMEOUT) && (m_config_type == e_config_app::AA))
    {
        err_code = get_num_value(value,
                                 D_CONFIG_METHOD_RESPONSE_TIMEOUT_MIN,
                                 D_CONFIG_METHOD_RESPONSE_TIMEOUT_MAX,
                                 D_CONFIG_METHOD_RESPONSE_TIMEOUT_DEF,
                                 m_config->m_method_response_timeout);
    }

    if (err_code != E_Error_Code::E_OK)
    {
        LOG_ERROR("could not load '" << D_CONFIG_METHOD_RESPONSE_TIMEOUT << "':" << get_error_string(err_code)
                                     << ", default value (" << D_CONFIG_METHOD_RESPONSE_TIMEOUT_DEF << "ms ) is set")
    }
    return true;
}

bool config_storer::add_socket_polling_timeout_value(ara::core::StringView& name, const char* value) const
{
    E_Error_Code err_code = E_Error_Code::E_OK;
    uint32_t aux_value = 0;

    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    if (name == D_CONFIG_SOCKET_POLLING_TIMEOUT)
    {
        err_code = get_num_value(value,
                                 D_CONFIG_SOCKET_POLLING_TIMEOUT_MIN,
                                 D_CONFIG_SOCKET_POLLING_TIMEOUT_MAX,
                                 D_CONFIG_SOCKET_POLLING_TIMEOUT_DEF,
                                 aux_value);
        m_config->m_sock_polling_timeout.timeout = std::chrono::milliseconds{aux_value};
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_SOCKET_POLLING_PERIOD)
    {
        err_code = get_num_value(value,
                                 D_CONFIG_SOCKET_POLLING_PERIOD_MIN,
                                 D_CONFIG_SOCKET_POLLING_PERIOD_MAX,
                                 D_CONFIG_SOCKET_POLLING_PERIOD_DEF,
                                 aux_value);
        m_config->m_sock_polling_timeout.poll_period = std::chrono::milliseconds{aux_value};
    }
    else
    {
        LOG_ERROR("Cannot add socket polling timeout " << name << "; Parameter not valid")
        return false;
    }

    if (err_code != E_Error_Code::E_OK)
    {
        if (err_code == E_Error_Code::E_OUT_OF_RANGE)
        {
            LOG_ERROR("could not load '" << name << "':" << get_error_string(err_code) << ", default value is set")
        }
        else
        {
            LOG_DEBUG("could not load '" << name << "':" << get_error_string(err_code))
        }
    }

    return true;
}

bool config_storer::add_monitor_link_state_period_value(ara::core::StringView& name, const char* value) const
{
    E_Error_Code err_code = E_Error_Code::E_OK;
    
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    if ((name == D_CONFIG_MONITOR_LINK_STATE_PERIOD) && (m_config_type == e_config_app::SD))
    {
        err_code = get_num_value(value,
                                 D_CONFIG_MONITOR_LINK_STATE_PERIOD_MIN,
                                 D_CONFIG_MONITOR_LINK_STATE_PERIOD_MAX,
                                 D_CONFIG_MONITOR_LINK_STATE_PERIOD_DEF,
                                 m_config->m_monitor_link_state_period);
    }
    else
    {
        LOG_ERROR("Cannot add monitor_link_state_period " << name << "; Parameter not valid")
        return false;
    }
    
    if (err_code != E_Error_Code::E_OK)
    {
        if (err_code == E_Error_Code::E_OUT_OF_RANGE)
        {
            LOG_ERROR("could not load '" << name << "':" << get_error_string(err_code) << ", default value is set")
        }
        else
        {
            LOG_DEBUG("could not load '" << name << "':" << get_error_string(err_code))
        }
    }

    return true;
}


bool config_storer::add_multicast_loop_value(ara::core::StringView& name, const char* value) const
{
    E_Error_Code err_code{E_Error_Code::E_OK};

    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    if (name == D_CONFIG_MULTICAST_LOOP)
    {
        err_code = get_bool_value(value, m_config->m_multicast_loop);
    }

    if ((err_code != E_Error_Code::E_OK) && (err_code != E_Error_Code::E_NOT_SET))
    {
        LOG_ERROR("could not load '" << D_CONFIG_MULTICAST_LOOP << "':" << get_error_string(err_code)
                                     << ", default value (" << D_CONFIG_MULTICAST_LOOP_DEF << "ms ) is set")
    }
    return true;
}

bool config_storer::add_received_tp_value(ara::core::StringView& name, const char* value) const
{
    E_Error_Code err_code = E_Error_Code::E_OK;

    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    if (name == D_CONFIG_MAX_UDP_RX_BUF_SIZE)
    {
        err_code = get_num_value(value,
                                 D_UDP_RX_BUFFER_MIN,
                                 D_UINT32_MAX_RANGE,
                                 D_CONFIG_DEF_UDP_RX_BUF_SIZE,
                                 m_config->m_udp_config.rx_max_buffer_size);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_UDP_CANCEL_OVERLAP_DATA)
    {
        err_code = get_bool_value(value, m_config->m_udp_config.cancel_overlapped_data_flag);
    }
    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    else if (name == D_CONFIG_UDP_SEGMENT_WAIT_TIME)
    {
        err_code = get_num_value(value,
                                 D_UINT32_ZERO,
                                 D_UINT32_MAX_RANGE,
                                 D_CONFIG_DEF_UDP_SEGMENT_WAIT_TIME,
                                 m_config->m_udp_config.segmented_data_wait_timeout);
    }
    else
    {
        LOG_ERROR("Cannot add receivd tp parameter " << name << "; Parameter not valid")
        return false;
    }

    if (err_code != E_Error_Code::E_OK)
    {
        LOG_DEBUG("could not load '" << name << "':" << get_error_string(err_code) << ", default value is set")
    }

    return true;
}

bool config_storer::add_max_msg_buffer_size_value(ara::core::StringView& name, const char* value) const
{
    E_Error_Code err_code = E_Error_Code::E_OK;

    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    if ((name == D_CONFIG_TX_BUFFER_SIZE_SOMEIP_MSG_MAX) && (m_config_type == e_config_app::AA))
    {
        const uint32_t min = 1U;
        const uint32_t max = std::numeric_limits<uint32_t>::max();
        err_code = get_num_value(value, min, max, D_CONFIG_TX_BUFFER_SIZE_SOMEIP_MSG_DEF, m_config->tx_max_buffer_size);
    }

    if (err_code != E_Error_Code::E_OK)
    {
        LOG_DEBUG("could not load '" << D_CONFIG_TX_BUFFER_SIZE_SOMEIP_MSG_MAX << "':" << get_error_string(err_code)
                                     << ", default value (" << D_CONFIG_TX_BUFFER_SIZE_SOMEIP_MSG_DEF << "KB ) is set")
    }

    return true;
}

bool config_storer::add_sd_collection_timeout_value(ara::core::StringView& name, const char* value) const
{
    E_Error_Code err_code = E_Error_Code::E_OK;

    /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
    if ((name == D_CONFIG_SD_COLLECTION_TIMEOUT) && (m_config_type == e_config_app::SD))
    {
        err_code = get_time_value(value, D_CONFIG_SD_COLLECTION_TIMEOUT_DEF, m_config->m_sd_collection_timeout);
    }

    if (err_code != E_Error_Code::E_OK)
    {
        LOG_DEBUG("could not load '" << D_CONFIG_SD_COLLECTION_TIMEOUT << "':" << get_error_string(err_code)
                                     << ", default value (" << D_CONFIG_SD_COLLECTION_TIMEOUT_DEF << "ms ) is set")
    }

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
    ara::core::String str{str_value};
    E_Error_Code err_code = E_Error_Code::E_OK;

    err_code = config_validator::is_valid_protocol(str, value);
    if (err_code == E_Error_Code::E_INVALID_VALUE)
    {
        value = protocol_type::UNKNOWN;
    }

    return err_code;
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
    bool success{false};
    T ret = 0U;

    if (p_id_type != e_config_id_type::E_UNDEFINED)
    {
        T num_id = 0U;
        errno    = 0;
        char* end;
        if (p_id_type == e_config_id_type::E_HEX)
        {
            num_id = static_cast<T>(strtoul(p_id_str.c_str(), &end, 16));
        }
        else
        {
            num_id = static_cast<T>(strtod(p_id_str.c_str(), &end));
        }

        if ((*end == '\0') && (errno == 0))
        {
            success = true;
            ret     = num_id;
        }
    }

    if (!success)
    {
        LOG_DEBUG("could not convert '" << p_id_str << "' to number")
    }

    return ret;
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
    const uint16_t min       = 28U;
    const uint16_t max       = 1404U;
    const uint16_t def_value = SOMEIP_PAYLOAD_LIMIT;
    E_Error_Code err_code    = E_Error_Code::E_OK;

    err_code = get_num_value(str_value, min, max, def_value, value);
    if (err_code == E_Error_Code::E_OK)
    {
        // Subtract based on [PRS_SOMEIP_00728]
        // SOME/IP-TP message transporting a segment,
        // the SOME/IP length covers 8 bytes of the SOME/IP header,
        // the 4 bytes of the TP header, and the segment itself.
        // note: default value is 1392 (already subtracted (8 + 4))
        value = static_cast<uint16_t>(value - SOMEIP_AND_TP_HDR_LEN);
        if ((value % TP_OFFSET_BASE) > 0U)
        {
            err_code = E_Error_Code::E_INVALID_VALUE;
            value    = static_cast<uint16_t>(value - (value % TP_OFFSET_BASE));
        }
    }

    return err_code;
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
    ara::core::String str = str_value;
    E_Error_Code err_code = E_Error_Code::E_OK;

    // Set value to default
    value = false;

    if (str == D_CONFIG_EVENT_SESSION_HANDLING_ACTIVE)
    {
        value = true;
    }
    else if (str == D_CONFIG_EVENT_SESSION_HANDLING_INACTIVE)
    {
        value = false;
    }
    else
    {
        err_code = E_Error_Code::E_INVALID_VALUE;
    }

    return err_code;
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
    // Load 'serializer' parameter
    ara::core::String str = str_value;
    E_Error_Code err_code = E_Error_Code::E_OK;

    // Set value to default
    // [TPS_MANI_03615] If the attribute serializer is not defined use someip
    value = e_serializer::E_SOMEIP;

    if (str == D_CONFIG_SERIALIZER_SIGNALBASED)
    {
        value = e_serializer::E_SIGNALBASED;
    }
    else if (str == D_CONFIG_SERIALIZER_SOMEIP)
    {
        value = e_serializer::E_SOMEIP;
    }
    else
    {
        err_code = E_Error_Code::E_INVALID_VALUE;
    }

    return err_code;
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
    E_Error_Code err_code = E_Error_Code::E_OK;

    if (strcmp(str_value, D_EMPTY_STRING) != 0)
    {
        value = str_value;
    }
    else
    {
        value    = "";
        err_code = E_Error_Code::E_NOT_SET;
    }

    return err_code;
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
    ara::core::String num_str{str_value};

    // Set value to default
    value = def_value;

    e_config_id_type num_type = e_config_id_type::E_UNDEFINED;
    E_Error_Code err_code     = config_validator::is_valid_num(num_str, num_type);
    if (err_code == E_Error_Code::E_OK)
    {
        uint64_t ret = 0U;
        ret          = convert_string_to_num<uint64_t>(num_str, num_type);
        if ((ret < min) || (ret > max))
        {
            err_code = E_Error_Code::E_OUT_OF_RANGE;
        }
        else
        {
            value = static_cast<T>(ret);
        }
    }
    else if (num_str.empty())
    {
        err_code = E_Error_Code::E_EMPTY;
    }

    return err_code;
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
    ara::core::String num_str{str_value};
    E_Error_Code err_code = E_Error_Code::E_OK;

    // Set value to default
    value.is_set = false;
    value.value  = def_value * TIME_ONE_SECOND_IN_MS_VAL;

    if (config_validator::is_float(num_str))
    {
        double num_value = std::atof(num_str.c_str());
        if ((num_value >= D_TIMER_MIN) && (num_value <= D_TIMER_MAX))
        {
            value.is_set = true;
            value.value  = static_cast<T>(num_value * TIME_ONE_SECOND_IN_MS_VAL);
        }
        else
        {
            value.is_misconfig = true;
            err_code           = E_Error_Code::E_OUT_OF_RANGE;
        }
    }
    else if (num_str.empty())
    {
        err_code = E_Error_Code::E_EMPTY;
    }
    else
    {
        err_code = E_Error_Code::E_INVALID_VALUE;
    }

    return err_code;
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
    ara::core::String bool_str{str_value};
    E_Error_Code err_code = E_Error_Code::E_OK;

    // Set value to default
    value = false;

    err_code = config_validator::is_valid_bool(bool_str, value);
    if (err_code != E_Error_Code::E_OK)
    {
        value = false;
    }

    return err_code;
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
    ara::core::String addr_str{str_value};
    E_Error_Code err_code = E_Error_Code::E_OK;

    // Set value to default
    value = "";

    err_code = config_validator::is_valid_ipv4_address(addr_str, ipv4_type);
    if (err_code == E_Error_Code::E_OK)
    {
        value = addr_str;
    }

    return err_code;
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
    switch (error_code)
    {
    case E_Error_Code::E_NOT_DEFINED:
        error_message = "parameter is not defined";
        break;
    case E_Error_Code::E_NOT_SET:
        error_message = "value is not set";
        break;
    case E_Error_Code::E_IS_ZERO:
        error_message = "value is zero";
        break;
    case E_Error_Code::E_EMPTY:
        error_message = "array is empty (size is 0)";
        break;
    case E_Error_Code::E_INVALID_VALUE:
        error_message = "value is invalid";
        break;
    case E_Error_Code::E_OUT_OF_RANGE:
        error_message = "value is out of range";
        break;
    case E_Error_Code::E_CANNOT_OPEN:
        error_message = "cannot be opened";
        break;
    case E_Error_Code::E_INVALID_FORMAT:
        error_message = "is an invalid format";
        break;
    case E_Error_Code::E_INVALID_IPV4_TX:
        error_message = "IPv4 transmission type is invalid";
        break;
    default:
        error_message = "";
        break;
    }
    return error_message;
}

} // namespace someip
} // namespace com
} // namespace ara
