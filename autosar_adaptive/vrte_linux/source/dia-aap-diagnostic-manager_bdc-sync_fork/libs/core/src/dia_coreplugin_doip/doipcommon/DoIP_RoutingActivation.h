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
 * \copyright  (c) 2018 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DOIP_ROUTINGACTIVATION_H
#define DOIP_ROUTINGACTIVATION_H


#define DOIP_RA_RESPCODE_UNKNOWN_SA                 0x00U
#define DOIP_RA_RESPCODE_NO_FREE_SOCKET             0x01U
#define DOIP_RA_RESPCODE_CONNECTION_IN_USE          0x02U
#define DOIP_RA_RESPCODE_SA_IN_USE                  0x03U
#define DOIP_RA_RESPCODE_AUTH_FAILED                0x04U
#define DOIP_RA_RESPCODE_CONF_FAILED                0x05U
#define DOIP_RA_RESPCODE_UNKNWON_TYPE               0x06U
#define DOIP_RA_RESPCODE_SUCCESS                    0x10U
#define DOIP_RA_RESPCODE_CONF_PENDING               0x11U

#define DOIP_CENTRAL_SECURITY_ID                    (uint8_t) 0xE0
#define DOIP_ROUTEACTIVE_NO_FURTHER_ACTION          (uint8_t) 0x00
#define DOIP_ROUTENOTACTIVE_INIT_CENTRAL_SECURITY   (uint8_t) 0x10

#endif
