/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2015-2021 Robert Bosch GmbH. All rights reserved.
 */
//#ifndef __INCLUDED_DIA_COMMON__
//#include <common/framework/application/dia_common.h>
//#endif
#include <dia_core.h>
#include <dia_ObjectWithUID.h>
#include <dia_HashCalculator.h>

namespace dia {

namespace ukernel {

// ----------------------------------------------------------------------------

ObjectWithUID::ObjectWithUID( std::string const& f_Name )
   : Object(),
     m_name( std::move( f_Name ) )
{
   m_uid = getHashCodeFromString( m_name );
}

// ----------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
