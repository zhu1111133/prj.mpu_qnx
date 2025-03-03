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

#include "dia_DemStatus.h"

namespace dia {

namespace dem {

template class DemStatusBase<uint8_t>;

// ----------------------------------------------------------------------------------------------------------------- //

template<typename T>
bool DemStatusBase<T>::isDTCControlEnabled = true;

// ----------------------------------------------------------------------------

template<typename T>
std::vector<uint8_t>::iterator DemStatusBase<T>::load( std::vector<uint8_t>& f_source, std::vector<uint8_t>::iterator f_it )
{
   DIA_TR_SCOPE();
   f_it = persistence::IPersistentObject::deserialise( this->statusBits, f_source, f_it );
   DIA_TR_INF( "loading status: 0x%02x", this->statusBits );

   return f_it;
}

// ----------------------------------------------------------------------------

template<typename T>
void DemStatusBase<T>::save( std::vector<uint8_t>& f_db )
{
   DIA_TR_SCOPE();
   persistence::IPersistentObject::serialise( f_db, this->statusBits );
   DIA_TR_INF( "saving status: 0x%02x", this->statusBits );
}

// ----------------------------------------------------------------------------

template<typename T>
void DemStatusBase<T>::setControlDTCSetting( uint8_t controlType )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "controlType: %d", controlType );

   if( DTC_CONTROL_OFF == controlType )
   {
      isDTCControlEnabled = false;
   }
   else
   {
      isDTCControlEnabled = true;
   }
}

// ----------------------------------------------------------------------------

template<typename T>
bool DemStatusBase<T>::getDTCControlEnabled() const
{
   return isDTCControlEnabled;
}

// ----------------------------------------------------------------------------

template< >
void UDSStatus::setBit<true>( uint8_t f_Bit )
{
   this->setStatus( this->getStatus() | f_Bit );
}

// ----------------------------------------------------------------------------

template< >
void UDSStatus::setBit<false>( uint8_t f_Bit )
{
   this->setStatus( static_cast<uint8_t>( this->getStatus() & ~f_Bit ) );
}

// ----------------------------------------------------------------------------

void UDSStatus::clear()
{
   DIA_TR_SCOPE();

   setBit<false>( UDSStatus::testFailed );
   setBit<false>( UDSStatus::testFailedThisOperatingCycle );
   setBit<false>( UDSStatus::pendingDTC );
   setBit<false>( UDSStatus::confirmedDTC );
   setBit<true>( UDSStatus::testNotCompletedSinceLastClear );
   setBit<false>( UDSStatus::testFailedSinceLastClear );
   setBit<true>( UDSStatus::testNotCompletedThisOperatingCycle );
   setBit<false>( UDSStatus::warningIndicatorRequested );
}

// ----------------------------------------------------------------------------

void UDSStatus::clearAging( bool f_resetBitTestFailedSinceLastClear )
{
   DIA_TR_SCOPE();

   setBit<false>( UDSStatus::confirmedDTC );

   if( f_resetBitTestFailedSinceLastClear )
   {
      setBit<false>( UDSStatus::testFailedSinceLastClear );
   }
}

// ----------------------------------------------------------------------------

void UDSStatus::pass()
{
   DIA_TR_SCOPE();

   setBit<false>( UDSStatus::testFailed );
   setBit<false>( UDSStatus::testNotCompletedSinceLastClear );
   setBit<false>( UDSStatus::testNotCompletedThisOperatingCycle );
}

// ----------------------------------------------------------------------------

//! Fail method sets corresponding bits of the DTC
//! bits testFailed, testFailedThisOperatingCycle, pendingDTC
//! testNotCompletedSinceLastClear, testFailedSinceLastClear and
//! testNotCompletedThisOperatingCycle are set
//!
void UDSStatus::fail()
{
   DIA_TR_SCOPE();

   setBit<true>( UDSStatus::testFailed );
   setBit<true>( UDSStatus::testFailedThisOperatingCycle );
   setBit<true>( UDSStatus::pendingDTC );
   setBit<false>( UDSStatus::testNotCompletedSinceLastClear );
   setBit<true>( UDSStatus::testFailedSinceLastClear );
   setBit<false>( UDSStatus::testNotCompletedThisOperatingCycle );
}

// ----------------------------------------------------------------------------

//! Confirm  method sets corresponding bits of the DTC
//! bit confirmedDTC is set
//!
void UDSStatus::confirm()
{
   DIA_TR_SCOPE();
   setBit<true>( UDSStatus::confirmedDTC );
}

