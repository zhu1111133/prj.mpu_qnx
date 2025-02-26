//! @copyright 2024 ETAS GmbH. All rights reserved.

#include <ara/diag/internal/DiagnosticServiceDynamicAccessListImpl.h>
#include <ara/diag/diagnostic_service_dynamic_access_list.h>
#include "gtest/gtest.h"
#include <ara/diag/internal/PrivateApi.h>


///@verbatim embed:rst:leading-slashes
///.. test_spec:: DiagnosticServiceDynamicAccessList_UT
///    :id: DiagnosticServiceDynamicAccessList_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * DiagnosticServiceDynamicAccessList::DiagnosticServiceDynamicAccessList( )
///         * Input: -
///            * test_constructor
///
///         *Test techniques rationale:*
///            * Equivalence classes testing method was applied for the constructor focusing on the proper initialization.
///            * Boundary testing is not applicable as the constructor does not involve numeric or boundary-sensitive operations.
///
///      * DiagnosticServiceDynamicAccessList::~DiagnosticServiceDynamicAccessList()
///         *Test techniques rationale:*
///            * Equivalence classes testing is not applicable for destructor.
///            * Boundary testing is not applicable as the destructor does not involve numeric or boundary-sensitive operations.
///
///      * DiagnosticServiceDynamicAccessList::Reserve(numberOfServiceHeads, maxServiceHeadSize)
///         * Inputs: numberOfServiceHeads, maxServiceHeadSize
///            * test_Reserve
///
///         *Test techniques rationale:*
///            * Boundary testing is not applicable as the Reserve(numberOfServiceHeads, maxServiceHeadSize) does not involve numeric or boundary-sensitive operations.
///
///      * DiagnosticServiceDynamicAccessList::MakeServiceBuilder(byte)
///         * Input: byte
///            * test_MakeServiceBuilder_Byte
///
///         *Test techniques rationale:*
///            * Boundary testing is not applicable as the MakeServiceBuilder(byte) does not involve numeric or boundary-sensitive operations.
///
///      * DiagnosticServiceDynamicAccessList::MakeServiceBuilder(byteString)
///         * Input: byteString
///            * test_MakeServiceBuilder_ByteString
///
///         *Test techniques rationale:*
///            * Boundary testing is not applicable as the MakeServiceBuilder(byte) does not involve numeric or boundary-sensitive operations.
///@endverbatim

// Test Class

