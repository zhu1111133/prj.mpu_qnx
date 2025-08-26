//! @copyright 2024 ETAS GmbH. All rights reserved.

#include "gtest/gtest.h"
#define private   public
#include <ara/diag/dynamic_access_list_diag_service_builder.h>
#include <ara/diag/internal/DynamicAccessListDiagServiceBuilderImpl.h>
#undef private
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/impl_type_dynamicaccesslisttype.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/impl_type_bytematchoperationtype.h>
#include "gmock/gmock.h"
#include <ara/core/vector.h>

using ::testing::AtLeast;
using ::testing::_;
using ::testing::Return;
using ::testing::Le;

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DynamicAccessListDiagServiceBuilder_UT
///    :id: DynamicAccessListDiagServiceBuilder_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * DynamicAccessListDiagServiceBuilder::DynamicAccessListDiagServiceBuilder(byte, dynamicAccessListRef)
///         * Input: byte
///            * constructor_call
///
///         *Test techniques rationale:*
///            * Equivalence classes testing method was applied for the constructor focusing on the proper initialization and assignment of the 'dynamicAccessListRef' parameter to the 'm_dynamicAccessListRef' member variable.
///              but for the sake of simplicty, the equivalence classes were not specified since they are already covered by the tests for 'Build()'.
///            * Boundary testing is not applicable as the constructor does not involve numeric or boundary-sensitive operations.
///
///      * DynamicAccessListDiagServiceBuilder::DynamicAccessListDiagServiceBuilder(bytePattern, dynamicAccessListRef)
///         * Input: bytePattern
///            * bytePattern: valid
///               * constructor_call_bytePatternString
///            * bytePattern.empty()
///               * constructor_call_bytePatternString_pattern_empty
///            * bytePattern: bytePattern exceeding the maximum limit
///               * constructor_call_bytePatternString_unsupported_number_of_bytes
///
///         *Test techniques rationale:*
///            * Boundary testing is not applicable constructor does not involve numeric or boundary-sensitive operations.
///
///      * DynamicAccessListDiagServiceBuilder::~DynamicAccessListDiagServiceBuilder()
///         *Test techniques rationale:*
///            * Equivalence classes testing is not applicable for destructor.
///            * Boundary testing is not applicable as the destructor does not involve numeric or boundary-sensitive operations.
///
///      * DynamicAccessListDiagServiceBuilder::Add(byte)
///         * Input: single byte
///            * Add_bytePattern_and_build
///
///         *Test techniques rationale:*
///            * Boundary testing is not applicable as the Add(byte) does not involve numeric or boundary-sensitive operations.
///
///      * DynamicAccessListDiagServiceBuilder::Add(bytePattern)
///         * Input: bytePattern
///            * bytePattern: valid
///               * Add_bytePatternString_and_build
///            * bytePattern.empty()
///               * Add_empty_bytePatternString_and_build
///            * bytePattern: bytePattern exceeding the maximum limit
///               * Add_bytePatternString_unsupported_number_of_bytes_and_build
///
///         *Test techniques rationale:*
///            * Boundary testing is not applicable as the Add(bytePattern) does not involve numeric or boundary-sensitive operations.
///
///      * DynamicAccessListDiagServiceBuilder::Build()
///         * Input: m_dynamicAccessList
///            * m_dynamicAccessList: valid
///               * Add_bytePattern_and_build
///               * Add_bytePatternString_and_build
///            * m_dynamicAccessList.empty()
///               * Build_no_pattern_to_finalize
///            * m_dynamicAccessList.bytePattern: bytePattern exceeding the maximum limit
///               * Build_invalid_pattern_bytes_to_finalize
///
///         *Test techniques rationale:*
///            * Boundary testing is not applicable as the Build() does not involve numeric or boundary-sensitive operations.
///
///@endverbatim

