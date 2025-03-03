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
#include "dia_PropertyBagFile.h"
#include "dia_PropertyFileWrapper.h"

#include <dia_utilities.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace utils = ukernel::utils;
namespace props {

//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------

PropertyBagFile::PropertyBagFile()
   : ukernel::Object(),
     PropertyBag( DIA_C_STR_PROPBAG_FILE )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

PropertyBagFile::~PropertyBagFile()
{
}

//-----------------------------------------------------------------------------

tDiaResult PropertyBagFile::getProperty( PropertyBagInfo& f_propertyBagInfo, uint64_t& f_propValue )
{
   DIA_TR_SCOPE();
   std::string strVal;

   f_propValue = 0U;

   if( DIA_SUCCESS != FileWrapper( f_propertyBagInfo ).readFile( strVal ) )
   {
      return DIA_FAILED;
   }

   if( !utils::strToU64( strVal, f_propValue ) )
   {
      return DIA_FAILED;
   }

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult PropertyBagFile::getProperty( PropertyBagInfo& f_propertyBagInfo, std::vector<uint8_t>& f_propValue )
{
   return FileWrapper( f_propertyBagInfo ).readFile( f_propValue );
}

//-----------------------------------------------------------------------------

tDiaResult PropertyBagFile::getProperty( PropertyBagInfo& f_propertyBagInfo, std::string& f_propValue )
{
   return FileWrapper( f_propertyBagInfo ).readFile( f_propValue );
}

//-----------------------------------------------------------------------------

tDiaResult PropertyBagFile::setProperty( PropertyBagInfo& f_propertyBagInfo, uint64_t const& f_propValue )
{
   std::string strVal { utils::toString( f_propValue ) };

   return FileWrapper( f_propertyBagInfo ).writeFile( strVal );
}

//-----------------------------------------------------------------------------

tDiaResult PropertyBagFile::setProperty( PropertyBagInfo& f_propertyBagInfo, std::vector<uint8_t> const& f_propValue )
{
   return FileWrapper( f_propertyBagInfo ).writeFile( f_propValue );
}

//-----------------------------------------------------------------------------

tDiaResult PropertyBagFile::setProperty( PropertyBagInfo& f_propertyBagInfo, std::string const& f_propValue )
{
   return FileWrapper( f_propertyBagInfo ).writeFile( f_propValue );
}

//-----------------------------------------------------------------------------

} // namespace props

} // namespace dia
