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
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_EXTENDED_DATA_COLLECTION_STRATEGY_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_EXTENDED_DATA_COLLECTION_STRATEGY_H_INCLUDED
// project headers
#include <dia_DemExtendedDataRecord.h>
#include <dia_DemExtendedDataCollectionStrategy.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace dem {

// ----------------------------------------------------------------------------------------------------------------- //

class MockExtendedDataCollectionStrategy
   : public ExtendedDataCollectionStrategy
{
public:
   MockExtendedDataCollectionStrategy( std::string const& f_Name = "MockExtendedDataCollectionStrategy" )
      : ExtendedDataCollectionStrategy( f_Name )
   {
   }

   ~MockExtendedDataCollectionStrategy() override
   {
   }

   //mock methods
   MOCK_METHOD2( collectExtendedData, tDiaResult( EventRecord&, std::list<std::shared_ptr<ExtendedDataRecord>>& ) );
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_EXTENDED_DATA_COLLECTION_STRATEGY_H_INCLUDED
