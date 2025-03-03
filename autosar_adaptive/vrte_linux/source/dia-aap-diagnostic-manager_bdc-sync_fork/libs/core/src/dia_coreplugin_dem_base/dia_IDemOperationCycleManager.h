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
#ifndef DIA_PLUGIN_DEM_IDEM_OPERATION_CYCLE_MANAGER_H_INCLUDED
#define DIA_PLUGIN_DEM_IDEM_OPERATION_CYCLE_MANAGER_H_INCLUDED
// project headers
#include <dia_core.h>
#include "dia_DemOperationCycle.h"
#include "dia_dem_types.h"

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace dem {

// https://www.guidgenerator.com/online-guid-generator.aspx
// HashCalculator ( UUID ) --> INT32 --> HEX
constexpr IID IID_OPERATION_CYCLE_MANAGER          = 0xd7daa833U;   // {04C0635F-CD36-46D0-9C82-0E917CD2E627}
constexpr IID IID_OPERATION_CYCLE_MANAGER_LISTENER = 0x09d3ec33U;   // {400C33C4-B56F-47B7-90B6-EB9F86CF500D}

enum class Notify { StartEnd, Start, End, None };

//! Interface to DEMs Operation Cycle Manager (dem::DemOperationCycleManager)
//!  Provide functions to add new and delete operation cycles (dem::DemOperationCycle).
//! \startuml
//!   !include dia_coreplugin_dem_base/docs/model/sequence_IDem_operation_cycle_manager.plantuml
//! \enduml
//!
/// @brief IDemOperationCycleManager class
/// @version IDemOperationCycleManager_MAJOR_1
/// @version IDemOperationCycleManager_MINOR_0
class IDemOperationCycleManager //: public ukernel::ObjectWithUID
{
   DIA_DECL_INTERFACE_IID( IID_OPERATION_CYCLE_MANAGER )

public:
   //! Interface to add a new Operation Cycle to Manager (dem::DemOperationCycleManager)
   //!
   //! \param[in] f_operationCycle_sp -- new Operation Cycle which will be added to Manager (reference).
   //!
   //! \return tDiaResult
   virtual tDiaResult addOperationCycle( std::shared_ptr<dem::DemOperationCycle> f_operationCycle_sp ) = 0;

   //! Remove operation cycle from Manager (dem::DemOperationCycleManager)
   //!
   //! \param[in] f_uid -- Operation cycle with this ID will be removed from Manager
   //!
   //! \return tDiaResult
   virtual tDiaResult removeOperationCycle( const UID f_uid ) = 0;

   //! Will return the number of operation cycles from Manager (dem::DemOperationCycleManager)
   //!
   //! \return number of Operation Cycles
   virtual size_t getNumberOfOperationCycles() const = 0;

   virtual bool isSetupDoneForOperationCycle( const UID f_uid ) = 0;

   virtual bool isOperationCycleActive( const UID f_uid )  = 0;
   virtual void setOperationCycleActive( const UID f_uid ) = 0;


   //! Call "Operation Cycle Start" for a given Operation Cycle identified by ID.
   //! - Process the event that a new operation cycle has been started.
   //!
   //! \param [in] f_uid -- Identifier for operation cycle
   //! \param[in] f_notifyMe -- Define on which operation cycle action we want to get a notificaion
   //!
   //! \return result of the operation cycle start
   virtual tDiaResult operationCycleStart( const UID f_uid, Notify const f_notifyMe = Notify::StartEnd ) = 0;

   //! Call "Operation Cycle End" for a given Operation Cycle identified by ID.
   //! - Process the event that an operation cycle has been ended.
   //!
   //! \param [in] f_uid -- Identifier for operation cycle
   //! \param[in] f_notifyMe -- Define on which operation cycle action we want to get a notificaion
   //!
   //! \return result of the operation cycle end
   virtual tDiaResult operationCycleEnd( const UID f_uid, Notify const f_notifyMe = Notify::End ) = 0;

   //! Process the event that a new operation cycle has been started.
   //!
   //! Notification is send via Listener IDemOperationCycleListener
   //! \param[in] f_notifyMe -- Define on which operation cycle action we want to get a notificaion
   virtual void operationCycleStart( Notify const f_notifyMe = Notify::StartEnd ) = 0;

protected:
   //! virtual base class destructor
   virtual ~IDemOperationCycleManager()
   {
   }
};

} // namespace dem

} // namespace dia


#endif // DIA_PLUGIN_DEM_IDEM_OPERATION_CYCLE_MANAGER_H_INCLUDED
