#ifndef ROUTINE_TYPED_INTERFACE_INT32_APP_H
#define ROUTINE_TYPED_INTERFACE_INT32_APP_H

#include "ara/diag/routine_typed_interface/routine_typed_interface_int32.h"


namespace ara {

namespace diag {

namespace routine_typed_interface {

class routine_typed_interface_int32_app
   : public Routine_Typed_Interface_int32
{
public:
   routine_typed_interface_int32_app( ara::core::String context );


   ara::core::Future<Routine_Typed_Interface_int32::StartOutput> Start( std::int32_t in1, const ara::diag::MetaInfo& meta_info,
                                                                        ara::diag::CancellationHandler cancellation_handler ) override;

private:
};

}

} // namespace diag

} // namespace ara
#endif // ROUTINE_TYPED_INTERFACE_INT32_APP_H
