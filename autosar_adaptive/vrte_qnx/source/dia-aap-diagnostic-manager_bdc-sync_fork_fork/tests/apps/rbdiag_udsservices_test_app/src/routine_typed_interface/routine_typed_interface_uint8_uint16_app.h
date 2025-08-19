/*
 * (C) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef ROUTINE_TYPED_INTERFACE_UINT8_UINT16_APP_H
#define ROUTINE_TYPED_INTERFACE_UINT8_UINT16_APP_H

#include "ara/diag/routine_typed_interface/routine_typed_interface_uint8_uint16.h"

namespace ara {

namespace diag {

namespace routine_typed_interface {

class routine_typed_interface_uint8_uint16_app
   : public Routine_Typed_Interface_uint8_uint16
{
public:
   routine_typed_interface_uint8_uint16_app( ara::core::String context );

   ara::core::Future<Routine_Typed_Interface_uint8_uint16::StartOutput> Start( std::uint8_t in1, std::uint16_t in2, const ara::diag::MetaInfo& /*meta_info*/, ara::diag::CancellationHandler /*cancellation_handler*/ ) override;

private:
};

} // namepace routine_typed_interface

} // namespace diag

} // namespace ara

#endif // ROUTINE_TYPED_INTERFACE_UINT8_UINT16_APP_H
