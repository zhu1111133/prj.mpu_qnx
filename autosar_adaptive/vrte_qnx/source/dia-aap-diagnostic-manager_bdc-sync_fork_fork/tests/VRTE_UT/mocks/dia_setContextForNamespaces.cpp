//! @copyright 2023 ETAS GmbH. All rights reserved.

// project headers
#include <dia_Logger.h>
#include <dia_trace.h>

namespace ara {

namespace exec {

DIA_IMPL_TRACE_CONTEXT( "exec" )

}
DIA_IMPL_TRACE_CONTEXT( "ara" )

}

namespace dia {

namespace dem {

DIA_IMPL_TRACE_CONTEXT( "dem" )

} // namespace dem

namespace persistence {

DIA_IMPL_TRACE_CONTEXT( "persistence" )

} // namespace persistence

namespace engine {

DIA_IMPL_TRACE_CONTEXT( "engine" )

} // namespace engine

namespace ecureset {

DIA_IMPL_TRACE_CONTEXT( "ecureset" )

} // namespace ecureset


namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

DIA_IMPL_TRACE_CONTEXT( "eventmanagement" )

} // namespace eventmanagement

namespace udsservices {

namespace authentication {

DIA_IMPL_TRACE_CONTEXT( "authentication" )

} // namespace authentication

DIA_IMPL_TRACE_CONTEXT( "udsservices" )

} // namespace udsservices

DIA_IMPL_TRACE_CONTEXT( "rbdiag" )

} // namespace rbdiag


DIA_IMPL_TRACE_CONTEXT( "vrteplugin" )

} // namespace vrteplugin

namespace vrte {

DIA_IMPL_TRACE_CONTEXT( "vrte" )

namespace rbdiag {

DIA_IMPL_TRACE_CONTEXT( "rbdiag" )

namespace diagnosticservices {

DIA_IMPL_TRACE_CONTEXT( "diagnosticservices" )

} // namespace diagnosticservices

} // namespace rbdiag

} // namespace vrte

} // namespace dia
