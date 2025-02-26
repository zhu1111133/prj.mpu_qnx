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
 * \copyright  (c) 2017-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "DoIP_Connection.h"
#include "DoIP_DoIPServerBase.h"
#include "DoIP_Channel.h"
#include "DoIP_EthernetBus.h"
#include <dia_Logger.h>

// 3rd library headers

// C++ standard library headers

namespace dia {

namespace doip {

DoIP_Channel::DoIP_Channel( DoIP_Connection& f_conn_r, uint16_t f_targetAddress )
   : cu16TargetAddress( f_targetAddress ),
     oConn( f_conn_r )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "u16TargetAddress=0x%x", cu16TargetAddress );
}

DoIP_Channel::~DoIP_Channel()
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "u16TargetAddress=0x%x", cu16TargetAddress );
   oConn.bRemove( this );
}

/**
 * This method must be implemented outside the lib by the user process.
 *
   DoIP_Channel* DoIP_Channel::poCreate(DoIP_Connection* poConn,
                                     DoIP_ChannelType type,
                                     uint8_t busNumber,
                                     uint16_t testerSA,
                                     uint16_t targetSA,
                                     uint32_t baseaddr,
                                     uint8_t addrext)
   {
   return NULL;
   }
 */

} // namespace doip

} // namespace dia

