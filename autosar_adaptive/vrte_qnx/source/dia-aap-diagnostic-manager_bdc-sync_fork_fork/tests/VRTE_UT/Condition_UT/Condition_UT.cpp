//! @copyright 2024 ETAS GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#define private   public
#include <ara/diag/internal/ConditionImpl.h>
#include <ara/diag/condition.h>
#undef private

#include "bosch/vrte/exm/ExecutionClientExt.hpp"

#include "libaradiag_flatcfg_generated.h"

#include <bosch/vrte/dia/rb_diag_common/FlatCfgFactory.h>

#include "mocks/bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComRbDiagConditionSkeleton.h"

using namespace testing;

bool                         bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagConditionSkeleton::m_conditionSkeletonConstructorCalled = false;
ara::core::InstanceSpecifier bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagConditionSkeleton::m_instanceSpecifier { ara::core::InstanceSpecifier( "dummy" ) };

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Condition_UT
///    :id: Condition_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * Condition::Impl::Impl( ara::core::InstanceSpecifier const& f_instanceSpecifier )
///         * Input: f_instanceSpecifier[ara::core::InstanceSpecifier&]
///            * Any: test_constructor
///
///         *Test techniques rationale:*
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * Condition::Impl::~Impl()
///         * Input: m_skeleton[std::unique_ptr<CAraComRbDiagConditionSkeleton>]
///            * nullptr: impl_destructor_skeleton_nullptr
///            * validPtr: test_destructor
///
///         *Test techniques rationale:*
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * ara::core::Result<ara::diag::ConditionType> Condition::Impl::implGetCondition()
///         *Test techniques rationale:*
///            * the method does not have any input or state therefore there were no boundary/equivalence/requirements test techniques applied
///
///      * ara::core::Result<void> Condition::Impl::implSetCondition( ara::diag::ConditionType f_condition )
///         * Input: f_condition[ara::diag::ConditionType]
///            * 0: test_setCondition_getCondition_kConditionFalse
///            * 1: test_setCondition_getCondition_kConditionTrue
///         * Input: m_conditionState[ara::diag::ConditionType]
///            * 0: test_setCondition_getCondition_kConditionFalse_to_kConditionFalse
///            * 1: test_setCondition_getCondition_kConditionFalse
///         * Input: m_skeleton[std::unique_ptr<CAraComRbDiagConditionSkeleton>]
///            * nullptr: implSetCondition_skeleton_nullptr
///            * validPtr: test_setCondition_getCondition_kConditionFalse
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ara::diag::ConditionType Condition::Impl::getInitialConditionState( ara::core::InstanceSpecifier const& f_instanceSpecifier )
///         * Input: f_instanceSpecifier[ara::core::InstanceSpecifier&]
///            * NotConfigured: getInitialConditionState_conditionInstanceSpecifier_notConfigured
///            * Configured: getInitialConditionState_conditionState_true
///         * Input: flatBuffer_sp[std::shared_ptr<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>]
///            * nullptr: getInitialConditionState_config_error
///            * validPtr: getInitialConditionState_conditionState_true
///         * Input: flatBuffer_sp->conditions()[flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticEnableCondition*>*]
///            * nullptr: getInitialConditionState_conditions_nullptr
///            * validPtr: getInitialConditionState_conditionState_true
///         * Input: condition->conditionInstanceSpecifier()[flatbuffer::String*]
///            * nullptr: getInitialConditionState_conditionInstanceSpecifier_nullptr
///            * validPtr: getInitialConditionState_conditionState_false
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///@endverbatim

