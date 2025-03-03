//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

// utils for API signature tests
#include "utils/type_traits_utils.hpp"

#include <type_traits>
#define private public
#define protected public
// Unit Under Test
#define noreturn
#include "Stubs/error_code.h"
#include "ara/com/com_error_domain.h"
#undef noreturn
#undef private
#undef protected
#include "gtest/gtest.h"
#include <array>
#include <string>

using CodeType     = ara::core::ErrorDomain::CodeType;
using ErrorCode    = ara::core::ErrorCode;
using ComErrc      = ara::com::ComErrc;
using ComException = ara::com::ComException;

/// @defgroup com_error_domain_tests ara_com UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ComErrorDomain_UT
///     :id: TS_UT_ComErrorDomain
///     :status: accepted
///     :tests: SWS_CM_EXT_10432_1, SWS_CM_EXT_11264_1, SWS_CM_EXT_11267_1, SWS_CM_EXT_11328_1, SWS_CM_EXT_11329_1,
///             SWS_CM_EXT_11330_1, SWS_CM_EXT_11331_1, SWS_CM_EXT_11332_1, SWS_CM_EXT_11333_1, SWS_CM_EXT_11334_1,
///             SWS_CM_EXT_11335_1, SC_COM_ARA_COM
///     :tags: test_req_based, test_interface
///
///     **Test Scope**
///
///         Testing of com error domain.
///
///     **Test Design**
///
///         Check the creation of a new ComErrorDomain instance and call the various member functions.
///
///     .. doxygengroup:: Com_Error_Domain_Test_Cases
///         :project: VRTE
///
/// @endverbatim
class ComErrorDomain_UT : public testing::Test
{
public:
    ara::com::ComErrorDomain comErrorDomain;
};

/// @addtogroup Com_Error_Domain_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the signatures of API functions**
///
/// **Test Steps**
///  1. Check the default constructor for ComErrorDomain.
///  2. Check the signature of the GetComErrorDomain function.
///  3. Check the signature of the MakeErrorCode function.
///
/// **Expected Result**
///  1. The ComErrorDomain is default constructable.
///  2. GetComErrorDomain returns a ara::core::ErrorDomain and takes no arguments.
///  3. MakeErrorCode returns a ara::core::ErrorCode and takes the arguments ara::com::ComErrc and
///     ara::core::ErrorDomain::SupportDataType.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_11330_1]}
// @ID{[SWS_CM_EXT_11334_1]}
// @ID{[SWS_CM_EXT_11335_1]}
TEST_F(ComErrorDomain_UT, API_Signature)
{
    // Constructor
    EXPECT_TRUE(std::is_nothrow_default_constructible<ara::com::ComErrorDomain>::value);

    // GetComErrorDomain function
    using GetComErrorDomainFunctionTrait = function_traits<decltype(ara::com::GetComErrorDomain)>;
    EXPECT_TRUE((is_same_v<GetComErrorDomainFunctionTrait::return_type, ara::core::ErrorDomain const&>));
    EXPECT_EQ(GetComErrorDomainFunctionTrait().NArgs, 0);

    // MakeErrorCode function
    using MakeErrorCodeFunctionTrait = function_traits<decltype(ara::com::MakeErrorCode)>;
    EXPECT_TRUE((is_same_v<MakeErrorCodeFunctionTrait::return_type, ara::core::ErrorCode>));
    EXPECT_TRUE((is_same_v<MakeErrorCodeFunctionTrait::arg<0>::type, ara::com::ComErrc>));
    EXPECT_TRUE((is_same_v<MakeErrorCodeFunctionTrait::arg<1>::type, ara::core::ErrorDomain::SupportDataType>));
}

/// @addtogroup Com_Error_Domain_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the returned reference of GetComErrorDomain()**
///
/// **Test Steps**
///  1. Call GetComErrorDomain() and compare the returned reference with the global ComErrorDomain.
///
/// **Expected Result**
///  The returned reference and the global ComErrorDomain are the same.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_11334_1]}
TEST_F(ComErrorDomain_UT, GetComErrorDomain)
{
    EXPECT_EQ(ara::com::internal::g_ComErrorDomain, ara::com::GetComErrorDomain());
}

