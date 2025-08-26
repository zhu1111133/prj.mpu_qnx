/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "update_and_install/VersionNumber.h"

#include "ara/core/string.h"

#include "tests/mocks/mock_logging.h"

#include <gtest/gtest.h>

using update_and_install::IVersionNumber;
using update_and_install::make_sharedVersionNumber;
using update_and_install::VersionNumber;

/// \brief Test c'tor: Valid data
TEST(VersionNumberTest, Constructor_123)
{
    VersionNumber vNo_Test = VersionNumber("1.2.3+1234");
    ara::core::String vStr_Expect = "1.2.3+1234";

    EXPECT_EQ(vNo_Test.to_string(), vStr_Expect);
    EXPECT_TRUE(vNo_Test.isValid());
}

/// \brief Test c'tor: Empty string
TEST(VersionNumberTest, Constructor_emptyString)
{
    VersionNumber vNo_Test = VersionNumber();

    EXPECT_FALSE(vNo_Test.isValid());
}

/// \brief Test c'tor: Major version is string
TEST(VersionNumberTest, Constructor_major_1)
{
    VersionNumber vNo_Test = VersionNumber("hallo.2.3.6548");

    EXPECT_FALSE(vNo_Test.isValid());
}

/// \brief Test c'tor: Major version is empty
TEST(VersionNumberTest, Constructor_major_2)
{
    VersionNumber vNo_Test = VersionNumber(".5.4.0");

    EXPECT_FALSE(vNo_Test.isValid());
}

/// \brief Test c'tor: Major version is a large number
TEST(VersionNumberTest, Constructor_major_3)
{
    VersionNumber vNo_Test = VersionNumber("65535.0.3-0");
    ara::core::String vStr_Expect = "65535.0.3-0";

    EXPECT_EQ(vNo_Test.to_string(), vStr_Expect);
    EXPECT_TRUE(vNo_Test.isValid());
}

/// \brief Test c'tor: Major version exceeds range
TEST(VersionNumberTest, Constructor_major_4)
{
    VersionNumber vNo_Test = VersionNumber("12345678901234567890123456.0.3+0");
    ara::core::String vStr_Expect = "12345678901234567890123456.0.3+0";

    EXPECT_EQ(vNo_Test.to_string(), vStr_Expect);
    EXPECT_TRUE(vNo_Test.isValid());
}

/// \brief Test c'tor: Major version is negative
TEST(VersionNumberTest, Constructor_major_5)
{
    VersionNumber vNo_Test = VersionNumber("-45.0.3.0");

    EXPECT_FALSE(vNo_Test.isValid());
}

/// \brief Test c'tor: Only one number
TEST(VersionNumberTest, Constructor_major_6)
{
    VersionNumber vNo_Test = VersionNumber("1");

    EXPECT_FALSE(vNo_Test.isValid());
}

// ********************************************

/// \brief Test c'tor: Minor version is string
TEST(VersionNumberTest, Constructor_minor_1)
{
    VersionNumber vNo_Test = VersionNumber("3.hallo.2.0");

    EXPECT_FALSE(vNo_Test.isValid());
}

/// \brief Test c'tor: Minor version is empty
TEST(VersionNumberTest, Constructor_minor_2)
{
    VersionNumber vNo_Test = VersionNumber("5..6.0");

    EXPECT_FALSE(vNo_Test.isValid());
}

/// \brief Test c'tor: Minor version is a large number
TEST(VersionNumberTest, Constructor_minor_3)
{
    VersionNumber vNo_Test = VersionNumber("1.65535.0+0");
    ara::core::String vStr_Expect = "1.65535.0+0";

    EXPECT_EQ(vNo_Test.to_string(), vStr_Expect);
    EXPECT_TRUE(vNo_Test.isValid());
}

/// \brief Test c'tor: Minor version exceeds range
TEST(VersionNumberTest, Constructor_minor_4)
{
    VersionNumber vNo_Test = VersionNumber("1.12345678901234567890123456.0-3");
    ara::core::String vStr_Expect = "1.12345678901234567890123456.0-3";

    EXPECT_EQ(vNo_Test.to_string(), vStr_Expect);
    EXPECT_TRUE(vNo_Test.isValid());
}

/// \brief Test c'tor: Minor version is negative
TEST(VersionNumberTest, Constructor_minor_5)
{
    VersionNumber vNo_Test = VersionNumber("12.-45.3.0");

    EXPECT_FALSE(vNo_Test.isValid());
}

/// \brief Test c'tor: Only two numbers
TEST(VersionNumberTest, Constructor_minor_6)
{
    VersionNumber vNo_Test = VersionNumber("1.2");

    EXPECT_FALSE(vNo_Test.isValid());
}

// ********************************************

/// \brief Test c'tor: Patch version is empty
TEST(VersionNumberTest, Constructor_patch_1)
{
    VersionNumber vNo_Test = VersionNumber("1.2.hallo.123");

    EXPECT_FALSE(vNo_Test.isValid());
}

