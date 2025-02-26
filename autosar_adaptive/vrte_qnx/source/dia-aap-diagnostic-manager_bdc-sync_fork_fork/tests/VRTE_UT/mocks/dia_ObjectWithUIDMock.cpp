/*!
 * \file
 *
 * \brief      MOCK for ObjectWithUID
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mock
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_core.h>
#include <dia_trace.h>
#include <dia_ObjectWithUID.h>

namespace dia {

namespace ukernel {

// ----------------------------------------------------------------------------

ObjectWithUID::ObjectWithUID( std::string const& f_Name )
   : m_name( std::move( f_Name ) ),
     m_uid( getHashCodeFromString( m_name ) )
{
   DIA_TR_INF( "Entering Mock of ObjectWithUID::ObjectWithUID" );
}

// ----------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
