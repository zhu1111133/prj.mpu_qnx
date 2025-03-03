//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_GENERICROUTINE_UT_MOCKS_GENERICROUTINETMOCK_H_INCLUDED
#define TESTS_VRTE_UT_GENERICROUTINE_UT_MOCKS_GENERICROUTINETMOCK_H_INCLUDED

#include "ara/diag/generic_routine.h"
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>

#include <gmock/gmock.h>

using ::testing::Mock;

using bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType;

class GenericRoutineMock
   : public ara::diag::GenericRoutine
{
public:
   GenericRoutineMock( const ara::core::InstanceSpecifier& f_specifier )
      : GenericRoutine( f_specifier )
   {
   }

   virtual ~GenericRoutineMock()
   {
   }

   MOCK_METHOD(
      ara::core::Future<OperationOutput>,
      subfunction,
      (
         UdsServiceRequestType,
         std::uint16_t,
         ara::core::Span<const std::uint8_t>,
         const ara::diag::MetaInfo&,
         ara::diag::CancellationHandler
      ) );

   ara::core::Future<OperationOutput> Start
   (
      std::uint16_t                       routineId,
      ara::core::Span<const std::uint8_t> requestData,
      const ara::diag::MetaInfo&          metaInfo,
      ara::diag::CancellationHandler      cancellationHandler
   ) override
   {
      return subfunction( UdsServiceRequestType::RoutineControlStart, routineId, requestData, metaInfo, std::move( cancellationHandler ) );
   }

   ara::core::Future<OperationOutput> Stop
   (
      std::uint16_t                       routineId,
      ara::core::Span<const std::uint8_t> requestData,
      const ara::diag::MetaInfo&          metaInfo,
      ara::diag::CancellationHandler      cancellationHandler
   ) override
   {
      return subfunction( UdsServiceRequestType::RoutineControlStop, routineId, requestData, metaInfo, std::move( cancellationHandler ) );
   }

   ara::core::Future<OperationOutput> RequestResults
   (
      std::uint16_t                       routineId,
      ara::core::Span<const std::uint8_t> requestData,
      const ara::diag::MetaInfo&          metaInfo,
      ara::diag::CancellationHandler      cancellationHandler
   ) override
   {
      return subfunction( UdsServiceRequestType::RoutineControlRequestResult, routineId, requestData, metaInfo, std::move( cancellationHandler ) );
   }
};

class SynchronousRoutineMock
   : public ara::diag::GenericRoutine
{
public:
   SynchronousRoutineMock( const ara::core::InstanceSpecifier& f_specifier )
      : GenericRoutine( f_specifier )
   {
   }

   virtual ~SynchronousRoutineMock()
   {
   }

   MOCK_METHOD(
      ara::core::Future<OperationOutput>,
      Start,
      (
         std::uint16_t,
         ara::core::Span<const std::uint8_t>,
         const ara::diag::MetaInfo&,
         ara::diag::CancellationHandler
      ), ( override ) );
};

#endif // TESTS_VRTE_UT_GENERICROUTINE_UT_MOCKS_GENERICROUTINETMOCK_H_INCLUDED
