/*!
 * \file
 *
 * \brief      Routine Control Class for Executing a Shell Command
 *
 * \details    Routine to Execute a shell command
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include "dia_RoutineCtrlExecuteShellCommand.h"
#include <algorithm>
#include <dia_utilities.h>

namespace dia {

namespace routines {

// ----------------------------------------------------------------------------------------------------------------- //

//! evaluate the parameters passed to this start routine method
tDiaResult RoutineCtrlExecuteShellCommand::evaluateStartParameters( std::vector<uint8_t> const& f_Params, std::vector<std::string>& f_Args )
{
   DIA_TR_SCOPE();
   // we want to pipe the last 4000 character of stdout and stderr to a file
   // assemble shell-command
   // example: we want to execute (content of f_Params)
   //   "ls -la /tmp"
   // The resulting command should be:
   //    "/bin/sh" "-c" "ls -la /tmp 2>&1 | tail -c 4089 > tmp/myTmpFile"
   // where "bin/sh" is already set in the constructor an will be added by the base-class
   // we cannot use set -o pipefail, because this is not supported by all shells
   std::string shellCmd;

   // if we have fixed args, first arg will be the command to be executed by /bin/sh
   for( auto const str : m_fixedArgs )
   {
      shellCmd += str + " ";
   }

   for( auto iter = f_Params.begin(); iter != f_Params.end(); ++iter )
   {
      shellCmd.push_back( static_cast<char>( *iter ) );
   }

   //   shellCmd+=" 2>&1 | tail -c 4089 > "
   DIA_TR_INF( "shellCmd=%s", shellCmd.c_str() );
   f_Args.clear();
   f_Args.push_back( "-c" );
   f_Args.push_back( shellCmd );

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace routines

} // namespace dia
