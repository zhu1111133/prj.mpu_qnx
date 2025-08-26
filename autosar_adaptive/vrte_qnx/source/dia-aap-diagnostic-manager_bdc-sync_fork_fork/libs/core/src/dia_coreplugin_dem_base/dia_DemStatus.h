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
#ifndef DIA_PLUGIN_DEM_DEM_STATUS_H_INCLUDED
#define DIA_PLUGIN_DEM_DEM_STATUS_H_INCLUDED

#include <dia_core.h>

#include "dia_IDemActions.h"
#include "dia_IPersistentObject.h"

namespace dia {

namespace dem {

constexpr uint8_t DTC_CONTROL_ON { 0x01U };  //!< Set Control On
constexpr uint8_t DTC_CONTROL_OFF { 0x02U }; //!< Set Control Off

//-----------------------------------------------------------------------------

class IStatus
   : public IActions
{
   virtual bool isFailed() const                          = 0;
   virtual bool hasFailedThisOperatingCycle() const       = 0;
   virtual bool hasNotCompletedSinceLastClear() const     = 0;
   virtual bool hasFailedSinceLastClear() const           = 0;
   virtual bool hasNotCompletedThisOperatingCycle() const = 0;
   virtual bool hasPendingDTC() const                     = 0;
   virtual bool hasConfirmedDTC() const                   = 0;
   virtual bool hasWarningIndicatorRequested() const      = 0;
};

//-----------------------------------------------------------------------------

template<typename T>
class DemStatusBase
   : public IStatus,
     public persistence::IPersistentObject
{
public:
   DemStatusBase()
      : IStatus(),
        persistence::IPersistentObject()
   {
   }

   //! Flag to identify if DTC is controlled or not
   static bool isDTCControlEnabled;

private:
   //! statusbit is initialised inside the dervied class constructor, here it is initialized with Type uint8_t for misra warning
   T statusBits = 0U;

public:

   //! Get status
   //!
   T getStatus() const
   {
      return this->statusBits;
   }

   //! Set new status
   //!
   //! \param[in] f_Status -- new status
   void setStatus( T const f_Status )
   {
      this->statusBits = f_Status;
   }

   //! Set setting for ControlDTC
   //!
   //! \param[in] f_ControlType -- DTC_CONTROL_OFF == disable ControlDTC, otherwise is enabled
   static void setControlDTCSetting( uint8_t const f_ControlType );

   //! Get DTCControlEnabled
   //!
   bool getDTCControlEnabled() const;

public: // overriding IPersistentObject methods

   //! Load status
   std::vector<uint8_t>::iterator load( std::vector<uint8_t>& f_source, std::vector<uint8_t>::iterator f_it ) override;

   //! Save status
   void save( std::vector<uint8_t>& f_db ) override;
};

//-----------------------------------------------------------------------------

//! ISO 14229-1:2013
//! D.2.3 DTC status bit definitions
class UDSStatus
   : public DemStatusBase<uint8_t>
{
public:
   UDSStatus()
      : DemStatusBase<uint8_t>()
   {
      clear();
      setControlDTCSetting( DTC_CONTROL_ON );
   }

public:
   static constexpr uint8_t testFailed                         = ( 1 << 0U ); // 0x01;
   static constexpr uint8_t testFailedThisOperatingCycle       = ( 1 << 1U ); // 0x02;
   static constexpr uint8_t pendingDTC                         = ( 1 << 2U ); // 0x04;
   static constexpr uint8_t confirmedDTC                       = ( 1 << 3U ); // 0x08;
   static constexpr uint8_t testNotCompletedSinceLastClear     = ( 1 << 4U ); // 0x10;
   static constexpr uint8_t testFailedSinceLastClear           = ( 1 << 5U ); // 0x20;
   static constexpr uint8_t testNotCompletedThisOperatingCycle = ( 1 << 6U ); // 0x40;
   static constexpr uint8_t warningIndicatorRequested          = ( 1 << 7U ); // 0x80;

private:
   template<bool b>
   void setBit( uint8_t );

public: // IActions overrides
   void clear() override;
   void clearAging( bool f_resetBitTestFailedSinceLastClear ) override;
   void pass() override;
   void fail() override;
   void confirm() override;

   void resettestfail() override;
   tDiaResult operationCycleStart() override;
   tDiaResult operationCycleEnd( UID f_uid ) override;

public: // IStatus overrides
        //    virtual bool isConfirmed() const override;
   virtual bool isFailed() const override;

   bool hasFailedThisOperatingCycle() const override;
   bool hasNotCompletedSinceLastClear() const override;
   bool hasFailedSinceLastClear() const override;
   bool hasNotCompletedThisOperatingCycle() const override;
   bool hasPendingDTC() const override;
   bool hasConfirmedDTC() const override;
   bool hasWarningIndicatorRequested() const override;

   //! Log this object to Logger Backend (used for debugging)
   //!
   void print_status_bits( std::string f_Note = "Status" );
};

//-----------------------------------------------------------------------------

} // namespace dem

} // namespace dia

#endif // DIA_PLUGIN_DEM_DEM_STATUS_H_INCLUDED