/// @addtogroup Com_Error_Domain_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that Name() and Message() return expected string values**
///
/// **Test Steps**
///  1. Check that calling Name() returns a string associated with ComErrorDomain.
///  2. Check that calling Message(errorCode) code responds to the correct English text.
///
/// **Expected Result**
///  1. Name() returns "Com".
///  2. Error codes relate to the correct English text.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_11331_1]}
// @ID{[SWS_CM_EXT_11332_1]}
// @ID{[SWS_CM_EXT_11333_1]}
// @ID{[SWS_CM_EXT_11328_1]}
// @ID{[SWS_CM_EXT_11329_1]}
// @ID{[SWS_CM_EXT_11267_1]}
TEST_F(ComErrorDomain_UT, ErrorStrings)
{
    // Name (SWS_CM_EXT_11331_1) and (SWS_CM_EXT_11267_1)
    EXPECT_EQ(ara::com::ComErrorDomain{}.Name(), "Com");
    // Identifier (SWS_CM_EXT_11267_1) and (SWS_CM_EXT_11329_1)
    EXPECT_EQ(ara::com::ComErrorDomain{}.Id(), 0x8000000000001267);

    // Message (SWS_CM_EXT_11332_1)
    const std::size_t N = 21;
    std::array<ComErrc, N> errCodeList{ComErrc::kOk,
                                       ComErrc::kServiceNotAvailable,
                                       ComErrc::kMaxSamplesExceeded,
                                       ComErrc::kNetworkBindingFailure,
                                       ComErrc::kGrantEnforcementError,
                                       ComErrc::kPeerIsUnreachable,
                                       ComErrc::kFieldValueIsNotValid,
                                       ComErrc::kSetHandlerNotSet,
                                       ComErrc::kUnsetFailure,
                                       ComErrc::kSampleAllocationFailure,
                                       ComErrc::kIllegalUseOfAllocate,
                                       ComErrc::kServiceNotOffered,
                                       ComErrc::kCommunicationLinkError,
                                       ComErrc::kCommunicationStackError,
                                       ComErrc::kInstanceIDCouldNotBeResolved,
                                       ComErrc::kMaxSampleCountNotRealizable,
                                       ComErrc::kWrongMethodCallProcessingMode,
                                       ComErrc::kErroneousFileHandle,
                                       ComErrc::kCouldNotExecute,
                                       ComErrc::kInvalidInstanceIdentifierString,
                                       static_cast<ComErrc>(0xFF)};
    std::array<std::string, N> errMsg{
        "No Error.",
        "Service is not available.",
        "Application holds more SamplePtrs than commited in Subscribe().",
        "Local failure has been detected by the network binding.",
        "Request was refused by Grant enforcement layer.",
        "TLS handshake fail.",
        "Field Value is not valid.",
        "SetHandler has not been registered.",
        "Failure has been detected by unset operation.",
        "Not Sufficient memory resources can be allocated.",
        "The allocation was illegally done via custom allocator (i.e. not via shared memory allocation).",
        "Service not offered.",
        "Communication link is broken.",
        "Communication Stack Error, e.g. network stack, network binding, or communication framework reports an error.",
        "ResolveInstanceIDs() failed to resolve InstanceID from InstanceSpecifier, i.e. is not mapped correctly.",
        "Provided maxSampleCount not realizable.",
        "Wrong processing mode passed to constructor method call.",
        "The FileHandle returned from FindService is corrupt/service not available.",
        "Command could not be executed in provided Execution Context.",
        "Given InstanceIdentifier string is corrupted or non-compliant.",
        "Unknown error."};

    for (size_t i = 0; i < errCodeList.size(); i++)
    {
        std::string err = comErrorDomain.Message(static_cast<CodeType>(errCodeList[i]));
        ASSERT_EQ(err, errMsg[i]);
    }

    // ThrowAsException (SWS_CM_EXT_11333_1)
    EXPECT_THROW(comErrorDomain.ThrowAsException(ComErrc::kNetworkBindingFailure), ara::com::ComException);

    // Fake only to increase coverage to 100%
    EXPECT_NO_THROW(comErrorDomain.ThrowAsException(ComErrc::kOk));

    // Constructs a ComException from an ara::core::ErrorCode (SWS_CM_EXT_11328_1)
    EXPECT_TRUE((std::is_constructible<ara::com::ComException, ara::com::ComErrc>::value));

    // check that ara::com::ComErrorDomain inherits from ara::core::ErrorDomain
    ASSERT_TRUE((std::is_base_of<ara::core::ErrorDomain, ara::com::ComErrorDomain>::value));
}

