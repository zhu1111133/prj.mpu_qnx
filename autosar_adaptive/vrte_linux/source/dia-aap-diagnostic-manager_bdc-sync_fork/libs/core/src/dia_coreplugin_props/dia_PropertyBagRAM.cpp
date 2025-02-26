/*!
 * \file
 *
 * \brief      property-bag with values only stored in RAM.
 *
 * \details    -
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_props
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include "dia_PropertyBagRAM.h"

// 3rd library headers

// C++ standard library headers
#include <string.h>


namespace dia {

namespace props {

//-----------------------------------------------------------------------------

PropertyBagRAM::PropertyBagRAM()
   : ukernel::Object(),
     PropertyBag( DIA_C_STR_PROPBAG_RAM )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

PropertyBagRAM::~PropertyBagRAM()
{
}

//-----------------------------------------------------------------------------

template<class T>
static tDiaResult getPropertyInternal( PropertyBagInfo& f_propertyBagInfo, T& f_propValue )
{
   DIA_TR_SCOPE();

   if( f_propertyBagInfo[0U] == 0U )
   {
      DIA_TR_ERR( "PropertyBagRAM::getPropertyInternal mPropExtData[0]==0" );
      f_propValue = T {};

      return DIA_FAILED;
   }
   T const* valAccess { reinterpret_cast<T const*>( f_propertyBagInfo[0U] ) };

   f_propValue = *valAccess;

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

template<class T>
static tDiaResult setPropertyInternal( PropertyBagInfo& f_propertyBagInfo, T const& f_propValue )
{
   DIA_TR_SCOPE();

   if( f_propertyBagInfo[0U] == 0U )
   {
      DIA_TR_ERR( "PropertyBagRAM::getPropertyInternal mPropExtData[0]==0" );

      return DIA_FAILED;
   }
   T* valAccess { reinterpret_cast<T*>( f_propertyBagInfo[0U] ) };

   *valAccess = f_propValue;

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult PropertyBagRAM::getProperty( PropertyBagInfo& f_propertyBagInfo, uint64_t& f_propValue )
{
   DIA_TR_SCOPE();

   return getPropertyInternal( f_propertyBagInfo, f_propValue );
}

//-----------------------------------------------------------------------------

tDiaResult PropertyBagRAM::getProperty( PropertyBagInfo& f_propertyBagInfo, std::vector<uint8_t>& f_propValue )
{
   DIA_TR_SCOPE();

   return getPropertyInternal( f_propertyBagInfo, f_propValue );
}

//-----------------------------------------------------------------------------

tDiaResult PropertyBagRAM::getProperty( PropertyBagInfo& f_propertyBagInfo, std::string& f_propValue )
{
   DIA_TR_SCOPE();

   return getPropertyInternal( f_propertyBagInfo, f_propValue );
}

//-----------------------------------------------------------------------------

tDiaResult PropertyBagRAM::setProperty( PropertyBagInfo& f_propertyBagInfo, uint64_t const& f_propValue )
{
   DIA_TR_SCOPE();

   return setPropertyInternal( f_propertyBagInfo, f_propValue );
}

//-----------------------------------------------------------------------------

tDiaResult PropertyBagRAM::setProperty( PropertyBagInfo& f_propertyBagInfo, std::vector<uint8_t> const& f_propValue )
{
   DIA_TR_SCOPE();

   return setPropertyInternal( f_propertyBagInfo, f_propValue );
}

//-----------------------------------------------------------------------------

tDiaResult PropertyBagRAM::setProperty( PropertyBagInfo& f_propertyBagInfo, std::string const& f_propValue )
{
   DIA_TR_SCOPE();

   return setPropertyInternal( f_propertyBagInfo, f_propValue );
}

//-----------------------------------------------------------------------------

} // namespace props

} // namespace dia
