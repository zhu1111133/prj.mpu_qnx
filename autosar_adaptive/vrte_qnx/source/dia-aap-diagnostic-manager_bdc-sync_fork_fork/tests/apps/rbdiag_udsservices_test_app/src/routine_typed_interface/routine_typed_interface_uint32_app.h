#ifndef ROUTINE_TYPED_INTERFACE_UINT32_APP_H
#define ROUTINE_TYPED_INTERFACE_UINT32_APP_H

#include "ara/diag/routine_typed_interface/routine_typed_interface_uint32.h"

namespace ara {

namespace diag {

namespace routine_typed_interface {

class routine_typed_interface_uint32_app
   : public Routine_Typed_Interface_uint32
{
public:
   routine_typed_interface_uint32_app( ara::core::String context );


   ara::core::Future<Routine_Typed_Interface_uint32::StartOutput> Start( std::uint32_t in1, const ara::diag::MetaInfo&, ara::diag::CancellationHandler ) override;
private:
};

}

} // namespace diag

} // namespace ara
#endif // ROUTINE_TYPED_INTERFACE_UINT32_APP_H
