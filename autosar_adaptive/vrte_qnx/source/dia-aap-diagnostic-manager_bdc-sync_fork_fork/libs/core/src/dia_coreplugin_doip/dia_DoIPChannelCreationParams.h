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
#ifndef DIA_PLUGIN_DOIP_DIA_DOIP_CHANNEL_CREATION_PARAMS_H_INCLUDED
#define DIA_PLUGIN_DOIP_DIA_DOIP_CHANNEL_CREATION_PARAMS_H_INCLUDED

// project headers
#include "doipserver/DoIP_Connection.h"

namespace dia {

namespace doip {

struct DoIPChannelCreationParams
{
   DoIP_Connection& oConn;
   DoIP_ChannelType type;
   uint8_t          busNumber;
   uint16_t         testerSA;
   uint16_t         targetSA;
   uint32_t         baseaddr;
   uint8_t          addrext;

   DoIPChannelCreationParams( DoIP_Connection& oConn_,
                              DoIP_ChannelType type_,
                              uint8_t          busNumber_,
                              uint16_t         testerSA_,
                              uint16_t         targetSA_,
                              uint32_t         baseaddr_ = 0U,
                              uint8_t          addrext_  = 0U )
      : oConn( oConn_ ),
        type( type_ ),
        busNumber( busNumber_ ),
        testerSA( testerSA_ ),
        targetSA( targetSA_ ),
        baseaddr( baseaddr_ ),
        addrext( addrext_ )
   {
   }
};

} // namespace doip

} // namespace dia


#endif // DIA_PLUGIN_DOIP_DIA_DOIP_CHANNEL_CREATION_PARAMS_H_INCLUDED
