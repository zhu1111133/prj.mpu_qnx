/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021-2022. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of
 *its contents to others without explicit authorization is prohibited. Offenders will be held liable
 *for the payment of damages. All rights reserved in the event of the grant of a patent, utility
 *model or design.
 *
 **********************************************************************************************************************
 */

#include "ara/core/internal/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "ara/core/core_error_domain.h"
#include "ara/core/error_code.h"
#include "ara/core/exception.h"
#include "ara/core/internal/result_storage.h"
#include "ara/core/internal/variant_internal.hpp"
#include "ara/core/optional.h"
#include "ara/core/optional_error.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"
#include "ara/core/variant.h"
#include "ara/core/vector.h"
EXCLUDE_COVERAGE_END

#define private public  // Redefinition works, when private function is explicitly private defined
#include "ara/core/instance_specifier.h"
#undef private

/// @brief Unit Test of class InstanceSpecifier
///
/// @defgroup InstanceSpecifier_Unit_Test InstanceSpecifier Unit Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: InstanceSpecifierTestFixture
///     :id: TS_UNIT_INSTANCESPECIFIER
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_INSTANCESPECIFIER
///     :tests: SWS_CORE_08032, SWS_CORE_10200, SWS_CORE_10201, SWS_CORE_10202, SWS_CORE_08021, SWS_CORE_08022,
///     SWS_CORE_08023, SWS_CORE_08024, SWS_CORE_08025, SWS_CORE_08029,
///             SWS_CORE_08042, SWS_CORE_08044, SWS_CORE_08043, SWS_CORE_08045, SWS_CORE_08046, SWS_CORE_08081,
///             SWS_CORE_08082, SWS_CORE_08041, SWS_CORE_08001, SC_ARA_CORE_InstanceSpecifier
///
///     **Test Scope**
///
///     | InstanceSpecifier object is created Successfully after passing a valid MetaModel Identifier
///        and throws an exception incase an invalid MetaModel is passed.
///
///     **Test Design**
///
///     | Googletest Framework is used.
///
///     **Expected Test Result**
///
///     | All test-cases must pass successfully, without reporting any errors.
///
///     .. doxygengroup:: InstanceSpecifier_UT_Test_Cases
///         :project: ara-core
/// @endverbatim

// Test suites
class InstanceSpecifierTestFixture : public testing::Test,
                                     public ::testing::WithParamInterface<std::pair<char, char>> {};

// Test sets
const ara::core::Vector<ara::core::String> successTestSet = {"noslash",
                                                             "a/B/c/D",
                                                             "E1/f2/G3/h4",
                                                             "Ii0/J_j1/Kk_2/Ll3_/M_m_4/N_n_5_",
                                                             "o0o1/P1P2/q3Q4/R5r6/s7s8/Tt9tT",
                                                             "z_Z_9_/y_Y_8/xX7_/wW_6/v_V5/uU4",
                                                             "Executables/ASWC1/Persistency_Process/DB1_R_PORT"};

const ara::core::Vector<ara::core::String> failureTestSet = {
    "/start/with/slash", "end/with/slash/",         "multiple//slashes",     "1/start/with/num",     "mid/2/with/num",
    "end/with/num/3",    "_/start/with/underscore", "mid/with/_/underscore", "end/with/underscore/_"};

const ara::core::String invalidStrTemp = "contain/invalid/char/";

using namespace ara::core;
using ::testing::Eq;
using ::testing::Lt;
using ::testing::Ne;
using ::testing::Not;

/// @addtogroup InstanceSpecifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that an InstanceSpecifier object is created successfully.
///
/// @endverbatim

TEST_F(InstanceSpecifierTestFixture, Create_Success) {
    for (auto& testStr : successTestSet) {
        auto instSpec = ara::core::InstanceSpecifier::Create(testStr);
        EXPECT_TRUE(instSpec.HasValue()) << "Test input:\"" << testStr << "\" failed";
    }
}

/// @addtogroup InstanceSpecifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that an object is not created when invalid MetaModel identifier is passed.
///
/// @endverbatim

TEST_F(InstanceSpecifierTestFixture, Create_FailureRuleViolation_Failure) {
    for (auto& testStr : failureTestSet) {
        auto instSpecRes = ara::core::InstanceSpecifier::Create(testStr);
        EXPECT_FALSE(instSpecRes) << "Test input:\"" << testStr << "\" failed";
    }
}

