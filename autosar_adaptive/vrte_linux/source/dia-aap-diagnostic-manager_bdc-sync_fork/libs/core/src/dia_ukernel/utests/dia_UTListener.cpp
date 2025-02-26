/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2013-2021 Robert Bosch GmbH. All rights reserved.
 */


#include <limits.h>
#include "gtest/gtest.h"

#include <dia_core.h>
#include <dia_Listener.h>

namespace dia {

namespace ukernel {

class UTClassListener
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
   }

   void TearDown() override
   {
   }
};

class TestListenerForErrorNotification
   : public virtual Listener
{
public:
   TestListenerForErrorNotification()
      : mErrInfo( DIA_E_NO_ERROR )
   {
   }

   ~TestListenerForErrorNotification() override = default;

//   virtual tVoid vOnError ( const dia::ErrorInfo& errInfo ) {
//      mErrInfo = errInfo.getErrorCode();
//   }

   tDiaResult getError() const
   {
      return mErrInfo;
   }

protected:
   tDiaResult mErrInfo;
};

// tests increment of reference counter.
TEST_F( UTClassListener, OnError )
{
   TestListenerForErrorNotification listener;
   //dia_ErrorInfo err;

   //listener.vOnError(err);
   //EXPECT_EQ(DIA_FAILED, listener.getError());
}

} // namespace ukernel

} // namespace dia
