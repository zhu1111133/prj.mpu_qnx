//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_ENGINEBODYUDS_H_INCLUDED
#define TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_ENGINEBODYUDS_H_INCLUDED

#include <dia_EngineBody.h>
#include <dia_Engine.h>

namespace dia {

namespace engine {

class EngineBodyUDS
   : public EngineBody
{
public:
   EngineBodyUDS( Engine& engine )
      : EngineBody( engine )
   {
   }

   EngineBodyUDS()
      : EngineBody()
   {
   }

   virtual ~EngineBodyUDS()
   {
   }

   static EngineBodyUDS* getInstance();

   void static deleteInstance();

   static std::unique_ptr<EngineBodyUDS> m_instance_p;

   void setEngine( Engine* /*pEngine*/ )
   {
   }
};

} // namespace engine

} // namespace dia

#endif // TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_ENGINEBODYUDS_H_INCLUDED
