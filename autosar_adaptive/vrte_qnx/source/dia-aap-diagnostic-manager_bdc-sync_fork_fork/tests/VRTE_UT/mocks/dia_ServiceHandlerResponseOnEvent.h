//! @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_DIA_SERVICEHANDLERRESPONSEONEVENT_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_DIA_SERVICEHANDLERRESPONSEONEVENT_H_INCLUDED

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
      m_instance_p.reset( this );
   }

   virtual ~ServiceHandlerResponseOnEvent()
   {
   }

   void static deleteInstance();

   static std::unique_ptr<ServiceHandlerResponseOnEvent> m_instance_p;
};

} // namespace roe

} // namespace dia

#endif // TESTS_VRTE_UT_MOCKS_DIA_SERVICEHANDLERRESPONSEONEVENT_H_INCLUDED