// Test Class
class DynamicAccessListDiagServiceBuilder_UT
   : public ::testing::Test
{
public:
   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }

   ara::core::Vector<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessListType> m_dynamicAccessList {};
   std::unique_ptr<ara::diag::DynamicAccessListDiagServiceBuilder>                                          m_dynamicAccessBuilder_up { nullptr };
};

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DynamicAccessListDiagServiceBuilder_UT::constructor_call
///    :id: TS_UT_DynamicAccessListDiagServiceBuilder_constructor_call
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_01169_EXT_1, SWS_DM_01166, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that the ara::diag::DynamicAccessListDiagServiceBuilder instance for a single byte pattern can be successfully created and used.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the constructor of the ara::diag::DynamicAccessListDiagServiceBuilder class.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that the instance of ara::diag::DynamicAccessListDiagServiceBuilder is created.
///
///    Test Steps
///    ----------
///
///    Verify that the DynamicAccessListDiagServiceBuilder instance is created and internally its Impl instance gets created.
///        **Expected Result:**
///        The created instance can be used.
///@endverbatim
TEST_F( DynamicAccessListDiagServiceBuilder_UT, constructor_call )
{
   ASSERT_EQ( m_dynamicAccessList.size(), 0 );
   EXPECT_CALL( bosch::vrte::dia::rb_diag_common::Logger::getLogger(), LogMessage( Le( bosch::vrte::dia::rb_diag_common::Logger::LogLevel::enERROR ) ) ).Times( 0 );
   m_dynamicAccessBuilder_up = std::make_unique<ara::diag::DynamicAccessListDiagServiceBuilder>( 0x34, m_dynamicAccessList );
   ASSERT_NE( m_dynamicAccessBuilder_up, nullptr );
   ASSERT_NE( m_dynamicAccessBuilder_up->m_impl, nullptr );
   ASSERT_EQ( m_dynamicAccessBuilder_up->m_impl->m_dynamicAccessList.size(), 1 );
   ASSERT_EQ( m_dynamicAccessBuilder_up->m_impl->m_dynamicAccessList[0].bytePattern.size(), 1 );
   ASSERT_EQ( m_dynamicAccessBuilder_up->m_impl->m_dynamicAccessList[0].byteMatchOperationPattern.size(), 1 );
   ASSERT_EQ( m_dynamicAccessBuilder_up->m_impl->m_dynamicAccessList[0].bytePattern[0], 0x34 );
   ASSERT_EQ( m_dynamicAccessBuilder_up->m_impl->m_dynamicAccessList[0].byteMatchOperationPattern[0], bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch );
   ASSERT_EQ( m_dynamicAccessList.size(), 0 );
}


///@verbatim embed:rst:leading-slashes
///.. test_spec:: DynamicAccessListDiagServiceBuilder_UT::constructor_call_bytePatternString
///    :id: TS_UT_DynamicAccessListDiagServiceBuilder_constructor_call_bytePatternString
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_01169_EXT_2, SWS_DM_01166, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that the ara::diag::DynamicAccessListDiagServiceBuilder instance for byte pattern string can be successfully created and used.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the constructor of the ara::diag::DynamicAccessListDiagServiceBuilder class.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that the instance of ara::diag::DynamicAccessListDiagServiceBuilder is created.
///
///    Test Steps
///    ----------
///
///    Verify that the DynamicAccessListDiagServiceBuilder instance is created and internally its Impl instance gets created.
///        **Expected Result:**
///        The created instance can be used.
///@endverbatim
TEST_F( DynamicAccessListDiagServiceBuilder_UT, constructor_call_bytePatternString )
{
   ara::core::Vector<uint8_t> bytePattern { 0x31, 0x01 };

   ASSERT_EQ( m_dynamicAccessList.size(), 0 );

   EXPECT_CALL( bosch::vrte::dia::rb_diag_common::Logger::getLogger(), LogMessage( Le( bosch::vrte::dia::rb_diag_common::Logger::LogLevel::enERROR ) ) ).Times( 0 );
   m_dynamicAccessBuilder_up = std::make_unique<ara::diag::DynamicAccessListDiagServiceBuilder>( bytePattern, m_dynamicAccessList );

   ASSERT_NE( m_dynamicAccessBuilder_up, nullptr );
   ASSERT_NE( m_dynamicAccessBuilder_up->m_impl, nullptr );
   ASSERT_EQ( m_dynamicAccessBuilder_up->m_impl->m_dynamicAccessList.size(), 1 );
   ASSERT_EQ( m_dynamicAccessBuilder_up->m_impl->m_dynamicAccessList[0].bytePattern.size(), 2 );
   ASSERT_EQ( m_dynamicAccessBuilder_up->m_impl->m_dynamicAccessList[0].byteMatchOperationPattern.size(), 2 );
   ASSERT_EQ( m_dynamicAccessBuilder_up->m_impl->m_dynamicAccessList[0].bytePattern[0], 0x31 );
   ASSERT_EQ( m_dynamicAccessBuilder_up->m_impl->m_dynamicAccessList[0].byteMatchOperationPattern[0], bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch );
   ASSERT_EQ( m_dynamicAccessBuilder_up->m_impl->m_dynamicAccessList[0].bytePattern[1], 0x01 );
   ASSERT_EQ( m_dynamicAccessBuilder_up->m_impl->m_dynamicAccessList[0].byteMatchOperationPattern[1], bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch );
   ASSERT_EQ( m_dynamicAccessList.size(), 0 );
}

