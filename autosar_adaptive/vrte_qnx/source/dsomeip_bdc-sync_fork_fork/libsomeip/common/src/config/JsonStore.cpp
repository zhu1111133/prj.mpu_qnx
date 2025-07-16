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

#include "config/JsonStore.h"

#include "log_manager.h"

#include <algorithm>
#include <ara/core/string_view.h>
#include <iostream>
#include <sstream>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * @brief push new state on the stack
 * @param[in] new_state : new state to push
 * @return false -> stack is full, true -> old values are stored and new state is pushed
 */
bool JsonStore::push_state(const ParserState new_state) noexcept
{
    if (m_stack_index >= MAXIMUM_CALLER_DEEPNESS - 1U)
    {
        LOG_ERROR("Max depthness reached " << m_stack_index)
        return false;
    }
    m_mask_stack[m_stack_index]    = m_parsed_mask;
    m_state_stack[m_stack_index++] = m_parser_state;
    m_parsed_mask                  = 0U;
    m_parser_state                 = new_state;
    return true;
}

/**
 * @brief pop old state from the stack
 * @return false -> stack was empty full, true -> old values are restored
 */
bool JsonStore::pop_state() noexcept
{
    if (m_stack_index == 0U)
    {
        LOG_ERROR("Cannot pop state " << static_cast<int32_t>(m_state_stack[m_stack_index]))
        return false;
    }
    m_mask_stack[m_stack_index] = m_parsed_mask;
    m_parser_state              = m_state_stack[--m_stack_index];
    m_parsed_mask               = m_mask_stack[m_stack_index];
    return true;
}

