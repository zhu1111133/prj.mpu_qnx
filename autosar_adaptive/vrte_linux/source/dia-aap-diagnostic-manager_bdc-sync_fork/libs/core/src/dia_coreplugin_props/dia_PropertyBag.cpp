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
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include <dia_core.h>

#include "dia_defsProps.h"
#include "dia_PropertyManager.h"
#include "dia_PropertyBag.h"

// 3rd library headers

// C++ standard library headers
#include <algorithm>

namespace dia {

namespace props {

//-----------------------------------------------------------------------------

PropertyBag::PropertyBag( const std::string& f_name )
   : ObjectWithUID( f_name ),
     m_isOpen( false )
{
}

//-----------------------------------------------------------------------------

PropertyBag::~PropertyBag()
{
}

//-----------------------------------------------------------------------------

bool PropertyBag::bIsOpen()
{
   return m_isOpen;
}

//-----------------------------------------------------------------------------

} // namespace props

} // namespace dia
