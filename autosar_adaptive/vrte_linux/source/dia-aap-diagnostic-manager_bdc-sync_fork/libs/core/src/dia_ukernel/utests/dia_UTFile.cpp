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
 * \copyright  (c) 2018 Robert Bosch GmbH. All rights reserved.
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

//-----------------------------------------------------------------------------

void UTFile::SetUp()
{
   m_TestObjName = "file_" + currentTimeData() + ".txt";
   m_TestObj     = std::make_shared<File>( m_TestObjName );
   auto euid = geteuid();

   if( 0 == euid )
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

//-----------------------------------------------------------------------------

void UTFile::TearDown()
{
   // remove file to ensure created file is be deleted.
   m_TestObj->remove();
   m_TestObj = nullptr;
}

//-----------------------------------------------------------------------------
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

   int ret = system( command.c_str() );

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

//-----------------------------------------------------------------------------

TEST_F( UTFile, getSize_FileDoesntExists )
{
   EXPECT_EQ( std::numeric_limits<uint32_t>::max(), m_TestObj->getSize() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFile, openNonExistingFile )
{
   EXPECT_EQ( DIA_E_FILE_OPEN_FAILED, m_TestObj->open( "" ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTFile, closeNonExistingFile )
{
   EXPECT_EQ( DIA_FAILED, m_TestObj->close() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFile, createAndRemove )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->create() );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->remove() );
}

/// Description:
///    test getLine function with parameter as string and with mFd as nullptr
///
/// Expected result:
///    return DIA_E_INVALID_FILE_HANDLE.
TEST_F( UTFile, getLineStringWithFiledescriptorAsNullptr )
{
   std::string Line;

   EXPECT_EQ( DIA_E_INVALID_FILE_HANDLE, m_TestObj->getLine( Line ) );
}

/// Description:
///    test getLine function with parameter as string and with ValidFiles
///
/// Expected result:
///    line context is read out correctly
TEST_F( UTFile, getLineStringWithValidFiles )
{
   std::string text( "\"xxyy\naabb\"" );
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
   int ret = system( command.c_str() );

   if( 0 != ret )
   {
      DIA_TR_INF( "system returned 0x%08X", ret );
   }
   std::unique_ptr<File> uNewTestObjPtr = std::make_unique<File>( tmpName.c_str() );

   EXPECT_EQ( DIA_SUCCESS, uNewTestObjPtr->open( "r" ) );
   std::string Line;

   EXPECT_EQ( DIA_SUCCESS, uNewTestObjPtr->getLine( Line ) );
   std::string expectString( "xxyy\n" );

   EXPECT_EQ( expectString, Line );
   uNewTestObjPtr->close();
   int errCodeRemove = remove( tmpName.c_str() );

   EXPECT_EQ( 0, errCodeRemove ) << "File " << tmpName << "has not been deleted." << std::endl;
}

/// Description:
///    test getLine function with 3 parameter and with Bufferpointer is nullptr
///
/// Expected result:
///    return DIA_E_INVALID_POINTER.
TEST_F( UTFile, getLineBufferWithBufferpointerAsNullptr )
{
   char*                     pBuffer      = nullptr;
   int32_t                   BufferSize   = 5000;
   std::unique_ptr<uint32_t> upLenReadStr = std::make_unique<uint32_t>();

   EXPECT_EQ( DIA_E_INVALID_POINTER, m_TestObj->getLine( pBuffer, BufferSize, upLenReadStr.get() ) );
}

/// Description:
///    test getLine function with 3 parameter and with LenReadStrPointer is nullptr
///
/// Expected result:
///    return DIA_E_INVALID_LENGTH.
TEST_F( UTFile, getLineBufferWithLenReadStrPointerAsNullptr )
{
   char                      buffer[5000] = { 0 };
   char*                     pBuffer      = &buffer[0];
   int32_t                   BufferSize   = 5000;
   std::unique_ptr<uint32_t> upLenReadStr = nullptr;

   EXPECT_EQ( DIA_E_INVALID_LENGTH, m_TestObj->getLine( pBuffer, BufferSize, upLenReadStr.get() ) );
}

/// Description:
///    test getLine function with 3 parameter and with InvalidFileHandle
///
/// Expected result:
///    return DIA_E_INVALID_FILE_HANDLE.
TEST_F( UTFile, getLineBufferWithInvalidFileHandle )
{
   char                      buffer[5000] = { 0 };
   char*                     pBuffer      = &buffer[0];
   int32_t                   BufferSize   = 5000;
   std::unique_ptr<uint32_t> upLenReadStr = std::make_unique<uint32_t>();

   EXPECT_EQ( DIA_E_INVALID_FILE_HANDLE, m_TestObj->getLine( pBuffer, BufferSize, upLenReadStr.get() ) );
}

/// Description:
///    test getLine function with 3 parameter succeed
///
/// Expected result:
///    line number is read out correctly.
TEST_F( UTFile, getLineBufferSucceed )
{
   char                      buffer[5000] = { 0 };
   char*                     pBuffer      = &buffer[0];
   int32_t                   BufferSize   = 5000;
   std::unique_ptr<uint32_t> upLenReadStr = std::make_unique<uint32_t>();

   std::string text( "\"xxyy\naabb\"" );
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
   int ret = system( command.c_str() );

   if( 0 != ret )
   {
      DIA_TR_INF( "system returned 0x%08X", ret );
   }
   std::unique_ptr<File> uNewTestObjPtr = std::make_unique<File>( tmpName.c_str() );

   EXPECT_EQ( DIA_SUCCESS, uNewTestObjPtr->open( "r" ) );

   EXPECT_EQ( DIA_SUCCESS, uNewTestObjPtr->getLine( pBuffer, BufferSize, upLenReadStr.get() ) );
   EXPECT_EQ( 5, *upLenReadStr );

   uNewTestObjPtr->close();
   int errCodeRemove = remove( tmpName.c_str() );

   EXPECT_EQ( 0, errCodeRemove ) << "File " << tmpName << "has not been deleted." << std::endl;
}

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
   std::string           pLine          = "Test";
   std::unique_ptr<File> uNewTestObjPtr = std::make_unique<File>( tmpName.c_str() );

   EXPECT_EQ( DIA_SUCCESS, uNewTestObjPtr->open( "w" ) );
   EXPECT_EQ( DIA_SUCCESS, uNewTestObjPtr->writeLine( pLine.c_str() ) );
   uNewTestObjPtr->close();
   //Read the line content out to check whether it is the same with the writline.
   EXPECT_EQ( DIA_SUCCESS, uNewTestObjPtr->open( "r" ) );
   std::string Line;

   EXPECT_EQ( DIA_SUCCESS, uNewTestObjPtr->getLine( Line ) );
   std::string expectString( "Test\n" );

   EXPECT_EQ( expectString, Line );

   uNewTestObjPtr->close();
   int errCodeRemove = remove( tmpName.c_str() );

   EXPECT_EQ( 0, errCodeRemove ) << "File " << tmpName << "has not been deleted." << std::endl;
}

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
   int ret = system( command.c_str() );

   if( 0 != ret )
   {
      DIA_TR_INF( "system returned 0x%08X", ret );
   }
   std::unique_ptr<File> uNewTestObjPtr = std::make_unique<File>( tmpName.c_str() );

   EXPECT_EQ( DIA_SUCCESS, uNewTestObjPtr->open( "r" ) );
   std::string Line;

   EXPECT_EQ( DIA_SUCCESS, uNewTestObjPtr->getLine( Line ) );
   EXPECT_EQ( false, uNewTestObjPtr->endOfFile() );
   EXPECT_EQ( DIA_FAILED, uNewTestObjPtr->getLine( Line ) );
   EXPECT_EQ( true, uNewTestObjPtr->endOfFile() );
   uNewTestObjPtr->close();
   int errCodeRemove = remove( tmpName.c_str() );

   EXPECT_EQ( 0, errCodeRemove ) << "File " << tmpName << "has not been deleted." << std::endl;
}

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

