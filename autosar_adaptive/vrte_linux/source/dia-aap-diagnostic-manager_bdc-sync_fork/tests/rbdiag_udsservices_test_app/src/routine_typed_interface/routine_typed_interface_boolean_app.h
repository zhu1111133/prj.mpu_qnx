#ifndef ROUTINE_TYPED_INTERFACE_BOOLEAN_APP_H
#define ROUTINE_TYPED_INTERFACE_BOOLEAN_APP_H
#include "ara/diag/routine_typed_interface/routine_typed_interface_boolean.h"
namespace ara {

namespace diag {

namespace routine_typed_interface {

class routine_typed_interface_boolean_app
   : public Routine_Typed_Interface_boolean
{
public:
   routine_typed_interface_boolean_app( ara::core::String context );

   ara::core::Future<Routine_Typed_Interface_boolean::StartOutput> Start( bool in1, const ara::diag::MetaInfo& meta_info,
                                                                          ara::diag::CancellationHandler cancellation_handler ) override;

private:
};

} // namespace routine_typed_interface

} // namespace diag

} // namespace ara
#endif // ROUTINE_TYPED_INTERFACE_BOOLEAN_APP_H
