/*!
 * \file       dia_ServiceHandlerResponseOnEvent.h
 *
 * \brief      Mock for ServiceHandlerResponseOnEvent
 *
 * \details 
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_VRTE_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_RESPONSE_ON_EVENT_H_INCLUDED
#define DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_RESPONSE_ON_EVENT_H_INCLUDED

#include <dia_ServiceHandlerUDSWithSPR.h>

namespace dia {

namespace roe {

class ServiceHandlerResponseOnEvent
   : public engine::ServiceHandlerUDSWithSPR
{
public:
   ServiceHandlerResponseOnEvent( uint8_t f_SubFun )
      : engine::ServiceHandlerUDSWithSPR( "ServiceHandler_ResponseOnEvent", dia::engine::defsUds::DIA_C_U8_UDS_SID_RESPONSE_ON_EVENT, f_SubFun )
   {
   }

   virtual ~ServiceHandlerResponseOnEvent()
   {
   }
};

} // namespace roe

} // namespace dia

#endif // DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_RESPONSE_ON_EVENT_H_INCLUDED