/// Description:
///    test setGroupByName function with invalid groupName
///
/// Expected result:
///    return DIA_FAILED.
TEST_F( UTFile, setGroupByNameWithInvalidGroupName )
{
   char    ctmp[]        = "tempXXXXXX";
   int32_t mkstempReturn = mkstemp( ctmp );

   close( mkstempReturn );
   // mkstemp returns the filehandle ID in case of success
   // and -1 in case of error. So any value >= 0 is fine.
   EXPECT_GE( mkstempReturn, 0 );
   std::string tmpName( ctmp );

   DIA_TR_INF( "File name is '%s'.", tmpName.c_str() );
   std::unique_ptr<File> uNewTestObjPtr = std::make_unique<File>( tmpName.c_str() );

   EXPECT_EQ( DIA_SUCCESS, uNewTestObjPtr->open( "r" ) );
   const char* groupName = "INVALID";

   EXPECT_EQ( DIA_FAILED, uNewTestObjPtr->setGroupByName( groupName ) );
   uNewTestObjPtr->close();
   int errCodeRemove = remove( tmpName.c_str() );

   EXPECT_EQ( 0, errCodeRemove ) << "File " << tmpName << "has not been deleted." << std::endl;
}

/// Description:
///    test setGroupByName function with valid groupName
///
/// Expected result:
///    return DIA_SUCCESS.
TEST_F( UTFile, setGroupByNameWithValidGroupName )
{
   char    ctmp[]        = "tempXXXXXX";
   int32_t mkstempReturn = mkstemp( ctmp );

   close( mkstempReturn );
   // mkstemp returns the filehandle ID in case of success
   // and -1 in case of error. So any value >= 0 is fine.
   EXPECT_GE( mkstempReturn, 0 );
   std::string tmpName( ctmp );

   DIA_TR_INF( "File name is '%s'.", tmpName.c_str() );
   std::unique_ptr<File> uNewTestObjPtr = std::make_unique<File>( tmpName.c_str() );

   EXPECT_EQ( DIA_SUCCESS, uNewTestObjPtr->open( "r" ) );

   std::string groupName = m_ValidGroupName;

   EXPECT_EQ( DIA_SUCCESS, uNewTestObjPtr->setGroupByName( groupName.c_str() ) );
   uNewTestObjPtr->close();
   int errCodeRemove = remove( tmpName.c_str() );

   EXPECT_EQ( 0, errCodeRemove ) << "File " << tmpName << "has not been deleted." << std::endl;
}

