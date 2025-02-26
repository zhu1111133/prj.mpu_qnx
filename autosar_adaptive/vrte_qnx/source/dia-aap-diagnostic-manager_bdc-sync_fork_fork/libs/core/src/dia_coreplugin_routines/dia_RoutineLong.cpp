/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines
 *
 * \copyright  (c) 2012-2021 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_RoutineLong.h>

namespace dia {

namespace routines {

////////////////////////////////////////////////////////////////////////////////
//
//
//
////////////////////////////////////////////////////////////////////////////////

RoutineLong::RoutineLong(
   const std::string& /*const char**/ name,
   uint16_t                           udsRoutineID, // uds subfunction
//      dia_eRoutineID routineID, // unique internal identifier
   RoutineMonitoringMode              monitoringMode
   )
   : Routine( name, udsRoutineID, RoutineType::LONG_TERM, monitoringMode )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

RoutineLong::~RoutineLong( void )
{
}

} // namespace routines

} // namespace dia
