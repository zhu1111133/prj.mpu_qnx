//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_CSIGNAL_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_CSIGNAL_H_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <mock_delegatee.h>

typedef void (* __sighandler_t) ( int );

class SignalMock
   : public MockDelegatee<SignalMock>
{
public:
   static inline const char* GetMockName()
   {
      return "SignalMock";
   }

   static SignalMock& GetDelegatee()
   {
      return MockDelegatee<SignalMock>::GetDelegatee();
   }

   MOCK_METHOD( __sighandler_t, signal, ( int, __sighandler_t ) );
};


extern __sighandler_t signal( int __sig, __sighandler_t __handler );

#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_CSIGNAL_H_INCLUDED
