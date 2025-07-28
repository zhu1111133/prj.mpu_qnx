/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_props_UT
 *
 * \copyright  (c) 2014-2021 Robert Bosch GmbH. All rights reserved.
 */

#include <dia_PropertyBagFileSwitches.h>
#include <dia_File.h>
#include <gtest/gtest.h>

#include <fstream>
#include <limits.h>
#include <stdlib.h>
#include <dia_File.h>

using namespace ::testing;

namespace dia {

namespace props {

//-----------------------------------------------------------------------------

class UTPropertyBagFileSwitches
   : public ::testing::Test
{
public:

protected:
   virtual void SetUp( void ) override
   {
      DIA_TR_INF( "UTPropertyBagFileSwitches::SetUp" );
      m_FileNameAndPath = "tmpXXXXXX";
      int retCode { mkstemp( const_cast<char*>( m_FileNameAndPath.c_str() ) ) };

      ASSERT_TRUE( ( retCode > 0 ) ) << "mkstemp FAILED";
      close( retCode );
      m_StrFileNameAndPath  = m_FileNameAndPath.c_str();
      m_PropertyBagInfo[0u] = (uint64_t) m_StrFileNameAndPath;
   }

   virtual void TearDown( void ) override
   {
      removeFile();
   }

   void writeFile( std::vector<uint8_t> data )
   {
      EXPECT_TRUE( ukernel::File::writeFile( m_StrFileNameAndPath, data ) );
   }

   void removeFile()
   {
      ukernel::File testFile( m_StrFileNameAndPath );

      if( testFile.doesExist() )
      {
         (void) testFile.remove();
      }
      EXPECT_FALSE( testFile.doesExist() );
   }

   bool doesFileExist()
   {
      ukernel::File testFile( m_StrFileNameAndPath );

      return testFile.doesExist();
   }

protected:
   std::string     m_FileNameAndPath;
   char const*     m_StrFileNameAndPath = m_FileNameAndPath.c_str();
   PropertyBagInfo m_PropertyBagInfo {};
};

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>NotImplementedFns: overrides returning not-implementd</dd>
///<dt>Expected result</dt><dd>methods return DIA_E_NOT_IMPLEMENTED</dd>
TEST_F( UTPropertyBagFileSwitches, NotImplementedFns )
{
   PropertyBagFileSwitches propBag;

   std::vector<uint8_t> wantValVector;
   std::string          wantValString;

   ASSERT_EQ( DIA_E_NOT_IMPLEMENTED, propBag.getProperty( m_PropertyBagInfo, wantValVector ) );
   ASSERT_EQ( DIA_E_NOT_IMPLEMENTED, propBag.getProperty( m_PropertyBagInfo, wantValString ) );
   ASSERT_EQ( DIA_E_NOT_IMPLEMENTED, propBag.setProperty( m_PropertyBagInfo, wantValVector ) );
   ASSERT_EQ( DIA_E_NOT_IMPLEMENTED, propBag.setProperty( m_PropertyBagInfo, wantValString ) );
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>call get when file exists</dd>
///<dt>Expected result</dt><dd>methods return success, value 1</dd>
TEST_F( UTPropertyBagFileSwitches, ok_get_true )
{
   PropertyBagFileSwitches propBag;
   uint64_t                gotVal { 0u };
   std::vector<uint8_t>    emptyFileContent;

   writeFile( emptyFileContent );
   ASSERT_TRUE( doesFileExist() );

   ASSERT_EQ( DIA_SUCCESS, propBag.getProperty( m_PropertyBagInfo, gotVal ) );
   ASSERT_EQ( 1u, gotVal );
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>call get when file does not exist</dd>
///<dt>Expected result</dt><dd>methods return success, value 0</dd>
TEST_F( UTPropertyBagFileSwitches, ok_get_false )
{
   PropertyBagFileSwitches propBag;
   uint64_t                gotVal { 1u };

   removeFile();

   ASSERT_EQ( DIA_SUCCESS, propBag.getProperty( m_PropertyBagInfo, gotVal ) );
   ASSERT_EQ( 0u, gotVal );
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>call set(1) when file does not exist</dd>
///<dt>Expected result</dt><dd>methods return success, file gets created</dd>
TEST_F( UTPropertyBagFileSwitches, ok_set_true )
{
   PropertyBagFileSwitches propBag;
   uint64_t                wantVal { 1u };

   removeFile();

   ASSERT_FALSE( doesFileExist() );
   ASSERT_EQ( DIA_SUCCESS, propBag.setProperty( m_PropertyBagInfo, wantVal ) );
   ASSERT_TRUE( doesFileExist() );
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>call set(0) when file does exist</dd>
///<dt>Expected result</dt><dd>methods return success, file gets deleted</dd>
TEST_F( UTPropertyBagFileSwitches, ok_set_false )
{
   PropertyBagFileSwitches propBag;
   uint64_t                wantVal { 0u };
   std::vector<uint8_t>    emptyFileContent;

   writeFile( emptyFileContent );
   ASSERT_TRUE( doesFileExist() );

   ASSERT_EQ( DIA_SUCCESS, propBag.setProperty( m_PropertyBagInfo, wantVal ) );
   ASSERT_FALSE( doesFileExist() );
}

} // namespace props

} // namespace dia