/// Description:
///    test setGroupByID function with empty fileName
///
/// Expected result:
///    return DIA_E_INVALID_FILE_HANDLE.
TEST_F( UTFile, setGroupByIDWithEmptyFileName )
{
   uint32_t groupID = 1234;

   EXPECT_EQ( DIA_E_INVALID_FILE_HANDLE, m_TestObj->setGroupByID( groupID ) );
}

/// Description:
///    test setGroupByID function with non empty fileName
///
/// Expected result:
///    return DIA_SUCCESS.
TEST_F( UTFile, setGroupByNameWithNonEmptyFileName )
{
   char    ctmp[]        = "tempXXXXXX";
   int32_t mkstempReturn = mkstemp( ctmp );

   close( mkstempReturn );
   // mkstemp returns the filehandle ID in case of success
   // and -1 in case of error. So any value >= 0 is fine.
   EXPECT_GE( mkstempReturn, 0 );
   std::string tmpName( ctmp );

   DIA_TR_INF( "File name is '%s'.", tmpName.c_str() );
   std::unique_ptr<File> uNewTestObjPtr = std::make_unique<File>( tmpName.c_str() );

   EXPECT_EQ( DIA_SUCCESS, uNewTestObjPtr->open( "r" ) );
   uint32_t groupID = getgid();

   EXPECT_EQ( DIA_SUCCESS, uNewTestObjPtr->setGroupByID( groupID ) );
   uNewTestObjPtr->close();
   int errCodeRemove = remove( tmpName.c_str() );

   EXPECT_EQ( 0, errCodeRemove ) << "File " << tmpName << "has not been deleted." << std::endl;
}

