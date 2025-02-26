/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_VRTE_UT
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef __INCLUDED_DIA_ENGINE_BODY_UDS__
#define __INCLUDED_DIA_ENGINE_BODY_UDS__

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

   static EngineBodyUDS* m_instance_p;

   void setEngine( Engine* /*pEngine*/ )
   {
   }
};

} // namespace engine

} // namespace dia

#endif
