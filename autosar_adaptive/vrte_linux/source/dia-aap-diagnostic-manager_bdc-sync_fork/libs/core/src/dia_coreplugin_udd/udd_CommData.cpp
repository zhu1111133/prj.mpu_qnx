/*!
 * \file
 *
 * \brief      UDD Communication Data
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_udd
 *
 * \copyright  (c) 2011-2020 Robert Bosch GmbH. All rights reserved.
 */

#include <dia_core.h>

#include "udd_CommData.h"

namespace dia {

namespace udd {

udd_CommData::udd_CommData( uint8_t* /*rawData*/, uint16_t /*len*/ )
   : mpRawData( nullptr )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

udd_CommData::~udd_CommData()
{
   DIA_TR_SCOPE();
}

} // namespace udd

} // namespace dia
