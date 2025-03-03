/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2012-2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef VD_DIAGLOG_INCLUDEGUARD_vd_diaglog_report_record_const_data
#define VD_DIAGLOG_INCLUDEGUARD_vd_diaglog_report_record_const_data

/* --Includes. */
//#define ETRACE_S_IMPORT_INTERFACE_GENERIC
//#define ET_TRACE_INFO_ON
//#include "etrace_if.h"

#include <dia_DemEventRecordData.h>

namespace dia {

namespace dem {

class EventRecordConstData
{
public:
   EventRecordConstData( const std::shared_ptr<std::vector<IEventRecordData>> pConfigTable /*pDtcDefinitionTable, const int iSize*/ )
      : mpConfigTable( pConfigTable )
//      m_DtcDefinitionTable(pDtcDefinitionTable),
//      m_iDtcDefinitionTableSize(iSize)
   {
   }

   virtual ~EventRecordConstData()
   {
   }

//   vdl_teDiaglogReportType GetReportType(uint16_t const Index)
//   {
//      return( GetData<vdl_teDiaglogReportType>(Index, m_DtcDefinitionTable[Index].m_eReportType));
//   }


   // GetItcId
   ITC getItcID( uint16_t index ) const
   {
      return( GetData<ITC>( index, mpConfigTable->at( index ).mITC /*m_DtcDefinitionTable[Index].m_u16ITC*/ ) );
   }

