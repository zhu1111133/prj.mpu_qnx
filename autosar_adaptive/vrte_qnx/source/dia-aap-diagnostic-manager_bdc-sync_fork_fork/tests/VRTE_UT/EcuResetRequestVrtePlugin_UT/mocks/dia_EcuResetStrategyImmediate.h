//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_ECURESETREQUESTVRTEPLUGIN_UT_MOCKS_DIA_ECURESETSTRATEGYIMMEDIATE_H_INCLUDED
#define TESTS_VRTE_UT_ECURESETREQUESTVRTEPLUGIN_UT_MOCKS_DIA_ECURESETSTRATEGYIMMEDIATE_H_INCLUDED

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <dia_EcuReset.h>
#include <dia_EcuResetImmediateFSM.h>
#include <dia_EcuResetStrategy.h>
namespace dia {

namespace ecureset {

class EcuResetStrategyImmediate
   : public EcuResetStrategy
{
public:
   EcuResetStrategyImmediate( const std::string& f_name, ResetType f_resetType )
      : EcuResetStrategy( f_name, f_resetType )
   {
   }

   virtual ~EcuResetStrategyImmediate()
   {
   }

//-----------------------------------------------------------------------------

   MOCK_METHOD( tDiaResult, acceptEvent, ( dia_EcuResetImmediateFSM::FsmEvent event, void* pArg, tDiaResult initialErrorCode ) );
protected:

   virtual void vFsmPreProcessReset( void* )  = 0;
   virtual void vFsmProcessReset( void* )     = 0;
   virtual void vFsmCancelProcessing( void* ) = 0;
};

} // namespace ecureset

} // namespace dia

#endif // TESTS_VRTE_UT_ECURESETREQUESTVRTEPLUGIN_UT_MOCKS_DIA_ECURESETSTRATEGYIMMEDIATE_H_INCLUDED
