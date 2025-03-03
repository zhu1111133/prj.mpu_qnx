#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "MockDl.hpp"
#include "MockDir.hpp"
#include "MockIKeyManagerConfig.hpp"

#include "provider-sample.hpp"
#include "providers/CryptoProviderRegistryFactory.hpp"
#include "StubConfigFactoryEcucfg.hpp"
#include <dirent.h>


namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace ::testing;
using namespace svc::crypto::providers;
using namespace svc::crypto::config;
using namespace svc::crypto::config::test;

class DaemonCryptoProviderRegistryFactory : public ::testing::Test
{
protected:
    NiceMock<MockDl> mDl;
    NiceMock<MockDir> mDir;
    dirent exDirent;
    const std::string empty_path;
    DIR exDir;

    DaemonCryptoProviderRegistryFactory()
    {
        CryptoProviderRegistryFactory::GetInstance();
    }

    auto& expectAllCommonInitCalls()
    {
        auto& configMock =
            static_cast<MockIKeyManagerConfig&>(svc::crypto::config::GetInstance());

        const char* exLib = "UtLibSample.so";
        size_t i;
 
        for(i=0; i<sizeof(exDirent.d_name) - 1 && exLib[i] != '\0'; i++){
	        exDirent.d_name[i] = exLib[i];}
        exDirent.d_name[i]='\0';

        EXPECT_CALL(configMock, GetCryptoProviderIdMapping)
            .WillOnce(Return(ara::core::Result<CryptoProviderIdMapping>::FromValue()));
        EXPECT_CALL(mDir, opendir(_))
            .WillOnce(Return(&exDir));
        auto& expectFirst =
        EXPECT_CALL(mDir, readdir(_))
            .WillOnce(Return(&exDirent));
        auto& expectSecond =
        EXPECT_CALL(mDir, readdir(_))
            .Times(1)
            .After(expectFirst)
            .WillOnce(Return(static_cast<dirent*>(NULL)));
        auto& expectThird =
        EXPECT_CALL(mDir, closedir(_))
            .Times(1)
            .After(expectSecond)
            .WillOnce(Return(0U));

        return expectThird;
    }
};

TEST_F(DaemonCryptoProviderRegistryFactory, Init_NoDirectoryOpen_Failure)
{
    auto& configMock =
        static_cast<MockIKeyManagerConfig&>(svc::crypto::config::GetInstance());

    EXPECT_CALL(configMock, GetCryptoProviderIdMapping)
        .WillOnce(Return(ara::core::Result<CryptoProviderIdMapping>::FromValue()));
    EXPECT_CALL(mDir, opendir(_))
        .WillOnce(Return(static_cast<DIR*>(nullptr)));
    auto retVal = CryptoProviderRegistryFactory::GetInstance().Init(empty_path);
    ASSERT_TRUE(retVal);
}

TEST_F(DaemonCryptoProviderRegistryFactory, Init_noLibrariesToRead_Success)
{
    auto& configMock =
            static_cast<MockIKeyManagerConfig&>(svc::crypto::config::GetInstance());

    EXPECT_CALL(configMock, GetCryptoProviderIdMapping)
        .WillOnce(Return(ara::core::Result<CryptoProviderIdMapping>::FromValue()));
    EXPECT_CALL(mDir, opendir(_))
        .WillOnce(Return(&exDir));
    EXPECT_CALL(mDir, readdir(_))
            .Times(1)
            .WillOnce(Return(static_cast<dirent*>(NULL)));
    EXPECT_CALL(mDir, closedir(_))
        .Times(1)
        .WillOnce(Return(0U));
    auto retVal = CryptoProviderRegistryFactory::GetInstance().Init(empty_path);
    ASSERT_TRUE(retVal);
}