/// @addtogroup InstanceSpecifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that no exception is thrown when a valid MetaModel identifier is passed.
///
/// @endverbatim

TEST_F(InstanceSpecifierTestFixture, Ctor_Success) {
    for (auto& testStr : successTestSet) {
        EXPECT_NO_THROW(ara::core::InstanceSpecifier instSpecRes(testStr)) << "Test input:\"" << testStr << "\" failed";
    }
}

/// @addtogroup InstanceSpecifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that a core exception is thrown when invalid MetaModel string is passed.
///
/// @endverbatim

TEST_F(InstanceSpecifierTestFixture, Ctor_FailureRuleViolation_Failure) {
    for (auto& testStr : failureTestSet) {
        EXPECT_THROW(ara::core::InstanceSpecifier instSpecRes(testStr), ara::core::Exception)
            << "Test input:\"" << testStr << "\" failed";
    }
}

/// @addtogroup InstanceSpecifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that no InstanceSpecifier object is created when an invalid MetaModel identifier is passed.
///
/// @endverbatim

TEST_F(InstanceSpecifierTestFixture, Create_InvalidMetaModelelement_Failure) {
    // pass invalid meta model element
    auto is = ara::core::InstanceSpecifier::Create("Executables/ASWC1/$_,#*/DB1_R_PORT");
    ASSERT_FALSE(is) << "Create_InvalidMetaModelelement Test failed";
    ASSERT_EQ(static_cast<CoreErrorDomain::CodeType>(ara::core::CoreErrc::kInvalidMetaModelShortname),
              is.Error().Value());
}

/// @addtogroup InstanceSpecifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that no object is created when an invalid MetaModel path is passed.
///
/// @endverbatim

TEST_F(InstanceSpecifierTestFixture, Create_InvalidMetaModelPath_Failure) {
    // pass empty element as one of the mm element
    auto is = ara::core::InstanceSpecifier::Create("Executables/ASWC1//DB1_R_PORT");
    ASSERT_FALSE(is) << "Create_InvalidMetaModelPath Test failed";
    ASSERT_EQ(static_cast<ara::core::CoreErrorDomain::CodeType>(ara::core::CoreErrc::kInvalidMetaModelPath),
              is.Error().Value());
}

/// @addtogroup InstanceSpecifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that no InstanceSpecifier object is successfully created when a whitespace is passed.
///
/// @endverbatim

TEST_F(InstanceSpecifierTestFixture, Create_WhiteSpace_Failure) {
    // pass empty element as one of the mm element
    auto is = ara::core::InstanceSpecifier::Create("  ");
    ASSERT_FALSE(is) << "Create_WhiteSpace Test failed";
    ASSERT_EQ(static_cast<ara::core::CoreErrorDomain::CodeType>(ara::core::CoreErrc::kInvalidMetaModelShortname),
              is.Error().Value());
}

/// @addtogroup InstanceSpecifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that no InstanceSpecifier object is successfully created when an Empty Path is passed.
///
/// @endverbatim

TEST_F(InstanceSpecifierTestFixture, Create_EmptyPath_Failure) {
    // pass empty element as one of the mm element
    auto is = ara::core::InstanceSpecifier::Create("");
    ASSERT_FALSE(is) << "Create_EmptyPath Test failed";
    ASSERT_EQ(static_cast<ara::core::CoreErrorDomain::CodeType>(ara::core::CoreErrc::kInvalidMetaModelPath),
              is.Error().Value());
}

/// @addtogroup InstanceSpecifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that no InstanceSpecifier object is created by passing invalid MetaModel char.
///
/// @endverbatim

TEST_P(InstanceSpecifierTestFixture, Create_InvalidChar_Failure) {
    auto testRange = GetParam();

    for (char invalidChar = testRange.first; invalidChar <= testRange.second; invalidChar++) {
        ara::core::String testStr = invalidStrTemp + invalidChar;
        auto instSpecRes = ara::core::InstanceSpecifier::Create(testStr);
        EXPECT_FALSE(instSpecRes) << "Test input:\"" << testStr << "\" failed";
    }
}

/// @addtogroup InstanceSpecifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that a core exception is thrown on passing invalid char.
///
/// @endverbatim

TEST_P(InstanceSpecifierTestFixture, Ctor_InvalidChar_Failure) {
    ara::core::String invalidStrTemp = "contain/invalid/char/";
    auto testRange = GetParam();

    for (char invalidChar = testRange.first; invalidChar <= testRange.second; invalidChar++) {
        ara::core::String testStr = invalidStrTemp + invalidChar;
        EXPECT_THROW(ara::core::InstanceSpecifier instSpecRes(testStr), ara::core::Exception)
            << "Test input:\"" << testStr << "\" failed";
    }
}