class DiagnosticServiceDynamicAccessList_UT
   : public ::testing::Test
{
public:
   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }
};

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DiagnosticServiceDynamicAccessList_UT::test_constructor
///    :id: TS_UT_DiagnosticServiceDynamicAccessList_test_constructor
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_01156, SWS_DM_01157, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that the ara::diag::DiagnosticServiceDynamicAccessList instance can be successfully created and used.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the constructor of the ara::diag::DiagnosticServiceDynamicAccessList class.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that the instance of ara::diag::DiagnosticServiceDynamicAccessList is created.
///
///    Test Steps
///    ----------
///
///    Verify that the DiagnosticServiceDynamicAccessList instance is created and internally its Impl instance gets created.
///        **Expected Result:**
///        The created instance can be used.
///
///@endverbatim
TEST_F( DiagnosticServiceDynamicAccessList_UT, test_constructor )
{
   ara::diag::DiagnosticServiceDynamicAccessList dynamicAccessList;

   ASSERT_NE( dynamicAccessList.getImpl( ara::diag::internal::s_privateApi ), nullptr );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DiagnosticServiceDynamicAccessList::test_destructor
///    :id: TS_DiagnosticServiceDynamicAccessList_test_destructor
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_01156, SWS_DM_01158, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ara::diag::DiagnosticServiceDynamicAccessList is destructible.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_destructible with ara::diag::DiagnosticServiceDynamicAccessList as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns true.
///
///    Test Steps
///    ----------
///
///    1. Call std::is_destructible with ara::diag::DiagnosticServiceDynamicAccessList as template type.
///    2. Verify that the function returns true.
///        **Expected Result:**
///        true
///
///@endverbatim
TEST( DiagnosticServiceDynamicAccessList, test_destructor )
{
   EXPECT_TRUE( std::is_destructible<ara::diag::DiagnosticServiceDynamicAccessList>() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DiagnosticServiceDynamicAccessList::test_class_final
///    :id: TS_DiagnosticServiceDynamicAccessList_test_class_final
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_01156, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ara::diag::DiagnosticServiceDynamicAccessList is final.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_final with ara::diag::DiagnosticServiceDynamicAccessList as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns true.
///
///    Test Steps
///    ----------
///
///    1. Call std::is_final with ara::diag::DiagnosticServiceDynamicAccessList as template type.
///    2. Verify that the function returns true.
///        **Expected Result:**
///        true
///
///@endverbatim
TEST( DiagnosticServiceDynamicAccessList, test_class_final )
{
   EXPECT_TRUE( std::is_final<ara::diag::DiagnosticServiceDynamicAccessList>() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DiagnosticServiceDynamicAccessList::test_copy_constructor
///    :id: TS_DiagnosticServiceDynamicAccessList_test_copy_constructor
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_01156, SWS_DM_01159, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ara::diag::DiagnosticServiceDynamicAccessList is copy constructible.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_copy_constructible with ara::diag::DiagnosticServiceDynamicAccessList as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns true.
///
///    Test Steps
///    ----------
///
///    1. Call std::is_copy_constructible with ara::diag::DiagnosticServiceDynamicAccessList as template type.
///    2. Verify that the function returns true.
///        **Expected Result:**
///        true
///
///@endverbatim
TEST( DiagnosticServiceDynamicAccessList, test_copy_constructor )
{
   EXPECT_TRUE( std::is_copy_constructible<ara::diag::DiagnosticServiceDynamicAccessList>() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DiagnosticServiceDynamicAccessList::test_copy_assignable
///    :id: TS_DiagnosticServiceDynamicAccessList_test_copy_assignable
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_01156, SWS_DM_01161, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ara::diag::DiagnosticServiceDynamicAccessList is copy assignable.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_copy_assignable with ara::diag::DiagnosticServiceDynamicAccessList as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns true.
///
///    Test Steps
///    ----------
///
///    1. Call std::is_copy_assignable with ara::diag::DiagnosticServiceDynamicAccessList as template type.
///    2. Verify that the function returns true.
///        **Expected Result:**
///        true
///
///@endverbatim
TEST( DiagnosticServiceDynamicAccessList, test_copy_assignable )
{
   EXPECT_TRUE( std::is_copy_assignable<ara::diag::DiagnosticServiceDynamicAccessList>() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DiagnosticServiceDynamicAccessList::test_move_constructor
///    :id: TS_DiagnosticServiceDynamicAccessList_test_move_constructor
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_01156, SWS_DM_01160, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ara::diag::DiagnosticServiceDynamicAccessList is move constructible.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_move_constructible with ara::diag::DiagnosticServiceDynamicAccessList as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns true.
///
///    Test Steps
///    ----------
///
///    1. Call std::is_move_constructible with ara::diag::DiagnosticServiceDynamicAccessList as template type.
///    2. Verify that the function returns true.
///        **Expected Result:**
///        true
///
///@endverbatim
TEST( DiagnosticServiceDynamicAccessList, test_move_constructor )
{
   EXPECT_TRUE( std::is_move_constructible<ara::diag::DiagnosticServiceDynamicAccessList>() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DiagnosticServiceDynamicAccessList::test_move_assignable
///    :id: TS_DiagnosticServiceDynamicAccessList_test_move_assignable
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_01156, SWS_DM_01162, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ara::diag::DiagnosticServiceDynamicAccessList is move assignable.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_move_constructible with ara::diag::DiagnosticServiceDynamicAccessList as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns true.
///
///    Test Steps
///    ----------
///
///    1. Call std::is_move_assignable with ara::diag::DiagnosticServiceDynamicAccessList as template type.
///    2. Verify that the function returns true.
///        **Expected Result:**
///        true
///
///@endverbatim
TEST( DiagnosticServiceDynamicAccessList, test_move_assignable )
{
   EXPECT_TRUE( std::is_move_assignable<ara::diag::DiagnosticServiceDynamicAccessList>() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DiagnosticServiceDynamicAccessList_UT::test_Reserve
///    :id: TS_UT_DiagnosticServiceDynamicAccessList_test_Reserve
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_01156, SWS_DM_01163, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that the ara::diag::DiagnosticServiceDynamicAccessList Reserve can be successfully called and reserves the memory.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the Reserve method of the ara::diag::DiagnosticServiceDynamicAccessList class using the instance of the class.
///    Check that the memory is reserved for dynamic access list.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    The dynamic access list is preallocated with memory required as per the number of service heads present in the pattern.
///
///    Test Steps
///    ----------
///
///    Use the ara::diag::DiagnosticServiceDynamicAccessList instance to call Reserve method and check the memory is preallocated for dynamic access list.
///        **Expected Result:**
///        The new capacity of the dynamic access list vector is same as the reserved capacity.
///
///@endverbatim
TEST_F( DiagnosticServiceDynamicAccessList_UT, test_Reserve )
{
   ara::diag::DiagnosticServiceDynamicAccessList dynamicAccessList;

   ASSERT_NE( dynamicAccessList.getImpl( ara::diag::internal::s_privateApi ), nullptr );
   dynamicAccessList.Reserve( 10, 4 );
   auto accessList = dynamicAccessList.getImpl( ara::diag::internal::s_privateApi )->getDynamicAccessList();

   ASSERT_EQ( accessList.capacity(), 10 );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DiagnosticServiceDynamicAccessList_UT::test_MakeServiceBuilder_Byte
///    :id: TS_UT_DiagnosticServiceDynamicAccessList_test_MakeServiceBuilder_Byte
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_01156, SWS_DM_01164, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that the ara::diag::DiagnosticServiceDynamicAccessList MakeServiceBuilder(Byte) can be successfully called and it returns the ara::diag::DynamicAccessListDiagServiceBuilder object.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the MakeServiceBuilder(Byte) method of the ara::diag::DiagnosticServiceDynamicAccessList class using the instance of the class.
///    Check that the ara::diag::DynamicAccessListDiagServiceBuilder object is returned.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Call to the MakeServiceBuilder(Byte) method of DiagnosticServiceDynamicAccessList class returns DynamicAccessListDiagServiceBuilder object successfully.
///
///    Test Steps
///    ----------
///
///    Use the ara::diag::DiagnosticServiceDynamicAccessList instance to call MakeServiceBuilder(Byte) method.
///        **Expected Result:**
///        MakeServiceBuilder(Byte) is called successfully and return DynamicAccessListDiagServiceBuilder object.
///
///@endverbatim
TEST_F( DiagnosticServiceDynamicAccessList_UT, test_MakeServiceBuilder_Byte )
{
   ara::diag::DiagnosticServiceDynamicAccessList      dynamicAccessList;
   ara::diag::DynamicAccessListDiagServiceBuilderMock builderMock;

   ASSERT_NE( dynamicAccessList.getImpl( ara::diag::internal::s_privateApi ), nullptr );
   EXPECT_CALL( builderMock, ctor() ).Times( 1 );
   dynamicAccessList.MakeServiceBuilder( 0x34U );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DiagnosticServiceDynamicAccessList_UT::test_MakeServiceBuilder_ByteString
///    :id: TS_UT_DiagnosticServiceDynamicAccessList_test_MakeServiceBuilder_ByteString
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_01156, SWS_DM_01165, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that the ara::diag::DiagnosticServiceDynamicAccessList MakeServiceBuilder(ByteString) can be successfully called and it returns the ara::diag::DynamicAccessListDiagServiceBuilder object.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the MakeServiceBuilder(ByteString) method of the ara::diag::DiagnosticServiceDynamicAccessList class using the instance of the class.
///    Check that the ara::diag::DynamicAccessListDiagServiceBuilder object is returned.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Call to the MakeServiceBuilder(ByteString) method of DiagnosticServiceDynamicAccessList class returns DynamicAccessListDiagServiceBuilder object successfully.
///
///    Test Steps
///    ----------
///
///    Use the ara::diag::DiagnosticServiceDynamicAccessList instance to call MakeServiceBuilder(ByteString) method.
///        **Expected Result:**
///        MakeServiceBuilder(ByteString) is called successfully and return DynamicAccessListDiagServiceBuilder object.
///
///@endverbatim
TEST_F( DiagnosticServiceDynamicAccessList_UT, test_MakeServiceBuilder_ByteString )
{
   ara::diag::DiagnosticServiceDynamicAccessList      dynamicAccessList;
   ara::diag::DynamicAccessListDiagServiceBuilderMock builderMock;
   ara::core::Vector<uint8_t>                         bytePattern { 0x31, 0x01 };

   ASSERT_NE( dynamicAccessList.getImpl( ara::diag::internal::s_privateApi ), nullptr );
   EXPECT_CALL( builderMock, ctor() ).Times( 1 );
   dynamicAccessList.MakeServiceBuilder( bytePattern );
}