bool JsonStore::CreateAndEnterSubnodeArrayToObject(const char* name) noexcept
{
    LOG_TRACE("JsonStore::CreateAndEnterSubnodeArrayToObject - array named "
              << name << " " << static_cast<int32_t>(m_parser_state) << " " << m_skip_states)
    if (m_skip_states > 0U)
    {
        LOG_TRACE("JsonStore::CreateAndEnterSubnodeArrayToObject skip - name: " << name)
        m_skip_states++;
        return true;
    }
    switch (m_parser_state)
    {
    case STATE_SD:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_APPLICATIONS)
        {
            if (!check_set_before(APPLICATIONS_IS_SET))
            {
                m_parsed_mask |= APPLICATIONS_IS_SET;
                static_cast<void>(push_state(STATE_APPLICATION_ARRAY));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_SERVICES)
        {
            if (!check_set_before(SERVICES_IS_SET))
            {
                m_parsed_mask |= SERVICES_IS_SET;
                static_cast<void>(push_state(STATE_SERVICES_ARRAY));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_REQUIRED_SERVICES)
        {
            if (!check_set_before(REQUIRED_SERVICES_IS_SET))
            {
                m_parsed_mask |= REQUIRED_SERVICES_IS_SET;
                static_cast<void>(push_state(STATE_REQ_SERVICES_ARRAY));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - array named "
                      << name << " is not part of top level configuration.")
            return false;
        }
        break;
    case STATE_AA:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_APPLICATIONS)
        {
            if (!check_set_before(APPLICATIONS_IS_SET))
            {
                m_parsed_mask |= APPLICATIONS_IS_SET;
                static_cast<void>(push_state(STATE_APPLICATION_ARRAY));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_SERVICES)
        {
            if (!check_set_before(SERVICES_IS_SET))
            {
                m_parsed_mask |= SERVICES_IS_SET;
                static_cast<void>(push_state(STATE_SERVICES_ARRAY));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_REQUIRED_SERVICES)
        {
            if (!check_set_before(REQUIRED_SERVICES_IS_SET))
            {
                m_parsed_mask |= REQUIRED_SERVICES_IS_SET;
                static_cast<void>(push_state(STATE_REQ_SERVICES_ARRAY));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - array named "
                      << name << " is not part of top level configuration.")
            return false;
        }
        break;
    case STATE_SERVICES:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_SERVICES_VLANS)
        {
            if (!check_set_before(VLANS_ARRAY_IS_SET))
            {
                m_parsed_mask |= VLANS_ARRAY_IS_SET;
                static_cast<void>(push_state(STATE_SERVICES_VLANS_ARRAY));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_EVENTGROUPS)
        {
            if (!check_set_before(EVENTGROUPS_ARR_IS_SET))
            {
                m_parsed_mask |= EVENTGROUPS_ARR_IS_SET;
                static_cast<void>(push_state(STATE_SERVICES_EVENT_GROUPS_ARRAY));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_EVENTS)
        {
            if (!check_set_before(EVENTS_ARR_IS_SET))
            {
                m_parsed_mask |= EVENTS_ARR_IS_SET;
                static_cast<void>(push_state(STATE_SERVICES_EVENTS_ARRAY));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_METHODS)
        {
            if (!check_set_before(METHODS_ARR_IS_SET))
            {
                m_parsed_mask |= METHODS_ARR_IS_SET;
                static_cast<void>(push_state(STATE_SERVICES_METHODS_ARRAY));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - array named "
                      << name << " is not part of top level configuration.")
            return false;
        }
        break;
    case STATE_REQ_SERVICES:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_SERVICES_VLANS)
        {
            if (!check_set_before(VLANS_ARRAY_IS_SET))
            {
                m_parsed_mask |= VLANS_ARRAY_IS_SET;
                static_cast<void>(push_state(STATE_REQ_SERVICES_VLANS_ARRAY));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_EVENTGROUPS)
        {
            if (!check_set_before(EVENTGROUPS_ARR_IS_SET))
            {
                m_parsed_mask |= EVENTGROUPS_ARR_IS_SET;
                static_cast<void>(push_state(STATE_REQ_SERVICES_EVENT_GROUPS_ARRAY));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_EVENTS)
        {
            if (!check_set_before(EVENTS_ARR_IS_SET))
            {
                m_parsed_mask |= EVENTS_ARR_IS_SET;
                static_cast<void>(push_state(STATE_REQ_SERVICES_EVENTS_ARRAY));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_METHODS)
        {
            if (!check_set_before(METHODS_ARR_IS_SET))
            {
                m_parsed_mask |= METHODS_ARR_IS_SET;
                static_cast<void>(push_state(STATE_REQ_SERVICES_METHODS_ARRAY));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - array named "
                      << name << " is not part of top level configuration.")
            return false;
        }
        break;
    case STATE_SERVICES_VLANS:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_TLS_SECURE_COM_PROPS)
        {
            if (!check_set_before(TLS_SECURE_COM_PROPS_IS_SET))
            {
                m_parsed_mask |= TLS_SECURE_COM_PROPS_IS_SET;
                static_cast<void>(push_state(STATE_SERVICES_TLS_ARRAY));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - array named "
                      << name << " is not part of top level configuration.")
            return false;
        }
        break;
    case STATE_REQ_SERVICES_VLANS:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_TLS_SECURE_COM_PROPS)
        {
            if (!check_set_before(TLS_SECURE_COM_PROPS_IS_SET))
            {
                m_parsed_mask |= TLS_SECURE_COM_PROPS_IS_SET;
                static_cast<void>(push_state(STATE_REQ_SERVICES_TLS_ARRAY));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - array named "
                      << name << " is not part of top level configuration.")
            return false;
        }
        break;
    case STATE_APPLICATION:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if ((name == D2_CONFIG_CLIENT_DEFINITIONS) && (m_config_type == e_config_app::AA))
        {
            if (!check_set_before(CLIENT_DEFS_IS_SET))
            {
                m_parsed_mask |= CLIENT_DEFS_IS_SET;
                static_cast<void>(push_state(STATE_APPLICATION_CLIENT_DEFS_ARRAY));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - array named "
                      << name << " is not part of top level configuration.")
            return false;
        }
        break;
    case STATE_SERVICES_STATIC_SD_CONFIG:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_STATIC_SD_DESTINATION_LISTS)
        {
            if (!check_set_before(STATIC_SD_DEST_LISTS_IS_SET))
            {
                m_parsed_mask |= STATIC_SD_DEST_LISTS_IS_SET;
                static_cast<void>(push_state(STATE_SERVICES_STATIC_DEST_ARRAY));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - array named "
                      << name << " is not part of top level configuration.")
            return false;
        }
        break;

    case STATE_SERVICES_EVENT_GROUPS:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if ((name == D2_CONFIG_EVENTS) && (m_config_type == e_config_app::AA))
        {
            if (!check_set_before(EVENTGROUPS_EVENTS_IS_SET))
            {
                m_parsed_mask |= EVENTGROUPS_EVENTS_IS_SET;
                static_cast<void>(push_state(STATE_SERVICES_EVENT_GROUPS_EVENT_ARRAY));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - array named "
                      << name << " is not part of top level configuration.")
            return false;
        }
        break;
    case STATE_REQ_SERVICES_EVENT_GROUPS:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if ((name == D2_CONFIG_EVENTS) && (m_config_type == e_config_app::AA))
        {
            if (!check_set_before(EVENTGROUPS_EVENTS_IS_SET))
            {
                m_parsed_mask |= EVENTGROUPS_EVENTS_IS_SET;
                static_cast<void>(push_state(STATE_REQ_SERVICES_EVENT_GROUPS_EVENT_ARRAY));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - array named "
                      << name << " is not part of top level configuration.")
            return false;
        }
        break;
    case STATE_APPLICATION_CLIENT_DEFS:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if ((name == D2_CONFIG_CLIENT_SERVER_OPERATIONS) && (m_config_type == e_config_app::AA))
        {
            if (!check_set_before(CLIENT_SRV_OP_IS_SET))
            {
                m_parsed_mask |= CLIENT_SRV_OP_IS_SET;
                static_cast<void>(push_state(STATE_APPLICATION_CLIENT_SERVER_OPERATION_ARRAY));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - array named "
                      << name << " is not part of top level configuration.")
            return false;
        }
        break;
    default:
        LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - wrong state detected "
                  << static_cast<int32_t>(m_parser_state))
        return false;
        break;
    }

    return true;
}

bool JsonStore::CreateAndEnterSubnodeArrayToArray() noexcept
{
    LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToArray")
    return false;
}

bool JsonStore::CreateAndEnterSubnodeObjectToObject(const char* name) noexcept
{
    LOG_TRACE("JsonStore::CreateAndEnterSubnodeObjectToObject - name: " << name << " "
                                                                        << static_cast<int32_t>(m_parser_state))
    if (m_skip_states > 0U)
    {
        LOG_TRACE("JsonStore::CreateAndEnterSubnodeObjectToObject skip - name: " << name)
        m_skip_states++;
        return true;
    }

    switch (m_parser_state)
    {
    case STATE_PREFIX:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_SD)
        {
            if (!check_set_before(SD_IS_SET))
            {
                m_parsed_mask |= SD_IS_SET;
                if (m_config_type == e_config_app::SD)
                {
                    m_config_storer.init_configuration(m_config_type);
                    static_cast<void>(push_state(STATE_SD));
                }
                else
                {
                    m_skip_states = 1U; // skip all SD configuration
                }
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_AA)
        {
            if (!check_set_before(AA_IS_SET))
            {
                m_parsed_mask |= AA_IS_SET;
                if (m_config_type == e_config_app::AA)
                {
                    m_config_storer.init_configuration(m_config_type);
                    static_cast<void>(push_state(STATE_AA));
                }
                else
                {
                    m_skip_states = 1U; // skip all SD configuration
                }
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - wrong name !")
            return false;
        }
        break;
    case STATE_SD:
        if (name == D2_CONFIG_SOCKET_POLLING)
        {
            if (!check_set_before(SOCKET_POLLING_IS_SET))
            {
                m_parsed_mask |= SOCKET_POLLING_IS_SET;
                static_cast<void>(push_state(STATE_SOCKET_POLLING));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_THREAD_CONFIG)
        {
            if (!check_set_before(THREAD_CONFIG_IS_SET))
            {
                m_parsed_mask |= THREAD_CONFIG_IS_SET;
                static_cast<void>(push_state(STATE_THREAD_CONFIG));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - object named "
                      << name << " is not part of \"service_discovery_manager\"")
            return false;
        }
        break;
    case STATE_AA:
        if (name == D2_CONFIG_SOCKET_POLLING)
        {
            if (!check_set_before(SOCKET_POLLING_IS_SET))
            {
                m_parsed_mask |= SOCKET_POLLING_IS_SET;
                static_cast<void>(push_state(STATE_SOCKET_POLLING));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_THREAD_CONFIG)
        {
            if (!check_set_before(THREAD_CONFIG_IS_SET))
            {
                m_parsed_mask |= THREAD_CONFIG_IS_SET;
                static_cast<void>(push_state(STATE_THREAD_CONFIG));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_RECEIVED_TP)
        {
            if (!check_set_before(RECEIVED_TP_IS_SET))
            {
                m_parsed_mask |= RECEIVED_TP_IS_SET;
                static_cast<void>(push_state(STATE_RECEIVED_TP));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - object named "
                      << name << " is not part of \"/COMSIPGATEWAY\"")
            return false;
        }
        break;
    case STATE_SERVICES:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if ((name == D2_CONFIG_DELAY_INITIAL_OFFER) && (m_config_type == e_config_app::SD))
        {
            if (!check_set_before(INITIAL_FIND_IS_SET))
            {
                m_config_storer.init_services_initial_offer_find();
                m_parsed_mask |= INITIAL_FIND_IS_SET;
                static_cast<void>(push_state(STATE_SERVICES_INITIAL_OFFER));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if ((name == D2_CONFIG_REQUEST_RESPONSE) && (m_config_type == e_config_app::SD))
        {
            if (!check_set_before(REQUEST_RESPONSE_IS_SET))
            {
                m_parsed_mask |= REQUEST_RESPONSE_IS_SET;
                static_cast<void>(push_state(STATE_SERVICES_REQUEST_RESPONSE));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if ((name == D2_CONFIG_STATIC_SD_CONFIG) && (m_config_type == e_config_app::AA))
        {
            if (!check_set_before(STATIC_SD_CONFIG_IS_SET))
            {
                m_parsed_mask |= STATIC_SD_CONFIG_IS_SET;
                static_cast<void>(push_state(STATE_SERVICES_STATIC_SD_CONFIG));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if ((name == D2_CONFIG_SO_RCVBUF) && (m_config_type == e_config_app::AA))
        {
            if (!check_set_before(SO_RCV_BUF_IS_SET))
            {
                m_parsed_mask |= SO_RCV_BUF_IS_SET;
                static_cast<void>(push_state(STATE_SERVICES_SO_RCV_BUF));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - object named "
                      << name << " is not part of \"services\"")
            return false;
        }
        break;
    case STATE_REQ_SERVICES:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if ((name == D2_CONFIG_DELAY_INITIAL_FIND) && (m_config_type == e_config_app::SD))
        {
            if (!check_set_before(INITIAL_FIND_IS_SET))
            {
                m_config_storer.init_services_initial_offer_find();
                m_parsed_mask |= INITIAL_FIND_IS_SET;
                static_cast<void>(push_state(STATE_REQ_SERVICES_INITIAL_FIND));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if ((name == D2_CONFIG_STATIC_SD_CONFIG) && (m_config_type == e_config_app::AA))
        {
            if (!check_set_before(STATIC_SD_CONFIG_IS_SET))
            {
                m_parsed_mask |= STATIC_SD_CONFIG_IS_SET;
                static_cast<void>(push_state(STATE_REQ_SERVICES_STATIC_SD_CONFIG));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if ((name == D2_CONFIG_SO_RCVBUF) && (m_config_type == e_config_app::AA))
        {
            if (!check_set_before(SO_RCV_BUF_IS_SET))
            {
                m_parsed_mask |= SO_RCV_BUF_IS_SET;
                static_cast<void>(push_state(STATE_REQ_SERVICES_SO_RCV_BUF));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - object named "
                      << name << " is not part of \"required_services\"")
            return false;
        }
        break;
    case STATE_SERVICES_STATIC_DEST:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_STATIC_DST_PORT)
        {
            if (!check_set_before(STATIC_DEST_PORT_IS_SET))
            {
                m_parsed_mask |= STATIC_DEST_PORT_IS_SET;
                static_cast<void>(push_state(STATE_SERVICES_STATIC_DEST_PORT));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - object named "
                      << name << " is not part of \"static_dest\"")
            return false;
        }
        break;
    case STATE_SERVICES_STATIC_SD_CONFIG:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_STATIC_SRC_PORT)
        {
            if (!check_set_before(STATIC_SD_SRC_PORT_IS_SET))
            {
                m_parsed_mask |= STATIC_SD_SRC_PORT_IS_SET;
                static_cast<void>(push_state(STATE_SERVICES_STATIC_SRC_PORT));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - object named "
                      << name << " is not part of \"static sd config\"")
            return false;
        }
        break;
    case STATE_SERVICES_EVENT_GROUPS:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_MULTICAST)
        {
            if (!check_set_before(MULTICAST_IS_SET))
            {
                m_parsed_mask |= MULTICAST_IS_SET;
                static_cast<void>(push_state(STATE_SERVICES_EVENT_GROUPS_MULTICAST));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - object named "
                      << name << " is not part of \"event groups\"")
            return false;
        }
        break;
    case STATE_REQ_SERVICES_EVENT_GROUPS:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_REQUEST_RESPONSE)
        {
            if (!check_set_before(EVENTGROUPS_REQ_RES_IS_SET))
            {
                m_parsed_mask |= EVENTGROUPS_REQ_RES_IS_SET;
                static_cast<void>(push_state(STATE_REQ_SERVICES_EVENT_GROUPS_REQUEST_RESPONSE));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - object named "
                      << name << " is not part of \"event groups\"")
            return false;
        }
        break;
    case STATE_REQ_SERVICES_STATIC_SD_CONFIG:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_STATIC_SRC_PORT)
        {
            if (!check_set_before(STATIC_SD_SRC_PORT_IS_SET))
            {
                m_parsed_mask |= STATIC_SD_SRC_PORT_IS_SET;
                static_cast<void>(push_state(STATE_REQ_SERVICES_STATIC_SRC_PORT));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_STATIC_DST_PORT)
        {
            if (!check_set_before(STATIC_DST_PORT_IS_SET))
            {
                m_parsed_mask |= STATIC_DST_PORT_IS_SET;
                static_cast<void>(push_state(STATE_REQ_SERVICES_STATIC_DST_PORT));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - object named "
                      << name << " is not part of \"static sd config\"")
            return false;
        }
        break;
    case STATE_SERVICES_VLANS:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_SRC_PORT)
        {
            if (!check_set_before(SERVICES_SRC_PORT_IS_SET))
            {
                m_parsed_mask |= SERVICES_SRC_PORT_IS_SET;
                static_cast<void>(push_state(STATE_SERVICES_SRC_PORT));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if ((name == D2_CONFIG_KEEP_ALIVE) && (m_config_type == e_config_app::AA))
        {
            if (!check_set_before(SERVICES_KEEP_ALIVE_IS_SET))
            {
                m_parsed_mask |= SERVICES_KEEP_ALIVE_IS_SET;
                m_config_storer.set_aa_keep_alive();
                static_cast<void>(push_state(STATE_SERVICES_KEEP_ALIVE));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if ((name == D2_CONFIG_SERVICE_DISCOVERY) && (m_config_type == e_config_app::SD))
        {
            if (!check_set_before(SERVICES_SD_IS_SET))
            {
                m_parsed_mask |= SERVICES_SD_IS_SET;
                static_cast<void>(push_state(STATE_SERVICES_SERVICE_DISCOVERY));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - name: " << name << " was alreadys set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - object named " << name
                                                                                       << " is not part of \"vlans\"")
            return false;
        }
        break;
    case STATE_REQ_SERVICES_VLANS:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_SRC_PORT)
        {
            if (!check_set_before(SERVICES_SRC_PORT_IS_SET))
            {
                m_parsed_mask |= SERVICES_SRC_PORT_IS_SET;
                static_cast<void>(push_state(STATE_REQ_SERVICES_SRC_PORT));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if ((name == D2_CONFIG_KEEP_ALIVE) && (m_config_type == e_config_app::AA))
        {
            if (!check_set_before(SERVICES_KEEP_ALIVE_IS_SET))
            {
                m_parsed_mask |= SERVICES_KEEP_ALIVE_IS_SET;
                static_cast<void>(push_state(STATE_REQ_SERVICES_KEEP_ALIVE));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if ((name == D2_CONFIG_SERVICE_DISCOVERY) && (m_config_type == e_config_app::SD))
        {
            if (!check_set_before(SERVICES_SD_IS_SET))
            {
                m_parsed_mask |= SERVICES_SD_IS_SET;
                static_cast<void>(push_state(STATE_REQ_SERVICES_SERVICE_DISCOVERY));
            }
            else
            {
                LOG_ERROR("JsonStore::CreateAndEnterSubnodeArrayToObject - name: " << name << " was alreadys set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - object named " << name
                                                                                       << " is not part of \"vlans\"")
            return false;
        }
        break;
    default:
        LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToObject - wrong state detected "
                  << static_cast<int32_t>(m_parser_state))
        return false;
    }
    return true;
}

bool JsonStore::CreateAndEnterSubnodeObjectToArray() noexcept
{
    LOG_TRACE("JsonStore::CreateAndEnterSubnodeObjectToArray " << static_cast<int32_t>(m_parser_state) << " "
                                                               << m_skip_states)
    if (m_skip_states > 0U)
    {
        LOG_TRACE("JsonStore::CreateAndEnterSubnodeObjectToArray skiping: ")
        m_skip_states++;
        return true;
    }
    switch (m_parser_state)
    {
    case STATE_APPLICATION_ARRAY:
        m_config_storer.init_application();
        static_cast<void>(push_state(STATE_APPLICATION));
        break;
    case STATE_SERVICES_ARRAY:
        m_config_storer.init_services(service_type::SERVICES);
        static_cast<void>(push_state(STATE_SERVICES));
        break;
    case STATE_REQ_SERVICES_ARRAY:
        m_config_storer.init_services(service_type::REQUIRED_SERVICES);
        static_cast<void>(push_state(STATE_REQ_SERVICES));
        break;
    case STATE_SERVICES_VLANS_ARRAY:
        static_cast<void>(m_config_storer.init_services_vlan());
        static_cast<void>(push_state(STATE_SERVICES_VLANS));
        break;
    case STATE_SERVICES_EVENT_GROUPS_ARRAY:
        static_cast<void>(m_config_storer.init_services_eventgroup());
        static_cast<void>(push_state(STATE_SERVICES_EVENT_GROUPS));
        break;
    case STATE_SERVICES_EVENTS_ARRAY:
        static_cast<void>(m_config_storer.init_services_event());
        static_cast<void>(push_state(STATE_SERVICES_EVENTS));
        break;
    case STATE_SERVICES_METHODS_ARRAY:
        static_cast<void>(m_config_storer.init_services_method());
        static_cast<void>(push_state(STATE_SERVICES_METHODS));
        break;
    case STATE_SERVICES_STATIC_DEST_ARRAY:
        m_config_storer.init_services_static_sd_dst_list();
        static_cast<void>(push_state(STATE_SERVICES_STATIC_DEST));
        break;
    case STATE_SERVICES_TLS_ARRAY:
        m_config_storer.init_services_tls_props();
        static_cast<void>(push_state(STATE_SERVICES_TLS));
        break;
    case STATE_REQ_SERVICES_VLANS_ARRAY:
        static_cast<void>(m_config_storer.init_services_vlan());
        static_cast<void>(push_state(STATE_REQ_SERVICES_VLANS));
        break;
    case STATE_REQ_SERVICES_EVENT_GROUPS_ARRAY:
        static_cast<void>(m_config_storer.init_services_eventgroup());
        static_cast<void>(push_state(STATE_REQ_SERVICES_EVENT_GROUPS));
        break;
    case STATE_REQ_SERVICES_EVENTS_ARRAY:
        static_cast<void>(m_config_storer.init_services_event());
        static_cast<void>(push_state(STATE_REQ_SERVICES_EVENTS));
        break;
    case STATE_REQ_SERVICES_METHODS_ARRAY:
        static_cast<void>(m_config_storer.init_services_method());
        static_cast<void>(push_state(STATE_REQ_SERVICES_METHODS));
        break;
    case STATE_REQ_SERVICES_TLS_ARRAY:
        m_config_storer.init_services_tls_props();
        static_cast<void>(push_state(STATE_REQ_SERVICES_TLS));
        break;
    case STATE_APPLICATION_CLIENT_DEFS_ARRAY:
        m_config_storer.init_client_defs();
        static_cast<void>(push_state(STATE_APPLICATION_CLIENT_DEFS));
        break;
    case STATE_APPLICATION_CLIENT_SERVER_OPERATION_ARRAY:
        static_cast<void>(push_state(STATE_APPLICATION_CLIENT_SERVER_OPERATION));
        break;
    default:
        LOG_ERROR("JsonStore::CreateAndEnterSubnodeObjectToArray - wrong state detected "
                  << static_cast<int32_t>(m_parser_state))
        return false;
        break;
    }

    return true;
}

bool JsonStore::AddStringToArray(const char* value) noexcept
{
    LOG_TRACE("JsonStore::AddStringToArray - value: " << value << " " << static_cast<int32_t>(m_parser_state) << " "
                                                      << m_skip_states)
    if (m_skip_states > 0U)
    {
        LOG_TRACE("JsonStore::AddStringToArray skiping: ")
        return true;
    }
    switch (m_parser_state)
    {
    case STATE_SERVICES_EVENT_GROUPS_EVENT_ARRAY:
        static_cast<void>(m_config_storer.add_services_eventgroup_event(value));
        break;
    case STATE_REQ_SERVICES_EVENT_GROUPS_EVENT_ARRAY:
        static_cast<void>(m_config_storer.add_services_eventgroup_event(value));
        break;
    default:
        LOG_ERROR("JsonStore::AddStringToArray - wrong state detected " << static_cast<int32_t>(m_parser_state))
        return false;
    }
    return true;
}

bool JsonStore::AddBoolToArray(const bool value) noexcept
{
    LOG_ERROR("JsonStore::AddBoolToArray" << value << "")
    return false;
}

bool JsonStore::AddDoubleToArray(const double value) noexcept
{
    LOG_ERROR("JsonStore::AddDoubleToArray" << value << "")
    return false;
}

bool JsonStore::AddInt32ToArray(const int32_t value) noexcept
{
    LOG_ERROR("JsonStore::AddInt32ToArray" << value << "")
    return false;
}

bool JsonStore::AddNullToArray() noexcept
{
    LOG_ERROR("JsonStore::AddNullToArray")
    return false;
}

bool JsonStore::AddStringToObject(const char* name, const char* value) noexcept
{
    LOG_TRACE("JsonStore::AddStringToObject - name: " << name << ", value: " << value << " "
                                                      << static_cast<int32_t>(m_parser_state) << " " << m_parsed_mask)
    if (m_skip_states > 0U)
    {
        LOG_TRACE("JsonStore::AddStringToObject skiping: ")
        return true;
    }
    switch (m_parser_state)
    {
    case STATE_APPLICATION:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_NAME)
        {
            if (!check_set_before(NAME_IS_SET))
            {
                static_cast<void>(m_config_storer.add_application_value(D2_CONFIG_NAME, value));
                m_parsed_mask |= NAME_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_AA:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_TX_BUFFER_SIZE_SOMEIP_MSG_MAX)
        {
            if (!check_set_before(MAX_TX_BUFFER_SIZE_MSG_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_max_msg_buffer_size_value(D2_CONFIG_TX_BUFFER_SIZE_SOMEIP_MSG_MAX, value));
                m_parsed_mask |= MAX_TX_BUFFER_SIZE_MSG_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_METHOD_RESPONSE_TIMEOUT)
        {
            if (!check_set_before(METHOD_RESPONSE_TIMEOUT_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_method_response_timeout_value(D2_CONFIG_METHOD_RESPONSE_TIMEOUT, value));
                m_parsed_mask |= METHOD_RESPONSE_TIMEOUT_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_MULTICAST_LOOP)
        {
            if (!check_set_before(MULTICAST_LOOP_IS_SET))
            {
                static_cast<void>(m_config_storer.add_multicast_loop_value(D2_CONFIG_MULTICAST_LOOP, value));
                m_parsed_mask |= MULTICAST_LOOP_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_SD:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_SD_COLLECTION_TIMEOUT)
        {
            if (!check_set_before(SD_COLLECTION_TIME_OUT_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_sd_collection_timeout_value(D2_CONFIG_SD_COLLECTION_TIMEOUT, value));
                m_parsed_mask |= SD_COLLECTION_TIME_OUT_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_MULTICAST_LOOP)
        {
            if (!check_set_before(MULTICAST_LOOP_IS_SET))
            {
                static_cast<void>(m_config_storer.add_multicast_loop_value(D2_CONFIG_MULTICAST_LOOP, value));
                m_parsed_mask |= MULTICAST_LOOP_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_MONITOR_LINK_STATE_PERIOD)
        {
            if (!check_set_before(MONITOR_LINK_STATE_PERIOD_IS_SET))
            {
                static_cast<void>(m_config_storer.add_monitor_link_state_period_value(D2_CONFIG_MONITOR_LINK_STATE_PERIOD, value));
                m_parsed_mask |= MONITOR_LINK_STATE_PERIOD_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_SERVICES:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_SERVICE_ID)
        {
            if (!check_set_before(SERVICE_ID_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_value(D2_CONFIG_SERVICE_ID, value));
                m_parsed_mask |= SERVICE_ID_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_INSTANCE_ID)
        {
            if (!check_set_before(INSTANCE_ID_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_value(D2_CONFIG_INSTANCE_ID, value));
                m_parsed_mask |= INSTANCE_ID_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if ((name == D2_CONFIG_SERVICE_INSTANCE_PRIO) && (m_config_type == e_config_app::AA))
        {
            if (!check_set_before(SERVICE_INSTANCE_PRIO_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_vlan_priority(D2_CONFIG_SERVICE_INSTANCE_PRIO, value));
                m_parsed_mask |= SERVICE_INSTANCE_PRIO_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_SERVICES_MAJOR)
        {
            if (!check_set_before(MAJOR_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_value(D2_CONFIG_SERVICES_MAJOR, value));
                m_parsed_mask |= MAJOR_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_SERVICES_MINOR)
        {
            if (!check_set_before(MINOR_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_value(D2_CONFIG_SERVICES_MINOR, value));
                m_parsed_mask |= MINOR_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_CYCLIC_OFFER)
        {
            if (!check_set_before(CYCLIC_OFFER_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_value(D2_CONFIG_CYCLIC_OFFER, value));
                m_parsed_mask |= CYCLIC_OFFER_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_TTL_OFFER)
        {
            if (!check_set_before(OFFER_TTL_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_value(D2_CONFIG_TTL_OFFER, value));
                m_parsed_mask |= OFFER_TTL_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_STATIC_SD_ENABLE)
        {
            if (!check_set_before(STATIC_SD_ENABLE_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_value(D2_CONFIG_STATIC_SD_ENABLE, value));
                m_parsed_mask |= STATIC_SD_ENABLE_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_REQ_SERVICES:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_SERVICE_ID)
        {
            if (!check_set_before(SERVICE_ID_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_value(D2_CONFIG_SERVICE_ID, value));
                m_parsed_mask |= SERVICE_ID_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_INSTANCE_ID)
        {
            if (!check_set_before(INSTANCE_ID_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_value(D2_CONFIG_INSTANCE_ID, value));
                m_parsed_mask |= INSTANCE_ID_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_SERVICES_MAJOR)
        {
            if (!check_set_before(MAJOR_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_value(D2_CONFIG_SERVICES_MAJOR, value));
                m_parsed_mask |= MAJOR_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_SERVICES_MINOR)
        {
            if (!check_set_before(MINOR_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_value(D2_CONFIG_SERVICES_MINOR, value));
                m_parsed_mask |= MINOR_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_TTL_FIND)
        {
            if (!check_set_before(CYCLIC_OFFER_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_value(D2_CONFIG_TTL_FIND, value));
                m_parsed_mask |= CYCLIC_OFFER_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_STATIC_SD_ENABLE)
        {
            if (!check_set_before(STATIC_SD_ENABLE_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_value(D2_CONFIG_STATIC_SD_ENABLE, value));
                m_parsed_mask |= STATIC_SD_ENABLE_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_SOCKET_POLLING:
    {
        ara::core::StringView socket_polling_timeout{D_CONFIG_SOCKET_POLLING_TIMEOUT};
        ara::core::StringView socket_polling_period{D_CONFIG_SOCKET_POLLING_PERIOD};
        if (name == socket_polling_timeout)
        {
            if (!check_set_before(SOCKET_POLLING_TIMEOUT_IS_SET))
            {
                static_cast<void>(m_config_storer.add_socket_polling_timeout_value(socket_polling_timeout, value));
                m_parsed_mask |= SOCKET_POLLING_TIMEOUT_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else if (name == socket_polling_period)
        {
            if (!check_set_before(SOCKET_POLLING_PERIOD_IS_SET))
            {
                static_cast<void>(m_config_storer.add_socket_polling_timeout_value(socket_polling_period, value));
                m_parsed_mask |= SOCKET_POLLING_PERIOD_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
    }
    break;
    case STATE_THREAD_CONFIG:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_MAX_THREADS)
        {
            if (!check_set_before(MAX_THREADS_IS_SET))
            {
                static_cast<void>(m_config_storer.add_thread_config_value(D2_CONFIG_MAX_THREADS, value));
                m_parsed_mask |= MAX_THREADS_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_MAX_TIMERS)
        {
            if (!check_set_before(MAX_TIMERS_IS_SET))
            {
                static_cast<void>(m_config_storer.add_thread_config_value(D2_CONFIG_MAX_TIMERS, value));
                m_parsed_mask |= MAX_TIMERS_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if ((name == D2_CONFIG_MAX_DISPATCHERS) && (m_config_type == e_config_app::AA))
        {
            if (!check_set_before(MAX_DISPATCHERS_IS_SET))
            {
                static_cast<void>(m_config_storer.add_thread_config_value(D2_CONFIG_MAX_DISPATCHERS, value));
                m_parsed_mask |= MAX_DISPATCHERS_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if ((name == D2_CONFIG_DISPATCH_QUEUE_LIMIT) && (m_config_type == e_config_app::AA))
        {
            if (!check_set_before(DISPATCH_QUEUE_LIMIT_IS_SET))
            {
                static_cast<void>(m_config_storer.add_thread_config_value(D2_CONFIG_DISPATCH_QUEUE_LIMIT, value));
                m_parsed_mask |= DISPATCH_QUEUE_LIMIT_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_SERVICES_INITIAL_OFFER:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_DELAY_MIN)
        {
            if (!check_set_before(MIN_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_initial_offer_find_value(D2_CONFIG_DELAY_MIN, value));
                m_parsed_mask |= MIN_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_DELAY_MAX)
        {
            if (!check_set_before(MAX_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_initial_offer_find_value(D2_CONFIG_DELAY_MAX, value));
                m_parsed_mask |= MAX_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_REPETITION_BASE)
        {
            if (!check_set_before(REP_BASE_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_initial_offer_find_value(D2_CONFIG_REPETITION_BASE, value));
                m_parsed_mask |= REP_BASE_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_REPETITION_MAX)
        {
            if (!check_set_before(REP_MAX_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_initial_offer_find_value(D2_CONFIG_REPETITION_MAX, value));
                m_parsed_mask |= REP_MAX_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_REQ_SERVICES_INITIAL_FIND:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_DELAY_MIN)
        {
            if (!check_set_before(MIN_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_initial_offer_find_value(D2_CONFIG_DELAY_MIN, value));
                m_parsed_mask |= MIN_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_DELAY_MAX)
        {
            if (!check_set_before(MAX_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_initial_offer_find_value(D2_CONFIG_DELAY_MAX, value));
                m_parsed_mask |= MAX_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_REPETITION_BASE)
        {
            if (!check_set_before(REP_BASE_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_initial_offer_find_value(D2_CONFIG_REPETITION_BASE, value));
                m_parsed_mask |= REP_BASE_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_REPETITION_MAX)
        {
            if (!check_set_before(REP_MAX_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_initial_offer_find_value(D2_CONFIG_REPETITION_MAX, value));
                m_parsed_mask |= REP_MAX_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_SERVICES_REQUEST_RESPONSE:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_REQUEST_RESPONSE_MIN)
        {
            if (!check_set_before(MIN_SD_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_request_response_value(D2_CONFIG_REQUEST_RESPONSE_MIN, value));
                m_parsed_mask |= MIN_SD_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_REQUEST_RESPONSE_MAX)
        {
            if (!check_set_before(MAX_SD_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_request_response_value(D2_CONFIG_REQUEST_RESPONSE_MAX, value));
                m_parsed_mask |= MAX_SD_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_SERVICES_VLANS:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_SRC_IPV4_ADDRESS)
        {
            if (!check_set_before(SRC_IPV4_ADDRESS_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_src_address(value));
                if (m_config_type == e_config_app::SD)
                {
                    static_cast<void>(m_config_storer.add_services_sd_value(D2_CONFIG_SD_SRC_IPV4_ADDRESS, value));
                }
                m_parsed_mask |= SRC_IPV4_ADDRESS_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if ((name == D2_CONFIG_SRC_IPV4_ADDRESS_PRIO) && (m_config_type == e_config_app::AA))
        {
            if (!check_set_before(SRC_IPV4_ADDRESS_PRIO_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_vlan_priority(D2_CONFIG_SRC_IPV4_ADDRESS_PRIO, value));
                m_parsed_mask |= SRC_IPV4_ADDRESS_PRIO_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_IPV4_TTL)
        {
            if (!check_set_before(IPV4_TTL_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_ipv4_ttl_value(D2_CONFIG_IPV4_TTL, value));
                m_parsed_mask |= IPV4_TTL_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if ((name == D2_CONFIG_UDP_BUFFER_SIZE_TRESH) && (m_config_type == e_config_app::AA))
        {
            if (!check_set_before(UDP_COL_BUFF_SIZE_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_vlan_value(D2_CONFIG_UDP_BUFFER_SIZE_TRESH, value));
                m_parsed_mask |= UDP_COL_BUFF_SIZE_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_REQ_SERVICES_VLANS:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_SRC_IPV4_ADDRESS)
        {
            if (!check_set_before(SRC_IPV4_ADDRESS_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_src_address(value));
                if (m_config_type == e_config_app::SD)
                {
                    static_cast<void>(m_config_storer.add_services_sd_value(D2_CONFIG_SD_SRC_IPV4_ADDRESS, value));
                }
                m_parsed_mask |= SRC_IPV4_ADDRESS_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if ((name == D2_CONFIG_SRC_IPV4_ADDRESS_PRIO) && (m_config_type == e_config_app::AA))
        {
            if (!check_set_before(SRC_IPV4_ADDRESS_PRIO_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_vlan_priority(D2_CONFIG_SRC_IPV4_ADDRESS_PRIO, value));
                m_parsed_mask |= SRC_IPV4_ADDRESS_PRIO_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_IPV4_TTL)
        {
            if (!check_set_before(IPV4_TTL_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_ipv4_ttl_value(D2_CONFIG_IPV4_TTL, value));
                m_parsed_mask |= IPV4_TTL_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if ((name == D2_CONFIG_UDP_BUFFER_SIZE_TRESH) && (m_config_type == e_config_app::AA))
        {
            if (!check_set_before(UDP_COL_BUFF_SIZE_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_vlan_value(D2_CONFIG_UDP_BUFFER_SIZE_TRESH, value));
                m_parsed_mask |= UDP_COL_BUFF_SIZE_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_SERVICES_STATIC_SD_CONFIG:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_STATIC_SRC_IPV4_ADDRESS)
        {
            if (!check_set_before(IPV4_ADR_SD_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_static_sd_value(D2_CONFIG_STATIC_SRC_IPV4_ADDRESS, value));
                m_parsed_mask |= IPV4_ADR_SD_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_STATIC_SRC_IPV4_ADDRESS_PRIO)
        {
            if (!check_set_before(IPV4_ADR_SD_PRIO_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_vlan_priority(D2_CONFIG_STATIC_SRC_IPV4_ADDRESS_PRIO, value));
                m_parsed_mask |= IPV4_ADR_SD_PRIO_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_SERVICES_SO_RCV_BUF:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_SO_RCVBUF_UDP)
        {
            if (!check_set_before(SO_RECV_BUF_UDP_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_so_rcv_value(D2_CONFIG_SO_RCVBUF_UDP, value));
                m_parsed_mask |= SO_RECV_BUF_UDP_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_SO_RCVBUF_TCP)
        {
            if (!check_set_before(SO_RECV_BUF_TCP_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_so_rcv_value(D2_CONFIG_SO_RCVBUF_TCP, value));
                m_parsed_mask |= SO_RECV_BUF_TCP_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_REQ_SERVICES_SO_RCV_BUF:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_SO_RCVBUF_UDP)
        {
            if (!check_set_before(SO_RECV_BUF_UDP_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_so_rcv_value(D2_CONFIG_SO_RCVBUF_UDP, value));
                m_parsed_mask |= SO_RECV_BUF_UDP_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_SO_RCVBUF_TCP)
        {
            if (!check_set_before(SO_RECV_BUF_TCP_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_so_rcv_value(D2_CONFIG_SO_RCVBUF_TCP, value));
                m_parsed_mask |= SO_RECV_BUF_TCP_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_REQ_SERVICES_STATIC_SD_CONFIG:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_STATIC_SRC_IPV4_ADDRESS)
        {
            if (!check_set_before(IPV4_ADR_SD_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_static_sd_value(D2_CONFIG_STATIC_SRC_IPV4_ADDRESS, value));
                m_parsed_mask |= IPV4_ADR_SD_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_STATIC_SRC_IPV4_ADDRESS_PRIO)
        {
            if (!check_set_before(IPV4_ADR_SD_PRIO_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_vlan_priority(D2_CONFIG_STATIC_SRC_IPV4_ADDRESS_PRIO, value));
                m_parsed_mask |= IPV4_ADR_SD_PRIO_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_STATIC_SRC_MULTICAST_IPV4_ADDRESS)
        {
            if (!check_set_before(IPV4_MULTI_ADR_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_static_sd_value(D2_CONFIG_STATIC_SRC_MULTICAST_IPV4_ADDRESS, value));
                m_parsed_mask |= IPV4_MULTI_ADR_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_STATIC_SRC_MULTICAST_PORT)
        {
            if (!check_set_before(IPV4_MULTI_PORT_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_static_sd_value(D2_CONFIG_STATIC_SRC_MULTICAST_PORT, value));
                m_parsed_mask |= IPV4_MULTI_PORT_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_STATIC_DST_IPV4_ADDRESS)
        {
            if (!check_set_before(IPV4_DST_ADR_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_static_sd_value(D2_CONFIG_STATIC_DST_IPV4_ADDRESS, value));
                m_parsed_mask |= IPV4_DST_ADR_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_SERVICES_SRC_PORT:
    case STATE_REQ_SERVICES_SRC_PORT:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_SRC_UNRELIABLE_PORT)
        {
            if (!check_set_before(SRC_UDP_PORT_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_src_port_value(D2_CONFIG_SRC_UNRELIABLE_PORT, value));
                m_parsed_mask |= SRC_UDP_PORT_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if ((name == D2_CONFIG_SRC_UNRELIABLE_PORT_PRIO) && (m_config_type == e_config_app::AA))
        {
            if (!check_set_before(SRC_UDP_PORT_PRIO_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_vlan_priority(D2_CONFIG_SRC_UNRELIABLE_PORT_PRIO, value));
                m_parsed_mask |= SRC_UDP_PORT_PRIO_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_SRC_RELIABLE_PORT)
        {
            if (!check_set_before(SRC_TCP_PORT_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_src_port_value(D2_CONFIG_SRC_RELIABLE_PORT, value));
                m_parsed_mask |= SRC_TCP_PORT_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if ((name == D2_CONFIG_SRC_RELIABLE_PORT_PRIO) && (m_config_type == e_config_app::AA))
        {
            if (!check_set_before(SRC_TCP_PORT_PRIO_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_vlan_priority(D2_CONFIG_SRC_RELIABLE_PORT_PRIO, value));
                m_parsed_mask |= SRC_TCP_PORT_PRIO_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_SERVICES_KEEP_ALIVE:
    case STATE_REQ_SERVICES_KEEP_ALIVE:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_KEEP_ALIVE_INTERVAL)
        {
            if (!check_set_before(KEEP_ALIVE_INTERVAL_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_keep_alive_value(D2_CONFIG_KEEP_ALIVE_INTERVAL, value));
                m_parsed_mask |= KEEP_ALIVE_INTERVAL_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_KEEP_ALIVE_PROBES_MAX)
        {
            if (!check_set_before(KEEP_ALIVE_PROBES_MAX_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_keep_alive_value(D2_CONFIG_KEEP_ALIVE_PROBES_MAX, value));
                m_parsed_mask |= KEEP_ALIVE_PROBES_MAX_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_KEEP_ALIVE_ENABLE)
        {
            if (!check_set_before(KEEP_ALIVE_ENABLE_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_keep_alive_value(D2_CONFIG_KEEP_ALIVE_ENABLE, value));
                m_parsed_mask |= KEEP_ALIVE_ENABLE_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_KEEP_ALIVE_TIME)
        {
            if (!check_set_before(KEEP_ALIVE_TIME_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_keep_alive_value(D2_CONFIG_KEEP_ALIVE_TIME, value));
                m_parsed_mask |= KEEP_ALIVE_TIME_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_SERVICES_EVENT_GROUPS_MULTICAST:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_MULTICAST_DST_IPV4_ADDR)
        {
            if (!check_set_before(IPV4_ADR_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_eventgroup_value(D2_CONFIG_MULTICAST_DST_IPV4_ADDR, value));
                m_parsed_mask |= IPV4_ADR_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_MULTICAST_DST_PORT)
        {
            if (!check_set_before(PORT_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_eventgroup_value(D2_CONFIG_MULTICAST_DST_PORT, value));
                m_parsed_mask |= PORT_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_REQ_SERVICES_EVENT_GROUPS_REQUEST_RESPONSE:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if ((name == D2_CONFIG_REQUEST_RESPONSE_MIN) && (m_config_type == e_config_app::SD))
        {
            if (!check_set_before(MIN_SD_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_eventgroup_value(D2_CONFIG_REQUEST_RESPONSE_MIN, value));
                m_parsed_mask |= MIN_SD_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if ((name == D2_CONFIG_REQUEST_RESPONSE_MAX) && (m_config_type == e_config_app::SD))
        {
            if (!check_set_before(MAX_SD_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_eventgroup_value(D2_CONFIG_REQUEST_RESPONSE_MAX, value));
                m_parsed_mask |= MAX_SD_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_SERVICES_SERVICE_DISCOVERY:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_SD_DST_IPV4_MULTICAST_ADDRESS)
        {
            if (!check_set_before(IPV4_SD_MULTI_ADR_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_sd_value(D2_CONFIG_SD_DST_IPV4_MULTICAST_ADDRESS, value));
                m_parsed_mask |= IPV4_SD_MULTI_ADR_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_SD_PORT)
        {
            if (!check_set_before(SD_PORT_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_sd_value(D2_CONFIG_SD_PORT, value));
                m_parsed_mask |= SD_PORT_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_SD_PRIO)
        {
            if (!check_set_before(SD_PRIO_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_vlan_priority(D2_CONFIG_SD_PRIO, value));
                m_parsed_mask |= SD_PRIO_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_SD_NETWORK_MASK)
        {
            if (!check_set_before(N_MASK_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_sd_value(D2_CONFIG_SD_NETWORK_MASK, value));
                m_parsed_mask |= N_MASK_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_REQ_SERVICES_SERVICE_DISCOVERY:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_SD_DST_IPV4_MULTICAST_ADDRESS)
        {
            if (!check_set_before(IPV4_SD_MULTI_ADR_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_sd_value(D2_CONFIG_SD_DST_IPV4_MULTICAST_ADDRESS, value));
                m_parsed_mask |= IPV4_SD_MULTI_ADR_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_SD_PORT)
        {
            if (!check_set_before(SD_PORT_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_sd_value(D2_CONFIG_SD_PORT, value));
                m_parsed_mask |= SD_PORT_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_SD_PRIO)
        {
            if (!check_set_before(SD_PRIO_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_vlan_priority(D2_CONFIG_SD_PRIO, value));
                m_parsed_mask |= SD_PRIO_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_SD_NETWORK_MASK)
        {
            if (!check_set_before(N_MASK_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_sd_value(D2_CONFIG_SD_NETWORK_MASK, value));
                m_parsed_mask |= N_MASK_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_SERVICES_EVENT_GROUPS:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_EVENTGROUP_ID)
        {
            if (!check_set_before(EVT_GRP_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_eventgroup_value(D2_CONFIG_EVENTGROUP_ID, value));
                m_parsed_mask |= EVT_GRP_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_MULTICAST_THRESHOLD)
        {
            if (!check_set_before(EVT_GRP_MULTI_THR_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_eventgroup_value(D2_CONFIG_MULTICAST_THRESHOLD, value));
                m_parsed_mask |= EVT_GRP_MULTI_THR_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_REQ_SERVICES_EVENT_GROUPS:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_EVENTGROUP_ID)
        {
            if (!check_set_before(EVT_GRP_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_eventgroup_value(D2_CONFIG_EVENTGROUP_ID, value));
                m_parsed_mask |= EVT_GRP_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_SUBSCRIBE_RETRY_DELAY)
        {
            if (!check_set_before(EVT_GRP_SUBS_RETRY_DELAY_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_eventgroup_value(D2_CONFIG_SUBSCRIBE_RETRY_DELAY, value));
                m_parsed_mask |= EVT_GRP_SUBS_RETRY_DELAY_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_SUBSCRIBE_RETRY_MAX)
        {
            if (!check_set_before(EVT_GRP_SUBS_RETRY_MAX_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_eventgroup_value(D2_CONFIG_SUBSCRIBE_RETRY_MAX, value));
                m_parsed_mask |= EVT_GRP_SUBS_RETRY_MAX_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_TTL)
        {
            if (!check_set_before(EVT_GRP_TTL_IS_SET))
            { // TODO change name bit
                static_cast<void>(m_config_storer.add_services_eventgroup_value(D2_CONFIG_TTL, value));
                m_parsed_mask |= EVT_GRP_TTL_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_SERVICES_EVENTS:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_EVENT_ID)
        {
            if (!check_set_before(MTD_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_event_value(D2_CONFIG_EVENT_ID, value));
                m_parsed_mask |= MTD_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_IS_FIELD)
        {
            if (!check_set_before(IS_FIELD_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_event_value(D2_CONFIG_IS_FIELD, value));
                m_parsed_mask |= IS_FIELD_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_IS_RELIABLE)
        {
            if (!check_set_before(IS_RELIABLE_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_event_value(D2_CONFIG_IS_RELIABLE, value));
                m_parsed_mask |= IS_RELIABLE_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_EVENT_BURST_SIZE)
        {
            if (!check_set_before(MTD_BURST_SIZE_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_event_value(D2_CONFIG_EVENT_BURST_SIZE, value));
                m_parsed_mask |= MTD_BURST_SIZE_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_EVENT_MAX_SEG_LEN)
        {
            if (!check_set_before(MTD_MAX_SEG_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_event_value(D2_CONFIG_EVENT_MAX_SEG_LEN, value));
                m_parsed_mask |= MTD_MAX_SEG_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_EVENT_SEPARATION_TIME)
        {
            if (!check_set_before(MTD_SEP_TIME_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_event_value(D2_CONFIG_EVENT_SEPARATION_TIME, value));
                m_parsed_mask |= MTD_SEP_TIME_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_EVENT_SESSION_HANDLING)
        {
            if (!check_set_before(SESSION_HAND_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_event_value(D2_CONFIG_EVENT_SESSION_HANDLING, value));
                m_parsed_mask |= SESSION_HAND_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_UDP_COLLECTION_TRIGGER)
        {
            if (!check_set_before(UDP_COL_TRIG_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_event_value(D2_CONFIG_UDP_COLLECTION_TRIGGER, value));
                m_parsed_mask |= UDP_COL_TRIG_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_UDP_COLLECTION_BUFFER_TIMEOUT)
        {
            if (!check_set_before(UDP_COL_TO_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_event_value(D2_CONFIG_UDP_COLLECTION_BUFFER_TIMEOUT, value));
                m_parsed_mask |= UDP_COL_TO_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_SERIALIZER)
        {
            if (!check_set_before(SERIALIZER_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_event_value(D2_CONFIG_SERIALIZER, value));
                m_parsed_mask |= SERIALIZER_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_REQ_SERVICES_EVENTS:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_EVENT_ID)
        {
            if (!check_set_before(MTD_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_event_value(D2_CONFIG_EVENT_ID, value));
                m_parsed_mask |= MTD_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_IS_FIELD)
        {
            if (!check_set_before(IS_FIELD_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_event_value(D2_CONFIG_IS_FIELD, value));
                m_parsed_mask |= IS_FIELD_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_IS_RELIABLE)
        {
            if (!check_set_before(IS_RELIABLE_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_event_value(D2_CONFIG_IS_RELIABLE, value));
                m_parsed_mask |= IS_RELIABLE_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_EVENT_MAX_SEG_LEN)
        {
            if (!check_set_before(MTD_MAX_SEG_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_event_value(D2_CONFIG_EVENT_MAX_SEG_LEN, value));
                m_parsed_mask |= MTD_MAX_SEG_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_EVENT_SEPARATION_TIME)
        {
            if (!check_set_before(MTD_SEP_TIME_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_event_value(D2_CONFIG_EVENT_SEPARATION_TIME, value));
                m_parsed_mask |= MTD_SEP_TIME_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_EVENT_SESSION_HANDLING)
        {
            if (!check_set_before(SESSION_HAND_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_event_value(D2_CONFIG_EVENT_SESSION_HANDLING, value));
                m_parsed_mask |= SESSION_HAND_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_UDP_COLLECTION_TRIGGER)
        {
            if (!check_set_before(UDP_COL_TRIG_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_event_value(D2_CONFIG_UDP_COLLECTION_TRIGGER, value));
                m_parsed_mask |= UDP_COL_TRIG_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_UDP_COLLECTION_BUFFER_TIMEOUT)
        {
            if (!check_set_before(UDP_COL_TO_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_event_value(D2_CONFIG_UDP_COLLECTION_BUFFER_TIMEOUT, value));
                m_parsed_mask |= UDP_COL_TO_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_SERIALIZER)
        {
            if (!check_set_before(SERIALIZER_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_event_value(D2_CONFIG_SERIALIZER, value));
                m_parsed_mask |= SERIALIZER_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_SERVICES_METHODS:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_METHOD_ID)
        {
            if (!check_set_before(MTD_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_method_value(D2_CONFIG_METHOD_ID, value));
                m_parsed_mask |= MTD_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_IS_FIELD)
        {
            if (!check_set_before(IS_FIELD_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_method_value(D2_CONFIG_IS_FIELD, value));
                m_parsed_mask |= IS_FIELD_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_IS_RELIABLE)
        {
            if (!check_set_before(IS_RELIABLE_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_method_value(D2_CONFIG_IS_RELIABLE, value));
                m_parsed_mask |= IS_RELIABLE_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_METHOD_BURST_SIZE_RESPONSE)
        {
            if (!check_set_before(MTD_BURST_SIZE_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_method_value(D2_CONFIG_METHOD_BURST_SIZE_RESPONSE, value));
                m_parsed_mask |= MTD_BURST_SIZE_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_METHOD_MAX_SEG_LEN_RESPONSE)
        {
            if (!check_set_before(MTD_MAX_SEG_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_method_value(D2_CONFIG_METHOD_MAX_SEG_LEN_RESPONSE, value));
                m_parsed_mask |= MTD_MAX_SEG_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_METHOD_SEPARATION_TIME_RESPONSE)
        {
            if (!check_set_before(MTD_SEP_TIME_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_method_value(D2_CONFIG_METHOD_SEPARATION_TIME_RESPONSE, value));
                m_parsed_mask |= MTD_SEP_TIME_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_UDP_COLLECTION_TRIGGER)
        {
            if (!check_set_before(UDP_COL_TRIG_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_method_value(D2_CONFIG_UDP_COLLECTION_TRIGGER, value));
                m_parsed_mask |= UDP_COL_TRIG_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_UDP_COLLECTION_BUFFER_TIMEOUT)
        {
            if (!check_set_before(UDP_COL_TO_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_method_value(D2_CONFIG_UDP_COLLECTION_BUFFER_TIMEOUT, value));
                m_parsed_mask |= UDP_COL_TO_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_REQ_SERVICES_METHODS:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_METHOD_ID)
        {
            if (!check_set_before(MTD_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_method_value(D2_CONFIG_METHOD_ID, value));
                m_parsed_mask |= MTD_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_IS_FIELD)
        {
            if (!check_set_before(IS_FIELD_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_method_value(D2_CONFIG_IS_FIELD, value));
                m_parsed_mask |= IS_FIELD_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_IS_RELIABLE)
        {
            if (!check_set_before(IS_RELIABLE_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_method_value(D2_CONFIG_IS_RELIABLE, value));
                m_parsed_mask |= IS_RELIABLE_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_METHOD_BURST_SIZE_REQUEST)
        {
            if (!check_set_before(MTD_BURST_SIZE_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_method_value(D2_CONFIG_METHOD_BURST_SIZE_REQUEST, value));
                m_parsed_mask |= MTD_BURST_SIZE_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_METHOD_MAX_SEG_LEN_REQUEST)
        {
            if (!check_set_before(MTD_MAX_SEG_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_method_value(D2_CONFIG_METHOD_MAX_SEG_LEN_REQUEST, value));
                m_parsed_mask |= MTD_MAX_SEG_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_METHOD_SEPARATION_TIME_REQUEST)
        {
            if (!check_set_before(MTD_SEP_TIME_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_method_value(D2_CONFIG_METHOD_SEPARATION_TIME_REQUEST, value));
                m_parsed_mask |= MTD_SEP_TIME_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_UDP_COLLECTION_TRIGGER)
        {
            if (!check_set_before(UDP_COL_TRIG_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_method_value(D2_CONFIG_UDP_COLLECTION_TRIGGER, value));
                m_parsed_mask |= UDP_COL_TRIG_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_UDP_COLLECTION_BUFFER_TIMEOUT)
        {
            if (!check_set_before(UDP_COL_TO_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_method_value(D2_CONFIG_UDP_COLLECTION_BUFFER_TIMEOUT, value));
                m_parsed_mask |= UDP_COL_TO_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_SERVICES_STATIC_DEST:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_STATIC_DST_IPV4_ADDRESS)
        {
            if (!check_set_before(IPV4_ADR_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_static_sd_dst_list_value(D2_CONFIG_STATIC_DST_IPV4_ADDRESS, value));
                m_parsed_mask |= IPV4_ADR_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_SERVICES_STATIC_SRC_PORT:
    case STATE_REQ_SERVICES_STATIC_SRC_PORT:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_STATIC_SRC_UNRELIABLE_PORT)
        {
            if (!check_set_before(SRC_UDP_PORT_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_static_sd_value(D2_CONFIG_STATIC_SRC_UNRELIABLE_PORT, value));
                m_parsed_mask |= SRC_UDP_PORT_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_STATIC_SRC_UNRELIABLE_PORT_PRIO)
        {
            if (!check_set_before(SRC_UDP_PORT_PRIO_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_vlan_priority(D2_CONFIG_STATIC_SRC_UNRELIABLE_PORT_PRIO, value));
                m_parsed_mask |= SRC_UDP_PORT_PRIO_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_STATIC_SRC_RELIABLE_PORT)
        {
            if (!check_set_before(SRC_TCP_PORT_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_static_sd_value(D2_CONFIG_STATIC_SRC_RELIABLE_PORT, value));
                m_parsed_mask |= SRC_TCP_PORT_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_STATIC_SRC_RELIABLE_PORT_PRIO)
        {
            if (!check_set_before(SRC_TCP_PORT_PRIO_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_vlan_priority(D2_CONFIG_STATIC_SRC_RELIABLE_PORT_PRIO, value));
                m_parsed_mask |= SRC_TCP_PORT_PRIO_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_REQ_SERVICES_STATIC_DST_PORT:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_STATIC_DST_UNRELIABLE_PORT)
        {
            if (!check_set_before(DST_UDP_PORT_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_static_sd_value(D2_CONFIG_STATIC_DST_UNRELIABLE_PORT, value));
                m_parsed_mask |= DST_UDP_PORT_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_STATIC_DST_RELIABLE_PORT)
        {
            if (!check_set_before(DST_TCP_PORT_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_static_sd_value(D2_CONFIG_STATIC_DST_RELIABLE_PORT, value));
                m_parsed_mask |= DST_TCP_PORT_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_SERVICES_STATIC_DEST_PORT:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_STATIC_DST_UNRELIABLE_PORT)
        {
            if (!check_set_before(DST_UDP_PORT_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_static_sd_dst_list_value(D2_CONFIG_STATIC_DST_UNRELIABLE_PORT, value));
                m_parsed_mask |= DST_UDP_PORT_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_STATIC_DST_RELIABLE_PORT)
        {
            if (!check_set_before(DST_TCP_PORT_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_static_sd_dst_list_value(D2_CONFIG_STATIC_DST_RELIABLE_PORT, value));
                m_parsed_mask |= DST_TCP_PORT_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_SERVICES_TLS:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_PROTOCOL)
        {
            if (!check_set_before(PROTOCOL_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_static_tls_props_value(D2_CONFIG_PROTOCOL, value));
                m_parsed_mask |= PROTOCOL_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_TLS_VERSION)
        {
            if (!check_set_before(TLS_VER_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_static_tls_props_value(D2_CONFIG_TLS_VERSION, value));
                m_parsed_mask |= TLS_VER_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_CIPHER_SUITE_NAME)
        {
            if (!check_set_before(CIPHER_SUITE_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_static_tls_props_value(D2_CONFIG_CIPHER_SUITE_NAME, value));
                m_parsed_mask |= CIPHER_SUITE_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_KEY_EXCHANGE)
        {
            if (!check_set_before(KEY_EXCHANGE_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_static_tls_props_value(D2_CONFIG_KEY_EXCHANGE, value));
                m_parsed_mask |= KEY_EXCHANGE_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_REQ_SERVICES_TLS:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_PROTOCOL)
        {
            if (!check_set_before(PROTOCOL_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_static_tls_props_value(D2_CONFIG_PROTOCOL, value));
                m_parsed_mask |= PROTOCOL_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_TLS_VERSION)
        {
            if (!check_set_before(TLS_VER_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_static_tls_props_value(D2_CONFIG_TLS_VERSION, value));
                m_parsed_mask |= TLS_VER_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_CIPHER_SUITE_NAME)
        {
            if (!check_set_before(CIPHER_SUITE_IS_SET))
            {
                static_cast<void>(
                    m_config_storer.add_services_static_tls_props_value(D2_CONFIG_CIPHER_SUITE_NAME, value));
                m_parsed_mask |= CIPHER_SUITE_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_KEY_EXCHANGE)
        {
            if (!check_set_before(KEY_EXCHANGE_IS_SET))
            {
                static_cast<void>(m_config_storer.add_services_static_tls_props_value(D2_CONFIG_KEY_EXCHANGE, value));
                m_parsed_mask |= KEY_EXCHANGE_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_APPLICATION_CLIENT_DEFS:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_CLIENT_ID)
        {
            if (!check_set_before(CLIENT_ID_IS_SET))
            {
                static_cast<void>(m_config_storer.add_application_value(D2_CONFIG_CLIENT_ID, value));
                m_parsed_mask |= CLIENT_ID_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_SERVICE_ID)
        {
            if (!check_set_before(APP_SERVICE_ID_IS_SET))
            {
                static_cast<void>(m_config_storer.add_application_value(D2_CONFIG_SERVICE_ID, value));
                m_parsed_mask |= APP_SERVICE_ID_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_INSTANCE_ID)
        {
            if (!check_set_before(APP_INSTANCE_ID_IS_SET))
            {
                static_cast<void>(m_config_storer.add_application_value(D2_CONFIG_INSTANCE_ID, value));
                m_parsed_mask |= APP_INSTANCE_ID_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_SERVICES_MAJOR)
        {
            if (!check_set_before(APP_MAJOR_IS_SET))
            {
                static_cast<void>(m_config_storer.add_application_value(D2_CONFIG_SERVICES_MAJOR, value));
                m_parsed_mask |= APP_MAJOR_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_SERVICES_MINOR)
        {
            if (!check_set_before(APP_MINOR_IS_SET))
            {
                static_cast<void>(m_config_storer.add_application_value(D2_CONFIG_SERVICES_MINOR, value));
                m_parsed_mask |= APP_MINOR_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_APPLICATION_CLIENT_SERVER_OPERATION:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_METHOD_ID)
        {
            if (!check_set_before(METHOD_ID_IS_SET))
            {
                static_cast<void>(m_config_storer.add_application_value(D2_CONFIG_METHOD_ID, value));
                m_parsed_mask |= METHOD_ID_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " is not valid here!")
            return false;
        }
        break;
    case STATE_RECEIVED_TP:
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        if (name == D2_CONFIG_MAX_UDP_RX_BUF_SIZE)
        {
            if (!check_set_before(UDP_MAX_UDP_RX_BUF_SIZE_IS_SET))
            {
                static_cast<void>(m_config_storer.add_received_tp_value(D2_CONFIG_MAX_UDP_RX_BUF_SIZE, value));
                m_parsed_mask |= UDP_MAX_UDP_RX_BUF_SIZE_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_UDP_CANCEL_OVERLAP_DATA)
        {
            if (!check_set_before(UDP_CANCEL_OVERLAP_DATA_IS_SET))
            {
                static_cast<void>(m_config_storer.add_received_tp_value(D2_CONFIG_UDP_CANCEL_OVERLAP_DATA, value));
                m_parsed_mask |= UDP_CANCEL_OVERLAP_DATA_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "Since it is not a cvalue expression.", false) */
        else if (name == D2_CONFIG_UDP_SEGMENT_WAIT_TIME)
        {
            if (!check_set_before(UDP_SEGMENT_WAIT_TIME_IS_SET))
            {
                static_cast<void>(m_config_storer.add_received_tp_value(D2_CONFIG_UDP_SEGMENT_WAIT_TIME, value));
                m_parsed_mask |= UDP_SEGMENT_WAIT_TIME_IS_SET;
            }
            else
            {
                LOG_ERROR("JsonStore::AddStringToObject - name: " << name << " was already set!")
                return false;
            }
        }
        else
        {
            return false;
        }
        break;
    default:
        LOG_ERROR("JsonStore::AddStringToObject - wrong state detected " << static_cast<int32_t>(m_parser_state))
        return false;
    }

    return true;
}

bool JsonStore::AddBoolToObject(const char* name, const bool value) noexcept
{
    LOG_ERROR("JsonStore::AddBoolToObject - name: " << name << ", value: " << value << "")
    return false;
}

bool JsonStore::AddDoubleToObject(const char* name, const double value) noexcept
{
    LOG_ERROR("JsonStore::AddDoubleToObject - name: " << name << ", value: " << value << "")
    return false;
}

bool JsonStore::AddInt32ToObject(const char* name, const int32_t value) noexcept
{
    LOG_ERROR("JsonStore::AddInt32ToObject - name: " << name << ", value: " << value << "")
    return false;
}

bool JsonStore::AddNullToObject(const char* name) noexcept
{
    LOG_ERROR("JsonStore::AddNullToObject - name: " << name << "")
    return false;
}

bool JsonStore::CloseArrayAndLeaveSubnode() noexcept
{
    LOG_TRACE("JsonStore::CloseArrayAndLeaveSubnode " << static_cast<int32_t>(m_parser_state) << " " << m_skip_states)
    if (m_skip_states > 0U)
    {
        LOG_TRACE("JsonStore::CloseArrayAndLeaveSubnode skiping back: ")
        m_skip_states--;
        return true;
    }
    switch (m_parser_state)
    {
    case STATE_APPLICATION_ARRAY:
        static_cast<void>(pop_state());
        break;
    case STATE_SERVICES_ARRAY:
        static_cast<void>(pop_state());
        break;
    case STATE_REQ_SERVICES_ARRAY:
        static_cast<void>(pop_state());
        break;
    case STATE_APPLICATION_CLIENT_DEFS_ARRAY:
        static_cast<void>(pop_state());
        break;
    case STATE_APPLICATION_CLIENT_SERVER_OPERATION_ARRAY:
        static_cast<void>(pop_state());
        break;
    case STATE_SERVICES_VLANS_ARRAY:
        static_cast<void>(pop_state());
        break;
    case STATE_SERVICES_EVENT_GROUPS_ARRAY:
        static_cast<void>(pop_state());
        break;
    case STATE_SERVICES_EVENTS_ARRAY:
        static_cast<void>(pop_state());
        break;
    case STATE_SERVICES_METHODS_ARRAY:
        static_cast<void>(pop_state());
        break;
    case STATE_SERVICES_STATIC_DEST_ARRAY:
        static_cast<void>(pop_state());
        break;
    case STATE_SERVICES_TLS_ARRAY:
        static_cast<void>(pop_state());
        break;
    case STATE_REQ_SERVICES_EVENT_GROUPS_ARRAY:
        static_cast<void>(pop_state());
        break;
    case STATE_REQ_SERVICES_EVENTS_ARRAY:
        static_cast<void>(pop_state());
        break;
    case STATE_REQ_SERVICES_METHODS_ARRAY:
        static_cast<void>(pop_state());
        break;
    case STATE_REQ_SERVICES_TLS_ARRAY:
        static_cast<void>(pop_state());
        break;
    case STATE_REQ_SERVICES_VLANS_ARRAY:
        static_cast<void>(pop_state());
        break;
    case STATE_SERVICES_EVENT_GROUPS_EVENT_ARRAY:
        static_cast<void>(pop_state());
        break;
    case STATE_REQ_SERVICES_EVENT_GROUPS_EVENT_ARRAY:
        static_cast<void>(pop_state());
        break;
    default:
        LOG_ERROR("JsonStore::CloseArrayAndLeaveSubnode - wrong state detected " << static_cast<int32_t>(m_parser_state))
        return false;
    }

    return true;
}

bool JsonStore::CloseObjectAndLeaveSubnode() noexcept
{
    bool retCode = true;
    LOG_TRACE("JsonStore::CloseObjectAndLeaveSubnode " << static_cast<int32_t>(m_parser_state) << " " << m_skip_states)
    if (m_skip_states > 0U)
    {
        LOG_TRACE("JsonStore::CloseObjectAndLeaveSubnode skiping back: ")
        m_skip_states--;
        return true;
    }
    switch (m_parser_state)
    {
    case STATE_PREFIX:
        if (!check_parsed_mask(SD_IS_SET | AA_IS_SET))
        {
            retCode = false;
            LOG_DEBUG("JsonStore::CloseObjectAndLeaveSubnode PARSING FINISHED")
        }
        break;
    case STATE_SD:
        if (!check_parsed_mask(APPLICATIONS_IS_SET | SERVICES_IS_SET | REQUIRED_SERVICES_IS_SET,
                               SD_COLLECTION_TIME_OUT_IS_SET | SOCKET_POLLING_IS_SET | THREAD_CONFIG_IS_SET
                                   | MULTICAST_LOOP_IS_SET | MONITOR_LINK_STATE_PERIOD_IS_SET))
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all SD attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_AA:
        if (!check_parsed_mask(APPLICATIONS_IS_SET | SERVICES_IS_SET | REQUIRED_SERVICES_IS_SET
                                   | MAX_TX_BUFFER_SIZE_MSG_IS_SET, SOCKET_POLLING_IS_SET 
                                   | RECEIVED_TP_IS_SET | THREAD_CONFIG_IS_SET
                                   | METHOD_RESPONSE_TIMEOUT_IS_SET | MULTICAST_LOOP_IS_SET))
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all AA attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_APPLICATION:
        if (m_config_type == e_config_app::SD)
        {
            if (check_parsed_mask(NAME_IS_SET))
            {
                m_config_storer.store_application();
            }
            else
            {
                retCode = false;
                LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - application name is not set!")
            }
        }
        else // if (m_config_type == e_config_app::AA)
        {
            if (check_parsed_mask(NAME_IS_SET | CLIENT_DEFS_IS_SET))
            {
                m_config_storer.store_application();
            }
            else
            {
                retCode = false;
                LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all application attributes are set!")
            }
        }
        static_cast<void>(pop_state());
        break;
    case STATE_SERVICES:
        if (m_config_type == e_config_app::SD)
        {
            m_config_storer.set_sd_vlan_priority();
            if (check_parsed_mask(SERVICE_ID_IS_SET | INSTANCE_ID_IS_SET | MAJOR_IS_SET | MINOR_IS_SET
                                  | CYCLIC_OFFER_IS_SET | OFFER_TTL_IS_SET | INITIAL_FIND_IS_SET
                                  | REQUEST_RESPONSE_IS_SET | VLANS_ARRAY_IS_SET | EVENTGROUPS_ARR_IS_SET))
            {
                if (!m_config_storer.store_services())
                {
                    retCode = false;
                    LOG_ERROR("config_storer::store_services - Some Events are not included in EventGroups!")
                }
            }
            else
            {
                retCode = false;
                LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all service attributes are set!")
            }
        }
        else // if (m_config_type == e_config_app::AA)
        {
            m_config_storer.set_aa_vlan_priority();
            if (!m_config_storer.verify_static_sd_enable())
            {
                retCode = false;
                LOG_ERROR("Static SD configuration error")
            }
            if (check_parsed_mask(SERVICE_ID_IS_SET | INSTANCE_ID_IS_SET | MAJOR_IS_SET | MINOR_IS_SET
                                      | VLANS_ARRAY_IS_SET | EVENTGROUPS_ARR_IS_SET | EVENTS_ARR_IS_SET
                                      | METHODS_ARR_IS_SET,
                                  SERVICE_INSTANCE_PRIO_IS_SET | STATIC_SD_ENABLE_IS_SET | STATIC_SD_CONFIG_IS_SET
                                      | SO_RCV_BUF_IS_SET))
            {
                if (!m_config_storer.store_services())
                {
                    retCode = false;
                    LOG_ERROR("config_storer::store_services - Some Events are not included in EventGroups!")
                }
            }
            else
            {
                retCode = false;
                LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all service attributes are set!")
            }
        }
        static_cast<void>(pop_state());
        break;
    case STATE_REQ_SERVICES:
        if (m_config_type == e_config_app::SD)
        {
            m_config_storer.set_sd_vlan_priority();
            if (check_parsed_mask(SERVICE_ID_IS_SET | INSTANCE_ID_IS_SET | MAJOR_IS_SET | MINOR_IS_SET
                                  | CYCLIC_OFFER_IS_SET | INITIAL_FIND_IS_SET | VLANS_ARRAY_IS_SET
                                  | EVENTGROUPS_ARR_IS_SET))
            {
                if (!m_config_storer.store_services())
                {
                    retCode = false;
                    LOG_ERROR("config_storer::store_services - Some Events are not included in EventGroups!")
                }
            }
            else
            {
                retCode = false;
                LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all required service attributes are set!")
            }
        }
        else // if (m_config_type == e_config_app::AA)
        {
            m_config_storer.set_aa_vlan_priority();
            if (!m_config_storer.verify_static_sd_enable())
            {
                retCode = false;
                LOG_ERROR("Static SD configuration error")
            }
            if (check_parsed_mask(SERVICE_ID_IS_SET | INSTANCE_ID_IS_SET | MAJOR_IS_SET | MINOR_IS_SET
                                      | VLANS_ARRAY_IS_SET | EVENTS_ARR_IS_SET | METHODS_ARR_IS_SET
                                      | EVENTGROUPS_ARR_IS_SET,
                                  STATIC_SD_ENABLE_IS_SET | STATIC_SD_CONFIG_IS_SET | SO_RCV_BUF_IS_SET))
            {
                if (!m_config_storer.store_services())
                {
                    retCode = false;
                    LOG_ERROR("config_storer::store_services - Some Events are not included in EventGroups!")
                }
            }
            else
            {
                retCode = false;
                LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all required service attributes are set!")
            }
        }
        static_cast<void>(pop_state());
        break;
    case STATE_SERVICES_INITIAL_OFFER:
        if (check_parsed_mask(MIN_IS_SET | MAX_IS_SET | REP_BASE_IS_SET | REP_MAX_IS_SET))
        {
            retCode = m_config_storer.store_services_initial_offer_find();
            if (retCode == false)
            {
                LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - store_services_initial_offer_find error!")
            }
        }
        else
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all initial offer attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_REQ_SERVICES_INITIAL_FIND:
        if (check_parsed_mask(MIN_IS_SET | MAX_IS_SET | REP_BASE_IS_SET | REP_MAX_IS_SET))
        {
            retCode = m_config_storer.store_services_initial_offer_find();
            if (retCode == false)
            {
                LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - store_services_initial_offer_find error!")
            }
        }
        else
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all initial find attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_SERVICES_REQUEST_RESPONSE:
        if (!check_parsed_mask(MIN_SD_IS_SET | MAX_SD_IS_SET))
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all request response attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_SERVICES_VLANS:
        if (m_config_type == e_config_app::SD)
        {
            m_config_storer.set_sd_ipv4_ttl();
            if (check_parsed_mask(SRC_IPV4_ADDRESS_IS_SET | SERVICES_SRC_PORT_IS_SET | SERVICES_SD_IS_SET,
                                  IPV4_TTL_IS_SET))
            {
                retCode = m_config_storer.store_services_vlan();
                if (retCode == false)
                {
                    LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - store_services_vlan() error!")
                }
            }
            else
            {
                retCode = false;
                LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all vlans attributes are set!")
            }
        }
        else // if (m_config_type == e_config_app::AA)
        {
            m_config_storer.set_aa_ipv4_ttl();
            if (check_parsed_mask(SRC_IPV4_ADDRESS_IS_SET | SRC_IPV4_ADDRESS_PRIO_IS_SET | SERVICES_SRC_PORT_IS_SET
                                      | UDP_COL_BUFF_SIZE_IS_SET | TLS_SECURE_COM_PROPS_IS_SET,
                                  IPV4_TTL_IS_SET | SERVICES_KEEP_ALIVE_IS_SET))
            {
                retCode = m_config_storer.store_services_vlan();
                if (retCode == false)
                {
                    LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - store_services_vlan() error!")
                }
            }
            else
            {
                retCode = false;
                LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all vlans attributes are set!")
            }
        }
        static_cast<void>(pop_state());
        break;
    case STATE_REQ_SERVICES_VLANS:
        if (m_config_type == e_config_app::SD)
        {
            m_config_storer.set_sd_ipv4_ttl();
            if (check_parsed_mask(SRC_IPV4_ADDRESS_IS_SET | SERVICES_SRC_PORT_IS_SET | SERVICES_SD_IS_SET,
                                  IPV4_TTL_IS_SET))
            {
                retCode = m_config_storer.store_services_vlan();
                if (retCode == false)
                {
                    LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - store_services_vlan() error!")
                }
            }
            else
            {
                retCode = false;
                LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all vlans attributes are set!")
            }
        }
        else // if (m_config_type == e_config_app::AA)
        {
            m_config_storer.set_aa_ipv4_ttl();
            if (check_parsed_mask(SRC_IPV4_ADDRESS_IS_SET | SRC_IPV4_ADDRESS_PRIO_IS_SET | SERVICES_SRC_PORT_IS_SET
                                      | UDP_COL_BUFF_SIZE_IS_SET | TLS_SECURE_COM_PROPS_IS_SET,
                                  IPV4_TTL_IS_SET | SERVICES_KEEP_ALIVE_IS_SET))
            {
                retCode = m_config_storer.store_services_vlan();
                if (retCode == false)
                {
                    LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - store_services_vlan() error!")
                }
            }
            else
            {
                retCode = false;
                LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all vlans attributes are set!")
            }
        }
        static_cast<void>(pop_state());
        break;
    case STATE_SERVICES_SRC_PORT:
    case STATE_REQ_SERVICES_SRC_PORT:
        if (!check_parsed_mask(SRC_UDP_PORT_IS_SET | SRC_TCP_PORT_IS_SET,
                               SRC_UDP_PORT_PRIO_IS_SET | SRC_TCP_PORT_PRIO_IS_SET))
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all src port attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_SERVICES_STATIC_SD_CONFIG:
        if (!check_parsed_mask(IPV4_ADR_SD_IS_SET | STATIC_SD_SRC_PORT_IS_SET | STATIC_SD_DEST_LISTS_IS_SET,
                               IPV4_ADR_SD_PRIO_IS_SET))
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all static sd config attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_SERVICES_KEEP_ALIVE:
    case STATE_REQ_SERVICES_KEEP_ALIVE:
        if (!check_parsed_mask(0, KEEP_ALIVE_INTERVAL_IS_SET | KEEP_ALIVE_PROBES_MAX_IS_SET
                               | KEEP_ALIVE_ENABLE_IS_SET | KEEP_ALIVE_TIME_IS_SET))
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all keep alive attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_SERVICES_SO_RCV_BUF:
        if (!check_parsed_mask(SO_RECV_BUF_UDP_IS_SET | SO_RECV_BUF_TCP_IS_SET))
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all so_rcv_buf attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_REQ_SERVICES_SO_RCV_BUF:
        if (!check_parsed_mask(SO_RECV_BUF_UDP_IS_SET | SO_RECV_BUF_TCP_IS_SET))
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all so_rcv_buf attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_SERVICES_EVENT_GROUPS:
        if (m_config_type == e_config_app::SD)
        {
            if (check_parsed_mask(EVT_GRP_IS_SET, MULTICAST_IS_SET))
            { // Change MULTICAST_IS_SET on the mandatory when the tool generates the correct json
                retCode = m_config_storer.store_services_eventgroup();
                if (retCode == false)
                {
                    LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - store_services_method error!")
                }
            }
            else
            {
                retCode = false;
                LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all event group attributes are set!")
            }
        }
        else // if (m_config_type == e_config_app::AA)
        {
            if (check_parsed_mask(EVT_GRP_IS_SET | EVENTGROUPS_EVENTS_IS_SET,
                                  EVT_GRP_MULTI_THR_IS_SET | MULTICAST_IS_SET))
            { // Change EVT_GRP_MULTI_THR_IS_SET , MULTICAST_IS_SET on the mandatory when the tool generates the correct json
                retCode = m_config_storer.store_services_eventgroup();
                if (retCode == false)
                {
                    LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - store_services_method error!")
                }
            }
            else
            {
                retCode = false;
                LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all event group attributes are set!")
            }
        }
        static_cast<void>(pop_state());
        break;
    case STATE_SERVICES_EVENTS:
        if (check_parsed_mask(MTD_IS_SET | IS_FIELD_IS_SET | IS_RELIABLE_IS_SET | MTD_MAX_SEG_IS_SET
                                  | MTD_SEP_TIME_IS_SET | SESSION_HAND_IS_SET | UDP_COL_TRIG_IS_SET | UDP_COL_TO_IS_SET
                                  | SERIALIZER_IS_SET,
                              MTD_BURST_SIZE_IS_SET))
        {
            retCode = m_config_storer.store_services_event();
            if (retCode == false)
            {
                LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - store_services_event error!")
            }
        }
        else
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all event attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_SERVICES_METHODS:
        if (check_parsed_mask(MTD_IS_SET | IS_FIELD_IS_SET | IS_RELIABLE_IS_SET | MTD_MAX_SEG_IS_SET
                                  | MTD_SEP_TIME_IS_SET | UDP_COL_TRIG_IS_SET | UDP_COL_TO_IS_SET,
                              MTD_BURST_SIZE_IS_SET))
        {
            retCode = m_config_storer.store_services_method();
            if (retCode == false)
            {
                LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - store_services_method error!")
            }
        }
        else
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all method attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_SERVICES_STATIC_DEST:
        if (check_parsed_mask(IPV4_ADR_IS_SET | STATIC_DEST_PORT_IS_SET))
        {
            retCode = m_config_storer.store_services_static_sd_dst_list();
            if (retCode == false)
            {
                LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - store_services_static_sd_dst_list error!")
            }
        }
        else
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all static sd destination list attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_SERVICES_STATIC_SRC_PORT:
        if (!check_parsed_mask(SRC_UDP_PORT_IS_SET | SRC_TCP_PORT_IS_SET,
                               SRC_UDP_PORT_PRIO_IS_SET | SRC_TCP_PORT_PRIO_IS_SET))
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all static src port attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_SERVICES_STATIC_DEST_PORT:
        if (!check_parsed_mask(0U, DST_UDP_PORT_IS_SET | DST_TCP_PORT_IS_SET))
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all static dst port attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_SERVICES_TLS:
        if (check_parsed_mask(PROTOCOL_IS_SET | TLS_VER_IS_SET | CIPHER_SUITE_IS_SET | KEY_EXCHANGE_IS_SET))
        {
            retCode = m_config_storer.store_services_static_tls_props();
            if (retCode == false)
            {
                LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - store_services_static_tls_props error!")
            }
        }
        else
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all static tls props attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_SERVICES_EVENT_GROUPS_MULTICAST:
        if (!check_parsed_mask(IPV4_ADR_IS_SET | PORT_IS_SET))
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all event group multicast attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_SERVICES_SERVICE_DISCOVERY:
        if (!check_parsed_mask(IPV4_SD_MULTI_ADR_IS_SET | SD_PORT_IS_SET, SD_PRIO_IS_SET | N_MASK_IS_SET))
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all service sd attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_REQ_SERVICES_EVENTS:
        if (check_parsed_mask(MTD_IS_SET | IS_RELIABLE_IS_SET | SERIALIZER_IS_SET))
        {
            retCode = m_config_storer.store_services_event();
            if (retCode == false)
            {
                LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - store_services_event error!")
            }
        }
        else
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all event attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_REQ_SERVICES_METHODS:
        if (check_parsed_mask(MTD_IS_SET | IS_FIELD_IS_SET | IS_RELIABLE_IS_SET | MTD_MAX_SEG_IS_SET
                                  | MTD_SEP_TIME_IS_SET | UDP_COL_TRIG_IS_SET | UDP_COL_TO_IS_SET,
                              MTD_BURST_SIZE_IS_SET))
        {
            retCode = m_config_storer.store_services_method();
            if (retCode == false)
            {
                LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - store_services_method error!")
            }
        }
        else
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all method attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_REQ_SERVICES_STATIC_SD_CONFIG:
        if (!check_parsed_mask(STATIC_SD_SRC_PORT_IS_SET | STATIC_DST_PORT_IS_SET | IPV4_ADR_SD_IS_SET
                                   | IPV4_DST_ADR_IS_SET,
                               IPV4_MULTI_ADR_IS_SET | IPV4_MULTI_PORT_IS_SET | IPV4_ADR_SD_PRIO_IS_SET))
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all STATE_REQ_SERVICES_STATIC_SD_CONFIG attributes "
                      "are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_REQ_SERVICES_TLS:
        if (check_parsed_mask(PROTOCOL_IS_SET | TLS_VER_IS_SET | CIPHER_SUITE_IS_SET | KEY_EXCHANGE_IS_SET))
        {
            retCode = m_config_storer.store_services_static_tls_props();
            if (retCode == false)
            {
                LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - store_services_static_tls_props error!")
            }
        }
        else
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all static tls props attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_REQ_SERVICES_STATIC_SRC_PORT:
        if (!check_parsed_mask(0U,
                               SRC_UDP_PORT_IS_SET | SRC_TCP_PORT_IS_SET | SRC_UDP_PORT_PRIO_IS_SET
                                   | SRC_TCP_PORT_PRIO_IS_SET))
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all static src port attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_REQ_SERVICES_STATIC_DST_PORT:
        if (!check_parsed_mask(0U, DST_UDP_PORT_IS_SET | DST_TCP_PORT_IS_SET))
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all static dst port attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_REQ_SERVICES_EVENT_GROUPS:
        if (m_config_type == e_config_app::SD)
        {
            if (check_parsed_mask(EVT_GRP_IS_SET | EVT_GRP_SUBS_RETRY_DELAY_IS_SET | EVT_GRP_SUBS_RETRY_MAX_IS_SET
                                      | EVT_GRP_TTL_IS_SET,
                                  EVENTGROUPS_REQ_RES_IS_SET))
            {
                retCode = m_config_storer.store_services_eventgroup();
                if (retCode == false)
                {
                    LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - store_services_eventgroup error!")
                }
            }
            else
            {
                retCode = false;
                LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all event group attributes are set!")
            }
        }
        else // if (m_config_type == e_config_app::AA)
        {
            if (check_parsed_mask(EVT_GRP_IS_SET | EVT_GRP_SUBS_RETRY_DELAY_IS_SET | EVT_GRP_SUBS_RETRY_MAX_IS_SET
                                      | EVENTGROUPS_EVENTS_IS_SET,
                                  EVENTGROUPS_REQ_RES_IS_SET))
            {
                retCode = m_config_storer.store_services_eventgroup();
                if (retCode == false)
                {
                    LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - store_services_method error!")
                }
            }
            else
            {
                retCode = false;
                LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all event group attributes are set!")
            }
        }
        static_cast<void>(pop_state());
        break;
    case STATE_REQ_SERVICES_EVENT_GROUPS_REQUEST_RESPONSE:
        if (m_config_type == e_config_app::SD)
        {
            if (!check_parsed_mask(MIN_SD_IS_SET | MAX_SD_IS_SET))
            {
                retCode = false;
                LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all event group attributes are set!")
            }
        }
        static_cast<void>(pop_state());
        break;
    case STATE_REQ_SERVICES_SERVICE_DISCOVERY:
        if (!check_parsed_mask(IPV4_SD_MULTI_ADR_IS_SET | SD_PORT_IS_SET, SD_PRIO_IS_SET | N_MASK_IS_SET))
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all service sd attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_APPLICATION_CLIENT_DEFS:
        if (check_parsed_mask(CLIENT_ID_IS_SET | APP_SERVICE_ID_IS_SET | APP_INSTANCE_ID_IS_SET | APP_MAJOR_IS_SET
                              | APP_MINOR_IS_SET | CLIENT_SRV_OP_IS_SET))
        {
            static_cast<void>(m_config_storer.add_application_client_def());
        }
        else
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all client definition ids are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_APPLICATION_CLIENT_SERVER_OPERATION:
        if (!check_parsed_mask(METHOD_ID_IS_SET))
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all client server operation attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_SOCKET_POLLING:
        if (!check_parsed_mask(0U, SOCKET_POLLING_TIMEOUT_IS_SET | SOCKET_POLLING_PERIOD_IS_SET))
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all socket polling attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_THREAD_CONFIG:
        if (!check_parsed_mask(0U,
                               MAX_THREADS_IS_SET | MAX_TIMERS_IS_SET | MAX_DISPATCHERS_IS_SET
                                   | DISPATCH_QUEUE_LIMIT_IS_SET))
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all thread config attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    case STATE_RECEIVED_TP:
        if (!check_parsed_mask(0U,
                               UDP_MAX_UDP_RX_BUF_SIZE_IS_SET | UDP_CANCEL_OVERLAP_DATA_IS_SET
                                   | UDP_SEGMENT_WAIT_TIME_IS_SET))
        {
            retCode = false;
            LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - not all received tp attributes are set!")
        }
        static_cast<void>(pop_state());
        break;
    default:
        LOG_ERROR("JsonStore::CloseObjectAndLeaveSubnode - wrong state detected "
                  << static_cast<int32_t>(m_parser_state))
        return false;
        break;
    }
    return retCode;
}

} // namespace someip
} // namespace com
} // namespace ara