TEST_F(DaemonCryptoProviderRegistryFactory, Init_CryptoProviderIdMapping_Failure)
{
    auto& configMock =
        static_cast<MockIKeyManagerConfig&>(svc::crypto::config::GetInstance());

    EXPECT_CALL(configMock, GetCryptoProviderIdMapping)
        .WillOnce(Return(ara::core::Result<CryptoProviderIdMapping>
                    ::FromError(ara::crypto::CryptoErrc::kEmptyContainer)));
    auto retVal = CryptoProviderRegistryFactory::GetInstance().Init(empty_path);
    ASSERT_TRUE(retVal);
}

TEST_F(DaemonCryptoProviderRegistryFactory, Init_OpenProviderLib_Failure)
{
    auto& expectCommon = expectAllCommonInitCalls();
    EXPECT_CALL(mDl, dlopen(_,_))
        .Times(1)
        .After(expectCommon)
        .WillOnce(Return(nullptr));

    auto retVal = CryptoProviderRegistryFactory::GetInstance().Init(empty_path);
    ASSERT_TRUE(retVal);
}

TEST_F(DaemonCryptoProviderRegistryFactory, Init_LoadingSharedLibrary_Failure)
{
    char* dlsym_error = new char();
    uint8_t* dlopenHandle = NULL;

    auto& expectCommon = expectAllCommonInitCalls();
    auto& expectForth = 
    EXPECT_CALL(mDl, dlopen(_,_))
        .Times(1)
        .After(expectCommon)
        .WillOnce(Return(dlopenHandle)); 
    EXPECT_CALL(mDl, dlerror())
        .Times(1)
        .After(expectForth)
        .WillOnce(Return(dlsym_error));

    auto retVal = CryptoProviderRegistryFactory::GetInstance().Init(empty_path);
    ASSERT_TRUE(retVal);

    delete dlopenHandle;
    delete dlsym_error;
}

TEST_F(DaemonCryptoProviderRegistryFactory, Init_LoadSymbolCreate_Failure)
{
    char* dlsym_error = new char();
    uint8_t* dlopenHandle = new uint8_t;

    auto& expectCommon = expectAllCommonInitCalls();
    auto& expectForth =
    EXPECT_CALL(mDl, dlopen(_,_))
        .Times(1)
        .After(expectCommon)
        .WillOnce(Return(dlopenHandle));
    auto& expectFifth = 
    EXPECT_CALL(mDl, dlerror())
        .Times(1)
        .After(expectForth)
        .WillOnce(Return(nullptr));    
    auto& expectSixth = 
    EXPECT_CALL(mDl, dlerror())
        .Times(1)
        .After(expectFifth)
        .WillOnce(Return(dlsym_error));
    EXPECT_CALL(mDl, dlclose(_))
        .Times(1)
        .After(expectSixth)
        .WillOnce(Return(0U));

    auto retVal = CryptoProviderRegistryFactory::GetInstance().Init(empty_path);
    ASSERT_TRUE(retVal);

    delete dlopenHandle;
    delete dlsym_error;
}

TEST_F(DaemonCryptoProviderRegistryFactory, Init_LoadSymbolDestroy_Failure)
{
    char* dlsym_error = new char();
    uint8_t* dlopenHandle = new uint8_t;
    size_t size_dlsymbHandle = sizeof(IDynamicProvider);
    size_t* dlsymbHandle = new size_t[size_dlsymbHandle];

    auto& expectCommon = expectAllCommonInitCalls();
    auto& expectForth =
    EXPECT_CALL(mDl, dlopen(_,_))
        .Times(1)
        .After(expectCommon)
        .WillOnce(Return(dlopenHandle));
    auto& expectSixth = 
    EXPECT_CALL(mDl, dlerror())
        .Times(1)
        .After(expectForth)
        .WillOnce(Return(nullptr));
    auto& expectSeventh =
    EXPECT_CALL(mDl, dlerror())
        .Times(1)
        .After(expectSixth)
        .WillOnce(Return(dlsym_error));
    EXPECT_CALL(mDl, dlclose(_))
        .Times(1)
        .After(expectSeventh)
        .WillOnce(Return(0U));

    auto retVal = CryptoProviderRegistryFactory::GetInstance().Init(empty_path);
    ASSERT_TRUE(retVal);

    delete dlopenHandle;
    delete dlsym_error;
    delete dlsymbHandle;
}