/// @addtogroup InstanceSpecifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify copy constructor and move constructor are called.
///
/// @endverbatim

TEST_F(InstanceSpecifierTestFixture, CpyCtor_Success) {
    for (ara::core::String strTemp : successTestSet) {
        InstanceSpecifier ins_spe_example(strTemp);
        InstanceSpecifier inc_spec_cpy(ins_spe_example);
        EXPECT_TRUE(ins_spe_example.ToString().compare(strTemp) == 0);
        EXPECT_TRUE(inc_spec_cpy.ToString().compare(strTemp) == 0);

        InstanceSpecifier inc_spec_mv(std::move(ins_spe_example));
        EXPECT_TRUE(ins_spe_example.ToString().compare(strTemp) != 0);
        EXPECT_TRUE(inc_spec_cpy.ToString().compare(strTemp) == 0);
    }
}

/// @addtogroup InstanceSpecifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify copy constructor and move assignment are called.
///
/// @endverbatim

TEST_F(InstanceSpecifierTestFixture, Assign_EmptyInstance_Success) {
    ara::core::String dummy_str = "dummy_str";
    for (ara::core::String strTemp : successTestSet) {
        InstanceSpecifier ins_spe_example(strTemp);
        InstanceSpecifier inc_spec_cpy(dummy_str);
        inc_spec_cpy = ins_spe_example;
        EXPECT_TRUE(ins_spe_example.ToString().compare(strTemp) == 0);
        EXPECT_TRUE(inc_spec_cpy.ToString().compare(strTemp) == 0);

        InstanceSpecifier inc_spec_mv(dummy_str);
        inc_spec_mv = std::move(ins_spe_example);
        EXPECT_TRUE(ins_spe_example.ToString().compare(strTemp) != 0);
        EXPECT_TRUE(inc_spec_cpy.ToString().compare(strTemp) == 0);
    }
}

/// @addtogroup InstanceSpecifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | InstanceSpecifier member value remains unchanged.
///
/// @endverbatim

TEST_F(InstanceSpecifierTestFixture, Assign_SameInstance_Success) {
    ara::core::String strTemp = "RandomValue";
    InstanceSpecifier ins_spe_example(strTemp);
    ins_spe_example = ins_spe_example;
    EXPECT_TRUE(ins_spe_example.ToString().compare(strTemp) == 0);

    ins_spe_example = std::move(ins_spe_example);
    EXPECT_TRUE(ins_spe_example.ToString().compare(strTemp) == 0);
}

/// @addtogroup InstanceSpecifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | InstanceSpecifier member value remains unchanged.
///
/// @endverbatim

TEST_F(InstanceSpecifierTestFixture, CpyAssign_SameIdentifier_Success) {
    ara::core::String strTemp = "RandomValue";
    InstanceSpecifier ins_spe_example(strTemp);
    InstanceSpecifier inc_spec_cpy(strTemp);
    inc_spec_cpy = ins_spe_example;
    EXPECT_TRUE(ins_spe_example.ToString().compare(strTemp) == 0);
    EXPECT_TRUE(inc_spec_cpy.ToString().compare(strTemp) == 0);
}

/// @addtogroup InstanceSpecifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify deconstructor is called.
///
/// @endverbatim

TEST_F(InstanceSpecifierTestFixture, Dtor_Success) {
    ara::core::String strTemp = "RandomValue";
    InstanceSpecifier* ins_spe_example_ptr = new InstanceSpecifier(strTemp);
    EXPECT_TRUE((ins_spe_example_ptr->mMetaModelIdentifier).compare(strTemp) == 0);
    delete ins_spe_example_ptr;
    SUCCEED();
}

INSTANTIATE_TEST_CASE_P(
    InvalidChar, InstanceSpecifierTestFixture,
    ::testing::Values(std::make_pair(static_cast<char>(0x20), static_cast<char>(0x2E)),    // from ( ) to (.)
                      std::make_pair(static_cast<char>(0x3A), static_cast<char>(0x40)),    // from (:) to (@)
                      std::make_pair(static_cast<char>(0x5B), static_cast<char>(0x60)),    // from ([) to (`)
                      std::make_pair(static_cast<char>(0x7B), static_cast<char>(0x7E))));  // from ({) to (~)

