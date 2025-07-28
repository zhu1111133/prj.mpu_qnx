#ifndef ROUTINE_TYPED_INTERFACE_ARRAY_INT16_APP_H
#define ROUTINE_TYPED_INTERFACE_ARRAY_INT16_APP_H

#include "ara/diag/routine_typed_interface/routine_typed_interface_array_int16.h"
namespace ara {

namespace diag {

namespace routine_typed_interface {

class routine_typed_interface_array_int16_app
   : public Routine_Typed_Interface_array_int16
{
public:
   routine_typed_interface_array_int16_app( ara::core::String context );

   // Inherited via Routine_Typed_Interface_array_int16
   ara::core::Future<Routine_Typed_Interface_array_int16::StartOutput> Start( ArrayOfInt16Type in1, const ara::diag::MetaInfo& meta_info,
                                                                              ara::diag::CancellationHandler cancellation_handler ) override;
};

} // namespace routine_typed_interface

} // namespace diag

} // namespace ara
#endif // ROUTINE_TYPED_INTERFACE_ARRAY_INT16_APP_H
