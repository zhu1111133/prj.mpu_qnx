/*!
 * \file
 *
 * \brief     UT for class EngineConfigExporter
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <limits.h>
#include <string.h>
#include <gtest/gtest.h>
#include <vector>

#include <dia_MockEngineServerConfiguration.h>
#include <dia_MockFile.h>
#include <dia_EngineConfigExporter.h>
#include <dia_ServiceAccessInfo.h>

using namespace testing;

namespace dia {

namespace engine {

// -----------------------------------------------------------------------------------------------------------------  //

class MyMockFile
   : public ukernel::MockFile
{
public:
   MyMockFile( char const* f_FileWithPath = "dummyFileName" )
      : MockFile( f_FileWithPath )
   {
   }

   virtual tDiaResult writeLine( char const* f_Line ) override
   {
      mWrittenLines.push_back( f_Line );

      return DIA_SUCCESS;
   }

   std::vector<std::string> mWrittenLines;
};

class MyMockEngineServerConfiguration
   : public MockEngineServerConfiguration
{
public:

   MOCK_METHOD( tDiaResult, getServiceInfos, ( std::vector<ServiceAccessInfo const*>& accessInfos ), ( const, override ) );
   MOCK_METHOD( tDiaResult, getSubfunctionInfos, ( std::vector<ServiceAccessInfo>& ), ( const, override ) );

   std::vector<ServiceAccessInfo const*> mServiceAccessInfos;
   uint32_t                              mNumCallsService     = 0U;
   uint32_t                              mNumCallsSubfunction = 0U;
};

// -----------------------------------------------------------------------------------------------------------------  //

class UTEngineConfigExporter
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   MyMockFile*                      mOutFile { nullptr };
   MyMockEngineServerConfiguration* mEngineServerConfiguration { nullptr };
   EngineConfigExporter*            mTestObj { nullptr };
   ServiceAccessInfo                mAccessInfo1;
   ServiceAccessInfo                mAccessInfo2;
   std::string                      mLine1;
   std::string                      mLine2;
};

// -----------------------------------------------------------------------------------------------------------------  //

void UTEngineConfigExporter::SetUp()
{
   mEngineServerConfiguration = new MyMockEngineServerConfiguration();
   mTestObj                   = new EngineConfigExporter;
   mOutFile                   = new MyMockFile( "dummyFileName" );
   std::vector<uint8_t> sessions1 { 0x01U, 0x60U };
   std::vector<uint8_t> sessions2 { 0x02U };
   std::vector<UID>     secLevels1 { 5U, 6U };
   std::vector<UID>     secLevels2 { 3U };

   mAccessInfo1 = ServiceAccessInfo( 0x10U, 0U, 0U, 1U, sessions1, secLevels1, 1U, 100U );
   mAccessInfo2 = ServiceAccessInfo( 0x11U, 0x1234U, 2U, 3U, sessions2, secLevels2, 7U, 7U );
   mLine1       = "16 0 0 1 2 1 96 2 5 6 1 100";
   mLine2       = "17 4660 2 3 1 2 1 3 7 7";
}

// -----------------------------------------------------------------------------------------------------------------  //

void UTEngineConfigExporter::TearDown()
{
   delete mEngineServerConfiguration;
   mEngineServerConfiguration = nullptr;
   delete mTestObj;
   mTestObj = nullptr;
   delete mOutFile;
   mOutFile = nullptr;
}

// -----------------------------------------------------------------------------------------------------------------  //

TEST_F( UTEngineConfigExporter, exportServices_OK )
{
   mEngineServerConfiguration->mServiceAccessInfos = std::vector<ServiceAccessInfo const*>{ &mAccessInfo1, &mAccessInfo2 };

   EXPECT_CALL( *mOutFile, open( StrEq( "w" ) ) ).WillOnce( Return( DIA_SUCCESS ) );

   EXPECT_CALL( *mOutFile, close() ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mEngineServerConfiguration, getServiceInfos( _ ) ).
   WillOnce( testing::Invoke( [this]( std::vector<ServiceAccessInfo const*>& accessInfos )
         {
            accessInfos = mEngineServerConfiguration->mServiceAccessInfos;
            const_cast<MyMockEngineServerConfiguration*>( mEngineServerConfiguration )->mNumCallsService++;

            return DIA_SUCCESS;
         } ) );
   tDiaResult diaResult = mTestObj->exportServices( *mEngineServerConfiguration, *mOutFile );

   EXPECT_EQ( DIA_SUCCESS, diaResult );
   EXPECT_EQ( 1U, mEngineServerConfiguration->mNumCallsService );
   EXPECT_EQ( 0U, mEngineServerConfiguration->mNumCallsSubfunction );
   EXPECT_EQ( (size_t) 2, mOutFile->mWrittenLines.size() );
   EXPECT_EQ( mLine1, mOutFile->mWrittenLines[0] );
   EXPECT_EQ( mLine2, mOutFile->mWrittenLines[1] );
}

// -----------------------------------------------------------------------------------------------------------------  //

TEST_F( UTEngineConfigExporter, exportServices_OK_with_nullptr )
{
   ServiceAccessInfo* accessInfo_p { nullptr };

   mEngineServerConfiguration->mServiceAccessInfos = std::vector<ServiceAccessInfo const*>{ &mAccessInfo1, &mAccessInfo2, accessInfo_p };

   EXPECT_CALL( *mOutFile, open( StrEq( "w" ) ) ).WillOnce( Return( DIA_SUCCESS ) );

   EXPECT_CALL( *mOutFile, close() ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mEngineServerConfiguration, getServiceInfos( _ ) ).
   WillOnce( testing::Invoke( [this]( std::vector<ServiceAccessInfo const*>& accessInfos )
         {
            accessInfos = mEngineServerConfiguration->mServiceAccessInfos;
            const_cast<MyMockEngineServerConfiguration*>( mEngineServerConfiguration )->mNumCallsService++;

            return DIA_SUCCESS;
         } ) );
   tDiaResult diaResult = mTestObj->exportServices( *mEngineServerConfiguration, *mOutFile );

   EXPECT_EQ( DIA_SUCCESS, diaResult );
   EXPECT_EQ( 1U, mEngineServerConfiguration->mNumCallsService );
   EXPECT_EQ( 0U, mEngineServerConfiguration->mNumCallsSubfunction );
   EXPECT_EQ( (size_t) 2, mOutFile->mWrittenLines.size() );
   EXPECT_EQ( mLine1, mOutFile->mWrittenLines[0] );
   EXPECT_EQ( mLine2, mOutFile->mWrittenLines[1] );
}

// -----------------------------------------------------------------------------------------------------------------  //

TEST_F( UTEngineConfigExporter, exportServices_empty )
{
   mEngineServerConfiguration->mServiceAccessInfos.clear();

   EXPECT_CALL( *mOutFile, open( StrEq( "w" ) ) ).WillOnce( Return( DIA_SUCCESS ) );

   EXPECT_CALL( *mOutFile, close() ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mEngineServerConfiguration, getServiceInfos( _ ) ).
   WillOnce( testing::Invoke( [this]( std::vector<ServiceAccessInfo const*>& accessInfos )
         {
            accessInfos = mEngineServerConfiguration->mServiceAccessInfos;
            const_cast<MyMockEngineServerConfiguration*>( mEngineServerConfiguration )->mNumCallsService++;

            return DIA_SUCCESS;
         } ) );
   tDiaResult diaResult = mTestObj->exportServices( *mEngineServerConfiguration, *mOutFile );

   EXPECT_EQ( DIA_SUCCESS, diaResult );
   EXPECT_EQ( 1U, mEngineServerConfiguration->mNumCallsService );
   EXPECT_EQ( 0U, mEngineServerConfiguration->mNumCallsSubfunction );
   EXPECT_EQ( (size_t) 0, mOutFile->mWrittenLines.size() );
}

// -----------------------------------------------------------------------------------------------------------------  //

TEST_F( UTEngineConfigExporter, exportServices_getServiceInfo_FAILED )
{
   mEngineServerConfiguration->mServiceAccessInfos = std::vector<ServiceAccessInfo const*>{ &mAccessInfo1, &mAccessInfo2 };

   EXPECT_CALL( *mOutFile, open( StrEq( "w" ) ) ).WillOnce( Return( DIA_SUCCESS ) );

   EXPECT_CALL( *mOutFile, close() ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mEngineServerConfiguration, getServiceInfos( _ ) ).WillOnce( Return( DIA_FAILED ) );
   tDiaResult diaResult = mTestObj->exportServices( *mEngineServerConfiguration, *mOutFile );

   EXPECT_EQ( DIA_FAILED, diaResult );
}

// -----------------------------------------------------------------------------------------------------------------  //

TEST_F( UTEngineConfigExporter, exportServices_fileOpenFail )
{
   mEngineServerConfiguration->mServiceAccessInfos.clear();

   EXPECT_CALL( *mOutFile, open( StrEq( "w" ) ) ).WillOnce( Return( DIA_FAILED ) );

   EXPECT_CALL( *mOutFile, close() ).Times( 0 );
   tDiaResult diaResult = mTestObj->exportServices( *mEngineServerConfiguration, *mOutFile );

   EXPECT_EQ( DIA_FAILED, diaResult );
   EXPECT_EQ( 0U, mEngineServerConfiguration->mNumCallsService );
   EXPECT_EQ( 0U, mEngineServerConfiguration->mNumCallsSubfunction );
   EXPECT_EQ( (size_t) 0, mOutFile->mWrittenLines.size() );
}

// -----------------------------------------------------------------------------------------------------------------  //

TEST_F( UTEngineConfigExporter, exportSubfunctions_OK )
{
   mEngineServerConfiguration->mServiceAccessInfos = std::vector<ServiceAccessInfo const*>{ &mAccessInfo1, &mAccessInfo2 };

   EXPECT_CALL( *mOutFile, open( StrEq( "w" ) ) ).WillOnce( Return( DIA_SUCCESS ) );

   EXPECT_CALL( *mOutFile, close() ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mEngineServerConfiguration, getSubfunctionInfos( An<std::vector<ServiceAccessInfo>&>() ) ).
   WillOnce( testing::Invoke( [this]( std::vector<ServiceAccessInfo>& accessInfos )
         {
            accessInfos.clear();

            for( auto iter { mEngineServerConfiguration->mServiceAccessInfos.begin() }; iter != mEngineServerConfiguration->mServiceAccessInfos.end(); ++iter )
            {
               accessInfos.push_back( *( *iter ) );
            }
            const_cast<MyMockEngineServerConfiguration*>( mEngineServerConfiguration )->mNumCallsSubfunction++;

            return DIA_SUCCESS;
         } ) );

   tDiaResult diaResult { mTestObj->exportSubfunctions( *mEngineServerConfiguration, *mOutFile ) };

   EXPECT_EQ( DIA_SUCCESS, diaResult );
   EXPECT_EQ( 0U, mEngineServerConfiguration->mNumCallsService );
   EXPECT_EQ( 1U, mEngineServerConfiguration->mNumCallsSubfunction );
   EXPECT_EQ( (size_t) 2, mOutFile->mWrittenLines.size() );
   EXPECT_EQ( mLine1, mOutFile->mWrittenLines[0] );
   EXPECT_EQ( mLine2, mOutFile->mWrittenLines[1] );
}

// -----------------------------------------------------------------------------------------------------------------  //

TEST_F( UTEngineConfigExporter, exportSubfunctions_empty )
{
   mEngineServerConfiguration->mServiceAccessInfos.clear();

   EXPECT_CALL( *mOutFile, open( StrEq( "w" ) ) ).WillOnce( Return( DIA_SUCCESS ) );

   EXPECT_CALL( *mOutFile, close() ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mEngineServerConfiguration, getSubfunctionInfos( An<std::vector<ServiceAccessInfo>&>() ) ).
   WillOnce( testing::Invoke( [this]( std::vector<ServiceAccessInfo>& accessInfos )
         {
            accessInfos.clear();

            for( auto iter { mEngineServerConfiguration->mServiceAccessInfos.begin() }; iter != mEngineServerConfiguration->mServiceAccessInfos.end(); ++iter )
            {
               accessInfos.push_back( *( *iter ) );
            }
            const_cast<MyMockEngineServerConfiguration*>( mEngineServerConfiguration )->mNumCallsSubfunction++;

            return DIA_SUCCESS;
         } ) );
   tDiaResult diaResult = mTestObj->exportSubfunctions( *mEngineServerConfiguration, *mOutFile );

   EXPECT_EQ( DIA_SUCCESS, diaResult );
   EXPECT_EQ( 0U, mEngineServerConfiguration->mNumCallsService );
   EXPECT_EQ( 1U, mEngineServerConfiguration->mNumCallsSubfunction );
   EXPECT_EQ( (size_t) 0, mOutFile->mWrittenLines.size() );
}

// -----------------------------------------------------------------------------------------------------------------  //

TEST_F( UTEngineConfigExporter, exportSubfunctions_subfunctionInfos_FAILED )
{
   mEngineServerConfiguration->mServiceAccessInfos = std::vector<ServiceAccessInfo const*>{ &mAccessInfo1, &mAccessInfo2 };

   EXPECT_CALL( *mOutFile, open( StrEq( "w" ) ) ).WillOnce( Return( DIA_SUCCESS ) );

   EXPECT_CALL( *mOutFile, close() ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mEngineServerConfiguration, getSubfunctionInfos( An<std::vector<ServiceAccessInfo>&>() ) ).
   WillOnce( Return( DIA_FAILED ) );

   tDiaResult diaResult { mTestObj->exportSubfunctions( *mEngineServerConfiguration, *mOutFile ) };

   EXPECT_EQ( DIA_FAILED, diaResult );
}

// -----------------------------------------------------------------------------------------------------------------  //

TEST_F( UTEngineConfigExporter, exportSubfunctions_fileOpenFail )
{
   mEngineServerConfiguration->mServiceAccessInfos.clear();

   EXPECT_CALL( *mOutFile, open( StrEq( "w" ) ) ).WillOnce( Return( DIA_FAILED ) );

   EXPECT_CALL( *mOutFile, close() ).Times( 0 );
   tDiaResult diaResult = mTestObj->exportSubfunctions( *mEngineServerConfiguration, *mOutFile );

   EXPECT_EQ( DIA_FAILED, diaResult );
   EXPECT_EQ( 0U, mEngineServerConfiguration->mNumCallsService );
   EXPECT_EQ( 0U, mEngineServerConfiguration->mNumCallsSubfunction );
   EXPECT_EQ( (size_t) 0, mOutFile->mWrittenLines.size() );
}

// -----------------------------------------------------------------------------------------------------------------  //

} // namespace engine

} // namespace dia
