/*!
 * \file
 *
 * \brief      Contains unit tests for class dia::DynamicLoaderManager
 *
 * \details    Contains unit tests for class dia::DynamicLoaderManager
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dynamic_loader_UT
 *
 * \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved
 *
 */
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <dia_DynamicLoaderManager.h>
#include <dia_FileDir.h>
#include <dia_APIPosix.h>
#include <dia_MockDynamicLoaderManager.h>
#include <dia_MockDynamicLoaderModule.h>
#include <dia_MockPluginManager.h>
#include <dia_MockInterfaceManager.h>
#include <dia_MockAPIPosix.h>
#include <dia_MockMicroCore.h>
#include <dia_MockFactory.h>

using namespace ::testing;

namespace dia {

namespace dynamic_loader {

constexpr uint32_t   FAKE_UINT32 = 0x00004711;
constexpr tDiaResult FAKE_RESULT = FAKE_UINT32;
constexpr uint32_t*  FAKE_PTR    = const_cast<uint32_t*>( &FAKE_UINT32 );

/*!
 * base class for unittest related to dia_DynmicLoaderManager
 */
class UTDynamicLoaderManager
   : public ::testing::Test
{
public:
   UTDynamicLoaderManager()
      : ::testing::Test(),
        m_pDynamicLoaderManager( nullptr )
   {
   }

protected:
   void SetUp() override;
   void TearDown() override;

   MockDynamicLoaderManager* m_pDynamicLoaderManager;
   ukernel::MockAPIPosix*    m_pPosixAPI { nullptr };
};

void UTDynamicLoaderManager::SetUp()
{
   MockDynamicLoaderManager::useMockSingleton         = true;
   MockDynamicLoaderManager::preventSingletonCreation = false;

   ukernel::MockPluginManager::useMockSingleton    = true;
   ukernel::MockInterfaceManager::useMockSingleton = true;

   m_pDynamicLoaderManager = (MockDynamicLoaderManager*) getInstanceOfDynamicLoaderManager();
   ASSERT_NE( nullptr, m_pDynamicLoaderManager );

   m_pPosixAPI = new ukernel::MockAPIPosix();
   ASSERT_NE( nullptr, m_pPosixAPI );
}

void UTDynamicLoaderManager::TearDown()
{
   releaseInstanceOfDynamicLoaderManager();
   ukernel::MockAPIPosix::deleteInstance();
   ukernel::MockPluginManager::useMockSingleton    = false;
   ukernel::MockInterfaceManager::useMockSingleton = false;
}

//! Scan and install a given folder which does not exists
TEST_F( UTDynamicLoaderManager, setup_noPluginManager )
{
   dia::ukernel::releaseInstanceOfPluginManager();
   dia::ukernel::MockPluginManager::preventSingletonCreation = true;

   EXPECT_EQ( DIA_FAILED, m_pDynamicLoaderManager->mock_setup() );

   dia::ukernel::MockPluginManager::preventSingletonCreation = false;
}

//! Scan and install a given folder which does not exists
TEST_F( UTDynamicLoaderManager, setup_setInterfaceFails )
{
   dia::ukernel::releaseInstanceOfInterfaceManager();
   dia::ukernel::MockInterfaceManager::preventSingletonCreation = true;

   EXPECT_EQ( DIA_FAILED, m_pDynamicLoaderManager->mock_setup() );

   dia::ukernel::MockInterfaceManager::preventSingletonCreation = false;
}

//! Scan and install a given folder which does not exist
TEST_F( UTDynamicLoaderManager, scanFolderForModulesAndInstall_doesNotExist )
{
   EXPECT_CALL( *m_pDynamicLoaderManager, scanFolderForModules( An<std::string const&>() ) ).WillOnce( Return( FAKE_RESULT ) );

   EXPECT_EQ( (tDiaResult) FAKE_RESULT, m_pDynamicLoaderManager->DynamicLoaderManager::scanFolderForModulesAndInstall( "/IDOESNOTEXIST/" ) );
}

/// Description:
///    Scan and install a given folder which exist
///
/// Expected result:
///    postEvent is called and return DIA_SUCCESS.
TEST_F( UTDynamicLoaderManager, scanFolderForModulesAndInstall_Exist )
{
   dia::ukernel::MockMicroCore::useMockSingleton = true;
   dia::ukernel::Factory*   l_pFactory   = dia::ukernel::getInstanceOfFactory();
   dia::ukernel::MicroCore* m_pMicroCore = dia::ukernel::createInstanceOfMicroCore( *l_pFactory );

   EXPECT_CALL( *m_pDynamicLoaderManager, scanFolderForModules( An<std::string const&>() ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( (ukernel::MockMicroCore&) ( *m_pMicroCore ), postEvent( An<std::shared_ptr<ukernel::Event>&>() ) ).Times( 1 );

   EXPECT_EQ( (tDiaResult) DIA_SUCCESS, m_pDynamicLoaderManager->DynamicLoaderManager::scanFolderForModulesAndInstall( "/IDOEEXIST/" ) );

   ukernel::MockMicroCore::deleteInstance();
   ukernel::releaseInstanceOfMicroCore();
   ukernel::releaseInstanceOfFactory();

   ukernel::MockMicroCore::useMockSingleton = false;
}

//! Scan a given folder which does not exist
TEST_F( UTDynamicLoaderManager, scanFolder_doesNotExist )
{
   EXPECT_EQ( DIA_E_FILE_DOES_NOT_EXIST, m_pDynamicLoaderManager->DynamicLoaderManager::scanFolderForModules( "/IDOESNOTEXIST/" ) );
}

/// Description:
///    Scan a given folder which exists but list files failed
///
/// Expected result:
///    scanFolderForModules returns DIA_E_FILE_OPEN_FAILED.
TEST_F( UTDynamicLoaderManager, scanFolder_existsButListFilesFails )
{
   ukernel::FileDir dir( "/tmp/extensions" );

   EXPECT_EQ( DIA_SUCCESS, dir.create() );

   ukernel::MockAPIPosix::setInstance( m_pPosixAPI );

   EXPECT_CALL( *m_pPosixAPI, popen( An<const char*>(), An<const char*>() ) ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( *m_pPosixAPI, perror( An<const char*>() ) ).Times( 1 );

   EXPECT_EQ( DIA_E_FILE_OPEN_FAILED, m_pDynamicLoaderManager->DynamicLoaderManager::scanFolderForModules( dir.getDirName() ) );
}

/// Description:
///    Scan a given folder which exists but fgets returns NullPtr
///
/// Expected result:
///    scanFolderForModules returns DIA_SUCCESS
TEST_F( UTDynamicLoaderManager, scanFolder_fgetsReturnsNullPtr )
{
   ukernel::FileDir dir( "/tmp/extensions" );

   EXPECT_EQ( DIA_SUCCESS, dir.create() );

   ukernel::MockAPIPosix::setInstance( m_pPosixAPI );

   EXPECT_CALL( *m_pPosixAPI, popen( An<const char*>(), An<const char*>() ) ).WillRepeatedly( Return( (FILE*) FAKE_PTR ) );
   EXPECT_CALL( *m_pPosixAPI, perror( An<const char*>() ) ).Times( 0 );
   EXPECT_CALL( *m_pPosixAPI, fgets( An<char*>(), An<int>(), (FILE*) FAKE_PTR /*An<FILE*>()*/ ) ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( *m_pPosixAPI, pclose( An<FILE*>() ) ).WillOnce( Return( 0 ) );

   EXPECT_EQ( DIA_SUCCESS, m_pDynamicLoaderManager->DynamicLoaderManager::scanFolderForModules( dir.getDirName() ) );
}

/// Description:
///    Scan a given folder which exists but pclose failed
///
/// Expected result:
///    scanFolderForModules returns DIA_E_FILE_CLOSE_FAILED.
TEST_F( UTDynamicLoaderManager, scanFolder_pcloseFails )
{
   ukernel::FileDir dir( "/tmp/extensions" );

   EXPECT_EQ( DIA_SUCCESS, dir.create() );

   ukernel::MockAPIPosix::setInstance( m_pPosixAPI );

   EXPECT_CALL( *m_pPosixAPI, popen( An<const char*>(), An<const char*>() ) ).WillRepeatedly( Return( (FILE*) FAKE_PTR ) );
   EXPECT_CALL( *m_pPosixAPI, perror( An<const char*>() ) ).Times( 0 );
   EXPECT_CALL( *m_pPosixAPI, fgets( An<char*>(), An<int>(), (FILE*) FAKE_PTR /*An<FILE*>()*/ ) ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( *m_pPosixAPI, pclose( An<FILE*>() ) ).WillOnce( Return( -1 ) );

   EXPECT_EQ( DIA_E_FILE_CLOSE_FAILED, m_pDynamicLoaderManager->DynamicLoaderManager::scanFolderForModules( dir.getDirName() ) );
}

/// Description:
///    Scan a given folder which exists but make module failed
///
/// Expected result:
///    scanFolderForModules returns DIA_E_MEMALLOC_FAILED.
TEST_F( UTDynamicLoaderManager, scanFolder_makeModuleFails )
{
   ukernel::FileDir dir( "/tmp/extensions" );

   EXPECT_EQ( DIA_SUCCESS, dir.create() );

   char* moduleName = (char*) "myTestModule.so";

   ukernel::MockAPIPosix::setInstance( m_pPosixAPI );

   EXPECT_CALL( *m_pPosixAPI, popen( An<const char*>(), An<const char*>() ) ).WillRepeatedly( Return( (FILE*) FAKE_PTR ) );
   EXPECT_CALL( *m_pPosixAPI, perror( An<const char*>() ) ).Times( 0 );
   {
      InSequence s;
      EXPECT_CALL( *m_pPosixAPI, fgets( An<char*>(), An<int>(), (FILE*) FAKE_PTR /*An<FILE*>()*/ ) ).WillOnce( Return( moduleName ) );
      EXPECT_CALL( *m_pPosixAPI, fgets( An<char*>(), An<int>(), (FILE*) FAKE_PTR /*An<FILE*>()*/ ) ).WillOnce( Return( nullptr ) );
   }
   EXPECT_CALL( *m_pPosixAPI, strpbrk( An<const char*>(), An<const char*>() ) ).WillOnce( Return( (char*) nullptr ) );
   EXPECT_CALL( *m_pDynamicLoaderManager, makeDynamicLoaderModule( An<std::string const&>() ) ).WillOnce( Return( ( std::shared_ptr<DynamicLoaderModule> ) nullptr ) );
   EXPECT_CALL( *m_pPosixAPI, pclose( An<FILE*>() ) ).WillOnce( Return( 0 ) );

   EXPECT_EQ( DIA_E_MEMALLOC_FAILED, m_pDynamicLoaderManager->DynamicLoaderManager::scanFolderForModules( dir.getDirName() ) );
}

/// Description:
///    Scan a given folder which exists but open module failed
///
/// Expected result:
///    scanFolderForModules returns DIA_E_DYNLOAD_OPEN_FAILED.
TEST_F( UTDynamicLoaderManager, scanFolder_openModuleFails )
{
   ukernel::FileDir dir( "/tmp/extensions" );

   EXPECT_EQ( DIA_SUCCESS, dir.create() );

   char  whitespace { '\t' };
   char* moduleName   = (char*) "myTestModule.so";
   auto  myTestModule = std::make_shared<MockDynamicLoaderModule>( moduleName );

   ukernel::MockAPIPosix::setInstance( m_pPosixAPI );

   EXPECT_CALL( *m_pPosixAPI, popen( An<const char*>(), An<const char*>() ) ).WillRepeatedly( Return( (FILE*) FAKE_PTR ) );
   EXPECT_CALL( *m_pPosixAPI, perror( An<const char*>() ) ).Times( 0 );
   EXPECT_CALL( *m_pPosixAPI, fgets( An<char*>(), An<int>(), (FILE*) FAKE_PTR /*An<FILE*>()*/ ) ).WillOnce( Return( moduleName ) );
   EXPECT_CALL( *m_pPosixAPI, strpbrk( An<const char*>(), An<const char*>() ) ).WillOnce( Return( &whitespace ) );
   EXPECT_CALL( *m_pDynamicLoaderManager, makeDynamicLoaderModule( An<std::string const&>() ) ).WillOnce( Return( ( std::shared_ptr<DynamicLoaderModule> ) myTestModule ) );
   EXPECT_CALL( *myTestModule, open( An<std::string const&>() ) ).WillOnce( Return( DIA_FAILED ) );
   EXPECT_CALL( *m_pPosixAPI, pclose( An<FILE*>() ) ).WillOnce( Return( 0 ) );

   EXPECT_EQ( DIA_E_DYNLOAD_OPEN_FAILED, m_pDynamicLoaderManager->DynamicLoaderManager::scanFolderForModules( dir.getDirName() ) );
   EXPECT_EQ( '\0', whitespace );
}

/// Description:
///    Scan a given folder for modules which exist
///
/// Expected result:
///    scanFolderForModules returns DIA_SUCCESS.
TEST_F( UTDynamicLoaderManager, scanFolder_succeeds )
{
   ukernel::FileDir dir( "/tmp/extensions" );

   EXPECT_EQ( DIA_SUCCESS, dir.create() );

   char* moduleName   = (char*) "myTestModule.so";
   auto  myTestModule = std::make_shared<MockDynamicLoaderModule>( moduleName );

   ukernel::MockAPIPosix::setInstance( m_pPosixAPI );

   EXPECT_CALL( *m_pPosixAPI, popen( An<const char*>(), An<const char*>() ) ).WillRepeatedly( Return( (FILE*) FAKE_PTR ) );
   EXPECT_CALL( *m_pPosixAPI, perror( An<const char*>() ) ).Times( 0 );
   {
      InSequence s;
      EXPECT_CALL( *m_pPosixAPI, fgets( An<char*>(), An<int>(), (FILE*) FAKE_PTR /*An<FILE*>()*/ ) ).WillOnce( Return( moduleName ) );
      EXPECT_CALL( *m_pPosixAPI, fgets( An<char*>(), An<int>(), (FILE*) FAKE_PTR /*An<FILE*>()*/ ) ).WillOnce( Return( nullptr ) );
   }
   EXPECT_CALL( *m_pPosixAPI, strpbrk( An<const char*>(), An<const char*>() ) ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( *m_pDynamicLoaderManager, makeDynamicLoaderModule( An<std::string const&>() ) ).WillOnce( Return( ( std::shared_ptr<DynamicLoaderModule> ) myTestModule ) );
   EXPECT_CALL( *myTestModule, open( An<std::string const&>() ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *m_pPosixAPI, pclose( An<FILE*>() ) ).WillOnce( Return( 0 ) );

   EXPECT_EQ( (std::size_t) 0, m_pDynamicLoaderManager->mock_getLoadedModulesRepo().size() );
   EXPECT_EQ( DIA_SUCCESS, m_pDynamicLoaderManager->DynamicLoaderManager::scanFolderForModules( dir.getDirName() ) );
   EXPECT_EQ( (std::size_t) 1, m_pDynamicLoaderManager->mock_getLoadedModulesRepo().size() );
}

/// Description:
///    Call Interface methods to satisfy code coverage.
///
/// Expected result:
///    No return values
TEST_F( UTDynamicLoaderManager, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   m_pDynamicLoaderManager->makeDynamicLoaderModule( "Test", "in order to call makeDynamicLoaderModule in source code" );
}

} // namespace dynamic_loader

} // namespace dia
