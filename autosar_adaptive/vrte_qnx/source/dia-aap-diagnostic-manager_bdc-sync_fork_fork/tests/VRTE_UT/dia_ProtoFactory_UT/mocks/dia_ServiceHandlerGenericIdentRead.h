//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGENERICIDENTREAD_H_INCLUDED
#define TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGENERICIDENTREAD_H_INCLUDED

#include <dia_ServiceHandlerUDS.h>

namespace dia {

namespace engine {

class ServiceHandlerGenericIdentRead
   : public engine::ServiceHandlerUDS
{
public:
   ServiceHandlerGenericIdentRead( const char* name, uint8_t sid, uint8_t did )
      : ServiceHandlerUDS( name, sid, (uint8_t) did )
   {
      m_instance_p.reset( this );
   }

   ServiceHandlerGenericIdentRead( const char* name, uint8_t sid, uint16_t did )
      : ServiceHandlerUDS( name, sid, did )
   {
      m_instance_p.reset( this );
   }

   virtual ~ServiceHandlerGenericIdentRead()
   {
   }

   void static deleteInstance();

   static std::unique_ptr<ServiceHandlerGenericIdentRead> m_instance_p;
};

} // namespace engine

} // namespace dia {

#endif // TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGENERICIDENTREAD_H_INCLUDED
