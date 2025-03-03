/*!
 * \file
 *
 * \brief      Snapshot Data Collection Strategy Base Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_DEM_BASE_DIA_DEM_SNAPSHOT_DATA_COLLECTION_STRATEGY_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_DIA_DEM_SNAPSHOT_DATA_COLLECTION_STRATEGY_H_INCLUDED

#include <dia_core.h>
#include <dia_DemSnapshotDataRecord.h>

namespace dia {

namespace dem {

class EventRecord;

class SnapshotDataCollectionStrategy
   : public ukernel::ObjectWithUID
{
public:
   //! constructor
   // RULECHECKER_comment(1, 2, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   SnapshotDataCollectionStrategy( std::string const f_Name )
      : ObjectWithUID( f_Name )
   {
   }

   ~SnapshotDataCollectionStrategy() override
   {
   }

   //! fill the identified snapshot data records of the given event record with current data identifier information
   //!
   //! \param[] f_rEventRecord
   //! \param[] f_pRecords
   virtual tDiaResult collectSnapshotData( EventRecord const& f_rEventRecord, std::list<std::shared_ptr<SnapshotDataRecord>>& f_pRecords ) = 0;

private:
   SnapshotDataCollectionStrategy() = delete;

   SnapshotDataCollectionStrategy( ObjectWithUID const& f_Obj ) = delete;

   SnapshotDataCollectionStrategy& operator=( ObjectWithUID const& f_Obj ) = delete;
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_DIA_DEM_SNAPSHOT_DATA_COLLECTION_STRATEGY_H_INCLUDED
