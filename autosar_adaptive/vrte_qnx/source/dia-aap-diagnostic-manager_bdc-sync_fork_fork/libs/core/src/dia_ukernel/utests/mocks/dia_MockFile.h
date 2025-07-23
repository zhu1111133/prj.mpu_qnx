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
 * \copyright  (c) 2014-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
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

   MOCK_METHOD( bool, doesExist, ( ), ( const, override ) );
   MOCK_METHOD( tDiaResult, open, ( const char* options ), ( override ) );
   MOCK_METHOD( tDiaResult, close, ( ), ( override ) );
   MOCK_METHOD( tDiaResult, writeLine, ( char const* f_line_p ), ( override ) );
   MOCK_METHOD( tDiaResult, getLine, ( std::string& f_line ), ( override ) );

   MOCK_METHOD( uint32_t, getSize, ( ), ( override ) );

   MOCK_METHOD( tDiaResult, rawRead, ( uint8_t * f_data_p, size_t* f_dataLength_p ), ( override ) );
   MOCK_METHOD( tDiaResult, rawRead, ( std::vector<uint8_t>& f_data ), ( override ) );
   MOCK_METHOD( tDiaResult, rawWrite, ( uint8_t const* const f_data_p, size_t* const f_dataLength ), ( override ) );
   MOCK_METHOD( tDiaResult, remove, ( ), ( override ) );

protected:
};

} // namespace ukernel

} // namespace dia
#endif // DIA_UCORE_DIA_MOCK_FILE_H_INCLUDED
