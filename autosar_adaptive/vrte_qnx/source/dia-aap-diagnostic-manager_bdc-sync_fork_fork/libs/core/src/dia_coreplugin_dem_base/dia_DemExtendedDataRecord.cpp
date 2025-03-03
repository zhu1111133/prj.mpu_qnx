/*!
 * \file
 *
 * \brief      Extended Data Record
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
#include <dia_DemExtendedData.h>
#include <dia_DemExtendedDataRecord.h>

namespace dia {

namespace dem {

void ExtendedDataRecord::reset()
{
   for( auto& dataItem : m_ExtendedDataRepo )
   {
      if( nullptr != dataItem )
      {
         dataItem->reset();
      }
   }
}

std::vector<uint8_t>::iterator ExtendedDataRecord::load( std::vector<uint8_t>& f_source, std::vector<uint8_t>::iterator f_it )
{
   DIA_TR_SCOPE();

   reset();

   f_it = persistence::IPersistentObject::deserialise( m_ExtendedRecordNumber, f_source, f_it );
   DIA_TR_INF( "loading ExtendedRecordNumber: %u", m_ExtendedRecordNumber );

   size_t l_RepoSize { 0U };

   f_it = persistence::IPersistentObject::deserialise( l_RepoSize, f_source, f_it );
   DIA_TR_INF( "loading RepoSize: %u", l_RepoSize );

   m_ExtendedDataRepo.resize( l_RepoSize );

   for( size_t itExtendedData { 0U }; itExtendedData < l_RepoSize; ++itExtendedData )
   {
      m_ExtendedDataRepo[itExtendedData] = std::make_unique<ExtendedData>();
      f_it                               = m_ExtendedDataRepo[itExtendedData]->load( f_source, f_it );
   }

   return f_it;
}

void ExtendedDataRecord::save( std::vector<uint8_t>& f_db )
{
   DIA_TR_SCOPE();

   persistence::IPersistentObject::serialise( f_db, m_ExtendedRecordNumber );
   DIA_TR_INF( "saving ExtendedRecordNumber: %u", m_ExtendedRecordNumber );

   persistence::IPersistentObject::serialise( f_db, m_ExtendedDataRepo.size() );
   DIA_TR_INF( "saving ExtendedRecordNumber.size: %u", m_ExtendedDataRepo.size() );

   for( auto itExtendedData = m_ExtendedDataRepo.begin(); itExtendedData != m_ExtendedDataRepo.end(); ++itExtendedData )
   {
      if( nullptr != *itExtendedData )
      {
         ( *itExtendedData )->save( f_db );
      }
   }
}

bool ExtendedDataRecord::operator==( ExtendedDataRecord const& f_cmp ) const
{
   bool retVal { true };

   if( m_ExtendedRecordNumber == f_cmp.m_ExtendedRecordNumber )
   {
      if( m_ExtendedDataRepo.size() == f_cmp.m_ExtendedDataRepo.size() )
      {
         for( size_t iElement { 0U }; ( iElement < m_ExtendedDataRepo.size() ) && retVal; ++iElement )
         {
            if( !( *m_ExtendedDataRepo[iElement] == *f_cmp.m_ExtendedDataRepo[iElement] ) )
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

uint8_t ExtendedDataRecord::getExtendedRecordNumber() const
{
   return m_ExtendedRecordNumber;
}

} // namespace dem

} // namespace dia
