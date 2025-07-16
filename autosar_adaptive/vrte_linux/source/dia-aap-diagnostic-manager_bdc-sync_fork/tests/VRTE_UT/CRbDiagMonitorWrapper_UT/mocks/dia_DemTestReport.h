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
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */


#ifndef DIA_DEMTESTREPORT_H_
#define DIA_DEMTESTREPORT_H_

#include <dia_core.h>
#include <dia_dem_types.h>
#include <gmock/gmock.h>

namespace dia {

namespace dem {

//!
//! Defines status of a TestReport
//!
enum class TestReportStatus
{
   NONE = 0,
   PASSED,             ///< test of DTC passed
   FAILED,             ///< test of DTC failed
   PREPASSED,          ///< unqualified test result DTC prepassed
   PREFAILED,          ///< unqualified test result DTC prefailed
   TESTCRITERIA_NOK,   ///< test condition of DTC not fulfilled
   DISABLE,            ///< disable persistent logging of DTC
   ENABLE,             ///< enable persistent logging of DTC
   RESETTESTFAIL       ///< Reset DTC Test Failed Bit
};

//! TestReport
//!
class TestReport
{
public:
   TestReport()
   {
   }

   TestReport( ITC const, TestReportStatus const f_status ) : mStatus {f_status}
   {
   }

   virtual ~TestReport()
   {
   }

   ITC getITC( void ) const;
   void setITC( ITC itc );

   DTC getDTC( void ) const;
   void setDTC( DTC dtc );

   TestReportStatus getStatus( void ) const {return mStatus;};
   void setStatus( TestReportStatus status );

   bool isDynamic( void ) const;
   void setDynamic( bool mode );

   uint32_t getTimestamp( void ) const;
   void setTimestamp( uint32_t timestamp );

protected:
   ITC              mITC          = 0;                      ///< Test Reports Internal Trouble Code
   DTC              mDTC          = 0;                      ///< Test Reports Diagnostic Trouble Code according to ISO 14229-1ISO_2d_14229_2d_1_2d_2013
   TestReportStatus mStatus       = TestReportStatus::NONE; ///< Status of this Test Report
   bool             mIsDynamicDTC = false;                  ///< Is the used DTC a dynamic code
   uint32_t         mTimestamp    = 0;                      ///< Time stamp of this Test Report
//   tExtDataArray           oExtData;
};

} // END namespace dem

} // END namespace dia

#endif /* DIA_DEMTESTREPORT_H_ */
