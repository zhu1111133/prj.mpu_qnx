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

#include "dia_DemOperationCycle.h"


namespace dia {

namespace dem {

// ----------------------------------------------------------------------------

DemOperationCycle::DemOperationCycle( const std::string& f_name, const bool f_autoStart, const bool f_autoEnd )
   : ukernel::Object(),
     std::enable_shared_from_this<DemOperationCycle>(),
     IDemOperationCycle(),
     Plugin( f_name ),
     m_autoStart( f_autoStart ),
     m_autoEnd( f_autoEnd )
{
   DIA_TR_SCOPE();
}

// ----------------------------------------------------------------------------

DemOperationCycle::DemOperationCycle( const int f_Id, const bool f_autoStart, const bool f_autoEnd )
   : ukernel::Object(),
     std::enable_shared_from_this<DemOperationCycle>(),
     IDemOperationCycle(),
     Plugin( "OperationCycle_" + std::to_string( f_Id ) ),
     m_autoStart( f_autoStart ),
     m_autoEnd( f_autoEnd )
{
   DIA_TR_SCOPE();
}

// ----------------------------------------------------------------------------

DemOperationCycle::~DemOperationCycle()
{
   m_pMemManager = nullptr;
}

// ----------------------------------------------------------------------------

tDiaResult DemOperationCycle::setup()
{
   DIA_TR_SCOPE();
   tDiaResult retCode = DIA_FAILED;

   m_pMemManager = dem::getInstanceOfEventMemoryManager();

   if( nullptr == m_pMemManager )
   {
      DIA_TR_WRN( "--- Calling dem::getInstanceOfEventMemoryManager failed" );
   }
   else
   {
      DIA_TR_INF( "--- Calling dem::getInstanceOfEventMemoryManager() done!" );
      retCode = DIA_SUCCESS;
   }

   m_isSetupDone = true;

   return retCode;
}

// ----------------------------------------------------------------------------

tDiaResult DemOperationCycle::shutdown()
{
   m_pMemManager = nullptr;

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

//! Use EventMemoryManager instance and forward START event to the corresponded EventMemoryManager
tDiaResult DemOperationCycle::operationCycleStart()
{
   DIA_TR_SCOPE();
   tDiaResult retCode = DIA_FAILED;

   DIA_TR_INF( "--- Sending Operation Cycle Start Event to Memory Manager" );

   if( nullptr == m_pMemManager )
   {
      DIA_TR_ERR( "--- Calling dem::DemOperationCycle::operationCycleStart() failed! Event Memory Manager pointer does not exists." );
   }
   else
   {
      retCode = m_pMemManager->processOperationCycleStart();
   }

   // set to active
   if( DIA_SUCCESS == retCode )
   {
      m_cycleIsActive = true;
   }
   else
   {
      DIA_TR_WRN( "--- Calling processOperationCycleStart () returned %d", retCode );
   }

   return retCode;
}

// ----------------------------------------------------------------------------

//! Use EventMemoryManager instance and forward END event to the corresponded EventMemoryManager
tDiaResult DemOperationCycle::operationCycleEnd()
{
   DIA_TR_SCOPE();
   tDiaResult retCode = DIA_FAILED;

   DIA_TR_INF( "--- Sending Operation Cycle End Event to Memory Manager" );

   if( nullptr == m_pMemManager )
   {
      DIA_TR_ERR( "--- Calling dem::DemOperationCycle::operationCycleEnd() failed! Event Memory Manager pointer does not exists." );
   }
   else
   {
      retCode = m_pMemManager->processOperationCycleEnd( this->getUID() );
   }

   // set to active
   if( DIA_SUCCESS == retCode )
   {
      m_cycleIsActive = false;
   }
   else
   {
      DIA_TR_WRN( "--- Calling processOperationCycleEnd () returned %d", retCode );
   }

   return retCode;
}

// ----------------------------------------------------------------------------

bool DemOperationCycle::operationCycleIsActive() const
{
   return m_cycleIsActive;
}

// ----------------------------------------------------------------------------

bool DemOperationCycle::isAutoStarted() const
{
   return m_autoStart;
}

// ----------------------------------------------------------------------------

bool DemOperationCycle::isAutoEnded() const
{
   return m_autoEnd;
}

// ----------------------------------------------------------------------------

void DemOperationCycle::setOperationCycleActive()
{
   // set to active
   m_cycleIsActive = true;
}

// ----------------------------------------------------------------------------

} // end namespace dem

} // end namespace dia
