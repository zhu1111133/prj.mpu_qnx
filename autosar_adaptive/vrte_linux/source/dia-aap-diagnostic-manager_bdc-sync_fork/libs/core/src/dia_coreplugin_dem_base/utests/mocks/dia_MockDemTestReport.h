/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_TEST_REPORT_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_TEST_REPORT_H_INCLUDED

#include <dia_core.h>
#include <dia_dem_types.h>
#include <dia_DemTestReport.h>

namespace dia {

namespace dem {

class MockDemTestReport
   : public TestReport
{
public:
   MockDemTestReport()
      : TestReport()
   {
   }

   MockDemTestReport( ITC f_ITC, TestReportStatus f_Status )
      : TestReport( f_ITC, f_Status )
   {
   }

   ~MockDemTestReport() override
   {
   }
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_TEST_REPORT_H_INCLUDED
