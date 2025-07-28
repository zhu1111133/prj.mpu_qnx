//*********************************************************************************************************************
//////
//////   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//////  | | / / _ \/_  __/ __/
//////  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this
/// document
///// as /  | | /   \   /  /  /_                  well as the /  |___/_/|_| /_/ /___/ communication
/// of
///// its contents to others without explicit /  authorization is prohibited. / Offenders will be
/// held
///// liable for the payment of damages. /                                All rights reserved in the
///// event of the grant of a patent, utility /                                model or design.
//////
//////*********************************************************************************************************************
/////// @file      X509DnImpl.cpp
/////// @brief     Unit test  for X509DnImpl class
///////// @author  VRTE security team
/////// @copyright  2022
#include "AlgId.hpp"
#include "CertificateCreatorMock.hpp"
#include "CryptoLog.hpp"
#include "IpcHelper.hpp"
#include "crypto_error_domain.h"
#include "x509/X509DNImpl.hpp"
#include "x509/X509ProviderHandler.hpp"
#include "x509/X509ProviderImpl.hpp"
#include <sstream>
namespace ara
{
namespace crypto
{
namespace X509
{
namespace test
{
using namespace ara::crypto::x509;
/// @brief Unit Test of class TestX509DnImpl
/////////
///////// @defgroup testX509Dn_Unit_Test testX509Dn Unit Tests
///////// @verbatim embed:rst:leading-slashes
/////////   .. test_spec:: X509DnImpl Unit Test
/////////      :id: TS_UNIT_testX509Dn
/////////      :status: accepted
/////////      :tests:
/////////      :satisfied_by: UT_TESTFILE_X509Dn
/////////
/////////      **Test Scope**
/////////
/////////      | Verify the behaviour of X509DnFile. This tests all elements and methods of the
/// class.
/////////
/////////      **Test Design**
/////////
/////////      Google test with interfaces for testX509Dn.
/////////
///////// @endverbatim
class testX509Dn : public ::testing::Test
{
public:
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<ara::crypto::x509::CertificateCreatorMock> certificateCreator =
        std::make_unique<ara::crypto::x509::CertificateCreatorMock>();
    std::unique_ptr<ara::crypto::x509::X509Provider> lX509ProviderImpl =
        std::make_unique<ara::crypto::x509::X509ProviderImpl>(
            std::make_unique<ara::crypto::x509::CertificateCreatorMock>(),
            ipc::Connection::Uptr{ipc.mMock});
    ara::crypto::x509::X509Provider* providerObj = lX509ProviderImpl.get();
    static const std::uint32_t kMaxAttributeId{23};
    mutable std::array<std::pair<std::string, std::string>, kMaxAttributeId> mAttr;

protected:
    void SetUp() override
    {
        ara::crypto::GlobalMemoryPool::get().initialize(1000);
    }

