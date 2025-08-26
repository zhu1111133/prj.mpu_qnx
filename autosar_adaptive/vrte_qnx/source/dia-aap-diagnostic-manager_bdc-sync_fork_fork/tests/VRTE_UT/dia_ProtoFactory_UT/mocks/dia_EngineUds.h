//! @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_ENGINEUDS_H_INCLUDED
#define TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_ENGINEUDS_H_INCLUDED

#include <dia_core.h>

#include <dia_EngineServer.h>
#include <dia_Event.h>

namespace dia {

namespace engine {

class EngineUds
   : public EngineServer
{
public:
   EngineUds() = default;

   EngineUds( const char* name, EngineServerConfiguration& config );

   ~EngineUds() override;

   tDiaResult postEvent( ukernel::Event* pEvent ) override;

   void static deleteInstance();

   static std::unique_ptr<EngineUds> m_instance_p;
};

} // namespace engine

} // namespace dia

#endif // TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_ENGINEUDS_H_INCLUDED
