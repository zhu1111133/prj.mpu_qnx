//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_DIA_DEMSNAPSHOTDATARECORD_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_DIA_DEMSNAPSHOTDATARECORD_H_INCLUDED

#include "dia_DemSnapshotData.h"

namespace dia {

namespace dem {

class SnapshotDataRecord
{
public:
   SnapshotDataRecord() = delete;

   SnapshotDataRecord( uint8_t const f_recno )
      : m_SnapshotRecordNumber{ f_recno }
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

   //! Compare operator
   bool operator==( SnapshotDataRecord const& f_cmp ) const;
};

} // namespace dem

} // namespace dia

#endif // TESTS_VRTE_UT_MOCKS_DIA_DEMSNAPSHOTDATARECORD_H_INCLUDED