/// Description:
///    test changeMode function with empty fileName
///
/// Expected result:
///    return DIA_E_INVALID_FILE_HANDLE.
TEST_F( UTFile, changeModeWithEmptyFileName )
{
   dia_FileMode fileMode = DIA_C_FILE_MODE_OTHER_W;

   EXPECT_EQ( DIA_E_INVALID_FILE_HANDLE, m_TestObj->changeMode( fileMode ) );
}

/// Description:
///    test changeMode function with non empty fileName
///
/// Expected result:
///    return DIA_SUCCESS.
TEST_F( UTFile, changeModeWithNonEmptyFileName )
{
   char    ctmp[]        = "tempXXXXXX";
   int32_t mkstempReturn = mkstemp( ctmp );

   close( mkstempReturn );
   // mkstemp returns the filehandle ID in case of success
   // and -1 in case of error. So any value >= 0 is fine.
   EXPECT_GE( mkstempReturn, 0 );
   std::string tmpName( ctmp );

   DIA_TR_INF( "File name is '%s'.", tmpName.c_str() );
   std::unique_ptr<File> uNewTestObjPtr = std::make_unique<File>( tmpName.c_str() );

   EXPECT_EQ( DIA_SUCCESS, uNewTestObjPtr->open( "r+" ) );
   dia_FileMode fileMode = DIA_C_FILE_MODE_OTHER_W;

   EXPECT_EQ( DIA_SUCCESS, uNewTestObjPtr->changeMode( fileMode ) );
   uNewTestObjPtr->close();
   int errCodeRemove = remove( tmpName.c_str() );

   EXPECT_EQ( 0, errCodeRemove ) << "File " << tmpName << "has not been deleted." << std::endl;
}

/// Description:
///    get directory name of the file
///
/// Expected result:
///    the director-portion of getFileName().
TEST_F( UTFile, getDirName )
{
   File tmpFile { "/my/direcectory/name.txt" };

   EXPECT_EQ( std::string{ "/my/direcectory" }, tmpFile.getDirName() );
}

/// Description:
///    read a chunk of data from a specific position in a text file
///
/// Expected result:
///    return DIA_SUCCESS for passed condition
///    return DIA_FAILED for failed condition
TEST_F( UTFile, readChunkData )
{
   std::string text( "\"The text file content to verify readChunkData...xxyy\nThe second line data in text file...\"" );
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
   int ret = system( command.c_str() );

   if( 0 != ret )
   {
      DIA_TR_INF( "system returned 0x%08X", ret );
   }

   auto uNewTestObjPtr = std::make_unique<File>( tmpName.c_str() );

   int         startPoint        = 4;
   int         startPoint_fail_1 = -5;
   int         startPoint_fail_2 = 9;
   int         endPoint          = 8;
   int         endPoint_fail1    = 31337;

   std::string data;

   EXPECT_EQ( DIA_SUCCESS, uNewTestObjPtr->readChunkData( startPoint, endPoint, data ) );
   EXPECT_STREQ( "text", data.c_str() );
   EXPECT_EQ( DIA_FAILED, uNewTestObjPtr->readChunkData( startPoint_fail_1, endPoint, data ) );
   EXPECT_EQ( DIA_FAILED, uNewTestObjPtr->readChunkData( startPoint_fail_2, endPoint, data ) );
   EXPECT_EQ( DIA_FAILED, uNewTestObjPtr->readChunkData( startPoint, endPoint_fail1, data ) );
}

} // namespace ukernel

} // namespace dia