/// \brief Test c'tor: Patch version is empty
TEST(VersionNumberTest, Constructor_patch_2)
{
    VersionNumber vNo_Test = VersionNumber("3.4.+4");

    EXPECT_FALSE(vNo_Test.isValid());
}

/// \brief Test c'tor: Patch version is a large number
TEST(VersionNumberTest, Constructor_patch_3)
{
    VersionNumber vNo_Test = VersionNumber("5.6.65535-997654");
    ara::core::String vStr_Expect = "5.6.65535-997654";

    EXPECT_EQ(vNo_Test.to_string(), vStr_Expect);
    EXPECT_TRUE(vNo_Test.isValid());
}

/// \brief Test c'tor: Patch version exceeds range
TEST(VersionNumberTest, Constructor_patch_4)
{
    VersionNumber vNo_Test = VersionNumber("1.2.12345678901234567890123456+3");
    ara::core::String vStr_Expect = "1.2.12345678901234567890123456+3";

    EXPECT_EQ(vNo_Test.to_string(), vStr_Expect);
    EXPECT_TRUE(vNo_Test.isValid());
}

/// \brief Test c'tor: Patch version is negative
TEST(VersionNumberTest, Constructor_patch_5)
{
    VersionNumber vNo_Test = VersionNumber("12.3.-45.0");

    EXPECT_FALSE(vNo_Test.isValid());
}

/// \brief Test c'tor: Nothing follows after patch version
TEST(VersionNumberTest, Constructor_patch_6)
{
    VersionNumber vNo_Test = VersionNumber("1.1.1");
    ara::core::String vStr_Expect = "1.1.1";

    EXPECT_EQ(vNo_Test.to_string(), vStr_Expect);
    EXPECT_TRUE(vNo_Test.isValid());
}

// ********************************************

/// \brief Test c'tor: Build number is string
TEST(VersionNumberTest, Constructor_build_1)
{
    VersionNumber vNo_Test = VersionNumber("11.22.33+hallobla.blub");
    ara::core::String vStr_Expect = "11.22.33+hallobla.blub";

    EXPECT_EQ(vNo_Test.to_string(), vStr_Expect);
    EXPECT_TRUE(vNo_Test.isValid());
}

/// \brief Test c'tor: Patch version is checked with example 1 in spec
TEST(VersionNumberTest, Constructor_build_2)
{
    VersionNumber vNo_Test = VersionNumber("1.0.0-alpha+001");
    ara::core::String vStr_Expect = "1.0.0-alpha+001";

    EXPECT_EQ(vNo_Test.to_string(), vStr_Expect);
    EXPECT_TRUE(vNo_Test.isValid());
}

/// \brief Test c'tor: Patch version is checked with example 2 in spec
TEST(VersionNumberTest, Constructor_build_3)
{
    VersionNumber vNo_Test = VersionNumber("1.0.0+20130313144700");
    ara::core::String vStr_Expect = "1.0.0+20130313144700";

    EXPECT_EQ(vNo_Test.to_string(), vStr_Expect);
    EXPECT_TRUE(vNo_Test.isValid());
}

/// \brief Test c'tor: Patch version is checked with example 3 in spec
TEST(VersionNumberTest, Constructor_build_4)
{
    VersionNumber vNo_Test = VersionNumber("1.0.0-beta+exp.sha.51");
    ara::core::String vStr_Expect = "1.0.0-beta+exp.sha.51";

    EXPECT_EQ(vNo_Test.to_string(), vStr_Expect);
    EXPECT_TRUE(vNo_Test.isValid());
}

// ********************************************

TEST(VersionNumberTest, Constructor_1911format_1)
{
    VersionNumber vNo_Test = VersionNumber("1.0.0.0");
    ara::core::String vStr_Expect = "1.0.0.0";

    EXPECT_EQ(vNo_Test.to_string(), vStr_Expect);
    EXPECT_TRUE(vNo_Test.isValid());
}

TEST(VersionNumberTest, Constructor_1911format_2)
{
    VersionNumber vNo_Test = VersionNumber("1.0.1.0");
    ara::core::String vStr_Expect = "1.0.1.0";

    EXPECT_EQ(vNo_Test.to_string(), vStr_Expect);
    EXPECT_TRUE(vNo_Test.isValid());
}

TEST(VersionNumberTest, Constructor_1911format_3)
{
    VersionNumber vNo_Test = VersionNumber("1.0.1.0-0");

    EXPECT_FALSE(vNo_Test.isValid());
}

// ********************************************

