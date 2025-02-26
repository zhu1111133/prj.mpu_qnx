/*!
 * \file
 *
 * \brief 
 *
 * \details
 *
 * \component Diagnostics
 *
 * \ingroup tests/VRTE_UT
 *
 * \copyright (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_ENGINE_UDS__
#define __INCLUDED_DIA_ENGINE_UDS__

#include <dia_core.h>

//#include <dia_EngineUds.h>
#include <dia_DiagSession.h>
#include <dia_Event.h>

namespace dia {

namespace engine {

class EngineUds
{
public:
   virtual ~EngineUds()
   {
   }

   MOCK_CONST_METHOD1( vEmit, void (ukernel::Event * pEvent) );
};

} // namespace engine

} // namespace dia

#endif // __INCLUDED_DIA_ENGINE_UDS__