/// Verify that the error is logged if constructor is called with empty pattern.
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( DynamicAccessListDiagServiceBuilder_UT, constructor_call_bytePatternString_pattern_empty )
{
   ara::core::Vector<uint8_t> bytePattern {};

   ASSERT_EQ( m_dynamicAccessList.size(), 0 );
   EXPECT_CALL( bosch::vrte::dia::rb_diag_common::Logger::getLogger(), LogMessage( Le( bosch::vrte::dia::rb_diag_common::Logger::LogLevel::enERROR ) ) ).Times( AtLeast( 1 ) );
   m_dynamicAccessBuilder_up = std::make_unique<ara::diag::DynamicAccessListDiagServiceBuilder>( bytePattern, m_dynamicAccessList );
   ASSERT_NE( m_dynamicAccessBuilder_up, nullptr );
   ASSERT_NE( m_dynamicAccessBuilder_up->m_impl, nullptr );
   ASSERT_EQ( m_dynamicAccessBuilder_up->m_impl->m_dynamicAccessList.size(), 0 );
   ASSERT_EQ( m_dynamicAccessList.size(), 0 );
}

/// Verify that the error is logged if constructor is called with service header bytes more than supported.
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( DynamicAccessListDiagServiceBuilder_UT, constructor_call_bytePatternString_unsupported_number_of_bytes )
{
   ara::core::Vector<uint8_t> bytePattern { 0x31, 0x01, 0xF1, 0x11, 0x22 };

   ASSERT_EQ( m_dynamicAccessList.size(), 0 );
   EXPECT_CALL( bosch::vrte::dia::rb_diag_common::Logger::getLogger(), LogMessage( Le( bosch::vrte::dia::rb_diag_common::Logger::LogLevel::enERROR ) ) ).Times( AtLeast( 1 ) );
   m_dynamicAccessBuilder_up = std::make_unique<ara::diag::DynamicAccessListDiagServiceBuilder>( bytePattern, m_dynamicAccessList );
   ASSERT_NE( m_dynamicAccessBuilder_up, nullptr );
   ASSERT_NE( m_dynamicAccessBuilder_up->m_impl, nullptr );
   ASSERT_EQ( m_dynamicAccessBuilder_up->m_impl->m_dynamicAccessList.size(), 0 );
   ASSERT_EQ( m_dynamicAccessList.size(), 0 );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DynamicAccessListDiagServiceBuilder_UT::destructor
///    :id: TS_UT_DynamicAccessListDiagServiceBuilder_destructor
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_01166, SWS_DM_01174, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that the instance of ara::diag::DynamicAccessListDiagServiceBuilder can be destroyed successfully.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create a an instance of ara::diag::DynamicAccessListDiagServiceBuilder class and call the its destructor.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that the created instance of ara::diag::DynamicAccessListDiagServiceBuilder is destroyed.
///
///    Test Steps
///    ----------
///
///    1. Verify that the DynamicAccessListDiagServiceBuilder instance is created and internally its Impl instance gets created.
///        **Expected Result:**
///        The DynamicAccessListDiagServiceBuilder instance created.
///    2.  Verify that when the destructor is called the instance is destroyed.
///        **Expected Result**
///        Instance is destroyed successfully.
///@endverbatim
TEST_F( DynamicAccessListDiagServiceBuilder_UT, destructor )
{
   m_dynamicAccessBuilder_up = std::make_unique<ara::diag::DynamicAccessListDiagServiceBuilder>( 0x34, m_dynamicAccessList );
   ASSERT_NE( m_dynamicAccessBuilder_up, nullptr );
   ASSERT_NE( m_dynamicAccessBuilder_up->m_impl, nullptr );
   m_dynamicAccessBuilder_up.reset();
   ASSERT_EQ( m_dynamicAccessBuilder_up, nullptr );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DynamicAccessListDiagServiceBuilder::copy_constructor
///    :id: TS_UT_DynamicAccessListDiagServiceBuilder_copy_constructor
///    :status: accepted
///    :tests: SWS_DM_01166, SWS_DM_01171, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ara::diag::DynamicAccessListDiagServiceBuilder is not copy constructible.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_copy_constructible with ara::diag::DynamicAccessListDiagServiceBuilder as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns false.
///
///    Test Steps
///    ----------
///
///    1. Call std::is_copy_constructible with ara::diag::DynamicAccessListDiagServiceBuilder as template type.
///    2. Verify that the function returns false.
///
///@endverbatim
TEST( DynamicAccessListDiagServiceBuilder, copy_constructor )
{
   EXPECT_FALSE( std::is_copy_constructible<ara::diag::DynamicAccessListDiagServiceBuilder>() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DynamicAccessListDiagServiceBuilder::copy_assignment
///    :id: TS_UT_DynamicAccessListDiagServiceBuilder_copy_assignment
///    :status: accepted
///    :tests: SWS_DM_01166, SWS_DM_01172, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ara::diag::DynamicAccessListDiagServiceBuilder not copy assignable.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_copy_assignable with ara::diag::DynamicAccessListDiagServiceBuilder as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns false.
///
///    Test Steps
///    ----------
///
///    1. Call std::is_copy_assignable with ara::diag::DynamicAccessListDiagServiceBuilder as template type.
///    2. Verify that the function returns false.
///
///@endverbatim
TEST( DynamicAccessListDiagServiceBuilder, copy_assignment )
{
   EXPECT_FALSE( std::is_copy_assignable<ara::diag::DynamicAccessListDiagServiceBuilder>() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DynamicAccessListDiagServiceBuilder::move_assignment
///    :id: TS_UT_DynamicAccessListDiagServiceBuilder_move_assignment
///    :status: accepted
///    :tests: SWS_DM_01166, SWS_DM_01173, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ara::diag::DynamicAccessListDiagServiceBuilder not move assignable.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_move_assignable with ara::diag::DynamicAccessListDiagServiceBuilder as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns false.
///
///    Test Steps
///    ----------
///
///    1. Call std::is_move_assignable with ara::diag::DynamicAccessListDiagServiceBuilder as template type.
///    2. Verify that the function returns false.
///
///@endverbatim
TEST( DynamicAccessListDiagServiceBuilder, move_assignment )
{
   EXPECT_FALSE( std::is_move_assignable<ara::diag::DynamicAccessListDiagServiceBuilder>() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DynamicAccessListDiagServiceBuilder::move_constructor
///    :id: TS_UT_DynamicAccessListDiagServiceBuilder_move_constructor
///    :status: accepted
///    :tests: SWS_DM_01166, SWS_DM_01170, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ara::diag::DynamicAccessListDiagServiceBuilder is move constructible.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_move_constructible with ara::diag::DynamicAccessListDiagServiceBuilder as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns true.
///
///    Test Steps
///    ----------
///
///    1. Call std::is_move_constructible with ara::diag::DynamicAccessListDiagServiceBuilder as template type.
///    2. Verify that the function returns true.
///
///@endverbatim
TEST( DynamicAccessListDiagServiceBuilder, move_constructor )
{
   EXPECT_TRUE( std::is_move_constructible<ara::diag::DynamicAccessListDiagServiceBuilder>() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DynamicAccessListDiagServiceBuilder::class_final
///    :id: TS_UT_DynamicAccessListDiagServiceBuilder_class_final
///    :status: accepted
///    :tests: SWS_DM_01166, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ara::diag::DynamicAccessListDiagServiceBuilder is final.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_final with ara::diag::DynamicAccessListDiagServiceBuilder as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns true.
///
///    Test Steps
///    ----------
///
///    1. Call std::is_final with ara::diag::DynamicAccessListDiagServiceBuilder as template type.
///    2. Verify that the function returns true.
///
///@endverbatim
TEST( DynamicAccessListDiagServiceBuilder, class_final )
{
   EXPECT_TRUE( std::is_final<ara::diag::DynamicAccessListDiagServiceBuilder>() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DynamicAccessListDiagServiceBuilder_UT::Add_bytePattern_and_build
///    :id: TS_UT_DynamicAccessListDiagServiceBuilder_Add_bytePattern_and_build
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_01166, SWS_DM_01167, SWS_DM_01175, SWS_DM_01181, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that the ara::diag::DynamicAccessListDiagServiceBuilder Add(Byte) and Build() method adds the passed byte pattern to dynamic access list.
///
///    Procedure
///    ~~~~~~~~~
///
///    Use the builder instance to call the Add method by passing a single byte pattern.
///    Call Build() method of builder class to finalize.
///    Check that the byte pattern gets added to the dynamic access list.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that the single byte pattern added via Add(Byte) method is present in the dynamic access list.
///
///    Test Steps
///    ----------
///
///    1. Call Add(Byte) method of ara::diag::DynamicAccessListDiagServiceBuilder class using instance of this class.
///        **Expected Result:**
///        The Add(Byte) method gets called successfully.
///    2. Call Build() method of the ara::diag::DynamicAccessListDiagServiceBuilder class to finalize the pattern.
///    3. Check that the passed single byte pattern is updated into the dynamic access list.
///        **Expected Result:**
///         The single byte pattern is present in the dynamic access list.
///@endverbatim
TEST_F( DynamicAccessListDiagServiceBuilder_UT, Add_bytePattern_and_build )
{
   m_dynamicAccessBuilder_up = std::make_unique<ara::diag::DynamicAccessListDiagServiceBuilder>( 0x34, m_dynamicAccessList );
   ASSERT_NE( m_dynamicAccessBuilder_up, nullptr );

   ASSERT_EQ( m_dynamicAccessList.size(), 0 );

   m_dynamicAccessBuilder_up->Add( 0x11 );
   m_dynamicAccessBuilder_up->Build();

   ASSERT_EQ( m_dynamicAccessList.size(), 2 );
   ASSERT_EQ( m_dynamicAccessList[0].bytePattern.size(), 4 );
   ASSERT_EQ( m_dynamicAccessList[0].byteMatchOperationPattern.size(), 4 );
   ASSERT_EQ( m_dynamicAccessList[1].bytePattern.size(), 4 );
   ASSERT_EQ( m_dynamicAccessList[1].byteMatchOperationPattern.size(), 4 );

   ASSERT_EQ( m_dynamicAccessList[0].bytePattern[0], 0x34 );
   ASSERT_EQ( m_dynamicAccessList[0].byteMatchOperationPattern[0], bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch );
   ASSERT_EQ( m_dynamicAccessList[0].bytePattern[1], 0xFF );
   ASSERT_EQ( m_dynamicAccessList[0].byteMatchOperationPattern[1], bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enInvalid );
   ASSERT_EQ( m_dynamicAccessList[0].bytePattern[2], 0xFF );
   ASSERT_EQ( m_dynamicAccessList[0].byteMatchOperationPattern[2], bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enInvalid );
   ASSERT_EQ( m_dynamicAccessList[0].bytePattern[3], 0xFF );
   ASSERT_EQ( m_dynamicAccessList[0].byteMatchOperationPattern[3], bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enInvalid );

   ASSERT_EQ( m_dynamicAccessList[1].bytePattern[0], 0x11 );
   ASSERT_EQ( m_dynamicAccessList[1].byteMatchOperationPattern[0], bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch );
   ASSERT_EQ( m_dynamicAccessList[1].bytePattern[1], 0xFF );
   ASSERT_EQ( m_dynamicAccessList[1].byteMatchOperationPattern[1], bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enInvalid );
   ASSERT_EQ( m_dynamicAccessList[1].bytePattern[2], 0xFF );
   ASSERT_EQ( m_dynamicAccessList[1].byteMatchOperationPattern[2], bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enInvalid );
   ASSERT_EQ( m_dynamicAccessList[1].bytePattern[3], 0xFF );
   ASSERT_EQ( m_dynamicAccessList[1].byteMatchOperationPattern[3], bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enInvalid );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DynamicAccessListDiagServiceBuilder_UT::Add_bytePatternString_and_build
///    :id: TS_UT_DynamicAccessListDiagServiceBuilder_Add_bytePatternString_and_build
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_01166, SWS_DM_01168, SWS_DM_01176, SWS_DM_01181, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that the ara::diag::DynamicAccessListDiagServiceBuilder Add(ByteString) and Build() method adds the passed byte patterns to dynamic access list.
///
///    Procedure
///    ~~~~~~~~~
///
///    Use the builder instance to call the Add method by passing the byte pattern string.
///    Call Build() method of builder class to finalize.
///    Check that the byte patterns gets added to the dynamic access list.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that all the byte patterns added via Add(ByteString) method are present in the dynamic access list.
///
///    Test Steps
///    ----------
///
///    1. Call Add(ByteString) method of ara::diag::DynamicAccessListDiagServiceBuilder class using instance of this class.
///        **Expected Result:**
///        The Add(ByteString) method gets called successfully.
///    2. Call Build() method of the ara::diag::DynamicAccessListDiagServiceBuilder class to finalize the pattern.
///    3. Check that the passed byte patterns are updated into the dynamic access list.
///        **Expected Result:**
///         All the byte patterns are present in the dynamic access list.
///@endverbatim
TEST_F( DynamicAccessListDiagServiceBuilder_UT, Add_bytePatternString_and_build )
{
   ara::core::Vector<uint8_t> bytePattern { 0x31, 0x01 };

   m_dynamicAccessBuilder_up = std::make_unique<ara::diag::DynamicAccessListDiagServiceBuilder>( bytePattern, m_dynamicAccessList );
   ASSERT_NE( m_dynamicAccessBuilder_up, nullptr );
   bytePattern = { 0x22, 0xF1, 0x56 };

   ASSERT_EQ( m_dynamicAccessList.size(), 0 );

   m_dynamicAccessBuilder_up->Add( bytePattern );
   m_dynamicAccessBuilder_up->Build();

   ASSERT_EQ( m_dynamicAccessList.size(), 2 );
   ASSERT_EQ( m_dynamicAccessList[0].bytePattern.size(), 4 );
   ASSERT_EQ( m_dynamicAccessList[0].byteMatchOperationPattern.size(), 4 );
   ASSERT_EQ( m_dynamicAccessList[1].bytePattern.size(), 4 );
   ASSERT_EQ( m_dynamicAccessList[1].byteMatchOperationPattern.size(), 4 );

   ASSERT_EQ( m_dynamicAccessList[0].bytePattern[0], 0x31 );
   ASSERT_EQ( m_dynamicAccessList[0].byteMatchOperationPattern[0], bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch );
   ASSERT_EQ( m_dynamicAccessList[0].bytePattern[1], 0x01 );
   ASSERT_EQ( m_dynamicAccessList[0].byteMatchOperationPattern[1], bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch );
   ASSERT_EQ( m_dynamicAccessList[0].bytePattern[2], 0xFF );
   ASSERT_EQ( m_dynamicAccessList[0].byteMatchOperationPattern[2], bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enInvalid );
   ASSERT_EQ( m_dynamicAccessList[0].bytePattern[3], 0xFF );
   ASSERT_EQ( m_dynamicAccessList[0].byteMatchOperationPattern[3], bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enInvalid );

   ASSERT_EQ( m_dynamicAccessList[1].bytePattern[0], 0x22 );
   ASSERT_EQ( m_dynamicAccessList[1].byteMatchOperationPattern[0], bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch );
   ASSERT_EQ( m_dynamicAccessList[1].bytePattern[1], 0xF1 );
   ASSERT_EQ( m_dynamicAccessList[1].byteMatchOperationPattern[1], bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch );
   ASSERT_EQ( m_dynamicAccessList[1].bytePattern[2], 0x56 );
   ASSERT_EQ( m_dynamicAccessList[1].byteMatchOperationPattern[2], bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch );
   ASSERT_EQ( m_dynamicAccessList[1].bytePattern[3], 0xFF );
   ASSERT_EQ( m_dynamicAccessList[1].byteMatchOperationPattern[3], bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enInvalid );
}

/// Verify that the error is logged if Add is called with empty byte pattern string.
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( DynamicAccessListDiagServiceBuilder_UT, Add_empty_bytePatternString_and_build )
{
   EXPECT_CALL( bosch::vrte::dia::rb_diag_common::Logger::getLogger(), LogMessage( Le( bosch::vrte::dia::rb_diag_common::Logger::LogLevel::enERROR ) ) ).Times( AtLeast( 1 ) );
   m_dynamicAccessBuilder_up = std::make_unique<ara::diag::DynamicAccessListDiagServiceBuilder>( 0x34, m_dynamicAccessList );
   ASSERT_NE( m_dynamicAccessBuilder_up, nullptr );
   ara::core::Vector<uint8_t> bytePattern {};

   ASSERT_EQ( m_dynamicAccessList.size(), 0 );

   m_dynamicAccessBuilder_up->Add( bytePattern );
   m_dynamicAccessBuilder_up->Build();

   ASSERT_EQ( m_dynamicAccessList.size(), 1 ); // single entry from constructor

   ASSERT_EQ( m_dynamicAccessList[0].bytePattern[0], 0x34 );
   ASSERT_EQ( m_dynamicAccessList[0].byteMatchOperationPattern[0], bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch );
   ASSERT_EQ( m_dynamicAccessList[0].bytePattern[1], 0xFF );
   ASSERT_EQ( m_dynamicAccessList[0].byteMatchOperationPattern[1], bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enInvalid );
   ASSERT_EQ( m_dynamicAccessList[0].bytePattern[2], 0xFF );
   ASSERT_EQ( m_dynamicAccessList[0].byteMatchOperationPattern[2], bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enInvalid );
   ASSERT_EQ( m_dynamicAccessList[0].bytePattern[3], 0xFF );
   ASSERT_EQ( m_dynamicAccessList[0].byteMatchOperationPattern[3], bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enInvalid );
}

/// Verify that the error is logged if Add is called with byte pattern string more than supported number of bytes.
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( DynamicAccessListDiagServiceBuilder_UT, Add_bytePatternString_unsupported_number_of_bytes_and_build )
{
   EXPECT_CALL( bosch::vrte::dia::rb_diag_common::Logger::getLogger(), LogMessage( Le( bosch::vrte::dia::rb_diag_common::Logger::LogLevel::enERROR ) ) ).Times( AtLeast( 1 ) );
   m_dynamicAccessBuilder_up = std::make_unique<ara::diag::DynamicAccessListDiagServiceBuilder>( 0x34, m_dynamicAccessList );
   ASSERT_NE( m_dynamicAccessBuilder_up, nullptr );
   ara::core::Vector<uint8_t> bytePattern { 0x31, 0x01, 0xF1, 0x14, 0x15 };

   ASSERT_EQ( m_dynamicAccessList.size(), 0 );

   m_dynamicAccessBuilder_up->Add( bytePattern );
   m_dynamicAccessBuilder_up->Build();

   ASSERT_EQ( m_dynamicAccessList.size(), 1 ); // only single entry from the constructor.

   ASSERT_EQ( m_dynamicAccessList[0].bytePattern[0], 0x34 );
   ASSERT_EQ( m_dynamicAccessList[0].byteMatchOperationPattern[0], bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch );
   ASSERT_EQ( m_dynamicAccessList[0].bytePattern[1], 0xFF );
   ASSERT_EQ( m_dynamicAccessList[0].byteMatchOperationPattern[1], bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enInvalid );
   ASSERT_EQ( m_dynamicAccessList[0].bytePattern[2], 0xFF );
   ASSERT_EQ( m_dynamicAccessList[0].byteMatchOperationPattern[2], bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enInvalid );
   ASSERT_EQ( m_dynamicAccessList[0].bytePattern[3], 0xFF );
   ASSERT_EQ( m_dynamicAccessList[0].byteMatchOperationPattern[3], bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enInvalid );
}

/// Verify that the error is logged when Build() is called but no pattern to finalize.
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( DynamicAccessListDiagServiceBuilder_UT, Build_no_pattern_to_finalize )
{
   ara::core::Vector<uint8_t> bytePattern {};

   EXPECT_CALL( bosch::vrte::dia::rb_diag_common::Logger::getLogger(), LogMessage( Le( bosch::vrte::dia::rb_diag_common::Logger::LogLevel::enERROR ) ) ).Times( AtLeast( 2 ) );
   m_dynamicAccessBuilder_up = std::make_unique<ara::diag::DynamicAccessListDiagServiceBuilder>( bytePattern, m_dynamicAccessList );
   ASSERT_NE( m_dynamicAccessBuilder_up, nullptr );

   ASSERT_EQ( m_dynamicAccessList.size(), 0 );
   m_dynamicAccessBuilder_up->Build();
   ASSERT_EQ( m_dynamicAccessList.size(), 0 );
}

/// Verify that the error is logged when Build() is called but has invalid number of bytes in pattern.
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( DynamicAccessListDiagServiceBuilder_UT, Build_invalid_pattern_bytes_to_finalize )
{
   EXPECT_CALL( bosch::vrte::dia::rb_diag_common::Logger::getLogger(), LogMessage( Le( bosch::vrte::dia::rb_diag_common::Logger::LogLevel::enERROR ) ) ).Times( AtLeast( 1 ) );
   m_dynamicAccessBuilder_up = std::make_unique<ara::diag::DynamicAccessListDiagServiceBuilder>( 0x34, m_dynamicAccessList );
   ASSERT_NE( m_dynamicAccessBuilder_up, nullptr );
   ara::diag::DynamicAccessListType dynamicAccessListElement { { 0x11, 0x12, 0x13, 0x14, 0x15 }, { bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch, bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch, bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch, bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch, bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch } };

   ASSERT_EQ( m_dynamicAccessList.size(), 0 );
   m_dynamicAccessBuilder_up->m_impl->m_dynamicAccessList.push_back( dynamicAccessListElement );
   m_dynamicAccessBuilder_up->Build();
   ASSERT_EQ( m_dynamicAccessList.size(), 1 ); // only single entry from constructor
}
