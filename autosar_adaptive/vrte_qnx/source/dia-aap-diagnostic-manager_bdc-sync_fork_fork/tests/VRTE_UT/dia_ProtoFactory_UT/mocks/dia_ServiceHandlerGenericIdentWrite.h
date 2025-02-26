//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGENERICIDENTWRITE_H_INCLUDED
#define TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGENERICIDENTWRITE_H_INCLUDED

 #include <dia_ServiceHandlerUDS.h>

namespace dia {

namespace engine {

class ServiceHandlerGenericIdentWrite
   : public engine::ServiceHandlerUDS
{
public:
   ServiceHandlerGenericIdentWrite( const char* name, uint8_t sid, uint8_t did )
      : ServiceHandlerUDS( name, sid, (uint8_t) did )
   {
      m_instance_p.reset( this );
   }

   ServiceHandlerGenericIdentWrite( const char* name, uint8_t sid, uint16_t did )
      : ServiceHandlerUDS( name, sid, did )
   {
      m_instance_p.reset( this );
   }

   virtual ~ServiceHandlerGenericIdentWrite()
   {
   }

   void static deleteInstance();

   static std::unique_ptr<ServiceHandlerGenericIdentWrite> m_instance_p;
};

}    // namespace engine

}    // namespace dia

#endif // TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGENERICIDENTWRITE_H_INCLUDED
