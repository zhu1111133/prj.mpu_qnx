#ifndef ROUTINE_TYPED_INTERFACE_INT8_APP_H
#define ROUTINE_TYPED_INTERFACE_INT8_APP_H


#include "ara/diag/routine_typed_interface/routine_typed_interface_int8.h"
namespace ara {

namespace diag {

namespace routine_typed_interface {

class routine_typed_interface_int8_app
   : public Routine_Typed_Interface_int8
{
public:
   routine_typed_interface_int8_app( ara::core::String context );


   ara::core::Future<Routine_Typed_Interface_int8::StartOutput> Start( std::int8_t in1, const ara::diag::MetaInfo&, ara::diag::CancellationHandler ) override;
private:
};

}

} // namespace diag

} // namespace ara

#endif // ROUTINE_TYPED_INTERFACE_INT8_APP_H
