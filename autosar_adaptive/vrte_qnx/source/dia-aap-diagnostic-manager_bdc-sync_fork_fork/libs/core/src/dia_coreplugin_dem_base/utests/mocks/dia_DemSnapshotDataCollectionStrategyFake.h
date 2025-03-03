/*!
 * \file
 *
 * \brief      Snapshot Data Collection Strategy -- Dummy Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_DEM_SNAPSHOT_DATA_COLLECTION_STRATEGY_FAKE_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_DEM_SNAPSHOT_DATA_COLLECTION_STRATEGY_FAKE_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_DemSnapshotDataCollectionStrategy.h>

// 3rd library headers

// C++ standard library headers
#include <map>


namespace dia {

namespace dem {

class SnapshotDataCollectionStrategyFake
   : public SnapshotDataCollectionStrategy
{
   SnapshotDataCollectionStrategyFake() = delete;

   SnapshotDataCollectionStrategyFake( ObjectWithUID const& f_Obj ) = delete;

   SnapshotDataCollectionStrategyFake& operator=( ObjectWithUID const& f_Obj ) = delete;

public:
   SnapshotDataCollectionStrategyFake( std::string const& f_Name );

   ~SnapshotDataCollectionStrategyFake() override
   {
   }

   tDiaResult collectSnapshotData( EventRecord& f_eventRecord, std::list<std::shared_ptr<SnapshotDataRecord>>& f_records ) override;

private:
   std::map<uint16_t, std::vector<uint8_t>> m_didRepo;
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_DEM_SNAPSHOT_DATA_COLLECTION_STRATEGY_FAKE_H_INCLUDED
