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
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_SNAPSHOT_DATA_COLLECTION_STRATEGY_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_SNAPSHOT_DATA_COLLECTION_STRATEGY_H_INCLUDED

#include <dia_DemSnapshotDataRecord.h>
#include <dia_DemSnapshotDataCollectionStrategy.h>

namespace dia {

namespace dem {

// ----------------------------------------------------------------------------------------------------------------- //

class MockSnapshotDataCollectionStrategy
   : public SnapshotDataCollectionStrategy
{
public:
   MockSnapshotDataCollectionStrategy( std::string const& f_Name = "MockSnapshotDataCollectionStrategy" )
      : SnapshotDataCollectionStrategy( f_Name )
   {
   }

   ~MockSnapshotDataCollectionStrategy() override
   {
   }

   //mock methods
   MOCK_METHOD2( collectSnapshotData, tDiaResult( EventRecord const&, std::list<std::shared_ptr<SnapshotDataRecord>>& ) );
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_SNAPSHOT_DATA_COLLECTION_STRATEGY_H_INCLUDED