class Condition_UT
   : public ::testing::Test
{
public:
   virtual ~Condition_UT()
   {
   }

protected:
   virtual void SetUp()
   {
      LIBARADIAGFlatBuffer::DiagnosticEnableCondition condition;

      LIBARADIAGFlatBuffer::flatbuffer::String condInstanceSpecifier( "conditionInstanceSpecifier" );

      LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticEnableCondition*> conditionVec;

      m_flatBufferPtr = std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>();

      EXPECT_CALL( m_ExmMock, GetProcessIdentifier() ).Times( 1U ).WillOnce( Return( "processIdentifier" ) );

      EXPECT_CALL( condition, conditionInstanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &condInstanceSpecifier ) );

      conditionVec.push_back( &condition );

      EXPECT_CALL( *m_flatBufferPtr, conditions() ).Times( 2U ).WillRepeatedly( Return( &conditionVec ) );

      EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).Times( 1U ).WillOnce( Return( m_flatBufferPtr ) );

      m_test_obj_p = std::make_unique<ara::diag::Condition>( ara::core::InstanceSpecifier( condInstanceSpecifier.str() ) );

      ASSERT_NE( nullptr, m_test_obj_p );
      ASSERT_NE( nullptr, m_test_obj_p->m_impl );
      ASSERT_NE( nullptr, m_test_obj_p->m_impl->m_skeleton );

      EXPECT_EQ( "conditionInstanceSpecifier", bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagConditionSkeleton::m_instanceSpecifier.ToString() );
      EXPECT_EQ( true, bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagConditionSkeleton::m_conditionSkeletonConstructorCalled );

      bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagConditionSkeleton::m_conditionSkeletonConstructorCalled = false;
   }

   virtual void TearDown()
   {
      m_test_obj_p.reset();
      m_test_obj_p = nullptr;

      m_flatBufferPtr.reset();
      m_flatBufferPtr = nullptr;
   }

   std::unique_ptr<ara::diag::Condition> m_test_obj_p { nullptr };

   std::shared_ptr<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> m_flatBufferPtr { nullptr };

   bosch::vrte::dia::rb_diag_common::FlatCfgFactoryMock m_flatCfgFactoryMock;

   bosch::vrte::exm::ExecutionClientExtMock m_ExmMock;
};

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Condition_UT::test_ConditionType
///    :id: TS_UT_Condition_UT_test_ConditionType
///    :status: accepted
///    :tests: SWS_DM_00710, [[tr_link_pubif_testspec()]]
///    :tags: test_interface, test_req_based
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ara::diag::ConditionType values are as per specification.
///
///    Procedure
///    ~~~~~~~~~
///
///    Compare the enum ara::diag::ConditionType against the numeric value.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check for equality of ara::diag::ConditionType against the numeric value.
///
///    Test Steps
///    ----------
///
///    1. Verify that enum ara::diag::ConditionType and its numeric value are equal.
///        **Expected Result:**
///        Equality check success.
///@endverbatim
TEST_F( Condition_UT, test_ConditionType )
{
   ASSERT_EQ( static_cast<uint8_t>( ara::diag::ConditionType::kConditionFalse ), 0x00U );
   ASSERT_EQ( static_cast<uint8_t>( ara::diag::ConditionType::kConditionTrue ), 0x01U );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Condition_UT::test_constructor
///    :id: TS_UT_Condition_UT_test_constructor
///    :status: accepted
///    :tests: SWS_DM_00711, SWS_DM_00712, [[tr_link_pubif_testspec()]]
///    :tags: test_interface, test_req_based, test_equi_class
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that an instance of Condition class can be created and used.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the constructor of Condition class by passing an instance specifier.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that Condition instance is created and the instance specifier is initalized.
///
///    Test Steps
///    ----------
///
///    1. Verify that GetProcessIdentifier() is invoked from execution management to get Process Identifier.
///        **Expected Result:**
///        Success.
///    2. Create instance of Condition with specific instance identifier.
///        **Expected Result:**
///        The created instance can be used.
///    3. Verify that a skeleton object is initialized with the argument passed as instance specifier.
///        **Expected Result:**
///        Success.
///@endverbatim
TEST_F( Condition_UT, test_constructor )
{
   // All the steps of constructor checks are added in setup steps to avoid repetition in all test cases.
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Condition_UT::test_destructor
///    :id: TS_UT_Condition_UT_test_destructor
///    :status: accepted
///    :tests: SWS_DM_00711, SWS_DM_00712, SWS_DM_00713, [[tr_link_pubif_testspec()]]
///    :tags: test_interface, test_req_based, test_equi_class
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that an instance of Condition class can be deleted and recreated properly.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the constructor of Condition class by passing an instance specifier.
///    Delete the object to test destructor and recreate to check if object is recreated properly.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that Condition instance is deleted and the skeleton stopOffer() method is invoked.
///
///    Test Steps
///    ----------
///
///    1. Create instance of Condition with specific instance identifier
///        **Expected Result:**
///        The created instance can be used.
///    2. Verify that a skeleton object is initialized with the argument passed as instance specifier.
///        **Expected Result:**
///        Success.
///    3. Delete the existing instance which will invoke the destructor.
///        **Expected Result:**
///        Instance deleted successfully and the skeleton stopOffer() method is invoked.
///    4. Recreate new instance of Condition with a different identifier.
///        **Expected Result:**
///        Condition creation successful.
///    5. Verify that the recreated instance is initialized with argument passed as instance specifier.
///        **Expected Result:**
///        The created instance can be used.
///@endverbatim
TEST_F( Condition_UT, test_destructor )
{
   EXPECT_NE( nullptr, m_test_obj_p );
   EXPECT_NE( nullptr, m_test_obj_p->m_impl );
   EXPECT_NE( nullptr, m_test_obj_p->m_impl->m_skeleton );
   EXPECT_CALL( *( m_test_obj_p->m_impl->m_skeleton ), stopOffer() ).Times( 1U );

   m_test_obj_p.reset();
   EXPECT_EQ( nullptr, m_test_obj_p );

   LIBARADIAGFlatBuffer::DiagnosticEnableCondition condition;

   LIBARADIAGFlatBuffer::flatbuffer::String condInstanceSpecifier( "conditionInstanceSpecifier_second" );

   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticEnableCondition*> conditionVec;

   m_flatBufferPtr = std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>();

   EXPECT_CALL( m_ExmMock, GetProcessIdentifier() ).Times( 1U ).WillOnce( Return( "processIdentifier" ) );
   EXPECT_CALL( condition, conditionInstanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &condInstanceSpecifier ) );

   conditionVec.push_back( &condition );

   EXPECT_CALL( *m_flatBufferPtr, conditions() ).Times( 2U ).WillRepeatedly( Return( &conditionVec ) );
   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).Times( 1U ).WillOnce( Return( m_flatBufferPtr ) );

   m_test_obj_p = std::make_unique<ara::diag::Condition>( ara::core::InstanceSpecifier( condInstanceSpecifier.str() ) );

   EXPECT_NE( nullptr, m_test_obj_p );
   EXPECT_NE( nullptr, m_test_obj_p->m_impl );
   EXPECT_NE( nullptr, m_test_obj_p->m_impl->m_skeleton );

   EXPECT_EQ( "conditionInstanceSpecifier_second", bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagConditionSkeleton::m_instanceSpecifier.ToString() );
   EXPECT_EQ( true, bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagConditionSkeleton::m_conditionSkeletonConstructorCalled );

   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagConditionSkeleton::m_conditionSkeletonConstructorCalled = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling Impl::getInitialConditionState(), getFlatCfg return nullptr.
///
/// Expected result:
///    kConditionTrue
///
/// Test Methods:
/// test_equi_class
TEST_F( Condition_UT, getInitialConditionState_config_error )
{
   LIBARADIAGFlatBuffer::flatbuffer::String condInstanceSpecifier( "conditionInstanceSpecifier" );

   EXPECT_CALL( m_ExmMock, GetProcessIdentifier() ).Times( 1U ).WillOnce( Return( "processIdentifier" ) );

   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).Times( 1U ).WillOnce( Return( nullptr ) );

   m_test_obj_p = std::make_unique<ara::diag::Condition>( ara::core::InstanceSpecifier( condInstanceSpecifier.str() ) );

   ara::core::Result<ara::diag::ConditionType> condType { m_test_obj_p->GetCondition() };

   EXPECT_EQ( true, static_cast<bool>( condType.Value() ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling Impl::getInitialConditionState(), conditions() returns nullptr.
///
/// Expected result:
///    kConditionTrue
///
/// Test Methods:
/// test_equi_class
TEST_F( Condition_UT, getInitialConditionState_conditions_nullptr )
{
   LIBARADIAGFlatBuffer::DiagnosticEnableCondition condition;

   LIBARADIAGFlatBuffer::flatbuffer::String condInstanceSpecifier( "conditionInstanceSpecifier" );

   m_flatBufferPtr = std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>();

   EXPECT_CALL( m_ExmMock, GetProcessIdentifier() ).Times( 1U ).WillOnce( Return( "processIdentifier" ) );

   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).Times( 1U ).WillOnce( Return( m_flatBufferPtr ) );

   EXPECT_CALL( *m_flatBufferPtr, conditions() ).Times( 1U ).WillOnce( Return( nullptr ) );

   m_test_obj_p = std::make_unique<ara::diag::Condition>( ara::core::InstanceSpecifier( condInstanceSpecifier.str() ) );

   ara::core::Result<ara::diag::ConditionType> condType { m_test_obj_p->GetCondition() };

   EXPECT_EQ( true, static_cast<bool>( condType.Value() ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling Impl::getInitialConditionState(), conditionInstanceSpecifier is nullptr.
///
/// Expected result:
///    kConditionTrue
///
/// Test Methods:
/// test_equi_class
TEST_F( Condition_UT, getInitialConditionState_conditionInstanceSpecifier_nullptr )
{
   LIBARADIAGFlatBuffer::DiagnosticEnableCondition condition;

   LIBARADIAGFlatBuffer::flatbuffer::String condInstanceSpecifier( "conditionInstanceSpecifier" );

   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticEnableCondition*> conditionVec;

   m_flatBufferPtr = std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>();

   EXPECT_CALL( m_ExmMock, GetProcessIdentifier() ).Times( 1U ).WillOnce( Return( "processIdentifier" ) );

   EXPECT_CALL( condition, conditionInstanceSpecifier() ).Times( 1U ).WillOnce( Return( nullptr ) );

   conditionVec.push_back( &condition );

   EXPECT_CALL( *m_flatBufferPtr, conditions() ).Times( 2U ).WillRepeatedly( Return( &conditionVec ) );

   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).Times( 1U ).WillOnce( Return( m_flatBufferPtr ) );

   m_test_obj_p = std::make_unique<ara::diag::Condition>( ara::core::InstanceSpecifier( condInstanceSpecifier.str() ) );

   ara::core::Result<ara::diag::ConditionType> condType { m_test_obj_p->GetCondition() };

   EXPECT_EQ( true, static_cast<bool>( condType.Value() ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling Impl::getInitialConditionState(), when there is a configuration mismatch(i.e. conditionInstanceSpecifier could not be found).
///
/// Expected result:
///    kConditionTrue
///
/// Test Methods:
/// test_equi_class
TEST_F( Condition_UT, getInitialConditionState_conditionInstanceSpecifier_notConfigured )
{
   LIBARADIAGFlatBuffer::DiagnosticEnableCondition condition;

   LIBARADIAGFlatBuffer::flatbuffer::String condInstanceSpecifier( "conditionInstanceSpecifier" );

   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticEnableCondition*> conditionVec;

   m_flatBufferPtr = std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>();

   EXPECT_CALL( m_ExmMock, GetProcessIdentifier() ).Times( 1U ).WillOnce( Return( "processIdentifier" ) );

   EXPECT_CALL( condition, conditionInstanceSpecifier() ).Times( 1U ).WillOnce( Return( nullptr ) );

   conditionVec.push_back( &condition );

   EXPECT_CALL( *m_flatBufferPtr, conditions() ).Times( 2U ).WillRepeatedly( Return( &conditionVec ) );

   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).Times( 1U ).WillOnce( Return( m_flatBufferPtr ) );

   m_test_obj_p = std::make_unique<ara::diag::Condition>( ara::core::InstanceSpecifier( "conditionInstanceSpecifier1" ) );

   ara::core::Result<ara::diag::ConditionType> condType { m_test_obj_p->GetCondition() };

   EXPECT_EQ( true, static_cast<bool>( condType.Value() ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling Impl::getInitialConditionState(), conditionState returns true.
///
/// Expected result:
///    kConditionTrue
///
/// Test Methods:
/// test_equi_class
TEST_F( Condition_UT, getInitialConditionState_conditionState_true )
{
   LIBARADIAGFlatBuffer::DiagnosticEnableCondition condition;

   LIBARADIAGFlatBuffer::flatbuffer::String condInstanceSpecifier( "conditionInstanceSpecifier" );

   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticEnableCondition*> conditionVec;

   m_flatBufferPtr = std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>();

   EXPECT_CALL( m_ExmMock, GetProcessIdentifier() ).Times( 1U ).WillOnce( Return( "processIdentifier" ) );

   EXPECT_CALL( condition, conditionInstanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &condInstanceSpecifier ) );

   EXPECT_CALL( condition, conditionState() ).Times( 1U ).WillOnce( Return( true ) );

   conditionVec.push_back( &condition );

   EXPECT_CALL( *m_flatBufferPtr, conditions() ).Times( 2U ).WillRepeatedly( Return( &conditionVec ) );

   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).Times( 1U ).WillOnce( Return( m_flatBufferPtr ) );

   m_test_obj_p = std::make_unique<ara::diag::Condition>( ara::core::InstanceSpecifier( condInstanceSpecifier.str() ) );

   ara::core::Result<ara::diag::ConditionType> condType { m_test_obj_p->GetCondition() };

   EXPECT_EQ( true, static_cast<bool>( condType.Value() ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling Impl::getInitialConditionState(), conditionState returns false.
///
/// Expected result:
///    kConditionFalse
///
/// Test Methods:
/// test_equi_class
TEST_F( Condition_UT, getInitialConditionState_conditionState_false )
{
   LIBARADIAGFlatBuffer::DiagnosticEnableCondition condition;

   LIBARADIAGFlatBuffer::flatbuffer::String condInstanceSpecifier( "conditionInstanceSpecifier" );

   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticEnableCondition*> conditionVec;

   m_flatBufferPtr = std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>();

   EXPECT_CALL( m_ExmMock, GetProcessIdentifier() ).Times( 1U ).WillOnce( Return( "processIdentifier" ) );

   EXPECT_CALL( condition, conditionInstanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &condInstanceSpecifier ) );

   EXPECT_CALL( condition, conditionState() ).Times( 1U ).WillOnce( Return( false ) );

   conditionVec.push_back( &condition );

   EXPECT_CALL( *m_flatBufferPtr, conditions() ).Times( 2U ).WillRepeatedly( Return( &conditionVec ) );

   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).Times( 1U ).WillOnce( Return( m_flatBufferPtr ) );

   m_test_obj_p = std::make_unique<ara::diag::Condition>( ara::core::InstanceSpecifier( condInstanceSpecifier.str() ) );

   ara::core::Result<ara::diag::ConditionType> condType { m_test_obj_p->GetCondition() };

   EXPECT_EQ( false, static_cast<bool>( condType.Value() ) );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Condition_UT::test_setCondition_getCondition_kConditionTrue
///    :id: TS_UT_Condition_UT_test_setCondition_getCondition_kConditionTrue
///    :status: accepted
///    :tests: SWS_DM_00711, SWS_DM_00714, SWS_DM_00715, [[tr_link_pubif_testspec()]]
///    :tags: test_interface, test_req_based, test_equi_class
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that SetCondition()/GetCondition() can be invoked using an instance of Condition class.
///    Check that the SetCondition() call triggers a condition state update when its state switches from kConditionFalse to kConditionTrue.
///    Verify that GetCondition() returns the updated condition state.
///
///    Procedure
///    ~~~~~~~~~
///
///    Set the initial state to kConditionFalse, call SetCondition() with kConditionTrue then get the condition state by calling GetCondition().
///
///    Verification
///    ~~~~~~~~~~~~
///
///    The condition state is updated to kConditionTrue.
///
///    Test Steps
///    ----------
///
///    1. Set the inital condition state to kConditionFalse.
///    2. Call SetCondition() with kConditionTrue and verify that the updateConditionState() mock is called with the same value.
///        **Expected Result:**
///        The condition state is properly updated to kConditionTrue.
///    3. Call GetCondition() and verify the returned value.
///        **Expected Result:**
///        The return condition state is kConditionTrue.
///@endverbatim
TEST_F( Condition_UT, test_setCondition_getCondition_kConditionTrue )
{
   m_test_obj_p->m_impl->m_skeleton = std::make_unique<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagConditionSkeleton>();

   m_test_obj_p->m_impl->m_conditionState = ara::diag::ConditionType::kConditionFalse;

   EXPECT_EQ( ara::diag::ConditionType::kConditionFalse, m_test_obj_p->m_impl->m_conditionState );

   EXPECT_CALL( *( m_test_obj_p->m_impl->m_skeleton ), updateConditionState( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::condition::EConditionState>( ara::diag::ConditionType::kConditionTrue ) ) ).Times( 1U );

   ara::core::Result<void> result { m_test_obj_p->SetCondition( ara::diag::ConditionType::kConditionTrue ) };

   EXPECT_EQ( true, result.HasValue() );

   ara::core::Result<ara::diag::ConditionType> condType { m_test_obj_p->GetCondition() };

   EXPECT_EQ( true, static_cast<bool>( condType.Value() ) );

   m_test_obj_p->m_impl->m_skeleton.reset();
   m_test_obj_p->m_impl->m_skeleton = nullptr;
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Condition_UT::test_setCondition_getCondition_kConditionFalse
///    :id: TS_UT_Condition_UT_test_setCondition_getCondition_kConditionFalse
///    :status: accepted
///    :tests: SWS_DM_00711, SWS_DM_00714, SWS_DM_00715, [[tr_link_pubif_testspec()]]
///    :tags: test_interface, test_req_based, test_equi_class
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that SetCondition()/GetCondition() can be invoked using an instance of Condition class.
///    Check that the SetCondition() call triggers a condition state update when its state switches from kConditionTrue to kConditionFalse.
///    Verify that GetCondition() returns the updated condition state.
///
///    Procedure
///    ~~~~~~~~~
///
///    Set the initial state to kConditionTrue, call SetCondition() with kConditionFalse then get the condition state by calling GetCondition().
///
///    Verification
///    ~~~~~~~~~~~~
///
///    The condition state is updated to kConditionFalse.
///
///    Test Steps
///    ----------
///
///    1. Set the inital condition state to kConditionTrue.
///    2. Call SetCondition() with kConditionFalse and verify that the updateConditionState() mock is called with the same value.
///        **Expected Result:**
///        The condition state is properly updated to kConditionFalse.
///    3. Call GetCondition() and verify the returned value.
///        **Expected Result:**
///        The return condition state is kConditionFalse.
///@endverbatim
TEST_F( Condition_UT, test_setCondition_getCondition_kConditionFalse )
{
   m_test_obj_p->m_impl->m_skeleton = std::make_unique<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagConditionSkeleton>();

   m_test_obj_p->m_impl->m_conditionState = ara::diag::ConditionType::kConditionTrue;

   EXPECT_EQ( ara::diag::ConditionType::kConditionTrue, m_test_obj_p->m_impl->m_conditionState );

   EXPECT_CALL( *( m_test_obj_p->m_impl->m_skeleton ), updateConditionState( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::condition::EConditionState>( ara::diag::ConditionType::kConditionFalse ) ) ).Times( 1U );

   ara::core::Result<void> result { m_test_obj_p->SetCondition( ara::diag::ConditionType::kConditionFalse ) };

   EXPECT_EQ( true, result.HasValue() );

   ara::core::Result<ara::diag::ConditionType> condType { m_test_obj_p->GetCondition() };

   EXPECT_EQ( false, static_cast<bool>( condType.Value() ) );

   m_test_obj_p->m_impl->m_skeleton.reset();
   m_test_obj_p->m_impl->m_skeleton = nullptr;
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Condition_UT::test_setCondition_getCondition_kConditionFalse_to_kConditionFalse
///    :id: TS_UT_Condition_UT_test_setCondition_getCondition_kConditionFalse_to_kConditionFalse
///    :status: accepted
///    :tests: SWS_DM_00711, SWS_DM_00714, SWS_DM_00715, [[tr_link_pubif_testspec()]]
///    :tags: test_interface, test_req_based, test_equi_class
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that SetCondition()/GetCondition() can be invoked using an instance of Condition class.
///    Check that the SetCondition() call with kConditionFalse does not triggers a condition update when its state is already kConditionFalse.
///    Verify that GetCondition() returns the current condition state.
///
///    Procedure
///    ~~~~~~~~~
///
///    Set the initial state to kConditionFalse, call SetCondition() with kConditionFalse then get the condition state by calling GetCondition().
///
///    Verification
///    ~~~~~~~~~~~~
///
///    The condition state remains kConditionFalse.
///
///    Test Steps
///    ----------
///
///    1. Set the inital condition state to kConditionFalse.
///    2. Call SetCondition() with kConditionFalse and verify that the updateConditionState() mock is not called.
///        **Expected Result:**
///        The condition state remains set to kConditionFalse.
///    3. Call GetCondition() and verify the returned value.
///        **Expected Result:**
///        The return condition state is kConditionFalse.
///@endverbatim
TEST_F( Condition_UT, test_setCondition_getCondition_kConditionFalse_to_kConditionFalse )
{
   m_test_obj_p->m_impl->m_skeleton = std::make_unique<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagConditionSkeleton>();

   m_test_obj_p->m_impl->m_conditionState = ara::diag::ConditionType::kConditionFalse;

   EXPECT_EQ( ara::diag::ConditionType::kConditionFalse, m_test_obj_p->m_impl->m_conditionState );

   EXPECT_CALL( *( m_test_obj_p->m_impl->m_skeleton ), updateConditionState( static_cast<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::condition::EConditionState>( ara::diag::ConditionType::kConditionFalse ) ) ).Times( 0U );

   ara::core::Result<void> result { m_test_obj_p->SetCondition( ara::diag::ConditionType::kConditionFalse ) };

   EXPECT_EQ( true, result.HasValue() );

   ara::core::Result<ara::diag::ConditionType> condType { m_test_obj_p->GetCondition() };

   EXPECT_EQ( false, static_cast<bool>( condType.Value() ) );

   m_test_obj_p->m_impl->m_skeleton.reset();
   m_test_obj_p->m_impl->m_skeleton = nullptr;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling SetCondition( kConditionFalse ), skeleton set to nullptr.
///
/// Expected result:
///    true
///
/// Test Methods:
/// test_equi_class
TEST_F( Condition_UT, implSetCondition_skeleton_nullptr )
{
   m_test_obj_p->m_impl->m_conditionState = ara::diag::ConditionType::kConditionTrue;

   EXPECT_EQ( ara::diag::ConditionType::kConditionTrue, m_test_obj_p->m_impl->m_conditionState );

   m_test_obj_p->m_impl->m_skeleton.reset();

   m_test_obj_p->m_impl->m_skeleton = nullptr;

   EXPECT_EQ( nullptr, m_test_obj_p->m_impl->m_skeleton );

   ara::core::Result<void> result { m_test_obj_p->SetCondition( ara::diag::ConditionType::kConditionFalse ) };

   EXPECT_EQ( true, result.HasValue() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling destructor skeleton set to nullptr.
///
/// Expected result:
///    void
///
/// Test Methods:
/// test_equi_class
TEST_F( Condition_UT, impl_destructor_skeleton_nullptr )
{
   m_test_obj_p->m_impl->m_skeleton.reset();

   m_test_obj_p->m_impl->m_skeleton = nullptr;

   EXPECT_EQ( nullptr, m_test_obj_p->m_impl->m_skeleton );
}
