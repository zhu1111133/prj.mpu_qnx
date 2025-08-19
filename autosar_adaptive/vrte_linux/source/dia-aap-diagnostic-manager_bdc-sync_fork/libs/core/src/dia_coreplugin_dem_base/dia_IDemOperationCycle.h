/*!
 * \file
 *
 * \brief      DEM Operation Cycle Interface
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_IDEM_OPERATION_CYCLE_H_
#define DIA_IDEM_OPERATION_CYCLE_H_


#include <dia_core.h>

#include "dia_dem_types.h"

namespace dia {

namespace dem {

// https://www.guidgenerator.com/online-guid-generator.aspx
// HashCalculator ( UUID ) --> INT32 --> HEX
constexpr IID IID_OPERATION_CYCLE = 0x783b3331U; // {4577D850-6A1C-4309-BFF2-A16D2BFDEFF2}

/// @brief IDemOperationCycle class
/// @version IDemOperationCycle_MAJOR_1
/// @version IDemOperationCycle_MINOR_0
class IDemOperationCycle //: public ukernel::ObjectWithUID
{
public:
   //! Process the event that a new operation cycle has been started.
   //!
   //! Notification is send via Listener IDemOperationCycleListener
   //!
   virtual tDiaResult operationCycleStart( void ) = 0;

   //! Process the event that a new operation cycle has been ended.
   virtual tDiaResult operationCycleEnd( void ) = 0;

   //! Return true if the operation cycle is started, otherwise false
   virtual bool operationCycleIsActive( void ) const = 0;

   //! Return true if the operation cycle will start automatically
   virtual bool isAutoStarted( void ) const = 0;

   //! Return true if the operation cycle will end automatically
   virtual bool isAutoEnded( void ) const = 0;

   bool isSetupDone( void ) const
   {
      return m_isSetupDone;
   }

protected:
   //! virtual base class destructor
   virtual ~IDemOperationCycle()
   {
   }

   bool m_isSetupDone = false;
};

} // namespace dem

} // namespace dia

#endif /* DIA_IDEM_OPERATION_CYCLE_H_ */