TEST_F(DaemonCryptoProviderRegistryFactory, Init_ProviderNotConfigured_Success)
{
    uint8_t* dlopenHandle = new uint8_t;

    auto& expectCommon = expectAllCommonInitCalls();
    auto& expectForth =
    EXPECT_CALL(mDl, dlopen(_,_))
        .Times(1)
        .After(expectCommon)
        .WillOnce(Return(dlopenHandle));
    auto& expectFifth =
    EXPECT_CALL(mDl, dlerror())
        .Times(1)
        .After(expectForth)
        .WillOnce(Return(nullptr));
    auto& expectSixth = 
    EXPECT_CALL(mDl, providerSelect())
        .Times(1)
        .After(expectFifth)
        .WillOnce(Return(0));
    auto& expectSeventh =
    EXPECT_CALL(mDl, dlerror())
        .Times(1)
        .After(expectSixth)
        .WillOnce(Return(nullptr));
    auto& expectEighth =
    EXPECT_CALL(mDl, dlerror())
        .Times(1)
        .After(expectSeventh)
        .WillOnce(Return(nullptr));
    EXPECT_CALL(mDl, dlclose(_))
        .Times(1)
        .After(expectEighth)
        .WillOnce(Return(0U));

    auto retVal = CryptoProviderRegistryFactory::GetInstance().Init(empty_path);
    ASSERT_TRUE(retVal);

    delete dlopenHandle;
}

TEST_F(DaemonCryptoProviderRegistryFactory, Init_WithNoNameProvider_Failure)
{
    uint8_t* dlopenHandle = new uint8_t;

    auto& expectCommon = expectAllCommonInitCalls();
    auto& expectForth =
    EXPECT_CALL(mDl, dlopen(_,_))
        .Times(1)
        .After(expectCommon)
        .WillOnce(Return(dlopenHandle));
    auto& expectFifth =
    EXPECT_CALL(mDl, dlerror())
        .Times(1)
        .After(expectForth)
        .WillOnce(Return(nullptr));
    auto& expectSixth = 
    EXPECT_CALL(mDl, providerSelect())
        .Times(3)
        .After(expectFifth)
        .WillRepeatedly(Return(2));
    auto& expectSeventh =
    EXPECT_CALL(mDl, dlerror())
        .Times(1)
        .After(expectSixth)
        .WillOnce(Return(nullptr));
    auto& expectEighth =
    EXPECT_CALL(mDl, dlerror())
        .Times(1)
        .After(expectSeventh)
        .WillOnce(Return(nullptr));
    EXPECT_CALL(mDl, dlclose(_))
        .Times(1)
        .After(expectEighth)
        .WillOnce(Return(0U));

    auto retVal = CryptoProviderRegistryFactory::GetInstance().Init(empty_path);
    ASSERT_TRUE(retVal);

    delete dlopenHandle;
}

TEST_F(DaemonCryptoProviderRegistryFactory, Init_WithNullptrProvider_Failure)
{
    uint8_t* dlopenHandle = new uint8_t;

    auto& expectCommon = expectAllCommonInitCalls();
    auto& expectForth =
    EXPECT_CALL(mDl, dlopen(_,_))
        .Times(1)
        .After(expectCommon)
        .WillOnce(Return(dlopenHandle));
    auto& expectFifth =
    EXPECT_CALL(mDl, dlerror())
        .Times(1)
        .After(expectForth)
        .WillOnce(Return(nullptr));
    auto& expectSixth =
    EXPECT_CALL(mDl, providerSelect())
        .Times(4)
        .After(expectFifth)
        .WillRepeatedly(Return(3));
    auto& expectSeventh =
    EXPECT_CALL(mDl, dlerror())
        .Times(1)
        .After(expectSixth)
        .WillOnce(Return(nullptr));
    auto& expectEighth =
    EXPECT_CALL(mDl, dlerror())
        .Times(1)
        .After(expectSeventh)
        .WillOnce(Return(nullptr));
    EXPECT_CALL(mDl, dlclose(_))
        .Times(1)
        .After(expectEighth)
        .WillOnce(Return(0U));

    auto retVal = CryptoProviderRegistryFactory::GetInstance().Init(empty_path);
    ASSERT_TRUE(retVal);

    delete dlopenHandle;
}

