/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_PLUGIN_ENGINE_DIA_MOCK_SUBPROCESS_H_INCLUDED
#define DIA_PLUGIN_ENGINE_DIA_MOCK_SUBPROCESS_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.

#include <dia_SubProcess.h>

namespace dia {

namespace engine {

class MockSubProcess
   : public SubProcess
{
public:
   MockSubProcess( std::string const& f_cmd, std::vector<std::string> const& f_args )
      : SubProcess( nullptr, f_cmd, f_args )
   {
   };

   MOCK_METHOD0( start, tDiaResult() );
   MOCK_CONST_METHOD0( getExitCode, int() );
   MOCK_METHOD0( kill, void() );
   MOCK_METHOD0( stop, void() );

   void mock_setOutput( std::string output )
   {
      m_output = output;
   }
};

} // namespace engine

} // namespace dia
#endif // DIA_PLUGIN_ENGINE_DIA_MOCK_SUBPROCESS_H_INCLUDED
