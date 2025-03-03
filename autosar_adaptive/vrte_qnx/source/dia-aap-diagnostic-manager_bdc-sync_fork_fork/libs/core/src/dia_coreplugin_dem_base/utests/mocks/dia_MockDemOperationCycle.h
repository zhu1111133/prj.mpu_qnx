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
#ifndef DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_OPERATION_CYCLE_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_OPERATION_CYCLE_H_INCLUDED

#include <dia_DemOperationCycle.h>

#include <dia_core.h>


namespace dia {

namespace dem {

class MockDemOperationCycle
   : public DemOperationCycle
{
public:
   //! Constructor
   //!
   //! \param[in] f_name -- used as identifier for this Object (ObjectWithUID)
   MockDemOperationCycle( const std::string& f_name, const bool f_autoStart = false, const bool f_autoEnd = false )
      : DemOperationCycle( f_name, f_autoStart, f_autoEnd )
   {
   }

   //! (deprecated) default class constructor
   MockDemOperationCycle() = delete;

   //
   ~MockDemOperationCycle( void ) override
   {
   }

   //Mock methods
   MOCK_METHOD0( operationCycleStart, tDiaResult() );
   MOCK_METHOD0( operationCycleEnd, tDiaResult() );
};

} // end namespace dem

} // end namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_OPERATION_CYCLE_H_INCLUDED
