//*********************************************************************************************************************
//
//   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//  | | / / _ \/_  __/ __/
//  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as
//  | | /   \   /  /  /_                  well as the
//  |___/_/|_| /_/ /___/          communication of its contents to others without explicit
//  authorization is prohibited.
//                                Offenders will be held liable for the payment of damages.
//                                All rights reserved in the event of the grant of a patent, utility
//                                model or design.
//
//*********************************************************************************************************************
/// @file
/// @brief     Unit test for CertificateCreator class
/// @author    VRTE security team
/// @copyright 2022

#include "AlgId.hpp"
#include "IpcHelper.hpp"
#include "mem_region.h"
#include "x509/CertificateCreator.hpp"
#include "x509/X509ProviderHandler.hpp"
#include "x509/X509ProviderImpl.hpp"
#include "ObjectAllocator.hpp"
#include "ObjectLimits.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include <iostream>
#include <memory>
#include <utility>
#include <vector>

namespace ara
{
namespace crypto
{
namespace x509
{
namespace ut
{
using ::testing::NiceMock;
using ::testing::NotNull;
using ::testing::Pointee;

#define DEFAULT_BYTE_ARRAY ("1234567890")
#define ALTERNATIVE_BYTE_ARRAY ("24680")

ara::crypto::ipc::certificateAttributes decodedCert{ara::crypto::Serializable::kFormatDerEncoded,
                                                    0,
                                                    std::numeric_limits<time_t>::min(),
                                                    std::numeric_limits<time_t>::min(),
                                                    sizeof(DEFAULT_BYTE_ARRAY),
                                                    sizeof(DEFAULT_BYTE_ARRAY),
                                                    sizeof(DEFAULT_BYTE_ARRAY),
                                                    sizeof(DEFAULT_BYTE_ARRAY),
                                                    sizeof(DEFAULT_BYTE_ARRAY),
                                                    sizeof(DEFAULT_BYTE_ARRAY),
                                                    DEFAULT_BYTE_ARRAY,
                                                    DEFAULT_BYTE_ARRAY,
                                                    DEFAULT_BYTE_ARRAY,
                                                    DEFAULT_BYTE_ARRAY,
                                                    DEFAULT_BYTE_ARRAY,
                                                    DEFAULT_BYTE_ARRAY,
                                                    CtxAlgId::KEM_RSA_4096,
                                                    CtxAlgId::SHA_512,
                                                    CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096,
                                                    0,
                                                    std::numeric_limits<size_t>::min(),
                                                    0};

class TestCertificateCreator : public ::testing::Test
{
protected:
    void* mMem{nullptr};

    void SetUp() override
    {
        ara::crypto::GlobalMemoryPool::get().initialize(1000);
        mMem = malloc(GetObjectAllocator().GetNeededSize());
        GetObjectAllocator().Init(mMem, GetObjectAllocator().GetNeededSize());
    }

    void TearDown() override
    {
        ara::crypto::GlobalMemoryPool::get().deinitialize();
        free(mMem);
    }
};

TEST_F(TestCertificateCreator, ParseCert)
{
    const auto dummyCertHandleId = 123;
    CertificateCreator certCreator{};
    X509Provider* provider = nullptr;
    auto cert = certCreator.CreateCertificate(*provider, dummyCertHandleId, decodedCert);
}

TEST_F(TestCertificateCreator, CertificateObjectCreationFailNewIPCConnectionErr)
{
    const auto dummyCertHandleId = 123;
    CertificateCreator certCreator{};
    X509Provider* provider = nullptr;
    ipc::ut::IpcConnectionFactoryWillReturnNull obj;
    auto cert = certCreator.CreateCertificate(*provider, dummyCertHandleId, decodedCert);
}

TEST_F(TestCertificateCreator, CreateCertificateAllocFails)
{
    const auto dummyCertHandleId = 123;
    CertificateCreator certCreator{};
    X509Provider* provider = nullptr;

    std::vector<Certificate::Uptr> certificates;

    for (size_t i = 0; i < kCryptoX509ImplCount; i++)
    {
        auto c = certCreator.CreateCertificate(*provider, dummyCertHandleId, decodedCert);
        ASSERT_TRUE(c) << c.Error().Message();

        certificates.push_back(std::move(c).Value());
    }
    auto c = certCreator.CreateCertificate(*provider, dummyCertHandleId, decodedCert);
    ASSERT_FALSE(c);
    ASSERT_TRUE(c.CheckError(CryptoErrc::kBusyResource)) << c.Error().Message();
}

} // namespace ut
} // namespace x509
} // namespace crypto
} // namespace ara
