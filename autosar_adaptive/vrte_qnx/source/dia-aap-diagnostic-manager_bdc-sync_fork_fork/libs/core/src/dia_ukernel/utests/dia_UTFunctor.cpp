/*!
 * \file
 *
 * \brief      UT for Notifier Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2016-2020 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>
#include "gtest/gtest.h"

#include <dia_core.h>
#include <dia_Functor.h>

const static int maxArgCount = 10;

namespace dia {

namespace ukernel {

class MyFunctorTestClass
{
public:
   //! class constructor
   MyFunctorTestClass()
   {
      reset();
   }

   //! class destructor
   virtual ~MyFunctorTestClass()
   {
   }

   void reset()
   {
      m_ReturnCode = DIA_SUCCESS;

      for( int i = 0; i < maxArgCount; ++i )
      {
         mIsFuncCalled[i] = false;
         mArgs[i]         = 0;
      }
   }

   virtual tDiaResult funcNumOfArgs0( void )
   {
      mIsFuncCalled[0] = true;

      return m_ReturnCode;
   }

   virtual tDiaResult funcNumOfArgs1( int arg1 )
   {
      mIsFuncCalled[1] = true;
      mArgs[1]         = arg1;

      return m_ReturnCode;
   }

   void funcNumOfArgs1NoReturnVal( int arg1 )
   {
      (void) funcNumOfArgs1( arg1 );
   }

   void funcNumOfRefArgs1NoReturnVal( const int& arg1 )
   {
      (void) funcNumOfArgs1( arg1 );
   }

   template<typename Type, template<typename, typename> class ContainerType>
   void funcNumOfTemplateArgs1NoReturnVal( const ContainerType<Type, std::allocator<Type>>& arg1 )
   {
      mIsFuncCalled[1] = true;
      mArgs[1]         = arg1[0];
   }

   virtual tDiaResult funcNumOfArgs2( int arg1, int arg2 )
   {
      mIsFuncCalled[2] = true;
      mArgs[1]         = arg1;
      mArgs[2]         = arg2;

      return m_ReturnCode;
   }

   virtual void funcNumOfArgs2NoReturnValue( int arg1, int arg2 )
   {
      (void) funcNumOfArgs2( arg1, arg2 );
   }

   virtual tDiaResult funcNumOfArgs3( int arg1, int arg2, int arg3 )
   {
      mIsFuncCalled[3] = true;
      mArgs[1]         = arg1;
      mArgs[2]         = arg2;
      mArgs[3]         = arg3;

      return m_ReturnCode;
   }

   virtual void funcNumOfArgs3NoReturnValue( int arg1, int arg2, int arg3 )
   {
      (void) funcNumOfArgs3( arg1, arg2, arg3 );
   }

   virtual tDiaResult funcNumOfArgs4( int arg1, int arg2, int arg3, int arg4 )
   {
      mIsFuncCalled[4] = true;
      mArgs[1]         = arg1;
      mArgs[2]         = arg2;
      mArgs[3]         = arg3;
      mArgs[4]         = arg4;

      return m_ReturnCode;
   }

   void funcNumOfArgs4NoReturnVal( int arg1, int arg2, int arg3, int arg4 )
   {
      (void) funcNumOfArgs4( arg1, arg2, arg3, arg4 );
   }

   virtual tDiaResult funcNumOfArgs5( int arg1, int arg2, int arg3, int arg4, int arg5 )
   {
      mIsFuncCalled[5] = true;
      mArgs[1]         = arg1;
      mArgs[2]         = arg2;
      mArgs[3]         = arg3;
      mArgs[4]         = arg4;
      mArgs[5]         = arg5;

      return m_ReturnCode;
   }

   void funcNumOfArgs5NoReturnVal( int arg1, int arg2, int arg3, int arg4, int arg5 )
   {
      (void) funcNumOfArgs5( arg1, arg2, arg3, arg4, arg5 );
   }

   tDiaResult        m_ReturnCode { DIA_SUCCESS };
   std::vector<bool> mIsFuncCalled { std::vector<bool>( maxArgCount, false ) };
   std::vector<int>  mArgs { std::vector<int>( maxArgCount, 0 ) };
};

//-----------------------------------------------------------------------------

class UTFunctor
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   MyFunctorTestClass* m_pTestObj;
};

//-----------------------------------------------------------------------------

void UTFunctor::SetUp()
{
   m_pTestObj = new MyFunctorTestClass;
}

//-----------------------------------------------------------------------------

void UTFunctor::TearDown()
{
   delete m_pTestObj;
   m_pTestObj = nullptr;
}

//-----------------------------------------------------------------------------

TEST_F( UTFunctor, FunctionWithoutArguments )
{
   m_pTestObj->reset();

   FunctorNoArgs<MyFunctorTestClass>* pFunctor { new FunctorNoArgs<MyFunctorTestClass>( m_pTestObj, &MyFunctorTestClass::funcNumOfArgs0 ) };

   ASSERT_FALSE( m_pTestObj->mIsFuncCalled[0] );
   ASSERT_EQ( DIA_SUCCESS, ( *pFunctor ) () );
   ASSERT_TRUE( m_pTestObj->mIsFuncCalled[0] );

   delete pFunctor;
   pFunctor = nullptr;
}

//-----------------------------------------------------------------------------

TEST_F( UTFunctor, FunctionWithOneArgument )
{
   m_pTestObj->reset();

   FunctorOneArg<MyFunctorTestClass, int>* pFunctor { new FunctorOneArg<MyFunctorTestClass, int>( m_pTestObj, &MyFunctorTestClass::funcNumOfArgs1, 5 ) };

   ASSERT_FALSE( m_pTestObj->mIsFuncCalled[1] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[1] );
   ASSERT_EQ( DIA_SUCCESS, ( *pFunctor ) () );
   ASSERT_TRUE( m_pTestObj->mIsFuncCalled[1] );
   ASSERT_EQ( 5, m_pTestObj->mArgs[1] );

   delete pFunctor;
   pFunctor = nullptr;
}

/// Description:
///    test functionality of FunctorOneRefArgNoReturnValue functor class .
///
/// Expected result:
///    store right parameter and call right function
TEST_F( UTFunctor, FunctionWithOneRefArgNoReturnValue )
{
   m_pTestObj->reset();

   int                                                                     arg1 { 5 };
   std::unique_ptr<FunctorOneRefArgNoReturnValue<MyFunctorTestClass, int>> pFunctor { std::make_unique<FunctorOneRefArgNoReturnValue<MyFunctorTestClass, int>>( m_pTestObj, &MyFunctorTestClass::funcNumOfRefArgs1NoReturnVal, arg1 ) };

   ASSERT_FALSE( m_pTestObj->mIsFuncCalled[1] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[1] );
   ASSERT_EQ( DIA_SUCCESS, ( *pFunctor ) () );
   ASSERT_TRUE( m_pTestObj->mIsFuncCalled[1] );
   ASSERT_EQ( 5, m_pTestObj->mArgs[1] );
}

/// Description:
///    test functionality of FunctorOneTemplateArgNoReturnValue functor class .
///
/// Expected result:
///    store right parameter and call right function
TEST_F( UTFunctor, FunctorOneTemplateArgNoReturnValue )
{
   m_pTestObj->reset();

   std::vector<int>                                                          arg1 { 5 };
   FunctorOneTemplateArgNoReturnValue<MyFunctorTestClass, int, std::vector>* pFunctor { new FunctorOneTemplateArgNoReturnValue<MyFunctorTestClass, int, std::vector>( m_pTestObj, &MyFunctorTestClass::funcNumOfTemplateArgs1NoReturnVal, arg1 ) };

   ASSERT_FALSE( m_pTestObj->mIsFuncCalled[1] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[1] );
   ASSERT_EQ( DIA_SUCCESS, ( *pFunctor ) () );
   ASSERT_TRUE( m_pTestObj->mIsFuncCalled[1] );
   ASSERT_EQ( 5, m_pTestObj->mArgs[1] );

   delete pFunctor;
   pFunctor = nullptr;
}

//-----------------------------------------------------------------------------

TEST_F( UTFunctor, FunctionWithTwoArguments )
{
   m_pTestObj->reset();

   FunctorTwoArgs<MyFunctorTestClass, int, int>* pFunctor { new FunctorTwoArgs<MyFunctorTestClass, int, int>( m_pTestObj, &MyFunctorTestClass::funcNumOfArgs2, 25, 5 ) };

   ASSERT_FALSE( m_pTestObj->mIsFuncCalled[2] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[1] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[2] );
   ASSERT_EQ( DIA_SUCCESS, ( *pFunctor ) () );
   ASSERT_TRUE( m_pTestObj->mIsFuncCalled[2] );
   ASSERT_EQ( 25, m_pTestObj->mArgs[1] );
   ASSERT_EQ( 5, m_pTestObj->mArgs[2] );

   delete pFunctor;
   pFunctor = nullptr;
}

//-----------------------------------------------------------------------------

TEST_F( UTFunctor, FunctionWithThreeArguments )
{
   m_pTestObj->reset();

   FunctorThreeArgs<MyFunctorTestClass, int, int, int>* pFunctor { new FunctorThreeArgs<MyFunctorTestClass, int, int, int>( m_pTestObj, &MyFunctorTestClass::funcNumOfArgs3, 25, 5, 1966 ) };

   ASSERT_FALSE( m_pTestObj->mIsFuncCalled[3] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[1] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[2] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[3] );
   ASSERT_EQ( DIA_SUCCESS, ( *pFunctor ) () );
   ASSERT_TRUE( m_pTestObj->mIsFuncCalled[3] );
   ASSERT_EQ( 25, m_pTestObj->mArgs[1] );
   ASSERT_EQ( 5, m_pTestObj->mArgs[2] );
   ASSERT_EQ( 1966, m_pTestObj->mArgs[3] );

   delete pFunctor;
   pFunctor = nullptr;
}

//-----------------------------------------------------------------------------

TEST_F( UTFunctor, FunctionWithFourArguments )
{
   m_pTestObj->reset();

   FunctorFourArgs<MyFunctorTestClass, int, int, int, int>* pFunctor { new FunctorFourArgs<MyFunctorTestClass, int, int, int, int>( m_pTestObj, &MyFunctorTestClass::funcNumOfArgs4, 25, 5, 1966, 13 ) };

   ASSERT_FALSE( m_pTestObj->mIsFuncCalled[4] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[1] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[2] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[3] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[4] );
   ASSERT_EQ( DIA_SUCCESS, ( *pFunctor ) () );
   ASSERT_TRUE( m_pTestObj->mIsFuncCalled[4] );
   ASSERT_EQ( 25, m_pTestObj->mArgs[1] );
   ASSERT_EQ( 5, m_pTestObj->mArgs[2] );
   ASSERT_EQ( 1966, m_pTestObj->mArgs[3] );
   ASSERT_EQ( 13, m_pTestObj->mArgs[4] );

   delete pFunctor;
   pFunctor = nullptr;
}

/// Description:
///    test functionality of FunctorFourArgsNoReturnValue functor class .
///
/// Expected result:
///    store right parameters and call right function
TEST_F( UTFunctor, FunctorFourArgsNoReturnValue )
{
   m_pTestObj->reset();

   std::unique_ptr<FunctorFourArgsNoReturnValue<MyFunctorTestClass, int, int, int, int>> upFunctor { std::make_unique<FunctorFourArgsNoReturnValue<MyFunctorTestClass, int, int, int, int>>( m_pTestObj, &MyFunctorTestClass::funcNumOfArgs4NoReturnVal, 25, 5, 1966, 13 ) };

   ASSERT_FALSE( m_pTestObj->mIsFuncCalled[4] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[1] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[2] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[3] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[4] );
   ASSERT_EQ( DIA_SUCCESS, ( *upFunctor ) () );
   ASSERT_TRUE( m_pTestObj->mIsFuncCalled[4] );
   ASSERT_EQ( 25, m_pTestObj->mArgs[1] );
   ASSERT_EQ( 5, m_pTestObj->mArgs[2] );
   ASSERT_EQ( 1966, m_pTestObj->mArgs[3] );
   ASSERT_EQ( 13, m_pTestObj->mArgs[4] );
}

//-----------------------------------------------------------------------------

TEST_F( UTFunctor, FunctionWithFiveArguments )
{
   m_pTestObj->reset();

   FunctorFiveArgs<MyFunctorTestClass, int, int, int, int, int>* pFunctor { new FunctorFiveArgs<MyFunctorTestClass, int, int, int, int, int>( m_pTestObj, &MyFunctorTestClass::funcNumOfArgs5, 25, 5, 1966, 13, 10 ) };

   ASSERT_FALSE( m_pTestObj->mIsFuncCalled[5] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[1] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[2] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[3] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[4] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[5] );
   ASSERT_EQ( DIA_SUCCESS, ( *pFunctor ) () );
   ASSERT_TRUE( m_pTestObj->mIsFuncCalled[5] );
   ASSERT_EQ( 25, m_pTestObj->mArgs[1] );
   ASSERT_EQ( 5, m_pTestObj->mArgs[2] );
   ASSERT_EQ( 1966, m_pTestObj->mArgs[3] );
   ASSERT_EQ( 13, m_pTestObj->mArgs[4] );
   ASSERT_EQ( 10, m_pTestObj->mArgs[5] );

   delete pFunctor;
   pFunctor = nullptr;
}

/// Description:
///    test functionality of FunctorFourArgsNoReturnValue functor class .
///
/// Expected result:
///    store right parameters and call right function
TEST_F( UTFunctor, FunctorFiveArgsNoReturnValue )
{
   m_pTestObj->reset();

   std::unique_ptr<FunctorFiveArgsNoReturnValue<MyFunctorTestClass, int, int, int, int, int>> upFunctor { std::make_unique<FunctorFiveArgsNoReturnValue<MyFunctorTestClass, int, int, int, int, int>>( m_pTestObj, &MyFunctorTestClass::funcNumOfArgs5NoReturnVal, 25, 5, 1966, 13, 10 ) };

   ASSERT_FALSE( m_pTestObj->mIsFuncCalled[5] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[1] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[2] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[3] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[4] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[5] );
   ASSERT_EQ( DIA_SUCCESS, ( *upFunctor ) () );
   ASSERT_TRUE( m_pTestObj->mIsFuncCalled[5] );
   ASSERT_EQ( 25, m_pTestObj->mArgs[1] );
   ASSERT_EQ( 5, m_pTestObj->mArgs[2] );
   ASSERT_EQ( 1966, m_pTestObj->mArgs[3] );
   ASSERT_EQ( 13, m_pTestObj->mArgs[4] );
   ASSERT_EQ( 10, m_pTestObj->mArgs[5] );
}

// -----------------------------------------------------------------------------

// This test is to cover the operator() of the FunctorOneArgNoReturnValue class
TEST_F( UTFunctor, test_operator_FunctorOneArgNoReturnValue )
{
   m_pTestObj->reset();

   int  arg1 { 5 };
   auto functor_sp = std::make_shared<FunctorOneArgNoReturnValue<MyFunctorTestClass, int>>( m_pTestObj, &MyFunctorTestClass::funcNumOfArgs1NoReturnVal, arg1 );

   ASSERT_FALSE( m_pTestObj->mIsFuncCalled[1] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[1U] );
   ASSERT_EQ( DIA_SUCCESS, ( *functor_sp ) () );
   ASSERT_TRUE( m_pTestObj->mIsFuncCalled[1] );
   ASSERT_EQ( 5, m_pTestObj->mArgs[1U] );
}

// -----------------------------------------------------------------------------

// This test is to cover the operator() of the FunctorTwoArgsNoReturnValue class
TEST_F( UTFunctor, test_operator_FunctorTwoArgsNoReturnValue )
{
   m_pTestObj->reset();

   int arg1 { 25 };
   int arg2 { 5 };

   auto functor_sp = std::make_shared<FunctorTwoArgsNoReturnValue<MyFunctorTestClass, int, int>>( m_pTestObj, &MyFunctorTestClass::funcNumOfArgs2NoReturnValue, arg1, arg2 );

   ASSERT_FALSE( m_pTestObj->mIsFuncCalled[2] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[1U] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[2U] );
   ASSERT_EQ( DIA_SUCCESS, ( *functor_sp ) () );
   ASSERT_TRUE( m_pTestObj->mIsFuncCalled[2] );
   ASSERT_EQ( 25, m_pTestObj->mArgs[1U] );
   ASSERT_EQ( 5, m_pTestObj->mArgs[2U] );
}

// -----------------------------------------------------------------------------

// This test is to cover the operator() of the FunctorThreeArgsNoReturnValue class
TEST_F( UTFunctor, test_FunctorThreeArgsNoReturnValue )
{
   m_pTestObj->reset();

   int arg1 { 25 };
   int arg2 { 5 };
   int arg3 { 1966 };

   auto functor_sp = std::make_shared<FunctorThreeArgsNoReturnValue<MyFunctorTestClass, int, int, int>>( m_pTestObj, &MyFunctorTestClass::funcNumOfArgs3NoReturnValue, arg1, arg2, arg3 );

   ASSERT_FALSE( m_pTestObj->mIsFuncCalled[3] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[1U] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[2U] );
   ASSERT_EQ( 0, m_pTestObj->mArgs[3U] );
   ASSERT_EQ( DIA_SUCCESS, ( *functor_sp ) () );
   ASSERT_TRUE( m_pTestObj->mIsFuncCalled[3] );
   ASSERT_EQ( 25, m_pTestObj->mArgs[1U] );
   ASSERT_EQ( 5, m_pTestObj->mArgs[2U] );
   ASSERT_EQ( 1966, m_pTestObj->mArgs[3U] );
}

// -----------------------------------------------------------------------------

// This test is to cover the operator() of the FunctorRetImpl class
TEST_F( UTFunctor, test_FunctorRetImpl )
{
   // Create a functor that calls the add member function of the test class with arguments 2 and 3
   FunctorRetImpl<tDiaResult, MyFunctorTestClass, int, int> functor( m_pTestObj, &MyFunctorTestClass::funcNumOfArgs2, 2, 3 );
   // Call the functor and check the result
   auto result = functor();

   EXPECT_EQ( result, DIA_SUCCESS );
}

// -----------------------------------------------------------------------------

// This test is to cover the operator() of the FunctorRetCpImpl class
TEST_F( UTFunctor, test_FunctorRetCpImpl )
{
   // Create a functor that calls the add member function of the test class with arguments 2 and 3
   FunctorRetCpImpl<tDiaResult, MyFunctorTestClass, int, int> functor( m_pTestObj, &MyFunctorTestClass::funcNumOfArgs2, 2, 3 );
   // Call the functor and check the result
   auto result = functor();

   EXPECT_EQ( result, DIA_SUCCESS );
}

// -----------------------------------------------------------------------------

// This test is to cover the operator() of the FunctorRetImpl class
TEST_F( UTFunctor, test_FunctorRet )
{
   class MyFunctor
      : public FunctorRet<int>
   {
public:
      int operator()() override
      {
         return 42;
      }
   } myFunctor;
   EXPECT_EQ( 42, myFunctor.execute() );
}

} // namespace ukernel

} // namespace dia
