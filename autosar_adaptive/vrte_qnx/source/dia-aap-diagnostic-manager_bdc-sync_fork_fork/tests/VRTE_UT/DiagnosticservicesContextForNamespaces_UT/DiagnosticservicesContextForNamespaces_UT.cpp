//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include <dia_core_macros.h>

#include <gtest/gtest.h>
#include <gmock/gmock.h>

namespace dia {

namespace ukernel {

using LogContextID = uint16_t;

namespace Logger {

LogContextID getTraceContext( std::string const&, bool = true )
{
   return 0U;
}

} // namespace Logger

} // namespace ukernel

extern dia::ukernel::LogContextID getTraceContext();

namespace vrte {

extern dia::ukernel::LogContextID getTraceContext();

namespace rbdiag {

extern dia::ukernel::LogContextID getTraceContext();

namespace diagnosticservices {

extern dia::ukernel::LogContextID getTraceContext();

} // namespace diagnosticservices

} // namespace rbdiag

} // namespace vrte

DIA_IMPL_TRACE_CONTEXT( "dia" );

} // namespace dia

TEST( DiagnosticservicesContextForNamespaces, getTraceContext )
{
   ASSERT_EQ( 0, dia::getTraceContext() );
   ASSERT_EQ( 0, dia::vrte::getTraceContext() );
   ASSERT_EQ( 0, dia::vrte::rbdiag::getTraceContext() );
   ASSERT_EQ( 0, dia::vrte::rbdiag::diagnosticservices::getTraceContext() );
}
