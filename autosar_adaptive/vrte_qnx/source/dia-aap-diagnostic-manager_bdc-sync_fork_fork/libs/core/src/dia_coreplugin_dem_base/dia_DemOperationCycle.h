/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_DEM_OPERATION_CYCLE__
#define __INCLUDED_DIA_DEM_OPERATION_CYCLE__

#include <dia_core.h>

#include "dia_IDemOperationCycleListener.h"
#include "dia_IDemOperationCycle.h"
#include "dia_DemEventMemoryManager.h"


#include <dia_Plugin.h>

namespace dia {

namespace dem {

//! Operation Cycle will be handled via DemOperationCycleManager
//!
class DemOperationCycle
   : public std::enable_shared_from_this<DemOperationCycle>,
     public IDemOperationCycle,
     public ukernel::Plugin
{
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( DemOperationCycle );

public:
   //! Constructor
   //!
   //! \param[in] f_name      -- used as identifier for this Object (ObjectWithUID)
   //! \param[in] f_autoStart -- should this operation cycle start automatically (default: false)
   //! \param[in] f_autoEnd   -- should this operation cycle end automatically (default: false)
   DemOperationCycle( const std::string& f_name, const bool f_autoStart = false, const bool f_autoEnd = false );

   //! Constructor
   //!
   //! \param[in] f_Id -- used as identifier for this Object (ObjectWithUID)
   //! \param[in] f_autoStart -- should this operation cycle start automatically (default: false)
   //! \param[in] f_autoEnd   -- should this operation cycle end automatically (default: false)
   DemOperationCycle( const int f_Id, const bool f_autoStart = false, const bool f_autoEnd = false );

   //! (deleted) default class constructor
   DemOperationCycle() = delete;

   //
   ~DemOperationCycle() override;

   //! \overload IDemOperationCycle
   tDiaResult operationCycleStart() override;

   //! \overload IDemOperationCycle
   tDiaResult operationCycleEnd() override;

   //! \overload IDemOperationCycle
   bool operationCycleIsActive() const override;

   //! \overload IDemOperationCycle
   bool isAutoStarted() const override;

   //! \overload IDemOperationCycle
   bool isAutoEnded() const override;

   void setOperationCycleActive();

   //! \overload IDemOperationCycle
   tDiaResult setup() override;

   //! \overload IDemOperationCycle
   tDiaResult shutdown() override;

private:
   dem::EventMemoryManager* m_pMemManager   = nullptr;   //!< Pointer to the event memory manager
   bool                     m_cycleIsActive = false;     //!< Provides information about the state of this operation cycle (true if operation cycle is started)
   bool                     m_autoStart     = false;     //!< Should this operation cycle start automatically
   bool                     m_autoEnd       = false;     //!< Should this operation cycle end automatically
};

} // end namespace dem

} // end namespace dia

#endif // __INCLUDED_DIA_DEM_OPERATION_CYCLE__
