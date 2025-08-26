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
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DEM_TYPES_H_INCLUDED
#define DIA_PLUGIN_DEM_TYPES_H_INCLUDED
// project headers

// 3rd library headers

// C++ standard library headers
#include <cstdint>
#include <string>


namespace dia {

namespace dem {

typedef uint32_t   ITC;
typedef uint32_t   DTC;

//typedef union
//{
//   struct
//   {
//      uint32_t m_bIsFailedInPreviousIgnCycle:1;     // 00000001 status FLAG - Failed in previous cycle
//      uint32_t m_bIsPassedInCurrentIgnCycle:1;      // 00000002 status FLAG - Passed in current cycle
//      uint32_t m_bIsFailedInCurrentIgnCycle:1;      // 00000004 status FLAG - Failed in current cycle
//      uint32_t m_bIsActive:1;                       // 00000008 status FLAG - DTC currently failed
//      uint32_t m_bIsHistory:1;                      // 00000010 status FLAG - DTC verfied/confirmed
//      uint32_t m_bIsCalibrationDTCEnabled:1;        // 00000020 status FLAG - is logging enabled via EOL?
//      uint32_t m_bIsFailedSinceDTCCleared:1;        // 00000040 status FLAG - Failed once since last clear command
//      uint32_t m_bIsNotPassedSinceDTCCleared:1;     // 00000080 status FLAG - not passed since last clear command
//      uint32_t m_bIsPassedSinceCurrentPowerUp:1;    // 00000100 status FLAG - Passed once this Powercycle
//      uint32_t m_bIsNotPassedSinceCurrentPowerUp:1; // 00000200 status FLAG - no Passed received this Powercycle
//      uint32_t m_bIsFailedInCurrentPowerCycle:1;    // 00000400 status FLAG - Failed once this Powercycle
//      uint32_t m_bIsNotCompleteThisOperationCycle:1;// 00000800 status FLAG - no Passed or Failed this Operation Cycle
//      uint32_t m_bIsNotCompleteSinceLastClear:1;    // 00001000 status FLAG - no Passed or Failed since last clear command
//      uint32_t m_bIsPassedSinceDTCCleared:1;        // 00002000 status FLAG - Passed once since last clear command
//      uint32_t m_bIsDTCControlEnabled:1;            // 00004000 status FLAG - is logging enabled via Control? // NOT USED
//      uint32_t m_bIsDTCReadByCalibrationEnabled:1;  // 00008000 status FLAG - is read enable by calibration, this one will be fully unsed, but not read out
//   } sStatus;
//
//   uint32_t u32Status;
//
//} EventRecordStatus; //tuRecordStatus;
//
//typedef union
//{
//   // define bit fields
//   struct
//   {
//      uint8_t m_bTestFailed:1;                      // 0b01 true if "DTC is current"
//      uint8_t m_bTestFailedThisOperationCycle:1;    // 0b02 true if "DTC is/was current in this operationcycle"
//      uint8_t m_bPendingDTC:1;                      // 0b04 same as m_bConfirmedDTC
//      uint8_t m_bConfirmedDTC:1;                    // 0b08 true if "DTC is history"
//      uint8_t m_bTestNotCompleteSinceLastClear:1;   // 0b10 true if "Test not passed/failed since DTC cleared"
//      uint8_t m_bTestFailedSinceLastClear:1;        // 0b20 true if "test failed since DTC have been cleared"
//      uint8_t m_bNotCompletedThisCycle:1;           // 0b40 true if "Test not passed/failed since Power Up"
//      uint8_t m_bWarningIndicator:1;                // 0b80
//   } sStatus;
//
//   uint8_t mStatus;
//
//} EventStatusUDS;
//

// data structure for report record config
struct ReadResult //vdl_tsDiaglogReadReport
{
   DTC     m_DTC { 0U };
   ITC     m_ITC { 0U };
   uint8_t m_status { 0U };
   int8_t  m_FDC { 0 };
};


//! Define different System Cycle States
enum class DiaglogSystemState : uint8_t
{
   DIAGLOG_EVENT_IGNITION_CYCLE_START = 0U,
   DIAGLOG_EVENT_IGNITION_CYCLE_END,
   DIAGLOG_EVENT_OPERATION_CYCLE_START,
   DIAGLOG_EVENT_OPERATION_CYCLE_END,
   DIAGLOG_EVENT_ACC_CYCLE_START,
   DIAGLOG_EVENT_ACC_CYCLE_END,
   DIAGLOG_EVENT_CRANK_CYCLE_START,
   DIAGLOG_EVENT_CRANK_CYCLE_END
};

enum class eTriggerDataCapture : uint8_t
{
   ON_CONFIRMED = 0U,               //!< Confirm Bit for Diagnostic Event is set
   ON_FDC_THRESHOLD,                //!< Diagnostic Event's FDC (Fault Detection Counter) threshold is reached
   ON_PENDING,                      //!< Pending Bit for Diagnostic Event result is set
   ON_FAILED,                       //!< Failed Bit for Diagnostic Event is set
   CUSTOM,                          //!< Custom Bit Mask
   ON_FAILED_THIS_OPERATION_CYCLE   //!< Failed this OperationCycle Bit for Diagnostic Event is set
};

//! Types of methods to determine the Snapshot Record number
enum class eTypeOfSnapshotDataRecordNumeration : uint8_t
{
   CALCULATED = 0U,
   CONFIGURED
};

//! This enumeration controls whether the aging and displacement mechanism
//! shall be applied to the "TestFailedSinceLastClear" status bit.
//! AGING_AND_DISPLACEMENT: The "TestFailedSinceLastClear" status bit is reset to 0, if aging or displacement applies.
//! NORMAL: Aging and displacement has no impact on the "TestFailedSinceLastClear" status bit.
enum class eDiagnosticStatusBitHandlingTestFailedSinceLastClear : uint8_t
{
   AGING_AND_DISPLACEMENT = 0U,
   NORMAL
};

//! Types of DataElement as whether data is provided by external application or by internal DEM
enum class eDataElementType : uint8_t
{
   External = 0U,
   DEM_AGINGCTR_DOWNCNT,
   DEM_AGINGCTR_UPCNT,
   DEM_OCCCTR,
   DEM_CURRENT_FDC
};

//! Structure of Diagnostic Parameter
struct DiagnosticParameter
{
   uint32_t         m_BitOffset { 0U };                               //!< BitOffset of DiagnosticParameter
   uint32_t         m_MaxNumberOfElements { 0U };                     //!< Maximum number of elements
   uint8_t          m_BaseType_Size { 0U };                           //!< Base type size of related DataElement
   uint8_t          m_ArraySizeSemantics { 0U };                      //!< Meaning of the value of the array size
   std::string      m_BaseType_Name { "" };                           //!< Base type name of related DataElement
   std::string      m_Name { "" };                                    //!< Name of the related DataElement
   eDataElementType m_DataElementType { eDataElementType::External }; //!< Type of the related DataElement
};

} // namespace dem

} // namespace dia

#endif // DIA_PLUGIN_DEM_TYPES_H_INCLUDED
