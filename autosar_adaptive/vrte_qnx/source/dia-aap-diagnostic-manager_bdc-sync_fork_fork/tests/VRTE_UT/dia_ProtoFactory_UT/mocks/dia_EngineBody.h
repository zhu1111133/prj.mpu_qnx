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
#ifndef __INCLUDED_DIA_ENGINE_BODY__
#define __INCLUDED_DIA_ENGINE_BODY__

#include <dia_Engine.h>

namespace dia {

namespace engine {

class EngineBody
{
public:
   EngineBody( Engine& engine )
      : mpEngine( &engine )
   {
   }

   EngineBody()
      : mpEngine( nullptr )
   {
   }

   virtual ~EngineBody()
   {
   }

   Engine* mpEngine;
};

} // namespace engine

} // namespace dia

#endif