TEST_F(DaemonCryptoProviderRegistryFactory, Init_ConfiguredProvider_Success)
{
    auto& configMock =
        static_cast<MockIKeyManagerConfig&>(svc::crypto::config::GetInstance());

    DIR exDirL;
    dirent exDirentL;
    uint8_t* dlopenHandle = new uint8_t;
    const char* exLib = "UtLibSample.so";
    size_t i;
 
    for(i=0; i<sizeof(exDirent.d_name) - 1 && exLib[i] != '\0'; i++){
	    exDirent.d_name[i] = exLib[i];}
    exDirent.d_name[i]='\0';

    CryptoProviderIdMapping givenMap{
        {
            "SAMPLE_PROVIDER_1", // Dummy Crypto provider id = 4
            4
        }
    };

    EXPECT_CALL(configMock, GetCryptoProviderIdMapping)
        .WillOnce(Return(ara::core::Result<CryptoProviderIdMapping>::FromValue(givenMap)));
    EXPECT_CALL(mDir, opendir(_))
        .WillOnce(Return(&exDirL));
    auto& expectFirst =
    EXPECT_CALL(mDir, readdir(_))
        .WillOnce(Return(&exDirentL));
    auto& expectSecond =
    EXPECT_CALL(mDir, readdir(_))
        .Times(1)
        .After(expectFirst)
        .WillOnce(Return(static_cast<dirent*>(NULL)));
    auto& expectThird =
    EXPECT_CALL(mDir, closedir(_))
        .Times(1)
        .After(expectSecond)
        .WillOnce(Return(0U));
    auto& expectForth =
    EXPECT_CALL(mDl, dlopen(_,_))
        .Times(1)
        .After(expectThird)
        .WillOnce(Return(dlopenHandle));
    auto& expectFifth =
    EXPECT_CALL(mDl, dlerror())
        .Times(1)
        .After(expectForth)
        .WillOnce(Return(nullptr));
    auto& expectSixth = 
    EXPECT_CALL(mDl, providerSelect())
        .Times(2)
        .After(expectFifth)
        .WillRepeatedly(Return(1));
    auto& expectSeventh =
    EXPECT_CALL(mDl, dlerror())
        .Times(1)
        .After(expectSixth)
        .WillOnce(Return(nullptr));
    EXPECT_CALL(mDl, dlerror())
        .Times(1)
        .After(expectSeventh)
        .WillOnce(Return(nullptr));

    auto retVal = CryptoProviderRegistryFactory::GetInstance().Init(empty_path);
    ASSERT_TRUE(retVal);

    delete dlopenHandle;
}

TEST_F(DaemonCryptoProviderRegistryFactory, GetFactory_Success)
{

    auto retVal = CryptoProviderRegistryFactory::GetInstance().GetFactory(4);
    ASSERT_NE(retVal, nullptr);
}

TEST_F(DaemonCryptoProviderRegistryFactory, Init_NewPathAssignment_Failure)
{
    auto& configMock =
        static_cast<MockIKeyManagerConfig&>(svc::crypto::config::GetInstance());

    const std::string new_path = "new/path";

    EXPECT_CALL(configMock, GetCryptoProviderIdMapping)
        .WillOnce(Return(ara::core::Result<CryptoProviderIdMapping>
                    ::FromError(ara::crypto::CryptoErrc::kEmptyContainer)));
    auto retVal = CryptoProviderRegistryFactory::GetInstance().Init(new_path);
    ASSERT_TRUE(retVal);
}

TEST_F(DaemonCryptoProviderRegistryFactory, DeInit_Success)
{
    EXPECT_CALL(mDl, dlclose(_));
    CryptoProviderRegistryFactory::GetInstance().Deinit();
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
