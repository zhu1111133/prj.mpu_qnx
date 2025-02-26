//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_ENGINECONFIGURATION_H_INCLUDED
#define TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_ENGINECONFIGURATION_H_INCLUDED

namespace dia {

namespace engine {

class Engine;

class EngineConfiguration
{
public:
   EngineConfiguration()
   {
      m_instance_p.reset( this );
   }

   virtual ~EngineConfiguration()
   {
   }

   void static deleteInstance();

   static std::unique_ptr<EngineConfiguration> m_instance_p;
};

} // namespace engine

} // namespace dia

#endif // TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_ENGINECONFIGURATION_H_INCLUDED
