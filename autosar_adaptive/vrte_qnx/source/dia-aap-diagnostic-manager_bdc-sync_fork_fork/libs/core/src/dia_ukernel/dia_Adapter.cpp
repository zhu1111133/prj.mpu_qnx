/*!
 * \file
 *
 * \brief      Base class for micro core adapters
 *
 * \details    This is the base class to be used for all different kinds of adapters used to adapt the micro core to the platform and RTOS
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_core.h>
#include <dia_Adapter.h>
#include "dia_version_git.h"

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

// ------------------------------------------------------------------------------------------------

Adapter::Adapter( std::string const& f_name )
   : Object(),
     ObjectWithUID( f_name )
{
   // check if we have a GIT Repo
   if( ( std::string( "true" ).compare( GIT_RETRIEVED_STATE ) ) == 0 )
   {
      DIA_TR_INF( "Adapter:                  %s", f_name.c_str() );

      // is this Repo modified?
      if( ( std::string( "true" ).compare( GIT_IS_DIRTY ) ) == 0 )
      {
         DIA_TR_INF( "Adapter:                  WARN: You have uncommitted changes." );
      }

      // Print information about the commit.
      // The format imitates the output from "git log" more details are available
      DIA_TR_INF( "Adapter - Commit Version: %s  (HEAD)", std::string( GIT_HEAD_SHA1 ).c_str() );
      DIA_TR_INF( "Adapter - Commit Date:    %s", std::string( GIT_COMMIT_DATE_ISO8601 ).c_str() );
   }
   else
   {
      DIA_TR_INF( "WARN: failed to get the current git state. You are not on a git repo." );
   }
}

// ------------------------------------------------------------------------------------------------

tDiaResult Adapter::setup()
{
   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Adapter::shutdown()
{
   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Adapter::install()
{
   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Adapter::deinstall()
{
   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Adapter::activate()
{
   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Adapter::deactivate()
{
   return DIA_SUCCESS;
}

bool Adapter::isReadyForInstallation() const
{
   return m_isReadyForInstallation;
}

bool Adapter::isReadyForActivation() const
{
   return m_isReadyForActivation;
}

void Adapter::readyForInstallation()
{
   m_isReadyForInstallation = true;
}

void Adapter::readyForActivation()
{
   m_isReadyForActivation = true;
}

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
