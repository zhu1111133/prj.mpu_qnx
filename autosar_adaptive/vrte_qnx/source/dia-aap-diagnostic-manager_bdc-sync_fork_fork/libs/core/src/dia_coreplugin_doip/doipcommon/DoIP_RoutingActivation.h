/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef DOIP_ROUTINGACTIVATION_H
#define DOIP_ROUTINGACTIVATION_H

// C++ standard library headers
#include <cstdint>

constexpr uint8_t DOIP_RA_RESPCODE_UNKNOWN_SA { 0x00U };
constexpr uint8_t DOIP_RA_RESPCODE_NO_FREE_SOCKET { 0x01U };
constexpr uint8_t DOIP_RA_RESPCODE_CONNECTION_IN_USE { 0x02U };
constexpr uint8_t DOIP_RA_RESPCODE_SA_IN_USE { 0x03U };
constexpr uint8_t DOIP_RA_RESPCODE_AUTH_FAILED { 0x04U };
constexpr uint8_t DOIP_RA_RESPCODE_CONF_FAILED { 0x05U };
constexpr uint8_t DOIP_RA_RESPCODE_UNKNOWN_TYPE { 0x06U };
constexpr uint8_t DOIP_RA_RESPCODE_SUCCESS { 0x10U };
constexpr uint8_t DOIP_RA_RESPCODE_CONF_PENDING { 0x11U };

constexpr uint8_t DOIP_CENTRAL_SECURITY_ID { 0xE0U };
constexpr uint8_t DOIP_ROUTEACTIVE_NO_FURTHER_ACTION { 0x00U };
constexpr uint8_t DOIP_ROUTENOTACTIVE_INIT_CENTRAL_SECURITY { 0x10U };

#endif
