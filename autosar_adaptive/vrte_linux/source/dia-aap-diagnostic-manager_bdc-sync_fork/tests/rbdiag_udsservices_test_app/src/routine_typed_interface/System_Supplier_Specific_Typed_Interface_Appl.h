/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 */
#ifndef SYSTEM_SUPPLIER_SPECIFIC_TYPED_INTERFACE_APPL_H
#define SYSTEM_SUPPLIER_SPECIFIC_TYPED_INTERFACE_APPL_H

#include "ara/diag/routine_typed_interface/system_supplier_specific_typed_interface.h"

namespace ara {

namespace diag {

namespace routine_typed_interface {

class System_Supplier_Specific_Typed_Interface_Appl
   : public System_Supplier_Specific_Typed_Interface
{
public:
   System_Supplier_Specific_Typed_Interface_Appl( ara::core::String context );

   virtual ara::core::Future<System_Supplier_Specific_Typed_Interface::StartOutput> Start( std::uint8_t start_req_selected_gear, const ara::diag::MetaInfo&, ara::diag::CancellationHandler );

   virtual ara::core::Future<System_Supplier_Specific_Typed_Interface::StopOutput> Stop( const ara::diag::MetaInfo& meta_info, ara::diag::CancellationHandler cancellation_handler );

   virtual ara::core::Future<System_Supplier_Specific_Typed_Interface::RequestResultsOutput> RequestResults( const ara::diag::MetaInfo& meta_info, ara::diag::CancellationHandler cancellation_handler );

private:
};

} // namespace routine_typed_interface

} // namespace diag

} // namespace ara

#endif
