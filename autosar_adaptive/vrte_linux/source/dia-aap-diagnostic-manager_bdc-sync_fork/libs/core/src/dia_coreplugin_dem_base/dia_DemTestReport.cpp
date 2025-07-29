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

#include "dia_DemTestReport.h"

namespace dia {

namespace dem {

TestReport::TestReport( ITC const f_itc, TestReportStatus const f_status )
   : mITC{ f_itc },
     mStatus{ f_status }
{
}

ITC TestReport::getITC( void ) const
{
   return mITC;
}

void TestReport::setITC( ITC itc )
{
   mITC = itc;
}

DTC TestReport::getDTC( void ) const
{
   return mDTC;
}

void TestReport::setDTC( DTC dtc )
{
   mDTC = dtc;
}

TestReportStatus TestReport::getStatus( void ) const
{
   return mStatus;
}

void TestReport::setStatus( TestReportStatus status )
{
   mStatus = status;
}

bool TestReport::isDynamic( void ) const
{
   return mIsDynamicDTC;
}

void TestReport::setDynamic( bool mode )
{
   mIsDynamicDTC = mode;
}

uint32_t TestReport::getTimestamp( void ) const
{
   return mTimestamp;
}

void TestReport::setTimestamp( uint32_t timestamp )
{
   mTimestamp = timestamp;
}

} // END namespace dem

} // END namespace dia
