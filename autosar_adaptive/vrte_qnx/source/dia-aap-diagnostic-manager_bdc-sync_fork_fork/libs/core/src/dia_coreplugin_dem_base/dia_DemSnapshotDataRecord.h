/*!
 * \file
 *
 * \brief      Snapshot Data Record
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_DEM_BASE_DIA_DEM_SNAPSHOT_DATA_RECORD_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_DIA_DEM_SNAPSHOT_DATA_RECORD_H_INCLUDED

#include <dia_core.h>
#include <vector>
#include <dia_DemSnapshotData.h>
#include <dia_IPersistentObject.h>

#include <memory> // for shared pointer

namespace dia {

namespace dem {

class SnapshotDataRecord
   : public persistence::IPersistentObject
{
public:
   SnapshotDataRecord() = delete;

   SnapshotDataRecord( uint8_t const f_recno )
      : persistence::IPersistentObject(),
        m_SnapshotRecordNumber{ f_recno }
   {
   }

   ~SnapshotDataRecord()
   {
   }

   void reset();

   uint8_t getSnapshotRecordNumber() const
   {
      return m_SnapshotRecordNumber;
   }

   //! number of the recorded. the number is calculated or configured
   uint8_t m_SnapshotRecordNumber { 0U };

   //! vector of snapshot data/freeze frame elements stored in this record
   std::vector<std::unique_ptr<SnapshotData>> m_SnapshotDataRepo;

   //! Load status
   std::vector<uint8_t>::iterator load( std::vector<uint8_t>& f_source, std::vector<uint8_t>::iterator f_it ) override;

   //! Save status
   void save( std::vector<uint8_t>& f_db ) override;

   //! Compare operator
   bool operator==( SnapshotDataRecord const& f_cmp ) const;
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_DIA_DEM_SNAPSHOT_DATA_RECORD_H_INCLUDED