/// \brief Test operator-functions
TEST(VersionNumberTest, OperatorFunctions)
{
    VersionNumber vNo1 = VersionNumber("1.0.0-0");
    VersionNumber vNo2 = VersionNumber("1.0.1+0");
    VersionNumber vNo3 = VersionNumber("1.1.0-0test1");
    VersionNumber vNo4 = VersionNumber("2.0.0+0test2");
    VersionNumber vNo5 = VersionNumber("1.10.0-23test");
    VersionNumber vNo6 = VersionNumber("1.10.0-88test");
    VersionNumber vNo7 = VersionNumber("1.0.9+10test");
    VersionNumber vNo8 = VersionNumber("1.0.10-9test");
    VersionNumber vNo9 = VersionNumber("1.0.11-8test");
    VersionNumber vNo10 = VersionNumber("1.2.12345678901234567890123455+3-7test");
    VersionNumber vNo11 = VersionNumber("1.2.12345678901234567890123456+3-6test");
    VersionNumber vNo12 = VersionNumber("1.0.0.0");
    VersionNumber vNo13 = VersionNumber("1.0.1.0");

    ASSERT_TRUE(vNo1.isValid());
    ASSERT_TRUE(vNo2.isValid());
    ASSERT_TRUE(vNo3.isValid());
    ASSERT_TRUE(vNo4.isValid());
    ASSERT_TRUE(vNo5.isValid());
    ASSERT_TRUE(vNo6.isValid());
    ASSERT_TRUE(vNo7.isValid());
    ASSERT_TRUE(vNo8.isValid());
    ASSERT_TRUE(vNo9.isValid());
    ASSERT_TRUE(vNo10.isValid());
    ASSERT_TRUE(vNo11.isValid());
    ASSERT_TRUE(vNo12.isValid());
    ASSERT_TRUE(vNo13.isValid());
    // Patch version
    EXPECT_TRUE(vNo1.isLowerThan(vNo2));

    // Minor version
    EXPECT_TRUE(vNo1.isLowerThanOrEqualTo(vNo3));

    // Major version
    EXPECT_TRUE(vNo4.isGreaterThanOrEqualTo(vNo1));

    EXPECT_FALSE(vNo3.isLowerThan(vNo2));
    EXPECT_TRUE(vNo5.isLowerThan(vNo4));
    EXPECT_FALSE(vNo4.isEqualTo(vNo2));
    EXPECT_TRUE(vNo5.isEqualTo(vNo6));
    EXPECT_FALSE(vNo5.isNotEqualTo(vNo6));
    EXPECT_TRUE(vNo7.isLowerThan(vNo8));
    EXPECT_FALSE(vNo8.isLowerThan(vNo7));
    EXPECT_TRUE(vNo8.isLowerThan(vNo9));
    EXPECT_FALSE(vNo9.isLowerThan(vNo8));
    EXPECT_TRUE(vNo10.isLowerThan(vNo11));
    EXPECT_FALSE(vNo11.isLowerThan(vNo10));
    EXPECT_FALSE(vNo11.isLowerThan(vNo11));  // same string should return false
    EXPECT_TRUE(vNo12.isLowerThan(vNo13));
    EXPECT_FALSE(vNo13.isLowerThan(vNo12));
    EXPECT_FALSE(vNo13.isLowerThan(vNo13));  // same string should return false
}

// Dummyclass to force a nullptr
class DummyVersionNumber : public update_and_install::IVersionNumber
{
public:
    DummyVersionNumber() noexcept {};
    DummyVersionNumber(const ara::core::String&) noexcept {};
    virtual ~DummyVersionNumber() noexcept = default;

    bool
    isValid() const noexcept
    {
        return false;
    }

    ara::core::String
    to_string() const noexcept
    {
        return "123dummy";
    }

    bool
    isLowerThan(const IVersionNumber&) const noexcept
    {
        return false;
    };

    bool
    isEqualTo(const IVersionNumber&) const noexcept
    {
        return false;
    };
};

/// \brief Test operator-functions
TEST(VersionNumberTest, OperatorFunctions_fail)
{
    VersionNumber vNo1 = VersionNumber("1.0.0.0");
    DummyVersionNumber dVNo1 = DummyVersionNumber();
    EXPECT_FALSE(vNo1.isLowerThan(dVNo1));
    EXPECT_FALSE(vNo1.isEqualTo(dVNo1));
}

/// \brief Test make_sharedVersionNumber
TEST(VersionNumberTest, make_shared_1)
{
    std::shared_ptr<IVersionNumber> vNo_Test = make_sharedVersionNumber("12.3.6+45");
    ara::core::String vStr_Expect = "12.3.6+45";

    EXPECT_EQ(vNo_Test->to_string(), vStr_Expect);
    EXPECT_TRUE(vNo_Test->isValid());
}

/// \brief Test output: Output version number
TEST(VersionNumberTest, output)
{
    VersionNumber vNo1 = VersionNumber("1.2.3-55");
    VersionNumber vNo2 = VersionNumber("1.10.6874+9123");
    ara::core::String vStr_Expect1 = "1.2.3-55";
    ara::core::String vStr_Expect2 = "1.10.6874+9123";

    EXPECT_STREQ(vNo1.to_string().c_str(), vStr_Expect1.c_str());
    EXPECT_STREQ(vNo2.to_string().c_str(), vStr_Expect2.c_str());
}

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
