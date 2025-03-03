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
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_SNAPSHOT_DATA_COLLECTION_STRATEGY_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_SNAPSHOT_DATA_COLLECTION_STRATEGY_H_INCLUDED
// project headers
#include <dia_DemSnapshotDataRecord.h>
#include <dia_DemSnapshotDataCollectionStrategy.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace dem {

// ------------------------------------------------------------------------------------------------

class MockSnapshotDataCollectionStrategy
   : public SnapshotDataCollectionStrategy
{
public:
   MockSnapshotDataCollectionStrategy( std::string const& f_name = "MockSnapshotDataCollectionStrategy" )
      : SnapshotDataCollectionStrategy( f_name )
   {
   }

   ~MockSnapshotDataCollectionStrategy() override
   {
   }

   //mock methods
   MOCK_METHOD2( collectSnapshotData, tDiaResult( EventRecord&, std::list<std::shared_ptr<SnapshotDataRecord>>& ) );
};

// ------------------------------------------------------------------------------------------------

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_SNAPSHOT_DATA_COLLECTION_STRATEGY_H_INCLUDED
