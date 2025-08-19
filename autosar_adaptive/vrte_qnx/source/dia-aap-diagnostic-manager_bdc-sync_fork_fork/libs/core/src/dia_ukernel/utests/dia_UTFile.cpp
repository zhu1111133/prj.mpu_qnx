/*!
 * \file
 *
 * \brief      UT for File Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_File.h>

// 3rd library headers
#include <grp.h>
#include "gtest/gtest.h"

// C++ standard library headers
#include <limits>
#include <iostream>
#include <cstdio>
#include <string>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>


namespace dia {

namespace ukernel {

class UTFile
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   //! Get current Time and Data -- %Y-%m-%d-%X
   std::string currentTimeData()
   {
      auto now       = std::chrono::system_clock::now();
      auto in_time_t = std::chrono::system_clock::to_time_t( now );

      std::stringstream ss;

      ss << std::put_time( std::localtime( &in_time_t ), "%Y-%m-%d-%X" );

      return ss.str();
   }

   std::shared_ptr<File> m_TestObj { nullptr };
   std::string           m_TestObjName { "" };
   std::string           m_ValidGroupName { "" };
};

// ------------------------------------------------------------------------------------------------

void UTFile::SetUp()
{
   m_TestObjName = "file_" + currentTimeData() + ".txt";
   m_TestObj     = std::make_shared<File>( m_TestObjName );
   ASSERT_NE( nullptr, m_TestObj );
   auto euid = geteuid();

   if( 0U == euid )
   {
      m_ValidGroupName = "root";
   }
   else
   {
      DIA_TR_INF( "Running as non-root" );
      m_ValidGroupName = std::string( getenv( "USER" ) );
   }
   DIA_TR_INF( "m_TestGroupName = %s", m_ValidGroupName.c_str() );
}

// ------------------------------------------------------------------------------------------------

void UTFile::TearDown()
{
   // remove file to ensure created file is be deleted.
   m_TestObj->remove();
   m_TestObj = nullptr;
}

// ------------------------------------------------------------------------------------------------
// This test could fail if you have your repository on a vmshare directory.
// In this case it could happen that the created temporary file could not
// be deleted from your hard disk. You have to delete it manually.
// Seems to be a problem with Windows File sharing.
TEST_F( UTFile, getSize_FileExists )
{
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->create() );

   std::string text( "x" );

   std::string command( "echo " );

   command += text;
   command += " > ";
   command += m_TestObj->getFileName();
   DIA_TR_INF( "Executing command: %s", command.c_str() );

   int ret { system( command.c_str() ) };

   if( 0 != ret )
   {
      DIA_TR_INF( "system returned 0x%08X", ret );
   }

   if( WIFEXITED( ret ) )
   {
      DIA_TR_INF( "system returned normally with value %d", WEXITSTATUS( ret ) );
   }

   EXPECT_EQ( 0, ret ) << "Executing of command '" << command << "' was unsuccessful.";
   EXPECT_EQ( text.length() + 1, m_TestObj->getSize() ); // echo changes text length
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->remove() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTFile, getSize_FileDoesntExists )
{
   EXPECT_EQ( std::numeric_limits<uint32_t>::max(), m_TestObj->getSize() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTFile, openNonExistingFile )
{
   EXPECT_EQ( DIA_E_FILE_OPEN_FAILED, m_TestObj->open( "" ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTFile, closeNonExistingFile )
{
   EXPECT_EQ( DIA_FAILED, m_TestObj->close() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTFile, createAndRemove )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->create() );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->remove() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test getLine function with parameter as string and with mFd as nullptr
///
/// Expected result:
///    return DIA_E_INVALID_FILE_HANDLE.
TEST_F( UTFile, getLineStringWithFileDescriptorAsNullptr )
{
   std::string line;

   EXPECT_EQ( DIA_E_INVALID_FILE_HANDLE, m_TestObj->getLine( line ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test getLine function with parameter as string and with ValidFiles
///
/// Expected result:
///    line context is read out correctly
TEST_F( UTFile, getLineStringWithValidFiles )
{
   std::string text( "\"xxyy\naabb\"" );
   char        ctmp[] { "tempXXXXXX" };
   int32_t     mkstempReturn { mkstemp( ctmp ) };

   close( mkstempReturn );
   // mkstemp returns the filehandle ID in case of success
   // and -1 in case of error. So any value >= 0 is fine.
   EXPECT_GE( mkstempReturn, 0 );
   std::string tmpName( ctmp );

   DIA_TR_INF( "File name is '%s'.", tmpName.c_str() );

   std::string command( "echo " );

   command += text;
   command += " > ";
   command += tmpName;
   DIA_TR_INF( "Executing command: %s", command.c_str() );
   int ret { system( command.c_str() ) };

   if( 0 != ret )
   {
      DIA_TR_INF( "system returned 0x%08X", ret );
   }
   auto newTestObj_up = std::make_unique<File>( tmpName.c_str() );

   ASSERT_NE( nullptr, newTestObj_up );

   EXPECT_EQ( DIA_SUCCESS, newTestObj_up->open( "r" ) );
   std::string line;

   EXPECT_EQ( DIA_SUCCESS, newTestObj_up->getLine( line ) );
   std::string expectString( "xxyy\n" );

   EXPECT_EQ( expectString, line );
   newTestObj_up->close();
   int errCodeRemove = remove( tmpName.c_str() );

   EXPECT_EQ( 0, errCodeRemove ) << "File " << tmpName << "has not been deleted." << std::endl;
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test getLine function with 3 parameter and with Bufferpointer is nullptr
///
/// Expected result:
///    return DIA_E_INVALID_POINTER.
TEST_F( UTFile, getLineBufferWithBufferpointerAsNullptr )
{
   char*                     buffer_p { nullptr };
   int32_t                   bufferSize { 5000 };
   std::unique_ptr<uint32_t> lenReadStr_up { std::make_unique<uint32_t>() };

   EXPECT_EQ( DIA_E_INVALID_POINTER, m_TestObj->getLine( buffer_p, bufferSize, lenReadStr_up.get() ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test getLine function with 3 parameter and with LenReadStrPointer is nullptr
///
/// Expected result:
///    return DIA_E_INVALID_LENGTH.
TEST_F( UTFile, getLineBufferWithLenReadStrPointerAsNullptr )
{
   char                      buffer[5000] { 0 };
   char*                     buffer_p = &buffer[0];
   int32_t                   bufferSize { 5000 };
   std::unique_ptr<uint32_t> lenReadStr_up { nullptr };

   EXPECT_EQ( DIA_E_INVALID_LENGTH, m_TestObj->getLine( buffer_p, bufferSize, lenReadStr_up.get() ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test getLine function with 3 parameter and with InvalidFileHandle
///
/// Expected result:
///    return DIA_E_INVALID_FILE_HANDLE.
TEST_F( UTFile, getLineBufferWithInvalidFileHandle )
{
   char                      buffer[5000] { 0 };
   char*                     buffer_p = &buffer[0];
   int32_t                   bufferSize { 5000 };
   std::unique_ptr<uint32_t> lenReadStr_up { std::make_unique<uint32_t>() };

   EXPECT_EQ( DIA_E_INVALID_FILE_HANDLE, m_TestObj->getLine( buffer_p, bufferSize, lenReadStr_up.get() ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test getLine function with 3 parameter succeed
///
/// Expected result:
///    line number is read out correctly.
TEST_F( UTFile, getLineBufferSucceed )
{
   char                      buffer[5000] { 0 };
   char*                     buffer_p = &buffer[0];
   int32_t                   bufferSize { 5000 };
   std::unique_ptr<uint32_t> lenReadStr_up { std::make_unique<uint32_t>() };
   std::string               text( "\"xxyy\naabb\"" );
   char                      ctmp[] { "tempXXXXXX" };
   int32_t                   mkstempReturn { mkstemp( ctmp ) };

   close( mkstempReturn );
   // mkstemp returns the filehandle ID in case of success
   // and -1 in case of error. So any value >= 0 is fine.
   EXPECT_GE( mkstempReturn, 0 );
   std::string tmpName( ctmp );

   DIA_TR_INF( "File name is '%s'.", tmpName.c_str() );

   std::string command( "echo " );

   command += text;
   command += " > ";
   command += tmpName;
   DIA_TR_INF( "Executing command: %s", command.c_str() );
   int ret { system( command.c_str() ) };

   if( 0 != ret )
   {
      DIA_TR_INF( "system returned 0x%08X", ret );
   }

   auto newTestObj_up = std::make_unique<File>( tmpName.c_str() );

   ASSERT_NE( nullptr, newTestObj_up );

   EXPECT_EQ( DIA_SUCCESS, newTestObj_up->open( "r" ) );
   EXPECT_EQ( DIA_SUCCESS, newTestObj_up->getLine( buffer_p, bufferSize, lenReadStr_up.get() ) );
   EXPECT_EQ( 5, *lenReadStr_up );

   newTestObj_up->close();
   int errCodeRemove { remove( tmpName.c_str() ) };

   EXPECT_EQ( 0, errCodeRemove ) << "File " << tmpName << "has not been deleted." << std::endl;
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test writeLine function
///
/// Expected result:
///    line content is correctly written.
TEST_F( UTFile, writeLine )
{
   char    ctmp[]        = "tempXXXXXX";
   int32_t mkstempReturn = mkstemp( ctmp );

   close( mkstempReturn );
   // mkstemp returns the filehandle ID in case of success
   // and -1 in case of error. So any value >= 0 is fine.
   EXPECT_GE( mkstempReturn, 0 );
   std::string tmpName( ctmp );

   DIA_TR_INF( "File name is '%s'.", tmpName.c_str() );
   std::string line1 { "Test" };
   auto        newTestObj_up = std::make_unique<File>( tmpName.c_str() );

   ASSERT_NE( nullptr, newTestObj_up );

   EXPECT_EQ( DIA_SUCCESS, newTestObj_up->open( "w" ) );
   EXPECT_EQ( DIA_SUCCESS, newTestObj_up->writeLine( line1.c_str() ) );
   newTestObj_up->close();
   //Read the line content out to check whether it is the same with the writline.
   EXPECT_EQ( DIA_SUCCESS, newTestObj_up->open( "r" ) );
   std::string line2;

   EXPECT_EQ( DIA_SUCCESS, newTestObj_up->getLine( line2 ) );
   std::string expectString( "Test\n" );

   EXPECT_EQ( expectString, line2 );

   newTestObj_up->close();
   int errCodeRemove = remove( tmpName.c_str() );

   EXPECT_EQ( 0, errCodeRemove ) << "File " << tmpName << "has not been deleted." << std::endl;
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test endOfFile function
///
/// Expected result:
///    correct endOfFile info is given.
TEST_F( UTFile, endOfFile )
{
   std::string text( "\"xxyy\"" );
   char        ctmp[]        = "tempXXXXXX";
   int32_t     mkstempReturn = mkstemp( ctmp );

   close( mkstempReturn );
   // mkstemp returns the filehandle ID in case of success
   // and -1 in case of error. So any value >= 0 is fine.
   EXPECT_GE( mkstempReturn, 0 );
   std::string tmpName( ctmp );

   DIA_TR_INF( "File name is '%s'.", tmpName.c_str() );

   std::string command( "echo " );

   command += text;
   command += " > ";
   command += tmpName;
   DIA_TR_INF( "Executing command: %s", command.c_str() );
   int ret { system( command.c_str() ) };

   if( 0 != ret )
   {
      DIA_TR_INF( "system returned 0x%08X", ret );
   }

   auto newTestObj_up = std::make_unique<File>( tmpName.c_str() );

   ASSERT_NE( nullptr, newTestObj_up );
   EXPECT_EQ( DIA_SUCCESS, newTestObj_up->open( "r" ) );

   std::string line;

   EXPECT_EQ( DIA_SUCCESS, newTestObj_up->getLine( line ) );
   EXPECT_EQ( false, newTestObj_up->endOfFile() );
   EXPECT_EQ( DIA_FAILED, newTestObj_up->getLine( line ) );
   EXPECT_EQ( true, newTestObj_up->endOfFile() );
   newTestObj_up->close();
   int errCodeRemove { remove( tmpName.c_str() ) };

   EXPECT_EQ( 0, errCodeRemove ) << "File " << tmpName << "has not been deleted." << std::endl;
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test setGroupByName function with EmptyFileName
///
/// Expected result:
///    return DIA_E_INVALID_FILE_HANDLE.
TEST_F( UTFile, setGroupByNameWithEmptyFileName )
{
   const char* groupName = "INVALID";

   EXPECT_EQ( DIA_E_INVALID_FILE_HANDLE, m_TestObj->setGroupByName( groupName ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test setGroupByName function with invalid groupName
///
/// Expected result:
///    return DIA_FAILED.
TEST_F( UTFile, setGroupByNameWithInvalidGroupName )
{
   char    ctmp[] { "tempXXXXXX" };
   int32_t mkstempReturn { mkstemp( ctmp ) };

   close( mkstempReturn );
   // mkstemp returns the filehandle ID in case of success
   // and -1 in case of error. So any value >= 0 is fine.
   EXPECT_GE( mkstempReturn, 0 );
   std::string tmpName( ctmp );

   DIA_TR_INF( "File name is '%s'.", tmpName.c_str() );
   auto newTestObj_up = std::make_unique<File>( tmpName.c_str() );

   ASSERT_NE( nullptr, newTestObj_up );

   EXPECT_EQ( DIA_SUCCESS, newTestObj_up->open( "r" ) );
   const char* groupName { "INVALID" };

   EXPECT_EQ( DIA_FAILED, newTestObj_up->setGroupByName( groupName ) );
   newTestObj_up->close();
   int errCodeRemove { remove( tmpName.c_str() ) };

   EXPECT_EQ( 0, errCodeRemove ) << "File " << tmpName << "has not been deleted." << std::endl;
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test setGroupByName function with valid groupName
///
/// Expected result:
///    return DIA_SUCCESS.
TEST_F( UTFile, setGroupByNameWithValidGroupName )
{
   char    ctmp[] { "tempXXXXXX" };
   int32_t mkstempReturn { mkstemp( ctmp ) };

   close( mkstempReturn );
   // mkstemp returns the filehandle ID in case of success
   // and -1 in case of error. So any value >= 0 is fine.
   EXPECT_GE( mkstempReturn, 0 );
   std::string tmpName( ctmp );

   DIA_TR_INF( "File name is '%s'.", tmpName.c_str() );
   auto newTestObj_up = std::make_unique<File>( tmpName.c_str() );

   ASSERT_NE( nullptr, newTestObj_up );

   EXPECT_EQ( DIA_SUCCESS, newTestObj_up->open( "r" ) );

   std::string groupName { m_ValidGroupName };

   EXPECT_EQ( DIA_SUCCESS, newTestObj_up->setGroupByName( groupName.c_str() ) );
   newTestObj_up->close();
   int errCodeRemove { remove( tmpName.c_str() ) };

   EXPECT_EQ( 0, errCodeRemove ) << "File " << tmpName << "has not been deleted." << std::endl;
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test setGroupByID function with empty fileName
///
/// Expected result:
///    return DIA_E_INVALID_FILE_HANDLE.
TEST_F( UTFile, setGroupByIDWithEmptyFileName )
{
   uint32_t groupID { 1234U };

   EXPECT_EQ( DIA_E_INVALID_FILE_HANDLE, m_TestObj->setGroupByID( groupID ) );
}

/// Description:
///    test setGroupByID function with non empty fileName
///
/// Expected result:
///    return DIA_SUCCESS.
TEST_F( UTFile, setGroupByNameWithNonEmptyFileName )
{
   char    ctmp[] { "tempXXXXXX" };
   int32_t mkstempReturn { mkstemp( ctmp ) };

   close( mkstempReturn );
   // mkstemp returns the filehandle ID in case of success
   // and -1 in case of error. So any value >= 0 is fine.
   EXPECT_GE( mkstempReturn, 0 );
   std::string tmpName( ctmp );

   DIA_TR_INF( "File name is '%s'.", tmpName.c_str() );
   auto newTestObj_up = std::make_unique<File>( tmpName.c_str() );

   ASSERT_NE( nullptr, newTestObj_up );

   EXPECT_EQ( DIA_SUCCESS, newTestObj_up->open( "r" ) );
   uint32_t groupID { static_cast<uint32_t>( getgid() ) };

   EXPECT_EQ( DIA_SUCCESS, newTestObj_up->setGroupByID( groupID ) );
   newTestObj_up->close();
   int errCodeRemove { remove( tmpName.c_str() ) };

   EXPECT_EQ( 0, errCodeRemove ) << "File " << tmpName << "has not been deleted." << std::endl;
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test changeMode function with empty fileName
///
/// Expected result:
///    return DIA_E_INVALID_FILE_HANDLE.
TEST_F( UTFile, changeModeWithEmptyFileName )
{
   dia_FileMode fileMode { DIA_C_FILE_MODE_OTHER_W };

   EXPECT_EQ( DIA_E_INVALID_FILE_HANDLE, m_TestObj->changeMode( fileMode ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    test changeMode function with non empty fileName
///
/// Expected result:
///    return DIA_SUCCESS.
TEST_F( UTFile, changeModeWithNonEmptyFileName )
{
   char    ctmp[] { "tempXXXXXX" };
   int32_t mkstempReturn { mkstemp( ctmp ) };

   close( mkstempReturn );
   // mkstemp returns the filehandle ID in case of success
   // and -1 in case of error. So any value >= 0 is fine.
   EXPECT_GE( mkstempReturn, 0 );
   std::string tmpName( ctmp );

   DIA_TR_INF( "File name is '%s'.", tmpName.c_str() );
   auto newTestObj_up = std::make_unique<File>( tmpName.c_str() );

   ASSERT_NE( nullptr, newTestObj_up );

   EXPECT_EQ( DIA_SUCCESS, newTestObj_up->open( "r+" ) );
   dia_FileMode fileMode { DIA_C_FILE_MODE_OTHER_W };

   EXPECT_EQ( DIA_SUCCESS, newTestObj_up->changeMode( fileMode ) );
   newTestObj_up->close();
   int errCodeRemove { remove( tmpName.c_str() ) };

   EXPECT_EQ( 0, errCodeRemove ) << "File " << tmpName << "has not been deleted." << std::endl;
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    get directory name of the file
///
/// Expected result:
///    the director-portion of getFileName().
TEST_F( UTFile, getDirName )
{
   File tmpFile { "/my/direcectory/name.txt" };

   EXPECT_EQ( std::string{ "/my/direcectory" }, tmpFile.getDirName() );

   File tmpFile2 { "name.txt" };

   EXPECT_EQ( std::string{ "" }, tmpFile2.getDirName() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    get name of the file without path
///
/// Expected result:
///    the file-name without director-portion.
TEST_F( UTFile, getFileNameWithoutPath )
{
   File tmpFile { "/my/direcectory/name.txt" };

   EXPECT_EQ( std::string{ "name.txt" }, tmpFile.getFileNameWithoutPath() );

   File tmpFile1 { "/my/direcectory/name" };

   EXPECT_EQ( std::string{ "name" }, tmpFile1.getFileNameWithoutPath() );

   File tmpFile2 { "name" };

   EXPECT_EQ( std::string{ "name" }, tmpFile2.getFileNameWithoutPath() );

   File tmpFile3 { "/name" };

   EXPECT_EQ( std::string{ "name" }, tmpFile3.getFileNameWithoutPath() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    get name of the file without path and extension
///
/// Expected result:
///    the file-name without directory-portion and extension.
TEST_F( UTFile, getBaseName )
{
   File tmpFile { "/my/direcectory/name.txt" };

   EXPECT_EQ( std::string{ "name" }, tmpFile.getBaseName() );

   File tmpFile1 { "/my/direcectory/name" };

   EXPECT_EQ( std::string{ "name" }, tmpFile1.getBaseName() );

   File tmpFile2 { "name" };

   EXPECT_EQ( std::string{ "name" }, tmpFile2.getBaseName() );

   File tmpFile3 { "name.txt" };

   EXPECT_EQ( std::string{ "name" }, tmpFile3.getBaseName() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    get extension of the file
///
/// Expected result:
///    the extension of the file
TEST_F( UTFile, getExtension )
{
   File tmpFile { "/my/direcectory/name.txt" };

   EXPECT_EQ( std::string{ ".txt" }, tmpFile.getExtension() );

   File tmpFile1 { "/my/direcectory/name" };

   EXPECT_EQ( std::string{ "" }, tmpFile1.getExtension() );

   File tmpFile2 { "name.txt" };

   EXPECT_EQ( std::string{ ".txt" }, tmpFile2.getExtension() );

   File tmpFile3 { "/name.txt" };

   EXPECT_EQ( std::string{ ".txt" }, tmpFile3.getExtension() );

   File tmpFile4 { "/name" };

   EXPECT_EQ( std::string{ "" }, tmpFile4.getExtension() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    read a chunk of data from a specific position in a text file
///
/// Expected result:
///    return DIA_SUCCESS for passed condition
///    return DIA_FAILED for failed condition
TEST_F( UTFile, readChunkData )
{
   std::string text( "\"The text file content to verify readChunkData...xxyy\nThe second line data in text file...\"" );
   char        ctmp[] { "tempXXXXXX" };
   int32_t     mkstempReturn { mkstemp( ctmp ) };

   close( mkstempReturn );
   // mkstemp returns the filehandle ID in case of success
   // and -1 in case of error. So any value >= 0 is fine.
   EXPECT_GE( mkstempReturn, 0 );
   std::string tmpName( ctmp );

   DIA_TR_INF( "File name is '%s'.", tmpName.c_str() );

   std::string command( "echo " );

   command += text;
   command += " > ";
   command += tmpName;

   DIA_TR_INF( "Executing command: %s", command.c_str() );
   int ret { system( command.c_str() ) };

   if( 0 != ret )
   {
      DIA_TR_INF( "system returned 0x%08X", ret );
   }

   auto newTestObj_up = std::make_unique<File>( tmpName.c_str() );

   ASSERT_NE( nullptr, newTestObj_up );

   int startPoint { 4 };
   int startPoint_fail_1 { -5 };
   int startPoint_fail_2 { 9 };
   int endPoint { 8 };
   int endPoint_fail1 { 31337 };

   std::string data;

   EXPECT_EQ( DIA_SUCCESS, newTestObj_up->readChunkData( startPoint, endPoint, data ) );
   EXPECT_STREQ( "text", data.c_str() );
   EXPECT_EQ( DIA_FAILED, newTestObj_up->readChunkData( startPoint_fail_1, endPoint, data ) );
   EXPECT_EQ( DIA_FAILED, newTestObj_up->readChunkData( startPoint_fail_2, endPoint, data ) );
   EXPECT_EQ( DIA_FAILED, newTestObj_up->readChunkData( startPoint, endPoint_fail1, data ) );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of ~File() for the case that isOpen() returns true.
TEST_F( UTFile, destructor )
{
   auto testObjName = "file_" + currentTimeData() + "_1.txt";
   auto testObj     = std::make_shared<File>( m_TestObjName );

   ASSERT_EQ( DIA_SUCCESS, testObj->create() );
   ASSERT_EQ( DIA_SUCCESS, testObj->open( "w" ) );
   EXPECT_TRUE( testObj->isOpen() );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of File::create() for the case that m_filePathName is empty.
TEST_F( UTFile, test_createWithEmptyFilePathName )
{
   auto testObj = std::make_shared<File>( "" );

   ASSERT_EQ( DIA_FAILED, testObj->create() );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of File::rawRead(uint8_t* f_data_p, size_t* f_dataLength_p) for the case that mFd is nullptr.
TEST_F( UTFile, test_rawReadWith_mFd_nullptr )
{
   size_t   bufferSize { 100U };
   uint8_t* buffer_p { new uint8_t [bufferSize]() };

   EXPECT_EQ( DIA_E_INVALID_FILE_HANDLE, m_TestObj->rawRead( buffer_p, &bufferSize ) );

   delete buffer_p;
   buffer_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of File::rawRead(uint8_t* f_data_p, size_t* f_dataLength_p) for the case that f_dataLength_p is nullptr.
TEST_F( UTFile, test_rawReadWithNullptr_f_dataLength_p_nullptr )
{
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->create() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->open( "w" ) );
   ASSERT_TRUE( m_TestObj->isOpen() );

   size_t   bufferSize { 100U };
   uint8_t* buffer_p { new uint8_t [bufferSize]() };

   EXPECT_EQ( DIA_E_INVALID_LENGTH, m_TestObj->rawRead( buffer_p, nullptr ) );

   delete buffer_p;
   buffer_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of File::rawRead(uint8_t* f_data_p, size_t* f_dataLength_p) for the case that f_data_p is nullptr.
TEST_F( UTFile, test_rawReadWithNullptr_f_data_p_nullptr )
{
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->create() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->open( "w" ) );
   ASSERT_TRUE( m_TestObj->isOpen() );

   size_t bufferSize { 100U };

   EXPECT_EQ( DIA_E_INVALID_POINTER, m_TestObj->rawRead( nullptr, &bufferSize ) );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of File::rawRead(uint8_t* f_data_p, size_t* f_dataLength_p) for the case that f_dataLength_p points to 0.
TEST_F( UTFile, test_rawReadWithNullptr_f_dataLength_pointing_to_0 )
{
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->create() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->open( "w" ) );
   ASSERT_TRUE( m_TestObj->isOpen() );

   size_t   bufferSize { 0U };
   uint8_t* buffer_p { new uint8_t [10U]() };

   EXPECT_EQ( DIA_FAILED, m_TestObj->rawRead( buffer_p, &bufferSize ) );

   delete buffer_p;
   buffer_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of rawRead( std::vector<uint8_t>& f_data ) for the case that mFd is nullptr.
TEST_F( UTFile, test_rawReadWith_mFd_nullptr_vector )
{
   std::vector<uint8_t> buffer {};

   EXPECT_EQ( DIA_FAILED, m_TestObj->rawRead( buffer ) );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of File::writeLine( char const* f_line_p ) for the case that mFd is nullptr.
TEST_F( UTFile, test_writeLineWith_mFd_nullptr )
{
   EXPECT_EQ( DIA_FAILED, m_TestObj->writeLine( "test" ) );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of rawWrite( uint8_t const* const f_data_p, size_t* const f_dataLength_p ) for the case that mFd is nullptr.
TEST_F( UTFile, test_rawWriteWith_mFd_nullptr )
{
   size_t   bufferSize { 100U };
   uint8_t* buffer_p { new uint8_t [bufferSize]() };

   EXPECT_EQ( DIA_E_INVALID_FILE_HANDLE, m_TestObj->rawWrite( buffer_p, &bufferSize ) );

   delete buffer_p;
   buffer_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of rawWrite( uint8_t const* const f_data_p, size_t* const f_dataLength_p ) for the case that f_dataLength_p is nullptr.
TEST_F( UTFile, test_rawWriteWithNullptr_f_dataLength_p_nullptr )
{
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->create() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->open( "w" ) );
   ASSERT_TRUE( m_TestObj->isOpen() );

   size_t   bufferSize { 100U };
   uint8_t* buffer_p { new uint8_t [bufferSize]() };

   EXPECT_EQ( DIA_E_INVALID_LENGTH, m_TestObj->rawWrite( buffer_p, nullptr ) );

   delete buffer_p;
   buffer_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of rawWrite( uint8_t const* const f_data_p, size_t* const f_dataLength_p ) for the case that f_dataLength_p points to 0 length.
TEST_F( UTFile, test_rawWriteWithNullptr_f_dataLength_pointingTo0 )
{
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->create() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->open( "w" ) );
   ASSERT_TRUE( m_TestObj->isOpen() );

   size_t  bufferSize { 0U };
   uint8_t buffer[10U] { 0U };

   EXPECT_EQ( DIA_FAILED, m_TestObj->rawWrite( buffer, &bufferSize ) );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of rawWrite( uint8_t const* const f_data_p, size_t* const f_dataLength_p ) for the case that f_data_p is nullptr.
TEST_F( UTFile, test_rawWriteWithNullptr_f_data_p_nullptr )
{
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->create() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->open( "w" ) );
   ASSERT_TRUE( m_TestObj->isOpen() );

   size_t bufferSize { 100U };

   EXPECT_EQ( DIA_E_INVALID_POINTER, m_TestObj->rawWrite( nullptr, &bufferSize ) );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of endOfFile() for the case that mFd is nullptr.
TEST_F( UTFile, test_endOfFileWith_mFd_nullptr )
{
   EXPECT_TRUE( m_TestObj->endOfFile() );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of readFile( char const* f_name_p, std::vector<uint8_t>& f_data ) for the case that f_name_p is nullptr.
TEST_F( UTFile, test_readFileWithNullptr_f_name_p_nullptr )
{
   std::vector<uint8_t> buffer {};

   EXPECT_FALSE( m_TestObj->readFile( nullptr, buffer ) );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of writeFile( char const* f_name_p, uint8_t const* f_data_p, size_t f_numBytes ) for the case that f_name_p is nullptr.
TEST_F( UTFile, test_writeFileWithNullptr_f_name_p_nullptr )
{
   EXPECT_FALSE( m_TestObj->writeFile( nullptr, nullptr, 0 ) );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of writeFile( char const* f_name_p, uint8_t const* f_data_p, size_t f_numBytes ) for the case that f_data_p is nullptr.
TEST_F( UTFile, test_writeFileWithNullptr_f_data_p_nullptr )
{
   char const* f_name_p { "test.txt" };

   EXPECT_FALSE( m_TestObj->writeFile( f_name_p, nullptr, 10U ) );
}

} // namespace ukernel

} // namespace dia