    void TearDown() override
    {
        ara::crypto::GlobalMemoryPool::get().deinitialize();
    }
};

TEST_F(testX509Dn, Provider)
{
    X509DNImpl obj(*providerObj);
    obj.MyProvider();
}

TEST_F(testX509Dn, ExportPublicNotSupported)
{
    X509DNImpl obj(*providerObj);
    Serializable::FormatId id = 3;
    auto exportedPublicly = obj.ExportPublicly(id);
    ASSERT_TRUE(exportedPublicly.CheckError(CryptoErrorDomain::Errc::kUnsupported));
}

TEST_F(testX509Dn, GettingString)
{
    X509DNImpl obj(*providerObj, "CN=abc");
    auto stringVal = obj.GetDnString();
    ASSERT_TRUE(stringVal.HasValue());
    auto result = stringVal.Value();
    ASSERT_EQ(result, "CN=abc");
}

TEST_F(testX509Dn, SetDnEmptyDN)
{
    std::unique_ptr<X509DNImpl> obj1 = std::make_unique<X509DNImpl>(*providerObj, "");
    auto result1 = obj1->SetDn("/");
}

TEST_F(testX509Dn, SetDnInvalidDN)
{
    std::unique_ptr<X509DNImpl> obj1 = std::make_unique<X509DNImpl>(*providerObj, "");
    auto result1 = obj1->SetDn("DN/");
}

TEST_F(testX509Dn, SetDnInvalidAttr)
{
    std::unique_ptr<X509DNImpl> obj1 = std::make_unique<X509DNImpl>(*providerObj, "");
    auto result1 = obj1->SetDn("InvalidDN=M/");
}

TEST_F(testX509Dn, ParseDn)
{
    std::unique_ptr<X509DNImpl> obj1 = std::make_unique<X509DNImpl>(*providerObj, "CN=abc");
    auto result1 = obj1->SetDn("CN=abc");
    auto resultAttribute = obj1->GetAttribute(X509DN::AttributeId::kCommonName);
    ASSERT_TRUE(resultAttribute.HasValue());
    ASSERT_EQ("abc", resultAttribute.Value());

    std::unique_ptr<X509DNImpl> obj2 = std::make_unique<X509DNImpl>(*providerObj, "C=abc");
    auto result2 = obj2->SetDn("C=abc");
    auto resultAttribute2 = obj2->GetAttribute(X509DN::AttributeId::kCountry);
    ASSERT_TRUE(resultAttribute2.HasValue());
    ASSERT_EQ("abc", resultAttribute2.Value());

    std::unique_ptr<X509DNImpl> obj3 = std::make_unique<X509DNImpl>(*providerObj, "O=abc");
    auto result3 = obj3->SetDn("O=abc");
    auto resultAttribute3 = obj3->GetAttribute(X509DN::AttributeId::kOrganization);
    ASSERT_TRUE(resultAttribute3.HasValue());
    ASSERT_EQ("abc", resultAttribute3.Value());

    std::unique_ptr<X509DNImpl> obj4 = std::make_unique<X509DNImpl>(*providerObj, "DNK=abc");
    auto result4 = obj4->SetDn("DNK=abc");
    auto resultAttribute4 = obj4->GetAttribute(X509DN::AttributeId::kDnQualifier);
    ASSERT_TRUE(resultAttribute4.HasValue());
    ASSERT_EQ("abc", resultAttribute4.Value());

    std::unique_ptr<X509DNImpl> obj5 = std::make_unique<X509DNImpl>(*providerObj, "DNS=abc");
    auto result5 = obj5->SetDn("DNS=abc");
    auto resultAttribute5 = obj5->GetAttribute(X509DN::AttributeId::kDns);
    ASSERT_TRUE(resultAttribute5.HasValue());

    std::unique_ptr<X509DNImpl> obj6 = std::make_unique<X509DNImpl>(*providerObj, "DC=abc");
    auto result6 = obj6->SetDn("DC=abc");
    auto resultAttribute6 = obj6->GetAttribute(X509DN::AttributeId::kDomainComponent);
    ASSERT_TRUE(resultAttribute6.HasValue());
    ASSERT_EQ("abc", resultAttribute6.Value());

    std::unique_ptr<X509DNImpl> obj7 =
        std::make_unique<X509DNImpl>(*providerObj, "emailAddress=abc");
    auto result7 = obj7->SetDn("emailAddress=abc");
    auto resultAttribute7 = obj7->GetAttribute(X509DN::AttributeId::kEmail);
    ASSERT_TRUE(resultAttribute7.HasValue());
    ASSERT_EQ("abc", resultAttribute7.Value());

    std::unique_ptr<X509DNImpl> obj8 = std::make_unique<X509DNImpl>(*providerObj, "GN=abc");
    auto result8 = obj8->SetDn("GN=abc");
    auto resultAttribute8 = obj8->GetAttribute(X509DN::AttributeId::kGivenName);
    ASSERT_TRUE(resultAttribute8.HasValue());
    ASSERT_EQ("abc", resultAttribute8.Value());

    std::unique_ptr<X509DNImpl> obj9 =
        std::make_unique<X509DNImpl>(*providerObj, "UNSTRUCTUREDNAME=abc");
    auto result9 = obj9->SetDn("UNSTRUCTUREDNAME=abc");
    auto resultAttribute9 = obj9->GetAttribute(X509DN::AttributeId::kHostName);
    ASSERT_TRUE(resultAttribute9.HasValue());
    ASSERT_EQ("abc", resultAttribute9.Value());

    std::unique_ptr<X509DNImpl> obj10 =
        std::make_unique<X509DNImpl>(*providerObj, "UNSTRUCTUREDADDRESS=abc");
    auto result10 = obj10->SetDn("UNSTRUCTUREDADDRESS=abc");
    auto resultAttribute10 = obj10->GetAttribute(X509DN::AttributeId::kIpAddress);
    ASSERT_TRUE(resultAttribute10.HasValue());
    ASSERT_EQ("abc", resultAttribute10.Value());

    std::unique_ptr<X509DNImpl> obj11 = std::make_unique<X509DNImpl>(*providerObj, "L=abc");
    auto result11 = obj11->SetDn("L=abc");
    auto resultAttribute11 = obj11->GetAttribute(X509DN::AttributeId::kLocality);
    ASSERT_TRUE(resultAttribute11.HasValue());
    ASSERT_EQ("abc", resultAttribute11.Value());

    std::unique_ptr<X509DNImpl> obj12 = std::make_unique<X509DNImpl>(*providerObj, "OU=abc");
    auto result12 = obj12->SetDn("OU=abc");
    auto resultAttribute12 = obj12->GetAttribute(X509DN::AttributeId::kOrgUnit);
    ASSERT_TRUE(resultAttribute12.HasValue());
    ASSERT_EQ("abc", resultAttribute12.Value());

    std::unique_ptr<X509DNImpl> obj13 = std::make_unique<X509DNImpl>(*providerObj, "PC=abc");
    auto result13 = obj13->SetDn("PC=abc");
    auto resultAttribute13 = obj13->GetAttribute(X509DN::AttributeId::kPostalCode);
    ASSERT_TRUE(resultAttribute13.HasValue());
    ASSERT_EQ("abc", resultAttribute13.Value());

    std::unique_ptr<X509DNImpl> obj14 =
        std::make_unique<X509DNImpl>(*providerObj, "SERIALNUMBER=abc");
    auto result14 = obj14->SetDn("SERIALNUMBER=abc");
    auto resultAttribute14 = obj14->GetAttribute(X509DN::AttributeId::kSerialNumbers);
    ASSERT_TRUE(resultAttribute14.HasValue());
    ASSERT_EQ("abc", resultAttribute14.Value());

    std::unique_ptr<X509DNImpl> obj15 = std::make_unique<X509DNImpl>(*providerObj, "ST=abc");
    auto result15 = obj15->SetDn("ST=abc");
    auto resultAttribute15 = obj15->GetAttribute(X509DN::AttributeId::kState);
    ASSERT_TRUE(resultAttribute15.HasValue());
    ASSERT_EQ("abc", resultAttribute15.Value());

    std::unique_ptr<X509DNImpl> obj16 = std::make_unique<X509DNImpl>(*providerObj, "STREET=abc");
    auto result16 = obj16->SetDn("STREET=abc");
    auto resultAttribute16 = obj16->GetAttribute(X509DN::AttributeId::kStreet);
    ASSERT_TRUE(resultAttribute16.HasValue());
    ASSERT_EQ("abc", resultAttribute16.Value());

    std::unique_ptr<X509DNImpl> obj17 = std::make_unique<X509DNImpl>(*providerObj, "SN=abc");
    auto result17 = obj17->SetDn("SN=abc");
    auto resultAttribute17 = obj17->GetAttribute(X509DN::AttributeId::kSurname);
    ASSERT_TRUE(resultAttribute17.HasValue());
    ASSERT_EQ("abc", resultAttribute17.Value());

    std::unique_ptr<X509DNImpl> obj18 = std::make_unique<X509DNImpl>(*providerObj, "T=abc");
    auto result18 = obj18->SetDn("T=abc");
    auto resultAttribute18 = obj18->GetAttribute(X509DN::AttributeId::kTitle);
    ASSERT_TRUE(resultAttribute18.HasValue());
    ASSERT_EQ("abc", resultAttribute18.Value());

    std::unique_ptr<X509DNImpl> obj19 = std::make_unique<X509DNImpl>(*providerObj, "UID=abc");
    auto result19 = obj19->SetDn("UID=abc");
    auto resultAttribute19 = obj19->GetAttribute(X509DN::AttributeId::kUserId);
    ASSERT_TRUE(resultAttribute19.HasValue());
    ASSERT_EQ("abc", resultAttribute19.Value());

    std::unique_ptr<X509DNImpl> obj20 = std::make_unique<X509DNImpl>(*providerObj, "UID=abc");
    auto result20 = obj20->SetDn(
        ""
        "="
        "");
    auto resultAttribute20 = obj20->GetAttribute(X509DN::AttributeId::kGenerationQualifier);
    ASSERT_TRUE(resultAttribute20.HasValue());
    ASSERT_EQ("", resultAttribute20.Value());
}

TEST_F(testX509Dn, SetAttribute)
{
    std::unique_ptr<X509DNImpl> obj1 = std::make_unique<X509DNImpl>(*providerObj, "UID=abc");
    auto result1 = obj1->SetAttribute(X509DN::AttributeId::kCommonName, "UID=abc");
    ASSERT_TRUE(result1.HasValue());

    auto result2 = obj1->SetAttribute(X509DN::AttributeId::kCountry, "C=abc");
    ASSERT_TRUE(result2.HasValue());
}

TEST_F(testX509Dn, getAttributeWithIndex)
{
    std::unique_ptr<X509DNImpl> obj1 = std::make_unique<X509DNImpl>(*providerObj, "UID=abc");
    auto resultAttribute = obj1->GetAttribute(X509DN::AttributeId::kCommonName, 1);
    ASSERT_TRUE(resultAttribute.HasValue());
}

TEST_F(testX509Dn, SetAttributeWithWrongIndex)
{
    std::unique_ptr<X509DNImpl> obj1 = std::make_unique<X509DNImpl>(*providerObj, "UID=abc");
    auto result = obj1->SetAttribute(static_cast<X509DN::AttributeId>(23), "UID=abc");
    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kUnknownIdentifier));
}

TEST_F(testX509Dn, SetAttributeisPrintableEqualTo0)
{
    std::unique_ptr<X509DNImpl> obj1 = std::make_unique<X509DNImpl>(*providerObj, "UID=abc");
    auto result = obj1->SetAttribute(X509DN::AttributeId::kCommonName, "\n");
    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kUnexpectedValue));
}

