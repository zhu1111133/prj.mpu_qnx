#ifndef ROUTINE_TYPED_INTERFACE_FLOAT_APP_H
#define ROUTINE_TYPED_INTERFACE_FLOAT_APP_H
#include "ara/diag/routine_typed_interface/routine_typed_interface_float.h"
namespace ara {

namespace diag {

namespace routine_typed_interface {

class routine_typed_interface_float_app
   : public Routine_Typed_Interface_float
{
public:
   routine_typed_interface_float_app( ara::core::String context );

   ara::core::Future<Routine_Typed_Interface_float::StartOutput> Start( float in1, const ara::diag::MetaInfo&, ara::diag::CancellationHandler ) override;
private:
};

} // namespace routine_typed_interface

} // namespace diag

} // namespace ara

#endif // ROUTINE_TYPED_INTERFACE_FLOAT_APP_H
