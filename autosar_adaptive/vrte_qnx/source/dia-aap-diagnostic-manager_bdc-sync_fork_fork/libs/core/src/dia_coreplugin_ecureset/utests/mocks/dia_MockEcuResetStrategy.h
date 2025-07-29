/**
 * \file
 *
 * \brief      Mock class for dia_EcuResetStrategy and dia_EcuResetStrategyImmediate
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef DIA_MOCK_ECURESETSTRATEGY_H_
#define DIA_MOCK_ECURESETSTRATEGY_H_

#include "dia_EcuResetStrategy.h"
#include "dia_EcuResetStrategyImmediate.h"
#include <gmock/gmock.h> // Brings in Google Mock.

namespace dia {

namespace ecureset {

class MockEcuResetStrategy
   : public EcuResetStrategy
{
public:
   MockEcuResetStrategy( const std::string& name, ResetType resetType )
      : EcuResetStrategy( name, resetType )
   {
   }

   ~MockEcuResetStrategy() override
   {
   }

   MOCK_METHOD0( handleRequest, tDiaResult() );
   MOCK_METHOD0( onTxConfirmation, void() );
   MOCK_METHOD0( vOnEcuResetCancel, void() );
   MOCK_METHOD0( vCancellationConfirmed, void() );
};

class MockEcuResetStrategyImmediate
   : public EcuResetStrategyImmediate
{
public:
   MockEcuResetStrategyImmediate( const std::string& name, ResetType resetType )
      : EcuResetStrategyImmediate( name, resetType )
   {
   }

   virtual ~MockEcuResetStrategyImmediate()
   {
   }

   void setFsmToNullptr()
   {
      mpFSM = nullptr;
   }

   MOCK_METHOD( tDiaResult, acceptEvent, ( dia_EcuResetImmediateFSM::FsmEvent event, void* pArg, tDiaResult initialErrorCode ), ( override ) );
   MOCK_METHOD0( handleRequest, tDiaResult() );
   MOCK_METHOD0( onTxConfirmation, void() );
   MOCK_METHOD0( vOnEcuResetCancel, void() );
   MOCK_METHOD0( vCancellationConfirmed, void() );
   void vFsmCheckConditions()
   {
      EcuResetStrategyImmediate::vFsmCheckConditions( nullptr );
   }

   void vFsmSetErrorConditionsNotMatched()
   {
      EcuResetStrategyImmediate::vFsmSetErrorConditionsNotMatched( nullptr );
   }

   void bFsmAreConditionsMatched()
   {
      EcuResetStrategyImmediate::bFsmAreConditionsMatched( nullptr );
   }
};

} // namespace ecureset

} // namespace dia
#endif // DIA_MOCK_ECURESETSTRATEGY_H_
