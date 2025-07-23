/*
 * generic_routine.cpp
 *
 *  Created on: 28.10.2020
 *      Author: xza2abt
 */

#include <ara/diag/generic_routine.h>
#include "GenericRoutineImpl_mock.h"
#include <ara/diag/diag_uds_nrc_error_domain.h>
#include <ara/core/promise.h>

namespace ara {

namespace diag {

// default definition for destructor
GenericRoutine::~GenericRoutine() noexcept = default;

GenericRoutine::GenericRoutine( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, ReentrancyType )
   : m_impl( std::make_shared<Impl>( ara_diag_instance_specifier, this ) )
{
}

ara::core::Future<ara::diag::GenericRoutine::OperationOutput> GenericRoutine::Stop( std::uint16_t,
                                                                                    ara::core::Span<const std::uint8_t>,
                                                                                    const MetaInfo&,
                                                                                    ara::diag::CancellationHandler )
{
   std::cout << "Stop shall never be called !" << std::endl;
   ara::core::Promise<OperationOutput, ara::core::ErrorCode> promise;

   promise.SetError( ara::diag::DiagUdsNrcErrc::kGeneralReject );

   return promise.get_future();
}

ara::core::Future<ara::diag::GenericRoutine::OperationOutput> GenericRoutine::RequestResults( std::uint16_t,
                                                                                              ara::core::Span<const std::uint8_t>,
                                                                                              const MetaInfo&,
                                                                                              ara::diag::CancellationHandler )
{
   std::cout << "RequestResults shall never be called !" << std::endl;
   ara::core::Promise<OperationOutput, ara::core::ErrorCode> promise;

   promise.SetError( ara::diag::DiagUdsNrcErrc::kGeneralReject );

   return promise.get_future();
}

} //namespace diag

} //namespace ara
