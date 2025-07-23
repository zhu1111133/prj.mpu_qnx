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

   void funcNumOfRefArgs1NoReturnVal( const int& arg1 )
   {
      mIsFuncCalled[1] = true;
      mArgs[1]         = arg1;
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

   virtual tDiaResult funcNumOfArgs3( int arg1, int arg2, int arg3 )
   {
      mIsFuncCalled[3] = true;
      mArgs[1]         = arg1;
      mArgs[2]         = arg2;
      mArgs[3]         = arg3;

      return m_ReturnCode;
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
      mIsFuncCalled[4] = true;
      mArgs[1]         = arg1;
      mArgs[2]         = arg2;
      mArgs[3]         = arg3;
      mArgs[4]         = arg4;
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
      mIsFuncCalled[5] = true;
      mArgs[1]         = arg1;
      mArgs[2]         = arg2;
      mArgs[3]         = arg3;
      mArgs[4]         = arg4;
      mArgs[5]         = arg5;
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

protected:
   MyFunctorTestClass* m_pTestObj;
};

//-----------------------------------------------------------------------------

void UTFunctor::SetUp()
{
   m_pTestObj = new MyFunctorTestClass;
   ASSERT_NE( nullptr, m_pTestObj );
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

   FunctorNoArgs<MyFunctorTestClass>* pFunctor = new FunctorNoArgs<MyFunctorTestClass>( m_pTestObj, &MyFunctorTestClass::funcNumOfArgs0 );

   ASSERT_NE( nullptr, pFunctor );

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

   FunctorOneArg<MyFunctorTestClass, int>* pFunctor = new FunctorOneArg<MyFunctorTestClass, int>( m_pTestObj, &MyFunctorTestClass::funcNumOfArgs1, 5 );

   ASSERT_NE( nullptr, pFunctor );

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

   int                                                                     arg1     = 5;
   std::unique_ptr<FunctorOneRefArgNoReturnValue<MyFunctorTestClass, int>> pFunctor = std::make_unique<FunctorOneRefArgNoReturnValue<MyFunctorTestClass, int>>( m_pTestObj, &MyFunctorTestClass::funcNumOfRefArgs1NoReturnVal, arg1 );

   ASSERT_NE( nullptr, pFunctor );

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
   FunctorOneTemplateArgNoReturnValue<MyFunctorTestClass, int, std::vector>* pFunctor = new FunctorOneTemplateArgNoReturnValue<MyFunctorTestClass, int, std::vector>( m_pTestObj, &MyFunctorTestClass::funcNumOfTemplateArgs1NoReturnVal, arg1 );

   ASSERT_NE( nullptr, pFunctor );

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

   FunctorTwoArgs<MyFunctorTestClass, int, int>* pFunctor = new FunctorTwoArgs<MyFunctorTestClass, int, int>( m_pTestObj, &MyFunctorTestClass::funcNumOfArgs2, 25, 5 );

   ASSERT_NE( nullptr, pFunctor );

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

   FunctorThreeArgs<MyFunctorTestClass, int, int, int>* pFunctor = new FunctorThreeArgs<MyFunctorTestClass, int, int, int>( m_pTestObj, &MyFunctorTestClass::funcNumOfArgs3, 25, 5, 1966 );

   ASSERT_NE( nullptr, pFunctor );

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

   FunctorFourArgs<MyFunctorTestClass, int, int, int, int>* pFunctor = new FunctorFourArgs<MyFunctorTestClass, int, int, int, int>( m_pTestObj, &MyFunctorTestClass::funcNumOfArgs4, 25, 5, 1966, 13 );

   ASSERT_NE( nullptr, pFunctor );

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

   std::unique_ptr<FunctorFourArgsNoReturnValue<MyFunctorTestClass, int, int, int, int>> upFunctor = std::make_unique<FunctorFourArgsNoReturnValue<MyFunctorTestClass, int, int, int, int>>( m_pTestObj, &MyFunctorTestClass::funcNumOfArgs4NoReturnVal, 25, 5, 1966, 13 );

   ASSERT_NE( nullptr, upFunctor );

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

   FunctorFiveArgs<MyFunctorTestClass, int, int, int, int, int>* pFunctor = new FunctorFiveArgs<MyFunctorTestClass, int, int, int, int, int>( m_pTestObj, &MyFunctorTestClass::funcNumOfArgs5, 25, 5, 1966, 13, 10 );

   ASSERT_NE( nullptr, pFunctor );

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

   std::unique_ptr<FunctorFiveArgsNoReturnValue<MyFunctorTestClass, int, int, int, int, int>> upFunctor = std::make_unique<FunctorFiveArgsNoReturnValue<MyFunctorTestClass, int, int, int, int, int>>( m_pTestObj, &MyFunctorTestClass::funcNumOfArgs5NoReturnVal, 25, 5, 1966, 13, 10 );

   ASSERT_NE( nullptr, upFunctor );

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

} // namespace ukernel

} // namespace dia
