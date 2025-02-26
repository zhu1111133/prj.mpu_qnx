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
 * \copyright  (c) 2015-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
//#ifndef __INCLUDED_DIA_COMMON__
//#include <common/framework/application/dia_common.h>
//#endif
// project headers
#include <dia_core.h>
#include <dia_ObjectWithUID.h>
#include <dia_HashCalculator.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

// ------------------------------------------------------------------------------------------------

ObjectWithUID::ObjectWithUID( std::string const& f_name )
   : Object(),
     m_name( std::move( f_name ) )
{
   m_uid = getHashCodeFromString( m_name );
}

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
