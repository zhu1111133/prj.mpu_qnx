/*!
 * \file
 *
 * \brief      Mock for dia::ukernel::File
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2014-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_DIA_MOCK_FILE_H_INCLUDED
#define DIA_UCORE_DIA_MOCK_FILE_H_INCLUDED

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_File.h>

using namespace testing;

namespace dia {

namespace ukernel {

class MockFile
   : public File
{
public:
   MockFile( char const* fileWithPath )
      : File( fileWithPath )
   {
   };
   virtual ~MockFile()
   {
   }

   MOCK_METHOD0( doesExist, bool() );
   MOCK_METHOD1( open, tDiaResult( const char* options ) );
   MOCK_METHOD0( close, tDiaResult() );
   MOCK_METHOD2( writeLine, tDiaResult( char* line, uint32_t u32LineSize ) );


protected:
};

} // namespace ukernel

} // namespace dia
#endif // DIA_UCORE_DIA_MOCK_FILE_H_INCLUDED
