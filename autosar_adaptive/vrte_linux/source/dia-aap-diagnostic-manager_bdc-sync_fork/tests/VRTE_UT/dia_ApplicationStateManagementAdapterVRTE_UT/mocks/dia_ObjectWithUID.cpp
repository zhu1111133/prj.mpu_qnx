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
#include <dia_ObjectWithUID.h>
#include <dia_HashCalculator.h>

namespace dia {

namespace ukernel {

// ----------------------------------------------------------------------------

ObjectWithUID::ObjectWithUID( std::string const f_Name )
   : mName( std::move( f_Name ) )
{
   mUID = getHashCodeFromString( mName );
}

// ----------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
