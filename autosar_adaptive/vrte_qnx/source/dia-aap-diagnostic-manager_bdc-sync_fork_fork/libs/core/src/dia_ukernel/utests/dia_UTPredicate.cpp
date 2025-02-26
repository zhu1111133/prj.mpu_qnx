/*!
 * \file
 *
 * \brief      Unit Test Class for dia::ukernel::Predicate
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2013-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

#include <dia_core.h>
#include <dia_Predicate.h>

namespace dia {

namespace ukernel {

constexpr CLASSID DIA_PREDICATE_CLASS_ID_UNIT_TEST { 0x12345678 };
constexpr UID     DIA_PREDICATE_UID_UNIT_TEST { 0x87654321 };

//------------------------------------------------------------------------------------------------------------------ //

class MyPredicate
   : public Predicate
{
public:
   //! class constructor
   MyPredicate()
      : Predicate( DIA_PREDICATE_CLASS_ID_UNIT_TEST, DIA_PREDICATE_UID_UNIT_TEST ),
        m_RunResult( DIA_FAILED )
   {
   }

   //! class constructor
   MyPredicate( const MyPredicate& f_Obj )
      : Predicate( f_Obj ),
        m_RunResult( f_Obj.m_RunResult )
   {
   }

   MyPredicate( CLASSID f_Cid, std::string f_Name )
      :  Predicate( f_Cid, f_Name )
   {
   }

   MyPredicate( CLASSID f_Cid )
      :  Predicate( f_Cid )
   {
   }

   MyPredicate( CLASSID f_Cid, UID f_Uid )
      :  Predicate( f_Cid, f_Uid )
   {
   }

   MyPredicate& operator =( const MyPredicate& f_Obj )
   {
      Predicate::operator =( f_Obj );

      return *this;
   }

   //! class destructor
   virtual ~MyPredicate()
   {
   }

   //! run the test
   virtual tDiaResult match()
   {
      return m_RunResult;
   }

   virtual void update( const std::vector<uint32_t>& /*args*/ )
   {
   }

   //! prototype pattern
   virtual Predicate* clone()
   {
      return new MyPredicate( *this );
   }

   void setReturnValueOfRunMethod( tDiaResult f_RetCode )
   {
      m_RunResult = f_RetCode;
   }

   void setUID( dia::UID f_Uid )
   {
      Predicate::setUID( f_Uid );
   }

   void setClassID( dia::CLASSID f_Cid )
   {
      Predicate::setClassID( f_Cid );
   }

   dia::CLASSID getClassID()
   {
      return Predicate::getClassID();
   }

   void setMatched( bool f_Matched )
   {
      Predicate::setMatched( f_Matched );
   }

   bool isMatched()
   {
      return Predicate::isMatched();
   }

protected:
   //!
   tDiaResult m_RunResult { DIA_FAILED };
};

//------------------------------------------------------------------------------------------------------------------ //

class UTPredicate
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
   MyPredicate* mTestObj;
};

//------------------------------------------------------------------------------------------------------------------ //

void UTPredicate::SetUp( void )
{
   mTestObj = new MyPredicate;
   ASSERT_NE( nullptr, mTestObj );
}

//------------------------------------------------------------------------------------------------------------------ //

void UTPredicate::TearDown( void )
{
   delete mTestObj;
   mTestObj = nullptr;
}

//------------------------------------------------------------------------------------------------------------------ //

TEST_F( UTPredicate, CopyConstructor )
{
   MyPredicate predicate( *mTestObj );

   EXPECT_EQ( DIA_PREDICATE_CLASS_ID_UNIT_TEST, predicate.getClassID() );
   EXPECT_EQ( DIA_PREDICATE_UID_UNIT_TEST, predicate.getUID() );
   EXPECT_EQ( false, predicate.isMatched() );
}

//------------------------------------------------------------------------------------------------------------------ //

TEST_F( UTPredicate, Constructor_ClassID_Name )
{
   CLASSID     classId { 1U };
   std::string name { "TEST" };

   MyPredicate predicate( classId, name );

   EXPECT_EQ( classId, predicate.getClassID() );
}

//------------------------------------------------------------------------------------------------------------------ //

TEST_F( UTPredicate, Constructor_ClassID_UID )
{
   UID     uid { 1U };
   CLASSID classId { 42U };

   MyPredicate predicate( classId, uid );

   EXPECT_EQ( classId, predicate.getClassID() );
   EXPECT_EQ( uid, predicate.getUID() );
}

//------------------------------------------------------------------------------------------------------------------ //

TEST_F( UTPredicate, Constructor_ClassID )
{
   CLASSID classId { 42U };

   MyPredicate predicate( classId );

   EXPECT_EQ( classId, predicate.getClassID() );
}

//------------------------------------------------------------------------------------------------------------------ //

TEST_F( UTPredicate, Clone )
{
   Predicate* pPredicate { mTestObj->clone() };

   EXPECT_EQ( DIA_PREDICATE_CLASS_ID_UNIT_TEST, pPredicate->getClassID() );
   EXPECT_EQ( DIA_PREDICATE_UID_UNIT_TEST, pPredicate->getUID() );
   EXPECT_EQ( false, pPredicate->isMatched() );

   delete pPredicate;
   pPredicate = nullptr;
}

//------------------------------------------------------------------------------------------------------------------ //

TEST_F( UTPredicate, Assign )
{
   CLASSID classId_1 { 23U };
   CLASSID classId_2 { 42U };

   MyPredicate pPredicate_1( classId_1 );
   MyPredicate pPredicate_2( classId_2 );

   EXPECT_EQ( classId_1, pPredicate_1.getClassID() );

   pPredicate_1 = pPredicate_2;

   EXPECT_EQ( pPredicate_1.getClassID(), pPredicate_2.getClassID() );
   EXPECT_EQ( pPredicate_1.getUID(), pPredicate_2.getUID() );
   EXPECT_EQ( false, pPredicate_1.isMatched() );
   EXPECT_EQ( false, pPredicate_2.isMatched() );
}

/// Description:
///    Call Interface methods to satisfy code coverage.
///
/// Expected result:
///    No return values
TEST_F( UTPredicate, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   MyPredicate myPredicate;

   myPredicate.checkPreConditions();
   myPredicate.setUID( UID{} );
}

//------------------------------------------------------------------------------------------------------------------ //

// This test is for coverage of setClassID() and getClassID()
TEST_F( UTPredicate, SetClassID )
{
   CLASSID classId { 42U };

   mTestObj->setClassID( classId );

   EXPECT_EQ( classId, mTestObj->getClassID() );
}

// ------------------------------------------------------------------------------------------------------------------ //

// This test is for coverage of setMatched() and isMatched()
TEST_F( UTPredicate, SetMatched )
{
   mTestObj->setMatched( true );
   EXPECT_TRUE( mTestObj->isMatched() );
   mTestObj->setMatched( false );
   EXPECT_FALSE( mTestObj->isMatched() );
}

} // namespace ukernel

} // namespace dia
