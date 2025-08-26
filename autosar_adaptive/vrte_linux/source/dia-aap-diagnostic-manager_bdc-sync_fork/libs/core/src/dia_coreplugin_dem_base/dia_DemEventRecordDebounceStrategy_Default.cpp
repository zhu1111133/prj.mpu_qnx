/*!
 * \file
 *
 * \brief      Event Record Debounce Strategy Interface
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */
#include "dia_DemEventRecordDebounceStrategy_Default.h"

namespace dia {

namespace dem {

// ----------------------------------------------------------------------------------------------------------------- //

bool DebounceStrategy_Default::fail()
{
   DIA_TR_SCOPE();

   return true;
}

// ----------------------------------------------------------------------------------------------------------------- //

bool DebounceStrategy_Default::prefail()
{
   DIA_TR_SCOPE();

   return fail();
}

// ----------------------------------------------------------------------------------------------------------------- //

bool DebounceStrategy_Default::pass()
{
   DIA_TR_SCOPE();

   return true;
}

// ----------------------------------------------------------------------------------------------------------------- //

bool DebounceStrategy_Default::prepass()
{
   DIA_TR_SCOPE();

   return pass();
}

} // namespace dem

} // namespace dia
