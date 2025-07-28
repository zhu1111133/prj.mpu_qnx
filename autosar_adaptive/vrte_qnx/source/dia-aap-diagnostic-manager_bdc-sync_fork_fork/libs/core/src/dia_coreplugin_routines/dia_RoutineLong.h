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
#ifndef __INCLUDED_DIA_ROUTINE_LONGTERM__
#define __INCLUDED_DIA_ROUTINE_LONGTERM__

#include <dia_Routine.h>

namespace dia {

namespace routines {

class RoutineLong
   : public Routine
{
//   DECL_DEPRECATED_DEFAULT_CONSTRUCTOR(RoutineLong);

public:
   //!
   RoutineLong( void ) = delete;

   //! class constructor
   RoutineLong(
      const std::string& /*const char**/ name,
      uint16_t                           udsRoutineID, // uds subfunction
//         dia_eRoutineID ID, // unique internal identifier
      RoutineMonitoringMode              monitoring = RoutineMonitoringMode::NOT_SUPPORTED
      );

   //! class destructor
   ~RoutineLong() override;

   tDiaResult requestResultWithOptionRecord( std::vector<uint8_t>& /*params*/ ) override
   {
      return DIA_E_SEQUENCE_ERROR;
   }
};

} // namespace routines

} // namespace dia
#endif /* __INCLUDED_DIA_ROUTINE_LONGTERM__ */
