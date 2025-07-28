/*!
 * \file
 *
 * \brief      UT for FilDir Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */
#include <cstdio>

#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

#include "dia_FileDir.h"

namespace dia {

namespace ukernel {

class UTFileDir
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::string              m_DirName { "UTFileDir" };
   std::shared_ptr<FileDir> m_spTestObj { nullptr };
};

// ----------------------------------------------------------------------------

void UTFileDir::SetUp()
{
   m_spTestObj = std::make_shared<FileDir>( m_DirName );
}

// ----------------------------------------------------------------------------

void UTFileDir::TearDown()
{
   m_spTestObj->remove();
   m_spTestObj = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call getDirName of FileDir.
///
/// Expected result:
///    The returned value has to be the same string like m_DirName.
TEST_F( UTFileDir, charConstructor )
{
   std::string testName { "UTFileDir2" };
   auto        spTestObj { std::make_shared<FileDir>( testName.c_str() ) };

   EXPECT_EQ( DIA_SUCCESS, spTestObj->create() );
   EXPECT_TRUE( spTestObj->doesExist() );
   EXPECT_STREQ( testName.c_str(), spTestObj->getDirName() );
   EXPECT_EQ( DIA_SUCCESS, spTestObj->remove() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Create a directory, check if it exists and delete it.
///
/// Expected result:
///    Success on all calls.
TEST_F( UTFileDir, createAndRemove )
{
   EXPECT_FALSE( m_spTestObj->doesExist() );
   EXPECT_EQ( DIA_SUCCESS, m_spTestObj->create() );
   EXPECT_TRUE( m_spTestObj->doesExist() );
   EXPECT_EQ( DIA_SUCCESS, m_spTestObj->create() );
   EXPECT_EQ( DIA_SUCCESS, m_spTestObj->remove() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call getDirName of FileDir.
///
/// Expected result:
///    The returned value has to be the same string like m_DirName.
TEST_F( UTFileDir, getDirName )
{
   EXPECT_STREQ( m_DirName.c_str(), m_spTestObj->getDirName() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Try to delete a non-existing directory.
///
/// Expected result:
///    The returned value has to be DIA_E_OPERATION_INVALID.
TEST_F( UTFileDir, folderNotExisting )
{
   time_t rawtime;

   time( &rawtime );

   struct tm* timeinfo { localtime( &rawtime ) };
   char buffer[80];

   strftime( buffer, sizeof( buffer ), "%d_%m_%Y_%H_%M_%S", timeinfo );
   std::string str( buffer );

   auto spTestObj { std::make_shared<FileDir>( "/tmp/" + str + ".txt" ) };

   EXPECT_EQ( DIA_E_OPERATION_INVALID, spTestObj->remove() );
   EXPECT_FALSE( spTestObj->doesExist() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Create a directory from an empty string.
///
/// Expected result:
///    The returned value has to be DIA_SUCCESS.
TEST_F( UTFileDir, emptyFilename )
{
   std::string name;
   auto        spTestObj { std::make_shared<FileDir>( name ) };

   EXPECT_EQ( DIA_SUCCESS, spTestObj->create() );
   EXPECT_FALSE( spTestObj->doesExist() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Create a directory from a string with multiple sub directories.
///
/// Expected result:
///    We have a directory tree created and removed.
TEST_F( UTFileDir, directoryTree )
{
   // multiple sub-directories
   auto spTestObj { std::make_shared<FileDir>( "UTFileDir/Folder1/Folder2" ) };

   EXPECT_EQ( DIA_SUCCESS, spTestObj->create() );
   EXPECT_TRUE( spTestObj->doesExist() );
   EXPECT_EQ( DIA_SUCCESS, spTestObj->remove() );
   EXPECT_FALSE( spTestObj->doesExist() );

   // since remove will only delete the deepest folder, thus we have to clean up
   auto spTestObj2 { std::make_shared<FileDir>( "UTFileDir/Folder1" ) };

   EXPECT_EQ( DIA_SUCCESS, spTestObj2->remove() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Create a directory from a string with multiple sub directories and delete them.
///
/// Expected result:
///    We have a directory tree created and removed.
TEST_F( UTFileDir, directoryTreeDeleteParent )
{
   // multiple sub-directories
   auto spTestObj { std::make_shared<FileDir>( "UTFileDir/Folder1/Folder2" ) };

   EXPECT_EQ( DIA_SUCCESS, spTestObj->create() );
   EXPECT_TRUE( spTestObj->doesExist() );

   // since remove will only delete the deepest folder, thus we have to clean up
   auto spTestObj2 { std::make_shared<FileDir>( "UTFileDir/Folder1" ) };

   EXPECT_EQ( DIA_E_DIR_DELETE_FAILED, spTestObj2->remove() );
   EXPECT_TRUE( spTestObj2->doesExist() );
   EXPECT_TRUE( spTestObj->doesExist() );

   EXPECT_EQ( DIA_SUCCESS, spTestObj->remove() );
   EXPECT_EQ( DIA_SUCCESS, spTestObj2->remove() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Check directory name handling with ending "/"
///
/// Expected result:
///    Shall work as expected
TEST_F( UTFileDir, pathWithEndingSlash )
{
   // multiple sub-directories
   auto spTestObj { std::make_shared<FileDir>( "UTFileDir2/" ) };

   EXPECT_EQ( DIA_SUCCESS, spTestObj->create() );
   EXPECT_TRUE( spTestObj->doesExist() );
   EXPECT_EQ( DIA_SUCCESS, spTestObj->remove() );
   EXPECT_FALSE( spTestObj->doesExist() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Check directory name "/"
///
/// Expected result:
///    The returned value has to be true.
TEST_F( UTFileDir, rootPath )
{
   // multiple sub-directories
   auto spTestObj { std::make_shared<FileDir>( "/" ) };

   EXPECT_TRUE( spTestObj->doesExist() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Check directory name "containing .."
///
/// Expected result:
///       UTFileDir
///        |- Test2
///        |- Test3
TEST_F( UTFileDir, StringWithFolderUp )
{
   // create dir under main test folder
   auto spTestObj { std::make_shared<FileDir>( m_DirName + "/Test2" ) };

   EXPECT_EQ( DIA_SUCCESS, spTestObj->create() );
   EXPECT_TRUE( spTestObj->doesExist() );

   // create dir under main test folder beside Test2 result -->
   // UTFileDir
   //  |- Test2
   //  |- Test3
   auto spTestObj2 { std::make_shared<FileDir>( m_DirName + "/Test2/../Test3" ) };

   EXPECT_EQ( DIA_SUCCESS, spTestObj2->create() );
   EXPECT_TRUE( spTestObj2->doesExist() );

   auto spTestObj3 { std::make_shared<FileDir>( m_DirName + "/Test3" ) };

   EXPECT_EQ( DIA_SUCCESS, spTestObj3->create() );
   EXPECT_TRUE( spTestObj3->doesExist() );

   EXPECT_EQ( DIA_SUCCESS, spTestObj3->remove() );
   EXPECT_EQ( DIA_SUCCESS, spTestObj->remove() );
}

// ----------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