   // GetDtcId
   DTC getDtcID( uint16_t index )  const
   {
      return( GetData<DTC>( index, mpConfigTable->at( index ).mDTC /*->a[Index].m_u32DTC*/ ) );
   }

//   // GetVariant
//   uint8_t GetVariant(uint16_t const Index) const
//   {
//      return( GetData<uint8_t>(Index, m_DtcDefinitionTable[Index].m_u8Variant));
//   }

//   // GetSeverity
//   uint8_t GetSeverity(uint16_t const Index) const
//   {
//      return( GetData<uint8_t>(Index, m_DtcDefinitionTable[Index].m_u8Severity));
//   }

//   // GetWarningIndicator
//   bool GetWarningIndicator(uint16_t const Index) const
//   {
//      return( GetData<bool>(Index, m_DtcDefinitionTable[Index].m_bWarningIndicator));
//   };

//   // GetDTCEnabled
//   bool GetDTCEnabled(uint16_t const Index) const
//   {
//      return( GetData<bool>(Index, m_DtcDefinitionTable[Index].m_bDTCEnabled));
//   };

//   // GetIsContinous
//   bool GetIsAgeingAllowed(uint16_t const Index) const
//   {
//      return( GetData<bool>(Index, m_DtcDefinitionTable[Index].m_bAgeingAllowed));
//   };

//   // GetCanClear
//   bool GetCanClear(uint16_t const Index) const
//   {
//      return( GetData<bool>(Index, m_DtcDefinitionTable[Index].m_bCanClear));
//   };

//   // GetIsClearOnFirstPass
//   bool GetIsClearOnFirstPass(uint16_t const Index) const
//   {
//      return( GetData<bool>(Index, m_DtcDefinitionTable[Index].m_bClearOnFirstPass));
//   };

//   // GetClearOnStartup
//   bool GetClearOnStartup(uint16_t const Index) const
//   {
//      return( GetData<bool>(Index, m_DtcDefinitionTable[Index].m_bClearOnStartup));
//   };

//   // GetIsStateChangeAllowedWithoutDebounce
//   bool GetIsStateChangeAllowedWithoutDebounce(uint16_t const Index) const
//   {
//      return( GetData<bool>(Index, m_DtcDefinitionTable[Index].m_bChangeWithoutDebounce));
//   };

//   // GetFailDelta
//   int32_t GetFailDelta(uint16_t const Index) const
//   {
//      return( GetData<int32_t>(Index, m_DtcDefinitionTable[Index].m_s32FailDelta));
//   };

//   // GetPassDelta
//   int32_t GetPassDelta(uint16_t const Index) const
//   {
//      return( GetData<int32_t>(Index, m_DtcDefinitionTable[Index].m_s32PassDelta));
//   };

//   // GetMaxAge
//   uint8_t GetMaxAge(uint16_t const Index) const
//   {
//      return( GetData<uint8_t>(Index, m_DtcDefinitionTable[Index].m_u8MaxAge));
//   };

//   // GetMaxAge
//   vdl_teDiaglogAgeingCycle GetAgeTriggerEvent(uint16_t const Index) const
//   {
//      return( GetData<vdl_teDiaglogAgeingCycle>(Index, m_DtcDefinitionTable[Index].m_eAgeingTrigger));
//   };

//   // GetTestFrequency
//   uint8_t GetTestFrequency(uint16_t const Index) const
//   {
//      return( GetData<uint8_t>(Index, m_DtcDefinitionTable[Index].m_U8TestFrequency));
//   };

//   // GetBlockingList
//   const uint32_t* ptrGetBlockList(uint16_t const Index) const
//   {
//      if(DIAGLOG_MAX_BLOCKDTCLIST > 0)
//      {
//         return( GetData<const uint32_t*>(Index, &(m_DtcDefinitionTable[Index].m_u32BlockingDTCList[0])));
//      }
//      else
//      {
//         return NULL;
//      }
//   };

//   // GetBlockingMode
//   uint32_t GetBlockingMode(uint16_t const Index) const
//   {
//      return( GetData<uint32_t>(Index, m_DtcDefinitionTable[Index].m_u32DTCBlockingMode));
//   };

//   // GetAppId
//   uint32_t GetAppId(uint16_t const Index) const
//   {
//      return( GetData<uint32_t>(Index, m_DtcDefinitionTable[Index].m_u32AppID));
//   };

//   // GetExtData
//   const uint8_t* ptrGetExtData(uint16_t const Index) const
//   {
//      if(DIAGLOG_MAX_EXTENDED_RECORDS_SUPPORTED > 0)
//      {
//         return( GetData<const uint8_t*>(Index, &(m_DtcDefinitionTable[Index].m_extendedDataRecords[0])));
//      }
//      else
//      {
//         return NULL;
//      }
//      /*
//      if(Index < m_iDtcDefinitionTableSize)
//      {
//         return &(m_DtcDefinitionTable[Index].m_extendedDataRecords[0]);
//      }
//      else
//      {
//         et_vErrmemStringNormal( TR_COMP_DIAGNOSIS, "DIAGLOG Get Data Index %x failed Size=%d",Index,m_iDtcDefinitionTableSize);
//         NORMAL_M_ASSERT_ALWAYS();
//         return NULL;
//      }
//      */
//   };
//   // GetSnapShotData
//   const uint8_t* ptrGetSnapShotData(uint16_t const Index) const
//   {
//      if(DIAGLOG_MAX_EXTENDED_RECORDS_SUPPORTED > 0)
//      {
//         return( GetData<const uint8_t*>(Index, &(m_DtcDefinitionTable[Index].m_snapshotDataRecords[0])));
//      }
//      else
//      {
//         return NULL;
//      }
//   };


private:

//   template <typename T>
//   bool GetData(const uint16_t Index, T& DestData, const T SourceData)
//   {
//      if(Index < m_iDtcDefinitionTableSize)
//      {
//         DestData = SourceData;
//         return true;
//      }
//      else
//      {
////         et_vErrmemStringNormal( TR_COMP_DIAGNOSIS, "DIAGLOG Get Data Index %x failed Size=%d",Index,m_iDtcDefinitionTableSize);
//         return false;
//      }
//   }


   template<typename T>
   T GetData( const uint16_t Index, const T SourceData )   const
   {
      if( Index < mpConfigTable->size() /*m_iDtcDefinitionTableSize*/ )
      {
         return SourceData;
      }
      else
      {
//         et_vErrmemStringNormal( TR_COMP_DIAGNOSIS, "DIAGLOG Get Data Index %x failed Size=%d",Index,m_iDtcDefinitionTableSize);

//         NORMAL_M_ASSERT_ALWAYS();
         return (T) 0;
      }
   }

protected:
   std::shared_ptr<std::vector<IEventRecordData>> mpConfigTable;
//   const trReportRecordData*  m_DtcDefinitionTable;
//   const int                  m_iDtcDefinitionTableSize;
};

}

}

#endif // VD_DIAGLOG_INCLUDEGUARD_vd_diaglog_report_record_const_data
