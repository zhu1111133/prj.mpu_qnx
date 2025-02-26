/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_EVENT_RECORD_DEBOUNCE_STRATEGY_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_EVENT_RECORD_DEBOUNCE_STRATEGY_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.

#include <dia_DemEventRecordDebounceStrategy.h>

namespace dia {

namespace dem {

class DebounceStrategyFake
   : public DebounceStrategy
{
public:
   DebounceStrategyFake()
      : DebounceStrategy( "MockDebounceStrategy" )
   {
   }

   ~DebounceStrategyFake() override
   {
   }

   bool fail() override
   {
      return true;
   }

   bool prefail() override
   {
      return true;
   }

   bool pass() override
   {
      return true;
   }

   bool prepass() override
   {
      return true;
   }

   bool reset() override
   {
      return true;
   }

   bool freeze() override
   {
      return true;
   }

   bool saveToNVM() override
   {
      return true;
   }

   int8_t getFaultDetectionCounter() const override
   {
      return 0U;
   }
};

class MockDebounceStrategy
   : public DebounceStrategyFake
{
public:
   MockDebounceStrategy()
      : DebounceStrategyFake()
   {
   }

   ~MockDebounceStrategy() override
   {
   }

   MOCK_METHOD0( fail, bool() );
   MOCK_METHOD0( prefail, bool() );
   MOCK_METHOD0( pass, bool() );
   MOCK_METHOD0( prepass, bool() );
   MOCK_METHOD0( reset, bool() );
   MOCK_METHOD0( freeze, bool() );
   MOCK_METHOD0( saveToNVM, bool() );
   MOCK_METHOD0( getFaultDetectionCounter, int8_t() );
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_EVENT_RECORD_DEBOUNCE_STRATEGY_H_INCLUDED