/// @addtogroup InstanceSpecifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the equality comparison operator for two InstanceSpecifier instances.
///
/// @endverbatim

TEST_F(InstanceSpecifierTestFixture, Equality_Success) {
    for (auto& testStr : successTestSet) {
        auto instSpecResIp = ara::core::InstanceSpecifier::Create(testStr);
        EXPECT_TRUE(instSpecResIp) << "Test input:\"" << testStr << "\" creation failed";
        if (!instSpecResIp) {
            // error in creation
            continue;
        }
        for (auto& cmpStr : successTestSet) {
            auto instSpecResCmp = ara::core::InstanceSpecifier::Create(cmpStr);
            EXPECT_TRUE(instSpecResCmp) << "Compare input:\"" << cmpStr << "\" creation failed for Test input:\""
                                        << testStr << "\"";
            if (!instSpecResCmp) {
                // error in creation
                continue;
            }

            auto resInstSpec = (instSpecResIp.Value() == instSpecResCmp.Value());
            if (testStr == cmpStr) {
                EXPECT_TRUE(resInstSpec) << "Test input:\"" << testStr << "\" == Compare input:\"" << cmpStr
                                         << "\" failed";
            } else {
                EXPECT_FALSE(resInstSpec)
                    << "Test input:\"" << testStr << "\" == Compare input:\"" << cmpStr << "\" failed";
            }
        }
    }
}

/// @addtogroup InstanceSpecifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the inequality comparison operator for two InstanceSpecifier instances.
///
/// @endverbatim

TEST_F(InstanceSpecifierTestFixture, UnEquality_Success) {
    for (auto& testStr : successTestSet) {
        auto instSpecResIp = ara::core::InstanceSpecifier::Create(testStr);
        EXPECT_TRUE(instSpecResIp) << "Test input:\"" << testStr << "\" creation failed";
        if (!instSpecResIp) {
            // error in creation
            continue;
        }
        for (auto& cmpStr : successTestSet) {
            auto instSpecResCmp = ara::core::InstanceSpecifier::Create(cmpStr);
            EXPECT_TRUE(instSpecResCmp) << "Compare input:\"" << cmpStr << "\" creation failed for Test input:\""
                                        << testStr << "\"";
            if (!instSpecResCmp) {
                // error in creation
                continue;
            }

            auto resInstSpec = (instSpecResIp.Value() != instSpecResCmp.Value());
            if (testStr != cmpStr) {
                EXPECT_TRUE(resInstSpec) << "Test input:\"" << testStr << "\" != Compare input:\"" << cmpStr
                                         << "\" failed";
            } else {
                EXPECT_FALSE(resInstSpec)
                    << "Test input:\"" << testStr << "\" != Compare input:\"" << cmpStr << "\" failed";
            }
        }
    }
}

/// @addtogroup InstanceSpecifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that InstanceSpecifier class default destructor can be called.
///
/// @endverbatim

TEST_F(InstanceSpecifierTestFixture, DeafultDtorIsCallable_Success) {
    // std::is_trivially_destructible<ara::core::InstanceSpecifier>::value
    // should evaluate to true this needs to be investigated.
    EXPECT_TRUE(std::is_destructible<ara::core::InstanceSpecifier>::value);
}

/// @addtogroup InstanceSpecifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify equality comparison operator between a string representation and InstanceSpecifier instance.
///
/// @endverbatim

TEST_F(InstanceSpecifierTestFixture, StrView_Equality_Success) {
    for (auto& testStr : successTestSet) {
        auto instSpecResIp = ara::core::InstanceSpecifier::Create(testStr);
        EXPECT_TRUE(instSpecResIp) << "Test input:\"" << testStr << "\" creation failed";
        if (!instSpecResIp) {
            // error in creation
            continue;
        }
        for (auto& cmpStr : successTestSet) {
            auto resStrView = (instSpecResIp.Value() == cmpStr);
            if (testStr == cmpStr) {
                EXPECT_TRUE(resStrView) << "Test input:\"" << testStr << "\" == Compare input:\"" << cmpStr
                                        << "\" failed";
            } else {
                EXPECT_FALSE(resStrView) << "Test input:\"" << testStr << "\" == Compare input:\"" << cmpStr
                                         << "\" failed";
            }
        }
    }
}

/// @addtogroup InstanceSpecifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify inequality comparison operator between a string representation and InstanceSpecifier instance.
///
/// @endverbatim