/// @addtogroup Com_Error_Domain_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check existence of the enum class and the presence of all literals in ara::core::ErrorDomain::CodeType**
///
/// **Test Steps**
///  1. Check for the existence of enumeration class
///     ara::com::ErrorDomain::CodeType.
///  2. Cycle through the enumeration.
///
/// **Expected Result**
///  The enumeration class ara::com::ComErrc exists and the following error codes are deemed present:
///		* kServiceNotAvailable (1)
///		* kMaxSamplesReached (2)
///		* kNetworkBindingFailure (3)
///		* kGrantEnforcementError (4)
///		* kPeerIsUnreachable (5)
///		* kFieldValueIsNotValid (6)
///		* kSetHandlerNotSet (7)
///		* kUnsetFailure (8)
///		* kSampleAllocationFailure (9)
///		* kIllegalUseOfAllocate (10)
///		* kServiceNotOf (11)
///		* kCommunicationLinkError (12)
///		* kCommunicationStackError (14)
///		* kInstanceIDCouldNotBeResolved (15)
///		* kMaxSampleCountNotRealizable (16)
///		* kWrongMethodCallProcessingMode (17)
///		* kErroneousFileHandle (18)
///		* kCouldNotExecute (19)
///		* kInvalidInstanceIdentifierString (20)
///
/// @endverbatim
// @ID{[SWS_CM_EXT_11264_1]}
// @ID{[SWS_CM_EXT_11267_1]}
// @ID{[SWS_CM_EXT_10432_1]}
// @ID{[SWS_CM_EXT_11329_1]}
TEST_F(ComErrorDomain_UT, ComErrors)
{
    // Check the enum class actually exists. Don't continue if it doesn't.
    ASSERT_TRUE(std::is_enum<ara::com::ComErrc>::value);

    // Check that the error domain class exists. Don't continue if it doesn't.
    ASSERT_TRUE(std::is_class<ara::com::ComErrorDomain>::value);

    // Determine that all required literals are present in the enum class.
    uint32_t enumVal(1);
    EXPECT_TRUE(enumVal++ == static_cast<uint32_t>(ara::com::ComErrc::kServiceNotAvailable));     //  1
    EXPECT_TRUE(enumVal++ == static_cast<uint32_t>(ara::com::ComErrc::kMaxSamplesExceeded));      //  2
    EXPECT_TRUE(enumVal++ == static_cast<uint32_t>(ara::com::ComErrc::kNetworkBindingFailure));   //  3
    EXPECT_TRUE(enumVal++ == static_cast<uint32_t>(ara::com::ComErrc::kGrantEnforcementError));   //  4
    EXPECT_TRUE(enumVal++ == static_cast<uint32_t>(ara::com::ComErrc::kPeerIsUnreachable));       //  5
    EXPECT_TRUE(enumVal++ == static_cast<uint32_t>(ara::com::ComErrc::kFieldValueIsNotValid));    //  6
    EXPECT_TRUE(enumVal++ == static_cast<uint32_t>(ara::com::ComErrc::kSetHandlerNotSet));        //  7
    EXPECT_TRUE(enumVal++ == static_cast<uint32_t>(ara::com::ComErrc::kUnsetFailure));            //  8
    EXPECT_TRUE(enumVal++ == static_cast<uint32_t>(ara::com::ComErrc::kSampleAllocationFailure)); //  9
    EXPECT_TRUE(enumVal++ == static_cast<uint32_t>(ara::com::ComErrc::kIllegalUseOfAllocate));    // 10
    EXPECT_TRUE(enumVal++ == static_cast<uint32_t>(ara::com::ComErrc::kServiceNotOffered));       // 11
    EXPECT_TRUE(enumVal++ == static_cast<uint32_t>(ara::com::ComErrc::kCommunicationLinkError));  // 12
    enumVal++;
    EXPECT_TRUE(enumVal++ == static_cast<uint32_t>(ara::com::ComErrc::kCommunicationStackError));         // 14
    EXPECT_TRUE(enumVal++ == static_cast<uint32_t>(ara::com::ComErrc::kInstanceIDCouldNotBeResolved));    // 15
    EXPECT_TRUE(enumVal++ == static_cast<uint32_t>(ara::com::ComErrc::kMaxSampleCountNotRealizable));     // 16
    EXPECT_TRUE(enumVal++ == static_cast<uint32_t>(ara::com::ComErrc::kWrongMethodCallProcessingMode));   // 17
    EXPECT_TRUE(enumVal++ == static_cast<uint32_t>(ara::com::ComErrc::kErroneousFileHandle));             // 18
    EXPECT_TRUE(enumVal++ == static_cast<uint32_t>(ara::com::ComErrc::kCouldNotExecute));                 // 19
    EXPECT_TRUE(enumVal++ == static_cast<uint32_t>(ara::com::ComErrc::kInvalidInstanceIdentifierString)); // 20
}
