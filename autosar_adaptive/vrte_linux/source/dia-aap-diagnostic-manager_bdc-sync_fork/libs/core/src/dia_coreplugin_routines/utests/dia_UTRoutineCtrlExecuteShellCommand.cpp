/*!
 * \file
 *
 * \brief     UT for RoutineCtrlExecuteShellCommand
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "dia_UTRoutineCtrlExecute.h"

#include <dia_RoutineCtrlExecuteShellCommand.h>
#include <dia_routines.h>
#include <dia_MockSubProcess.h>
#include <dia_UTHelpers.h>
#include <string>
#include <vector>
using namespace ::testing;

namespace dia {

namespace routines {

class TestRoutineCtrlExecuteShellCommand
   : public RoutineCtrlExecuteShellCommand
{
public:
   TestRoutineCtrlExecuteShellCommand( ConfigBits                      f_cfgMask,
                                       std::vector<std::string> const& f_fixedArgs = std::vector<std::string>( ) )
      : RoutineCtrlExecuteShellCommand( "TestRoutineCtrlExecuteShellCommand",
                                        0x4711,
                                        f_cfgMask,
                                        f_fixedArgs )
   {
      DIA_TR_SCOPE();
   }

   tDiaResult callEvaluateStartParameters( std::vector<uint8_t> const& /*f_params*/, std::vector<std::string>& /*f_args*/ )
   {
      return setup();
   }
};

class UTRoutineCtrlExecuteShellCommand
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
      DIA_TR_SCOPE();
   }

   void TearDown() override
   {
      DIA_TR_SCOPE();
   }

   void addStrToUds( std::vector<uint8_t>& u8Params, std::string const& strArg )
   {
      // \TODO: why u8Params must be empty? Is this just an initial value that Params is not empty?
      if( !u8Params.empty() && !strArg.empty() )
      {
         u8Params.push_back( 0u );
      }

      for( auto chr : strArg )
      {
         u8Params.push_back( static_cast<uint8_t>( chr ) );
      }
   }
};

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Constructor
///
/// Expected result:
///    ShellCommand constructed correctly for short- and long-term
TEST_F( UTRoutineCtrlExecuteShellCommand, Constructor )
{
   RoutineCtrlExecuteShellCommand routineShort( "r1",
                                                0x1234,
                                                ConfigBits::CFG_PARAMS_SUPPORTED,
                                                std::vector<std::string>{ "hello" } );

   EXPECT_EQ( routines::RoutineType::SHORT_TERM, routineShort.getType() );

   RoutineCtrlExecuteShellCommand routineLong( "r2",
                                               0x1235,
                                               ConfigBits::CFG_PARAMS_SUPPORTED
                                               | ConfigBits::CFG_REQUEST_RESULT_SUPPORTED
                                               | ConfigBits::CFG_CAPTURE_STDOUT );

   EXPECT_EQ( routines::RoutineType::LONG_TERM, routineLong.getType() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    evaluateStartParameters
///
/// Expected result:
///    fixed and variable parameters are converted correctly for system-call
TEST_F( UTRoutineCtrlExecuteShellCommand, evaluateStartParameters )
{
   RoutineCtrlExecuteShellCommand routineShort( "r3",
                                                0x1236,
                                                ConfigBits::CFG_PARAMS_SUPPORTED,
                                                std::vector<std::string>{ "hello" } );
   std::vector<uint8_t> udsArgs;

   addStrToUds( udsArgs, "world" );

   std::vector<std::string> gotArgs;

   EXPECT_EQ( DIA_SUCCESS, routineShort.evaluateStartParameters( udsArgs, gotArgs ) );

   for( auto a : gotArgs )
   {
      DIA_TR_INF( "ut: got arg:'%s'", a.c_str() );
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

} //namespace routines

} //namespace dia