TEST_F(InstanceSpecifierTestFixture, StrView_UnEquality_Success) {
    for (auto& testStr : successTestSet) {
        auto instSpecResIp = ara::core::InstanceSpecifier::Create(testStr);
        EXPECT_TRUE(instSpecResIp) << "Test input:\"" << testStr << "\" creation failed";
        if (!instSpecResIp) {
            // error in creation
            continue;
        }
        for (auto& cmpStr : successTestSet) {
            auto resStrView = (instSpecResIp.Value() != cmpStr);
            if (testStr != cmpStr) {
                EXPECT_TRUE(resStrView) << "Test input:\"" << testStr << "\" != Compare input:\"" << cmpStr
                                        << "\" failed";
            } else {
                EXPECT_FALSE(resStrView) << "Test input:\"" << testStr << "\" != Compare input:\"" << cmpStr
                                         << "\" failed";
            }
        }
    }
}

/// @addtogroup InstanceSpecifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that one instance of InstanceSpecifier is less than another, upon lexicographical comparison.
///
/// @endverbatim

TEST_F(InstanceSpecifierTestFixture, Lessthan_Success) {
    ara::core::InstanceSpecifier const is1("Executables/ASWC1/Persistency_Process/ABC_PORT");
    ara::core::InstanceSpecifier const is2("Executables/ASWC1/Persistency_Process/BCD_PORT");
    ASSERT_THAT(is1, Lt(is2));
}

/// @addtogroup InstanceSpecifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that one instance of InstanceSpecifier is not less than another, upon lexicographical comparison.
///
/// @endverbatim

TEST_F(InstanceSpecifierTestFixture, Lessthan_Failure) {
    ara::core::InstanceSpecifier const is1("Executables/ASWC1/Persistency_Process/BCD_PORT");
    ara::core::InstanceSpecifier const is2("Executables/ASWC1/Persistency_Process/ABC_PORT");
    ASSERT_THAT(is1, Not(Lt(is2)));
}

/// @addtogroup InstanceSpecifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if two InstanceSpecifier instances are not equal.
///
/// @endverbatim

TEST_F(InstanceSpecifierTestFixture, EqualTo_Failure) {
    ara::core::InstanceSpecifier const is1("Executables/ASWC1/BCD_PORT");

    ara::core::StringView testStr{"Executables/ASWC1/ABC_PORT"};
    EXPECT_FALSE(ara::core::operator==(testStr, is1));
}

/// @addtogroup InstanceSpecifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if two InstanceSpecifier instances are equal.
///
/// @endverbatim

TEST_F(InstanceSpecifierTestFixture, EqualTo_Success) {
    ara::core::InstanceSpecifier const is2("Executables/ASWC1/ABC_PORT");

    ara::core::StringView testStr{"Executables/ASWC1/ABC_PORT"};
    EXPECT_TRUE(ara::core::operator==(testStr, is2));
}

/// @addtogroup InstanceSpecifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that two InstanceSpecifier instances are equal.
///
/// @endverbatim

TEST_F(InstanceSpecifierTestFixture, NotEqualTo_Failure) {
    ara::core::InstanceSpecifier const is1("Executables/BCD_PORT");

    ara::core::StringView testStr{"Executables/BCD_PORT"};
    EXPECT_FALSE(ara::core::operator!=(testStr, is1));
}

/// @addtogroup InstanceSpecifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that two InstanceSpecifier instances are not equal.
///
/// @endverbatim

TEST_F(InstanceSpecifierTestFixture, NotEqualTo_Success) {
    ara::core::InstanceSpecifier const is2("Executables/ABC_PORT");

    ara::core::StringView testStr{"Executables/BCD_PORT"};
    EXPECT_TRUE(ara::core::operator!=(testStr, is2));
}

/// @addtogroup InstanceSpecifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that a stringified form of InstanceSpecifier is returned.
///
/// @endverbatim

TEST_F(InstanceSpecifierTestFixture, ToString_Success) {
    for (auto& testStr : successTestSet) {
        auto instSpec = ara::core::InstanceSpecifier::Create(testStr);
        EXPECT_TRUE(instSpec.HasValue()) << "Test input:\"" << testStr << "\" creation failed";
        if (!instSpec) {
            // error in creation
            continue;
        }

        auto instSpecStrView = instSpec.Value().ToString();
        EXPECT_EQ(testStr.compare(instSpecStrView), 0)
            << "Test input:\"" << testStr << "\" not matching";  // compilation error
    }
}

int main(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
