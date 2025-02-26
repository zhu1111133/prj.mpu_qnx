//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      ExecutionClientExt.hpp
/// @brief     ExecutionClientExt Class
/// @copyright Robert Bosch GmbH  2019
/// @author
//=============================================================================

#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_EXM_EXECUTIONCLIENTEXT_HPP_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_EXM_EXECUTIONCLIENTEXT_HPP_INCLUDED

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "mock_delegatee.h"

namespace bosch {

namespace vrte {

namespace exm {

class ExecutionClientExtMock
   : public MockDelegatee<ExecutionClientExtMock>
{
public:
   static inline const char* GetMockName()
   {
      return "ExecutionClientExtMock";
   }

   static ExecutionClientExtMock& GetDelegatee()
   {
      return MockDelegatee<ExecutionClientExtMock>::GetDelegatee();
   }

   MOCK_METHOD( const char*, GetProcessIdentifier, ( ), ( const ) );
};

/// @brief ExecutionClientExt class
class ExecutionClientExt
{
public:
   /// @brief Destructor
   ~ExecutionClientExt()
   {
   }

   /// @brief Constructor
   ExecutionClientExt()
   {
   }

   /// @brief copy construction
   ExecutionClientExt( const ExecutionClientExt& )
   {
   }

   /// @brief copy assignment operator
   ExecutionClientExt& operator=( const ExecutionClientExt& ) noexcept;

   /// @brief Function to retrieve the Process Identifier
   /// Each Process has a unique Identifier which is defined by the Execution Manager. This Identifier can
   /// be retrieved by the Process using this function
   /// @return  const char*        Process Identifer. On error, an empty string is returned
   const char* GetProcessIdentifier()
   {
      return ExecutionClientExtMock::GetDelegatee().GetProcessIdentifier();
   }
};

} // namespace exm

} // namespace vrte

} // namespace bosch

#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_EXM_EXECUTIONCLIENTEXT_HPP_INCLUDED
