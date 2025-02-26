/*!
 * \file
 *
 * \brief      Contains unit tests for class dia::DynamicLoaderModule
 *
 * \details    Contains unit tests for class dia::DynamicLoaderModule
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

#include <dia_DynamicLoaderModule.h>
#include <dia_APIPosix.h>
#include <dia_MockAPIPosix.h>

using namespace ::testing;

namespace dia {

namespace dynamic_loader {

constexpr uint32_t  FAKE_UINT32_01 = 0x00001111;
constexpr uint32_t  FAKE_UINT32_02 = 0x00002222;
constexpr uint32_t* FAKE_PTR_01    = const_cast<uint32_t*>( &FAKE_UINT32_01 );
constexpr uint32_t* FAKE_PTR_02    = const_cast<uint32_t*>( &FAKE_UINT32_02 );

class MyTestDynamicLoaderModule
   : public DynamicLoaderModule
{
public:
   MyTestDynamicLoaderModule() = delete;

   MyTestDynamicLoaderModule( std::string const& f_ModuleLibraryName )
      : DynamicLoaderModule( f_ModuleLibraryName )
   {
   }

   MyTestDynamicLoaderModule( std::unique_ptr<ukernel::PluginEntryObject> f_Manifest )
      : DynamicLoaderModule( std::move( f_Manifest ) )
   {
   }

   ~MyTestDynamicLoaderModule()
   {
   }

   void setModuleHandle( void* f_fakeModuleHandle )
   {
      m_pModuleHandle = f_fakeModuleHandle;
   }
};

class UTDynamicLoaderModule
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<MyTestDynamicLoaderModule> m_TestObj { nullptr };
   ukernel::MockAPIPosix*                     m_pDllAPI { nullptr };
};

// ------------------------------------------------------------------

void UTDynamicLoaderModule::SetUp()
{
   m_TestObj = std::make_shared<MyTestDynamicLoaderModule>( "TestModule" );
   ASSERT_NE( nullptr, m_TestObj );
   m_pDllAPI = new ukernel::MockAPIPosix();
   ASSERT_NE( nullptr, m_pDllAPI );
}

// ------------------------------------------------------------------

void UTDynamicLoaderModule::TearDown()
{
   ukernel::MockAPIPosix::deleteInstance();
   m_TestObj = nullptr;
}

//-----------------------------------------------------------------------------

TEST_F( UTDynamicLoaderModule, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   ASSERT_EQ( false, m_TestObj->isOpen() );
}

// ------------------------------------------------------------------

TEST_F( UTDynamicLoaderModule, getName )
{
   EXPECT_EQ( "TestModule", m_TestObj->getName() );
}

// ------------------------------------------------------------------

TEST_F( UTDynamicLoaderModule, open_NOK )
{
   EXPECT_EQ( DIA_E_DYNLOAD_OPEN_FAILED, m_TestObj->open( "/DOESNOTEXIST" ) );
}

/// Description:
///    open function failed but with m_upManifest is not nullptr
///
/// Expected result:
///    return DIA_E_DYNLOAD_OPEN_FAILED.
TEST_F( UTDynamicLoaderModule, open_NOK_with_upManifest_not_nullptr )
{
   std::unique_ptr<ukernel::PluginEntryObject> upPluginEntryObject = std::make_unique<ukernel::PluginEntryObject>( "Test" );

   upPluginEntryObject->setLoaderFlags( 0xFFFFFFFF );
   DynamicLoaderModule testObj( std::move( upPluginEntryObject ) );

   EXPECT_EQ( DIA_E_DYNLOAD_OPEN_FAILED, testObj.open( "/DOESNOTEXIST" ) );
}

/// Description:
///    open function of with m_upManifest is not nullptr
///
/// Expected result:
///    return DIA_SUCCESS.
TEST_F( UTDynamicLoaderModule, open_OK )
{
   std::unique_ptr<ukernel::PluginEntryObject> upPluginEntryObject = std::make_unique<ukernel::PluginEntryObject>( "Test" );

   upPluginEntryObject->setLoaderFlags( 0x0 );
   ukernel::MockAPIPosix::setInstance( m_pDllAPI );
   EXPECT_CALL( *m_pDllAPI, dlopen( An<const char*>(), An<int>() ) ).WillRepeatedly( Return( FAKE_PTR_01 ) );
   DynamicLoaderModule testObj( std::move( upPluginEntryObject ) );

   EXPECT_EQ( DIA_SUCCESS, testObj.open( "/EXIST" ) );
}

TEST_F( UTDynamicLoaderModule, loadSymbol_Failed_InvalidHandle )
{
   const char* pSymbolName { "dummy_symbol" };
   int*        pDummySymbol { nullptr };

   EXPECT_EQ( DIA_E_DYNLOAD_INVALID_HANDLE, m_TestObj->loadSymbol<int*>( pSymbolName, &pDummySymbol ) );
   EXPECT_EQ( nullptr, m_TestObj->loadSymbol( pSymbolName ) );
}

TEST_F( UTDynamicLoaderModule, loadSymbol_Failed_InvalidSymbolPointerPassed )
{
   const char* pSymbolName { "dummy_symbol" };

   // set a module handle that is not a nullptr to simulate that the shared object was opened before
   m_TestObj->setModuleHandle( (void*) FAKE_PTR_01 );

   EXPECT_EQ( DIA_E_DYNLOAD_INVALID_POINTER, m_TestObj->loadSymbol<int*>( pSymbolName, nullptr ) );
}

TEST_F( UTDynamicLoaderModule, loadSymbol_Failed_Symbol_is_nullptr )
{
   const char* pSymbolName { "dummy_symbol" };
   char        pErrorMessage[] = { "No Symbol Found." };
   int*        pDummySymbol { nullptr };

   // set a module handle that is not a nullptr to simulate that the shared object was opened before
   m_TestObj->setModuleHandle( (void*) FAKE_PTR_01 );

   ukernel::MockAPIPosix::setInstance( m_pDllAPI );

   EXPECT_CALL( *m_pDllAPI, dlsym( An<void*>(), An<const char*>() ) ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( *m_pDllAPI, dlerror() ).WillRepeatedly( Return( pErrorMessage ) );

   EXPECT_EQ( DIA_E_DYNLOAD_INVALID_SYMBOL, m_TestObj->loadSymbol<int*>( pSymbolName, &pDummySymbol ) );
   EXPECT_EQ( nullptr, m_TestObj->loadSymbol( pSymbolName ) );
}

TEST_F( UTDynamicLoaderModule, loadSymbol_Success )
{
   const char* pSymbolName { "dummy_symbol" };
   char        pErrorMessage[] = { "No Symbol Found." };
   int*        pDummySymbol { nullptr };

   // set a module handle that is not a nullptr to simulate that the shared object was opened before
   m_TestObj->setModuleHandle( (void*) FAKE_PTR_01 );

   ukernel::MockAPIPosix::setInstance( m_pDllAPI );

   EXPECT_CALL( *m_pDllAPI, dlsym( An<void*>(), An<const char*>() ) ).WillRepeatedly( Return( (void*) FAKE_PTR_02 ) );
   EXPECT_CALL( *m_pDllAPI, dlerror() ).WillRepeatedly( Return( pErrorMessage ) );

   EXPECT_NE( nullptr, m_TestObj->loadSymbol( pSymbolName ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->loadSymbol<int*>( pSymbolName, &pDummySymbol ) );
   EXPECT_EQ( (void*) FAKE_PTR_02, pDummySymbol );
}

// ------------------------------------------------------------------

} // namespace dynamic_loader

} // namespace dia
