/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_props
 *
 * \copyright  (c) 2015-2021 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include "dia_PropertyFileWrapper.h"
#include "dia_PropertyBagFileSwitches.h"

#include <dia_File.h>
#include <dia_utilities.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace utils = ukernel::utils;
namespace props {

//-----------------------------------------------------------------------------

PropertyBagFileSwitches::PropertyBagFileSwitches()
   : ukernel::Object(),
     PropertyBag( DIA_C_STR_PROPBAG_FILESWITCH )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

PropertyBagFileSwitches::~PropertyBagFileSwitches()
{
}

//-----------------------------------------------------------------------------

tDiaResult PropertyBagFileSwitches::getProperty( PropertyBagInfo& f_propertyBagInfo, uint64_t& f_propValue )
{
   return FileWrapper( f_propertyBagInfo ).getExists( f_propValue );
}

//-----------------------------------------------------------------------------

tDiaResult PropertyBagFileSwitches::setProperty( PropertyBagInfo& f_propertyBagInfo, uint64_t const& f_propValue )
{
   return FileWrapper( f_propertyBagInfo ).setExists( f_propValue ? true : false );
}

//-----------------------------------------------------------------------------

} // namespace props

} // namespace dia
