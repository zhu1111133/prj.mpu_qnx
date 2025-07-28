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

#include <dia_PropertyBagFile.h>
#include <dia_File.h>
#include <dia_UTHelpers.h>
#include <gtest/gtest.h>

#include <fstream>
#include <stdlib.h>
#include <limits.h>

using namespace ::testing;

namespace dia {

namespace props {

//-----------------------------------------------------------------------------

class UTPropertyBagFile
   : public ::testing::Test
{
public:

protected:
   virtual void SetUp( void ) override
   {
      DIA_TR_INF( "UTPropertyBagFile::SetUp" );

      m_PropKey         = 0u;
      m_FileNameAndPath = "tmpXXXXXX";
      int retCode { mkstemp( const_cast<char*>( m_FileNameAndPath.c_str() ) ) };

      ASSERT_TRUE( ( retCode > 0 ) ) << "mkstemp FAILED";
      close( retCode );
      m_StrFileNameAndPath  = m_FileNameAndPath.c_str();
      m_PropertyBagInfo[0u] = reinterpret_cast<uint64_t>( m_StrFileNameAndPath );

      ukernel::ut::setRawData( m_RawData100, 100u );
   }

   virtual void TearDown( void ) override
   {
      removeFile();
   }

   void writeFile( std::vector<uint8_t> f_data )
   {
      EXPECT_TRUE( ukernel::File::writeFile( m_StrFileNameAndPath, f_data ) );
   }

   void writeFile( std::string f_data )
   {
      EXPECT_TRUE( ukernel::File::writeFile( m_StrFileNameAndPath, f_data ) );
   }

   std::vector<uint8_t> readFile()
   {
      std::vector<uint8_t> data;

      EXPECT_TRUE( ukernel::File::readFile( m_StrFileNameAndPath, data ) );

      return data;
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
   UID                  m_PropKey = 0u;
   std::string          m_FileNameAndPath;
   char const*          m_StrFileNameAndPath = m_FileNameAndPath.c_str();
   std::vector<uint8_t> m_RawData100;
   PropertyBagInfo      m_PropertyBagInfo {};
};


//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>GetPropertyU64_OK</dd>
///<dt>Expected result</dt><dd>return success and provide correct value</dd>
TEST_F( UTPropertyBagFile, GetPropertyU64_OK )
{
   PropertyBagFile propBag;
   uint64_t        wantVal = 42u;
   std::string     wantValString { "42" };

   writeFile( wantValString );

   uint64_t gotVal { 0u };

   ASSERT_EQ( DIA_SUCCESS, propBag.getProperty( m_PropertyBagInfo, gotVal ) );

   //check content
   ASSERT_EQ( wantVal, gotVal );
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>GetPropertyU64_Err_InvalidFileContent</dd>
///<dt>Expected result</dt><dd>return failer and set value to 0</dd>
TEST_F( UTPropertyBagFile, GetPropertyU64_Err_InvalidFileContent )
{
   PropertyBagFile propBag;
   std::string     wantValInvalid { "not a number" };

   writeFile( wantValInvalid );

   uint64_t gotVal { 1u };

   ASSERT_NE( DIA_SUCCESS, propBag.getProperty( m_PropertyBagInfo, gotVal ) );

   //check content
   ASSERT_EQ( 0u, gotVal );
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>GetPropertyVector_OK</dd>
///<dt>Expected result</dt><dd>return success and provide correct value</dd>
TEST_F( UTPropertyBagFile, GetPropertyVector_OK )
{
   PropertyBagFile      propBag;
   std::vector<uint8_t> wantData = m_RawData100;

   writeFile( wantData );

   std::vector<uint8_t> gotData;

   ASSERT_EQ( DIA_SUCCESS, propBag.getProperty( m_PropertyBagInfo, gotData ) );

   //check content
   ASSERT_TRUE( ukernel::ut::checkVectors( wantData, gotData ) );
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>GetPropertyString_OK</dd>
///<dt>Expected result</dt><dd>return success and provide correct value</dd>
TEST_F( UTPropertyBagFile, GetPropertyString_OK )
{
   PropertyBagFile propBag;
   std::string     wantString { "Hello World" };

   writeFile( wantString );
   std::string gotString;

   ASSERT_EQ( DIA_SUCCESS, propBag.getProperty( m_PropertyBagInfo, gotString ) );

   //check content
   ASSERT_EQ( wantString, gotString );
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>GetPropertyString_FixedReadLen_OK</dd>
///<dt>Expected result</dt><dd>return success and provide correct value</dd>
TEST_F( UTPropertyBagFile, GetPropertyString_FixedReadLen_OK )
{
   PropertyBagFile propBag;
   std::string     wantString { "Hello World" };

   writeFile( wantString );
   wantString           = "Hello";
   m_PropertyBagInfo[2] = (uint64_t) wantString.size();

   std::string gotString;

   ASSERT_EQ( DIA_SUCCESS, propBag.getProperty( m_PropertyBagInfo, gotString ) );

   //check content
   ASSERT_EQ( wantString, gotString );
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>GetProperty_Err_NotExistingFile (for all 3 types)</dd>
///<dt>Expected result</dt><dd>return failure and provide cleared value or 0</dd>
TEST_F( UTPropertyBagFile, GetProperty_Err_NotExistingFile )
{
   PropertyBagFile      propBag;
   uint64_t             wantU64 { 0u };
   std::vector<uint8_t> wantVector;
   std::string          wantString;

   removeFile();

   uint64_t             gotU64 { 1u };
   std::vector<uint8_t> gotVector { 1u, 2u, 3u };
   std::string          gotString { "Invalid" };

   ASSERT_NE( DIA_SUCCESS, propBag.getProperty( m_PropertyBagInfo, gotU64 ) );
   ASSERT_NE( DIA_SUCCESS, propBag.getProperty( m_PropertyBagInfo, gotVector ) );
   ASSERT_NE( DIA_SUCCESS, propBag.getProperty( m_PropertyBagInfo, gotString ) );

   //check content
   ASSERT_EQ( wantU64, gotU64 );
   ASSERT_TRUE( ukernel::ut::checkVectors( wantVector, gotVector ) );
   ASSERT_EQ( wantString, gotString );
}


//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>SetPropertyU64_OK</dd>
///<dt>Expected result</dt><dd>return success and write file correctly</dd>
TEST_F( UTPropertyBagFile, SetPropertyU64_OK )
{
   PropertyBagFile propBag;
   uint64_t        wantData    = 100u;
   std::string     wantDataStr = "100";

   removeFile();
   ASSERT_EQ( DIA_SUCCESS, propBag.setProperty( m_PropertyBagInfo, wantData ) );

   std::vector<uint8_t> gotData = readFile();

   ASSERT_EQ( (size_t) 3u, gotData.size() );
   ASSERT_EQ( '1', gotData[0u] );
   ASSERT_EQ( '0', gotData[1u] );
   ASSERT_EQ( '0', gotData[2u] );
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>SetPropertyVector_OK</dd>
///<dt>Expected result</dt><dd>return success and write file correctly</dd>
TEST_F( UTPropertyBagFile, SetPropertyVector_OK )
{
   PropertyBagFile      propBag;
   std::vector<uint8_t> wantData = m_RawData100;

   removeFile();
   ASSERT_EQ( DIA_SUCCESS, propBag.setProperty( m_PropertyBagInfo, wantData ) );

   std::vector<uint8_t> gotData = readFile();

   ASSERT_TRUE( doesFileExist() );
   ASSERT_TRUE( ukernel::ut::checkVectors( wantData, gotData ) );
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>SetPropertyString_OK</dd>
///<dt>Expected result</dt><dd>return success and write file correctly</dd>
TEST_F( UTPropertyBagFile, SetPropertyString_OK )
{
   PropertyBagFile propBag;
   std::string     wantString { "Hello World" };

   removeFile();
   ASSERT_EQ( DIA_SUCCESS, propBag.setProperty( m_PropertyBagInfo, wantString ) );

   ASSERT_TRUE( doesFileExist() );
   std::vector<uint8_t> gotVector = readFile();

   ASSERT_EQ( wantString.size(), gotVector.size() );
   std::string gotString;

   gotString.resize( gotVector.size() );
   memcpy( &gotString[0u], gotVector.data(), gotString.size() );
   DIA_TR_INF( "wantString=%s", wantString.c_str() );
   DIA_TR_INF( "gotString=%s", gotString.c_str() );
   ASSERT_TRUE( wantString == gotString );
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>SetProperty_ErrPermission</dd>
///<dt>Expected result</dt><dd>return failure</dd>
TEST_F( UTPropertyBagFile, DISABLED_SetProperty_ErrPermission )
{
   PropertyBagFile      propBag;
   uint64_t             wantDataU64    = 42u;
   std::vector<uint8_t> wantDataVector = m_RawData100;
   std::string          wantDataString = "Hello Word";

   writeFile( wantDataVector );

   ukernel::File testFile( m_StrFileNameAndPath );

   testFile.changeMode( ukernel::DIA_C_FILE_MODE_USER_R );

   ASSERT_NE( DIA_SUCCESS, propBag.setProperty( m_PropertyBagInfo, wantDataU64 ) );
   ASSERT_NE( DIA_SUCCESS, propBag.setProperty( m_PropertyBagInfo, wantDataVector ) );
   ASSERT_NE( DIA_SUCCESS, propBag.setProperty( m_PropertyBagInfo, wantDataString ) );
}

} // namespace props

} // namespace dia
