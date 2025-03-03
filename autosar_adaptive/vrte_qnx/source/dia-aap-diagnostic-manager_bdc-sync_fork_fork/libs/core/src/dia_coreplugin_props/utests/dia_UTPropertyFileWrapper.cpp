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
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

// project headers
#include <dia_PropertyFileWrapper.h>
#include <dia_File.h>
#include <dia_MockFile.h>

// 3rd library headers
#include <gtest/gtest.h>

// C++ standard library headers

using namespace ::testing;

namespace dia {

namespace props {

class MockFileWrapper
   : public FileWrapper
{
public:
   MockFileWrapper( PropertyBagInfo& f_propertyBagInfo )
      : FileWrapper( f_propertyBagInfo )
   {
   }

   void set_m_file_sp( std::shared_ptr<ukernel::File> f_file_sp )
   {
      m_file_sp = f_file_sp;
   }
};

class UTPropertyFileWrapper
   : public ::testing::Test
{
public:
   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }
};

// This test is for coverage of readFile for the case that getSize returns the maximum value
TEST_F( UTPropertyFileWrapper, testFileWrapper_readFile_getSize_returns_max )
{
   PropertyBagInfo propertyBagInfo;

   propertyBagInfo[0U] = reinterpret_cast<uint64_t>( "testFile.txt" );
   propertyBagInfo[1U] = 0U;
   propertyBagInfo[2U] = 0U;

   MockFileWrapper mockFileWrapper( propertyBagInfo );

   std::shared_ptr<ukernel::MockFile> mockFile_sp { std::make_shared<ukernel::MockFile>( "testFile.txt" ) };

   mockFileWrapper.set_m_file_sp( mockFile_sp );

   EXPECT_CALL( *mockFile_sp, doesExist() ).WillOnce( Return( true ) );
   EXPECT_CALL( *mockFile_sp, getSize() ).WillOnce( Return( std::numeric_limits<uint32_t>::max() ) );

   std::string container;

   EXPECT_EQ( DIA_FAILED, mockFileWrapper.readFile( container ) );
}

// This test is for coverage of readFile for the case that open returns DIA_FAILED
TEST_F( UTPropertyFileWrapper, testFileWrapper_readFile_open_failed )
{
   PropertyBagInfo propertyBagInfo;

   propertyBagInfo[0U] = reinterpret_cast<uint64_t>( "testFile.txt" );
   propertyBagInfo[1U] = 0U;
   propertyBagInfo[2U] = 0U;

   MockFileWrapper mockFileWrapper( propertyBagInfo );

   std::shared_ptr<ukernel::MockFile> mockFile_sp { std::make_shared<ukernel::MockFile>( "testFile.txt" ) };

   mockFileWrapper.set_m_file_sp( mockFile_sp );

   EXPECT_CALL( *mockFile_sp, doesExist() ).WillOnce( Return( true ) );
   EXPECT_CALL( *mockFile_sp, getSize() ).WillOnce( Return( 10U ) );
   EXPECT_CALL( *mockFile_sp, open( _ ) ).WillOnce( Return( DIA_FAILED ) );

   std::string container;

   EXPECT_EQ( DIA_FAILED, mockFileWrapper.readFile( container ) );
}

// This test is for coverage of the readFile for the case that rawRead returns DIA_FAILED
TEST_F( UTPropertyFileWrapper, testFileWrapper_readFile_rawRead_failed )
{
   PropertyBagInfo propertyBagInfo;

   propertyBagInfo[0U] = reinterpret_cast<uint64_t>( "testFile.txt" );
   propertyBagInfo[1U] = 0U;
   propertyBagInfo[2U] = 0U;

   MockFileWrapper mockFileWrapper( propertyBagInfo );

   std::shared_ptr<ukernel::MockFile> mockFile_sp { std::make_shared<ukernel::MockFile>( "testFile.txt" ) };

   mockFileWrapper.set_m_file_sp( mockFile_sp );

   EXPECT_CALL( *mockFile_sp, doesExist() ).WillOnce( Return( true ) );
   EXPECT_CALL( *mockFile_sp, getSize() ).WillOnce( Return( 10U ) );
   EXPECT_CALL( *mockFile_sp, open( _ ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mockFile_sp, rawRead( _, _ ) ).WillOnce( Return( DIA_FAILED ) );

   std::string container;

   EXPECT_EQ( DIA_FAILED, mockFileWrapper.readFile( container ) );
}

// This test is for coverage of the FileWrapper class for the case that writeFile returns DIA_FAILED because m_file_sp is nullptr
TEST_F( UTPropertyFileWrapper, testFileWrapper_writeFile_m_file_sp_is_nullptr )
{
   PropertyBagInfo propertyBagInfo;

   propertyBagInfo[0U] = reinterpret_cast<uint64_t>( "testFile.txt" );
   propertyBagInfo[1U] = 0U;
   propertyBagInfo[2U] = 0U;

   MockFileWrapper mockFileWrapper( propertyBagInfo );

   mockFileWrapper.set_m_file_sp( nullptr );
   std::string container;

   EXPECT_EQ( DIA_FAILED, mockFileWrapper.writeFile( container ) );
}

// This test is for coverage of writeFile for the case that writeFile returns DIA_FAILED because open failed
TEST_F( UTPropertyFileWrapper, testFileWrapper_writeFile_open_failed )
{
   PropertyBagInfo propertyBagInfo;

   propertyBagInfo[0U] = reinterpret_cast<uint64_t>( "testFile.txt" );
   propertyBagInfo[1U] = 0U;
   propertyBagInfo[2U] = 0U;

   MockFileWrapper mockFileWrapper( propertyBagInfo );

   std::shared_ptr<ukernel::MockFile> mockFile_sp { std::make_shared<ukernel::MockFile>( "testFile.txt" ) };

   mockFileWrapper.set_m_file_sp( mockFile_sp );

   EXPECT_CALL( *mockFile_sp, open( _ ) ).WillOnce( Return( DIA_FAILED ) );

   std::string container;

   EXPECT_EQ( DIA_FAILED, mockFileWrapper.writeFile( container ) );
}

// This test is for coverage of writeFile for the case that writeFile returns DIA_FAILED because rawWrite failed
TEST_F( UTPropertyFileWrapper, testFileWrapper_writeFile_rawWrite_failed )
{
   PropertyBagInfo propertyBagInfo;

   propertyBagInfo[0U] = reinterpret_cast<uint64_t>( "testFile.txt" );
   propertyBagInfo[1U] = 0U;
   propertyBagInfo[2U] = 0U;

   MockFileWrapper mockFileWrapper( propertyBagInfo );

   std::shared_ptr<ukernel::MockFile> mockFile_sp { std::make_shared<ukernel::MockFile>( "testFile.txt" ) };

   mockFileWrapper.set_m_file_sp( mockFile_sp );

   EXPECT_CALL( *mockFile_sp, open( _ ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mockFile_sp, rawWrite( _, _ ) ).WillOnce( Return( DIA_FAILED ) );

   std::string container;

   EXPECT_EQ( DIA_FAILED, mockFileWrapper.writeFile( container ) );
}

// This test is for coverage of setExists for the case that m_file_sp is a nullptr
TEST_F( UTPropertyFileWrapper, testFileWrapper_setExists_m_file_sp_is_nullptr )
{
   PropertyBagInfo propertyBagInfo;

   propertyBagInfo[0U] = reinterpret_cast<uint64_t>( "testFile.txt" );
   propertyBagInfo[1U] = 0U;
   propertyBagInfo[2U] = 0U;

   MockFileWrapper mockFileWrapper( propertyBagInfo );

   mockFileWrapper.set_m_file_sp( nullptr );

   EXPECT_EQ( DIA_FAILED, mockFileWrapper.setExists( true ) );
}

// This test is for coverage of setExists for the case that doesExist() returns success because haveVal equals wantVal
TEST_F( UTPropertyFileWrapper, testFileWrapper_setExists_doesExist_haveVal_equal_wantVal )
{
   PropertyBagInfo propertyBagInfo;

   propertyBagInfo[0U] = reinterpret_cast<uint64_t>( "testFile.txt" );
   propertyBagInfo[1U] = 0U;
   propertyBagInfo[2U] = 0U;

   MockFileWrapper mockFileWrapper( propertyBagInfo );

   std::shared_ptr<ukernel::MockFile> mockFile_sp { std::make_shared<ukernel::MockFile>( "testFile.txt" ) };

   mockFileWrapper.set_m_file_sp( mockFile_sp );

   EXPECT_CALL( *mockFile_sp, doesExist() ).WillOnce( Return( true ) );

   EXPECT_EQ( DIA_SUCCESS, mockFileWrapper.setExists( true ) );
}

// This test is for coverage of setExists for the case that doesExist() returns failed because open failed
TEST_F( UTPropertyFileWrapper, testFileWrapper_setExists_doesExist_open_failed )
{
   PropertyBagInfo propertyBagInfo;

   propertyBagInfo[0U] = reinterpret_cast<uint64_t>( "testFile.txt" );
   propertyBagInfo[1U] = 0U;
   propertyBagInfo[2U] = 0U;

   MockFileWrapper mockFileWrapper( propertyBagInfo );

   std::shared_ptr<ukernel::MockFile> mockFile_sp { std::make_shared<ukernel::MockFile>( "testFile.txt" ) };

   mockFileWrapper.set_m_file_sp( mockFile_sp );

   EXPECT_CALL( *mockFile_sp, doesExist() ).WillOnce( Return( false ) );
   EXPECT_CALL( *mockFile_sp, open( _ ) ).WillOnce( Return( DIA_FAILED ) );

   EXPECT_EQ( DIA_FAILED, mockFileWrapper.setExists( true ) );
}

// This test is for coverage of setExists for the case that doesExist() returns failed because writeLine failed
TEST_F( UTPropertyFileWrapper, testFileWrapper_setExists_doesExist_writeLine_failed )
{
   PropertyBagInfo propertyBagInfo;

   propertyBagInfo[0U] = reinterpret_cast<uint64_t>( "testFile.txt" );
   propertyBagInfo[1U] = 0U;
   propertyBagInfo[2U] = 0U;

   MockFileWrapper mockFileWrapper( propertyBagInfo );

   std::shared_ptr<ukernel::MockFile> mockFile_sp { std::make_shared<ukernel::MockFile>( "testFile.txt" ) };

   mockFileWrapper.set_m_file_sp( mockFile_sp );

   EXPECT_CALL( *mockFile_sp, doesExist() ).WillOnce( Return( false ) );
   EXPECT_CALL( *mockFile_sp, open( _ ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mockFile_sp, writeLine( _ ) ).WillOnce( Return( DIA_FAILED ) );

   EXPECT_EQ( DIA_FAILED, mockFileWrapper.setExists( true ) );
}

// This test is for coverage of setExists for the case that doesExist() returns failed because remove failed
TEST_F( UTPropertyFileWrapper, testFileWrapper_setExists_doesExist_remove_failed )
{
   PropertyBagInfo propertyBagInfo;

   propertyBagInfo[0U] = reinterpret_cast<uint64_t>( "testFile.txt" );
   propertyBagInfo[1U] = 0U;
   propertyBagInfo[2U] = 0U;

   MockFileWrapper mockFileWrapper( propertyBagInfo );

   std::shared_ptr<ukernel::MockFile> mockFile_sp { std::make_shared<ukernel::MockFile>( "testFile.txt" ) };

   mockFileWrapper.set_m_file_sp( mockFile_sp );

   EXPECT_CALL( *mockFile_sp, doesExist() ).WillOnce( Return( true ) );
   EXPECT_CALL( *mockFile_sp, remove() ).WillOnce( Return( DIA_FAILED ) );

   EXPECT_EQ( DIA_FAILED, mockFileWrapper.setExists( false ) );
}

} // namespace props

} // namespace dia