// ----------------------------------------------------------------------------

//! resettestfail method sets corresponding bits of the DTC.
//! bit testFailed is unset
//!
void UDSStatus::resettestfail()
{
   DIA_TR_SCOPE();
   setBit<false>( UDSStatus::testFailed );
}

// ----------------------------------------------------------------------------

tDiaResult UDSStatus::operationCycleStart()
{
   DIA_TR_SCOPE();

   setBit<false>( UDSStatus::testFailedThisOperatingCycle );
   setBit<true>( UDSStatus::testNotCompletedThisOperatingCycle );

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

tDiaResult UDSStatus::operationCycleEnd( UID f_uid )
{
   DIA_TR_SCOPE();
   (void) f_uid;

   uint8_t status = this->getStatus();

   if( ( ( status& UDSStatus::testFailedThisOperatingCycle ) == 0U ) &&
       ( ( status& UDSStatus::testNotCompletedThisOperatingCycle ) == 0U ) )
   {
      setBit<false>( UDSStatus::pendingDTC );
   }

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

bool UDSStatus::isFailed() const
{
   return static_cast<bool>( this->getStatus() & UDSStatus::testFailed );
}

// ----------------------------------------------------------------------------

bool UDSStatus::hasFailedThisOperatingCycle() const
{
   return static_cast<bool>( this->getStatus() & UDSStatus::testFailedThisOperatingCycle );
}

// ----------------------------------------------------------------------------

bool UDSStatus::hasNotCompletedSinceLastClear() const
{
   return static_cast<bool>( this->getStatus() & UDSStatus::testNotCompletedSinceLastClear );
}

// ----------------------------------------------------------------------------

bool UDSStatus::hasFailedSinceLastClear() const
{
   return static_cast<bool>( this->getStatus() & UDSStatus::testFailedSinceLastClear );
}

// ----------------------------------------------------------------------------

bool UDSStatus::hasNotCompletedThisOperatingCycle() const
{
   return static_cast<bool>( this->getStatus() & UDSStatus::testNotCompletedThisOperatingCycle );
}

// ----------------------------------------------------------------------------

bool UDSStatus::hasPendingDTC() const
{
   return static_cast<bool>( this->getStatus() & UDSStatus::pendingDTC );
}

// ----------------------------------------------------------------------------

bool UDSStatus::hasConfirmedDTC() const
{
   return static_cast<bool>( this->getStatus() & UDSStatus::confirmedDTC );
}

// ----------------------------------------------------------------------------

bool UDSStatus::hasWarningIndicatorRequested() const
{
   return static_cast<bool>( this->getStatus() & UDSStatus::warningIndicatorRequested );
}

// ----------------------------------------------------------------------------

void UDSStatus::print_status_bits( std::string f_note )
{
#if defined( DIA_ENABLE_DBG_TRACE )
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s", f_note );
   DIA_TR_INF( "  testFailed:                         %d ", ( this->getStatus() & UDSStatus::testFailed ) != 0U ? 1 : 0 );
   DIA_TR_INF( "  testFailedThisOperatingCycle:       %d ", ( this->getStatus() & UDSStatus::testFailedThisOperatingCycle ) != 0U ? 1 : 0 );
   DIA_TR_INF( "  pendingDTC:                         %d ", ( this->getStatus() & UDSStatus::pendingDTC ) != 0U ? 1 : 0 );
   DIA_TR_INF( "  confirmedDTC:                       %d ", ( this->getStatus() & UDSStatus::confirmedDTC ) != 0U ? 1 : 0 );
   DIA_TR_INF( "  testNotCompletedSinceLastClear:     %d ", ( this->getStatus() & UDSStatus::testNotCompletedSinceLastClear ) != 0U ? 1 : 0 );
   DIA_TR_INF( "  testFailedSinceLastClear:           %d ", ( this->getStatus() & UDSStatus::testFailedSinceLastClear ) != 0U ? 1 : 0 );
   DIA_TR_INF( "  testNotCompletedThisOperatingCycle: %d ", ( this->getStatus() & UDSStatus::testNotCompletedThisOperatingCycle ) != 0U ? 1 : 0 );
   DIA_TR_INF( "  warningIndicatorRequested:          %d ", ( this->getStatus() & UDSStatus::warningIndicatorRequested ) != 0U ? 1 : 0 );
#else
   (void) f_note;
#endif // DIA_ENABLE_DBG_TRACE
}

// ----------------------------------------------------------------------------

} // namespace dem

} // namespace dia
