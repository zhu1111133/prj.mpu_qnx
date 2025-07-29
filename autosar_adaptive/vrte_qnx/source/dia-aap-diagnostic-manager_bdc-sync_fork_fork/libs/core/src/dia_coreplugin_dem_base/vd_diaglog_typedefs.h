/*!
 * \file
 *
 * \brief
 *
 * \details    DiagLog Typdef Definitions, this defines could be config dependend
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2012 Robert Bosch GmbH. All rights reserved.
 */

#ifndef VD_DIAGLOG_INCLUDEGUARD_vd_diaglog_typedefs
#define VD_DIAGLOG_INCLUDEGUARD_vd_diaglog_typedefs

//#ifndef VD_DIAGLOG_INCLUDEGUARD_vd_diaglog_typedefs_basic
//   #include <common/framework/vd_diaglog_typedefs_basic.h>
//#endif
//
//#ifndef VD_DIAGLOG_INCLUDEGUARD_vd_diaglog_configuration
//   #include <project/framework/vd_diaglog_configuration.h>
//#endif

//struct trReportRecordData
//{
//   uint16_t                             m_u16ITC;                     // ITC ID
//   uint32_t                             m_u32DTC;                     // DTC Id
//   vdl_teDiaglogReportType          m_eReportType;                // Report Typ
//   uint8_t                              m_u8Variant;                  // variant depending DTC
//   uint8_t                              m_u8Severity;                 // unused
//   uint32_t                             m_bWarningIndicator:1;        // unused
//   uint32_t                             m_bDTCEnabled:1;              // unused
//   uint32_t                             m_bCanClear:1;                // clearcommand allowed
//   uint32_t                             m_bAgeingAllowed:1;           // automatic clearing allowed
//   uint32_t                             m_bClearOnFirstPass:1;        // clear on first pass
//   uint32_t                             m_bClearOnStartup:1;          // clear on each startup
//   uint32_t                             m_bChangeWithoutDebounce:1;   // Test will directly switch to fail, but History only after debouncing Time
//   int32_t                             m_s32FailDelta;               // Fail debouncetime in [ms]
//   int32_t                             m_s32PassDelta;               // Pass debouncetime in [ms]
//   uint8_t                              m_u8MaxAge;                   // Agingvalue, number of cycles before automatic clearing
//   vdl_teDiaglogAgeingCycle         m_eAgeingTrigger;             // Ageingtrigger event
//   uint8_t                              m_U8TestFrequency;            // currently unused
//   uint32_t                             m_u32BlockingDTCList[DIAGLOG_MAX_BLOCKDTCLIST];      // List of DTC's which block this DTC
//   uint32_t                             m_u32DTCBlockingMode;         // Bitfield if blocked in special conditions
//   uint32_t                             m_u32AppID;                   // The CCA ID of the Application that is responsbile for reporting this DTC
//   uint8_t                              m_extendedDataRecords[DIAGLOG_MAX_EXTENDED_RECORDS_SUPPORTED];     // extended data record numbers
//   uint8_t                              m_snapshotDataRecords[DIAGLOG_MAX_SNAPSHOT_RECORDS_SUPPORTED];     // snapshot data record numbers
//};

struct tMemoryFactory
{
   uint8_t                     u8MemoryId;                   // unique Memory ID for Read/Clear Request
   vdl_teDiaglogReportProtocol eReportProtcol;               // Report Protocol
   uint8_t                     u8StatusAvailabilityMask;     // Status Flags which have to be supported
   const trReportRecordData*   pConstRecordDataArray;        // Pointer to ReporRecord Struct
   int                         iSizeOfRecordDataArray;       // Size of ReportRecord Struct
   const char*                 acMemoryFileName;             // File destination + name for Storeing
};


#endif // VD_DIAGLOG_INCLUDEGUARD_vd_diaglog_typedefs
