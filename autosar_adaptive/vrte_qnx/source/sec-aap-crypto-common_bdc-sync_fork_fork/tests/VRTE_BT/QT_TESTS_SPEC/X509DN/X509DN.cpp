/// @copyright 2022 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ara/crypto/common/entry_point.h"
#include "util/BytesUtil.hpp"
#include "x509/CertificateImpl.hpp"
#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace qt
{
namespace x509
{

// <Configuration>
// C1) GoodCACert
ara::core::InstanceSpecifier kC1instanceSpecifier("CryptoQTExecutable/RSCP_CryptoQTUser/RP_GoodCACert");

// C2)
std::string kC2x509DnString = "/CN=Good CA";
ara::crypto::x509::X509DN::AttributeId kC3attribute =
    static_cast<ara::crypto::x509::X509DN::AttributeId>(0xFFFF);
std::string kC3Id = "Good CA";
ara::crypto::x509::X509DN::AttributeId kC4attribute =
    ara::crypto::x509::X509DN::AttributeId::kCommonName;
std::string kC4Id = "";
ara::crypto::x509::X509DN::AttributeId kC5attribute = kC4attribute;
std::string kC5Id = "Good CA";

// C6)
const std::string kC6IssuerDnString{"/C=US/O=Test Certificates 2011/CN=Good CA"};

class X509DN : public ::testing::Test
{
protected:
public:
    void SetUp()
    {
        // <Pre-Conditions>
        // |   1) ECU started and AP machine booted with all configured apps running
    }

    virtual void TearDown()
    {
    }
};

TEST_F(X509DN, _QT_1_X509DN_methods_from_X509DN_object)
{
    //[TS1]
    // Instantiate x509 provider (LoadX509Provider())
    auto x509Provider = ara::crypto::LoadX509Provider();

    // Valid instance returned
    ASSERT_TRUE(x509Provider);

    //[TS2]
    // load certificate from a slot (LoadCertificate() with InstanceSpecifier of C1)
    auto loadCertRes = x509Provider->LoadCertificate(kC1instanceSpecifier);

    // Returned result contains a uptr to a certificate (HasValue())
    ASSERT_TRUE(loadCertRes) << loadCertRes.Error().Message();
    ASSERT_NE(loadCertRes.Value(), nullptr);
    {
        // [TS3]
        // Call SubjectDn() on the certificate

        // Returned const X509DN& referencing Subject DN in C1)
        // There is no way to know if the reference is referencing valid memory
        // we just check that no exception was thrown during reference creation
        ASSERT_NO_THROW({ loadCertRes.Value()->SubjectDn(); });

        // [TS4]
        // Call GetAttribute() on the X509DN object with AttributeId kCommonName
        auto commonNameRes = loadCertRes.Value()->SubjectDn().GetAttribute(
            ara::crypto::x509::X509DN::AttributeId::kCommonName);

        // Returned CN from Subject DN in C1)
        ASSERT_TRUE(commonNameRes) << commonNameRes.Error().Message();
        ASSERT_STREQ(commonNameRes->c_str(), "Good CA");
        // [TS5]
        // Call GetAttribute() on the X509DN object with AttributeId kOrganization
        auto organizationRes = loadCertRes.Value()->SubjectDn().GetAttribute(
            ara::crypto::x509::X509DN::AttributeId::kOrganization);

        // Returned O from Subject DN in C1)
        ASSERT_TRUE(organizationRes) << organizationRes.Error().Message();
        ASSERT_STREQ(organizationRes->c_str(), "Test Certificates 2011");

        // [TS6]
        // Call GetAttribute() on the X509DN object with AttributeId kCountry
        auto countryRes = loadCertRes.Value()->SubjectDn().GetAttribute(
            ara::crypto::x509::X509DN::AttributeId::kCountry);

        // Returned C from Subject DN in C1)
        ASSERT_TRUE(countryRes) << countryRes.Error().Message();
        ASSERT_STREQ(countryRes->c_str(), "US");

        // [TS7]
        // Call GetDnString() on the X509DN object
        auto dnStringRes = loadCertRes.Value()->SubjectDn().GetDnString();

        // Returned string from Subject DN in C1)
        ASSERT_TRUE(dnStringRes) << dnStringRes.Error().Message();
        ASSERT_STREQ(dnStringRes->c_str(), "/C=US/O=Test Certificates 2011/CN=Good CA");
    }
    {
        // [TS8]
        // Call IssuerDn() on the certificate
        // Returned const X509DN& referencing Subject DN in C1)
        // There is no way to know if the reference is referencing valid memory
        // we just check that no exception was thrown during reference creation
        ASSERT_NO_THROW({ loadCertRes.Value()->IssuerDn(); });

        // [TS9]
        // Call GetAttribute() on the X509DN object with AttributeId kCommonName
        auto commonNameRes = loadCertRes.Value()->IssuerDn().GetAttribute(
            ara::crypto::x509::X509DN::AttributeId::kCommonName);

        // Returned CN from Subject DN in C1)
        ASSERT_TRUE(commonNameRes) << commonNameRes.Error().Message();
        ASSERT_STREQ(commonNameRes->c_str(), "Trust Anchor");
        // [TS10]
        // Call GetAttribute() on the X509DN object with AttributeId kOrganization
        auto organizationRes = loadCertRes.Value()->IssuerDn().GetAttribute(
            ara::crypto::x509::X509DN::AttributeId::kOrganization);

        // Returned O from Subject DN in C1)
        ASSERT_TRUE(organizationRes) << organizationRes.Error().Message();
        ASSERT_STREQ(organizationRes->c_str(), "Test Certificates 2011");

        // [TS11]
        // Call GetAttribute() on the X509DN object with AttributeId kCountry
        auto countryRes = loadCertRes.Value()->IssuerDn().GetAttribute(
            ara::crypto::x509::X509DN::AttributeId::kCountry);

        // Returned C from Subject DN in C1)
        ASSERT_TRUE(countryRes) << countryRes.Error().Message();
        ASSERT_STREQ(countryRes->c_str(), "US");

        // [TS12]
        // Call GetDnString() on the X509DN object
        auto dnStringRes = loadCertRes.Value()->IssuerDn().GetDnString();

        // Returned string from Subject DN in C1)
        ASSERT_TRUE(dnStringRes) << dnStringRes.Error().Message();
        ASSERT_STREQ(dnStringRes->c_str(), "/C=US/O=Test Certificates 2011/CN=Trust Anchor");
    }
}

TEST_F(X509DN, _QT_2_X509DN_methods_from_X509DN_Utrp_and_Utrpc)
{
    //[TS1]
    // Instantiate x509 provider (LoadX509Provider())
    auto x509Provider = ara::crypto::LoadX509Provider();

    // Valid instance returned
    ASSERT_TRUE(x509Provider);

    {
        //[TS2]
        // build a X509DN object and get a Uptrc to it (BuildDn() with string of C2)
        auto x509DNRes = x509Provider->BuildDn(kC2x509DnString);

        // Returned result contains a uptrc to a X509DN (HasValue())
        ASSERT_TRUE(x509DNRes) << x509DNRes.Error().Message();
        ASSERT_NE(x509DNRes.Value(), nullptr);

        // [TS3]
        // Call GetDnString() on the X509DN uptrc
        auto dnStringRes = x509DNRes.Value()->GetDnString();

        // Returned string from Subject DN in C2)
        ASSERT_TRUE(dnStringRes) << dnStringRes.Error().Message();
        ASSERT_EQ(dnStringRes.Value(), kC2x509DnString);
    }
    {
        //[TS4]
        // create an empty X509DN object and get a Uptr to it (CreateEmptyDn())
        auto x509DNRes = x509Provider->CreateEmptyDn();

        // Returned result contains a uptrc to a X509DN (HasValue())
        ASSERT_TRUE(x509DNRes) << x509DNRes.Error().Message();
        ASSERT_NE(x509DNRes.Value(), nullptr);

        //[TS5]
        // Call SetAttribute() on the uptr with with attribute and id of C3)
        auto setAttributeRes = x509DNRes.Value()->SetAttribute(kC3attribute, kC3Id);

        // Returned result invalid (!HasValue(), CryptoErrorDomain::kUnknownIdentifier)
        ASSERT_FALSE(setAttributeRes.HasValue());
        ASSERT_TRUE(setAttributeRes.CheckError(CryptoErrc::kUnknownIdentifier));

        //[TS6]
        // Call SetAttribute() on the uptr with with attribute and id of C4)
        setAttributeRes = x509DNRes.Value()->SetAttribute(kC4attribute, kC4Id);

        // Returned result invalid (!HasValue(), CryptoErrorDomain::kUnexpectedValue)
        ASSERT_FALSE(setAttributeRes.HasValue());
        ASSERT_TRUE(setAttributeRes.CheckError(CryptoErrc::kUnexpectedValue));

        //[TS7]
        // Call SetAttribute() on the uptr with with attribute and id of C5)
        setAttributeRes = x509DNRes.Value()->SetAttribute(kC5attribute, kC5Id);

        // Returned value valid (HasValue())
        ASSERT_TRUE(setAttributeRes.HasValue());

        // [TS8]
        // Call GetDnString() on the X509DN uptrc
        auto dnStringRes = x509DNRes.Value()->GetDnString();

        // Returned string from Subject DN in C2)
        ASSERT_TRUE(dnStringRes) << dnStringRes.Error().Message();
        ASSERT_EQ(dnStringRes.Value(), kC2x509DnString);
    }
    {
        //[TS9]
        // create an empty X509DN object and get a Uptr to it (CreateEmptyDn())
        auto x509DNRes = x509Provider->CreateEmptyDn();

        // Returned result contains a uptrc to a X509DN (HasValue())
        ASSERT_TRUE(x509DNRes) << x509DNRes.Error().Message();
        ASSERT_NE(x509DNRes.Value(), nullptr);

        //[TS10]
        // Call SetDn() on the uptr with with attribute and id of C6)
        auto setDnRes = x509DNRes.Value()->SetDn(kC6IssuerDnString);

        // Returned value valid (HasValue())
        ASSERT_TRUE(setDnRes.HasValue());

        // [TS11]
        // Call GetAttribute() on the X509DN object with AttributeId kCommonName
        auto commonNameRes =
            x509DNRes.Value()->GetAttribute(ara::crypto::x509::X509DN::AttributeId::kCommonName);

        // Returned CN from Subject DN in C1)
        ASSERT_TRUE(commonNameRes) << commonNameRes.Error().Message();
        ASSERT_EQ(commonNameRes.Value(), "Good CA");
        // [TS12]
        // Call GetAttribute() on the X509DN object with AttributeId kOrganization
        auto organizationRes =
            x509DNRes.Value()->GetAttribute(ara::crypto::x509::X509DN::AttributeId::kOrganization);

        // Returned O from Subject DN in C1)
        ASSERT_TRUE(organizationRes) << organizationRes.Error().Message();
        ASSERT_EQ(organizationRes.Value(), "Test Certificates 2011");

        // [TS13]
        // Call GetAttribute() on the X509DN object with AttributeId kCountry
        auto countryRes =
            x509DNRes.Value()->GetAttribute(ara::crypto::x509::X509DN::AttributeId::kCountry);

        // [TS14]
        // Call GetDnString() on the X509DN uptrc
        auto dnStringRes = x509DNRes.Value()->GetDnString();

        // Returned string from Subject DN in C2)
        ASSERT_TRUE(dnStringRes) << dnStringRes.Error().Message();
        ASSERT_EQ(dnStringRes.Value(), kC6IssuerDnString);
    }
}

} // namespace x509
} // namespace qt
} // namespace crypto
} // namespace ara
