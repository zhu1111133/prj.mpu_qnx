/*!
 * \file
 *
 * \brief      Configuration Item Data Element Part
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2019-2020 Robert Bosch GmbH. All rights reserved.
 */
// C++ standard library headers

// 3rd library headers

// project headers
#include "dia_ConfigurationItemData.h"

namespace dia {

namespace ukernel {

// ----------------------------------------------------------------------------------------------------------------- //

ConfigurationItemData::ConfigurationItemData( std::string const& f_name )
   : Object(),
     ObjectWithUID( f_name )
{
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace ukernel

} // namespace dia
