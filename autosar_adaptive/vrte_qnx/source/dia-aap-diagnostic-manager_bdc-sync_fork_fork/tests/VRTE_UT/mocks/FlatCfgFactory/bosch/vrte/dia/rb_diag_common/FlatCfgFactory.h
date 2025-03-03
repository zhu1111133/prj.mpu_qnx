/// @file
/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef BOSCH_VRTE_DIA_RB_DIAG_COMMON_FLATCFGFACTORY_H_INCLUDED
#define BOSCH_VRTE_DIA_RB_DIAG_COMMON_FLATCFGFACTORY_H_INCLUDED

#include <memory>
#include "libaradiag_flatcfg_generated.h"
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <mock_delegatee.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_common {

// Created a copy of the original FlatCfgFactory.h header file as mock to also get rid of the static member variables.

class FlatCfgFactoryMock
   : public MockDelegatee<FlatCfgFactoryMock>
{
public:
   static inline const char* GetMockName()
   {
      return "FlatCfgFactoryMock";
   }

   static FlatCfgFactoryMock& GetDelegatee()
   {
      return MockDelegatee<FlatCfgFactoryMock>::GetDelegatee();
   }

   MOCK_METHOD( std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>, getFlatCfg, ( ) );
};

class FlatCfgFactory
{
public:
   static std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> getFlatCfg()
   {
      // Delegate the call to mock delegatee.
      return FlatCfgFactoryMock::GetDelegatee().getFlatCfg();
   }
};

} // namespace rb_diag_common

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // include protection
