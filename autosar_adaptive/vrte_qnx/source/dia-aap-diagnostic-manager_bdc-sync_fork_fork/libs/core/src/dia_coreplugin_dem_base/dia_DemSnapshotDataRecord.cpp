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

#include <dia_core.h>
#include <vector>
#include <dia_DemSnapshotData.h>
#include <dia_DemSnapshotDataRecord.h>

namespace dia {

namespace dem {

void SnapshotDataRecord::reset()
{
   DIA_TR_SCOPE();

   for( auto& dataItem : m_SnapshotDataRepo )
   {
      if( nullptr != dataItem )
      {
         dataItem->reset();
      }
      else
      {
         DIA_TR_WRN( "dataItem is nullptr" );
      }
   }
}

std::vector<uint8_t>::iterator SnapshotDataRecord::load( std::vector<uint8_t>& f_source, std::vector<uint8_t>::iterator f_it )
{
   DIA_TR_SCOPE();

   reset();

   f_it = persistence::IPersistentObject::deserialise( m_SnapshotRecordNumber, f_source, f_it );
   DIA_TR_INF( "loading SnapshotRecordNumber: %u", m_SnapshotRecordNumber );

   size_t l_RepoSize { 0U };

   f_it = persistence::IPersistentObject::deserialise( l_RepoSize, f_source, f_it );
   DIA_TR_INF( "loading RepoSize: %u", l_RepoSize );

   m_SnapshotDataRepo.resize( l_RepoSize );

   for( size_t iSnapshotData { 0U }; iSnapshotData < l_RepoSize; ++iSnapshotData )
   {
      // \TODO: this is wrong for Configured numeration
      m_SnapshotDataRepo[iSnapshotData] = std::make_unique<SnapshotData>( iSnapshotData );
      f_it                              = m_SnapshotDataRepo[iSnapshotData]->load( f_source, f_it );
   }

   return f_it;
}

void SnapshotDataRecord::save( std::vector<uint8_t>& f_db )
{
   DIA_TR_SCOPE();

   persistence::IPersistentObject::serialise( f_db, m_SnapshotRecordNumber );
   DIA_TR_INF( "saving SnapshotRecordNumber: %u", m_SnapshotRecordNumber );

   persistence::IPersistentObject::serialise( f_db, m_SnapshotDataRepo.size() );
   DIA_TR_INF( "saving SnapshotDataRepo.size: %u", m_SnapshotDataRepo.size() );

   for( auto itSnapshotData = m_SnapshotDataRepo.begin(); itSnapshotData != m_SnapshotDataRepo.end(); ++itSnapshotData )
   {
      if( nullptr != *itSnapshotData )
      {
         ( *itSnapshotData )->save( f_db );
      }
   }
}

bool SnapshotDataRecord::operator==( SnapshotDataRecord const& f_cmp ) const
{
   bool retVal { true };

   if( m_SnapshotRecordNumber == f_cmp.m_SnapshotRecordNumber )
   {
      if( m_SnapshotDataRepo.size() == f_cmp.m_SnapshotDataRepo.size() )
      {
         for( size_t iElement { 0U }; ( iElement < m_SnapshotDataRepo.size() ) && retVal; ++iElement )
         {
            if( !( *m_SnapshotDataRepo[iElement] == *f_cmp.m_SnapshotDataRepo[iElement] ) )
            {
               retVal = false;
            }
         }
      }
      else
      {
         retVal = false;
      }
   }
   else
   {
      retVal = false;
   }

   return retVal;
}

} // namespace dem

} // namespace dia
