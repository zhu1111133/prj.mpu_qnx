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
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_DemSnapshotDataCollectionStrategyFake.h>
#include <dia_DemSnapshotDataRecord.h>
#include <dia_DemSnapshotData.h>

#include <map>
#include <vector>

namespace dia {

namespace dem {

SnapshotDataCollectionStrategyFake::SnapshotDataCollectionStrategyFake( std::string const& f_Name )
   : SnapshotDataCollectionStrategy( f_Name )
{
   DIA_TR_SCOPE();

   // This is just for testing until we have a working ARA implementation
   // Values are only dummy values
   std::vector<uint8_t> data1 = { 0x01U, 0x02U, 0x03U, 0x04U };
   std::vector<uint8_t> data2 = { 0x05U, 0x06U, 0x07U, 0x08U };
   std::vector<uint8_t> data3 = { 0x11U, 0x12U, 0x13U, 0x14U };
   std::vector<uint8_t> data4 = { 0x15U, 0x16U, 0x17U, 0x18U };

   m_DIDRepo[0x0001] = data1;
   m_DIDRepo[0x0002] = data2;
   m_DIDRepo[0x0003] = data3;
   m_DIDRepo[0x0004] = data4;
}

tDiaResult SnapshotDataCollectionStrategyFake::collectSnapshotData( EventRecord const& /*eventRecord*/, std::list<std::shared_ptr<SnapshotDataRecord>>& f_pRecords )
{
   DIA_TR_SCOPE();

   if( f_pRecords.empty() )
   {
      return DIA_FAILED;
   }

   for( auto pRecord : f_pRecords )
   {
      if( nullptr != pRecord )
      {
         for( std::size_t index = 0U; index < pRecord->m_SnapshotDataRepo.size(); ++index )
         {
            if( nullptr != pRecord->m_SnapshotDataRepo[index] )
            {
               auto iter = m_DIDRepo.find( pRecord->m_SnapshotDataRepo[index]->m_DID );

               if( iter != m_DIDRepo.end() )
               {
                  pRecord->m_SnapshotDataRepo[index]->m_Data = iter->second;
               }
            }
         }
      }
   }

   return DIA_SUCCESS;
}

} // namespace dem

} // namespace dia
