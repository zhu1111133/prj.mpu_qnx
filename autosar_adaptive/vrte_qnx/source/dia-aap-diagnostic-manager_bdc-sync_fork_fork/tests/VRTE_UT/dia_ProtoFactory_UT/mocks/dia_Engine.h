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
#ifndef __INCLUDED_DIA_ENGINE__
#define __INCLUDED_DIA_ENGINE__

#include <dia_EngineConfiguration.h>
#include <dia_EngineBody.h>

namespace dia {
namespace engine {
class EngineBody;
class Engine
{
public:
   Engine( ) = default;
   Engine(const char* name, EngineConfiguration&) : mName(name), mpBody(nullptr) {}
   virtual ~Engine () {}
   virtual const char* getName() const { return mName; }
   virtual tDiaResult setup() { return dia::DIA_SUCCESS; };
   virtual void setBody ( EngineBody& body ) { mpBody = &body; }

   const char* mName;
  // const EngineConfiguration& mConfig;
   EngineBody* mpBody;
};

} // namespace engine
} // namespace dia
#endif
