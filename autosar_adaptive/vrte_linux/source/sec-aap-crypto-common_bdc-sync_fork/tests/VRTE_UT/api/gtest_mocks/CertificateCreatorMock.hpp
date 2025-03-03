//*********************************************************************************************************************
//
//   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//  | | / / _ \/_  __/ __/
//  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as
//  well as the
//  |___/_/|_| /_/ /___/          communication of its contents to others without explicit
//  authorization is prohibited.
//                                Offenders will be held liable for the payment of damages.
//                                All rights reserved in the event of the grant of a patent, utility
//                                model or design.
//
//*********************************************************************************************************************
/// @file      CertificateCreatorMock.hpp
/// @brief
/// @author    VRTE security team
/// @copyright 2021
///
#ifndef TESTS_VRTE_UT_MOCKS_CONNECTIONCREATORMOCK
#define TESTS_VRTE_UT_MOCKS_CONNECTIONCREATORMOCK
#include "x509/ICertificateCreator.hpp"
#include <gmock/gmock.h> //This is a standard header file required to utilize gmock features.
namespace ara
{
namespace crypto
{
namespace x509
{
class CertificateCreatorMock : public ICertificateCreator
{
public:
    CertificateCreatorMock()
    {
        ON_CALL(*this, CreateCertificate)
            .WillByDefault(testing::Return(testing::ByMove(
                core::Result<Certificate::Uptr>::FromError(CryptoErrc::kRuntimeFault))));
    }

    MOCK_METHOD(core::Result<Certificate::Uptr>,
                CreateCertificate,
                (X509Provider & provider,
                 uint32_t certInterfaceHandle,
                 const ara::crypto::ipc::certificateAttributes& decodedCert),
                (override));
};
} // namespace x509
} // namespace crypto
} // namespace ara
#endif /* TESTS_VRTE_UT_MOCKS_CONNECTIONCREATORMOCK */