TEST_F(testX509Dn, SetAttributeWithIndex)
{
    std::unique_ptr<X509DNImpl> obj1 = std::make_unique<X509DNImpl>(*providerObj, "UID=abc");
    auto result1 = obj1->SetAttribute(X509DN::AttributeId::kCommonName, 1, "UID=abc");
    ASSERT_TRUE(result1.HasValue());
    auto result2 = obj1->SetAttribute(X509DN::AttributeId::kCountry, 2, "C=abc");
    ASSERT_TRUE(result2.HasValue());
}
TEST_F(testX509Dn, OperatorOverload)
{
    std::unique_ptr<X509DNImpl> obj1 = std::make_unique<X509DNImpl>(*providerObj, "UID=abc");
    std::unique_ptr<X509DNImpl> obj2 = std::make_unique<X509DNImpl>(*providerObj, "UID=abc");
    obj1 == obj2;
}

TEST_F(testX509Dn, OperatorOverloadNEQ)
{
    std::unique_ptr<X509DN> obj1 = std::make_unique<X509DNImpl>(*providerObj, "UID=abc");
    std::unique_ptr<X509DN> obj2 = std::make_unique<X509DNImpl>(*providerObj, "UID=xyz");
    *obj1 != *obj2;
}

} // namespace test
} // namespace X509
} // namespace crypto
} // namespace ara
