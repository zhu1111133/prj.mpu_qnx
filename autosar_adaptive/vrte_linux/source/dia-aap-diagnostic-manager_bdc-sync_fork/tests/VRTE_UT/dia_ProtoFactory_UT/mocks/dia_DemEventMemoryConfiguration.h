/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_VRTE_UT
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DEM_EVENT_MEMORY_CONFIGURATION_H_INCLUDED
#define DIA_PLUGIN_DEM_EVENT_MEMORY_CONFIGURATION_H_INCLUDED

#include <dia_core.h>
#include <dia_DemEventRecordData.h>
#include <vector>
#include <memory>

namespace dia {
namespace dem {

// Default EventMemory initialization values
constexpr char                                DEFAULT_EV_MEMORY_NAME_VALUE[]                                 = "";                                              //!< Name of the EventMemory
constexpr uint16_t                            DEFAULT_EV_MEMORY_UDS_MEMORY_ID_VALUE                          = 0xFFFFU;                                         //!< UDS Memory ID
constexpr uint8_t                             DEFAULT_EV_MEMORY_PROTOCOL_ID_VALUE                            = 0xFFU;                                           //!<
constexpr uint8_t                             DEFAULT_EV_MEMORY_STATUS_AVAILABILITY_MASK_VALUE               = 0xFFU;                                           //!<
constexpr char                                DEFAULT_EV_MEMORY_FILENAME_VALUE[]                             = "";                                              //!<
constexpr uint16_t                            DEFAULT_EV_MEMROY_MAX_NUMBER_OF_SNAPSHOT_DATA_PER_RECORD_VALUE = 10U;                                             //!< Number of SnapshotData stored for a EventRecord (can be reduced within each EventRecord)
constexpr eTypeOfSnapshotDataRecordNumeration DEFAULT_EV_MEMORY_TYPE_OF_SNAPSHOT_DATA_RECORD_NUMERATION      = eTypeOfSnapshotDataRecordNumeration::CALCULATED; //!< Method used to determine SnapshotData record number


struct EventMemoryConfigurationData
{
   //! Constructor
   EventMemoryConfigurationData( std::string f_MemoryName, uint16_t f_UdsMemoryID, uint8_t f_ProtocolID, uint8_t f_StatusAvailabilityMask,
                                 std::vector<EventRecordData> const & f_pEventRecordData,
                                 std::string f_FileName                                                   = DEFAULT_EV_MEMORY_FILENAME_VALUE,
                                 uint16_t const f_MaxNumberOfSnapshotDataPerEventRecord                   = DEFAULT_EV_MEMROY_MAX_NUMBER_OF_SNAPSHOT_DATA_PER_RECORD_VALUE,
                                 eTypeOfSnapshotDataRecordNumeration f_TypeOfSnapshotDataRecordNumeration = DEFAULT_EV_MEMORY_TYPE_OF_SNAPSHOT_DATA_RECORD_NUMERATION )
      : m_MemoryName( f_MemoryName ),
        m_UdsMemoryID( f_UdsMemoryID ),
        m_ProtocolID( f_ProtocolID ),
        m_StatusAvailabilityMask( f_StatusAvailabilityMask ),
        m_EventRecordData( f_pEventRecordData ),
        m_FileName( f_FileName ),
        m_MaxNumberOfSnapshotDataPerEventRecord( f_MaxNumberOfSnapshotDataPerEventRecord ),
        m_TypeOfSnapshotDataRecordNumeration( f_TypeOfSnapshotDataRecordNumeration )
   {
   }

   std::string const                   m_MemoryName                            = DEFAULT_EV_MEMORY_NAME_VALUE;                                   //!< Name of the Memory
   uint16_t const                      m_UdsMemoryID                           = DEFAULT_EV_MEMORY_UDS_MEMORY_ID_VALUE;                          //!< Unique Memory ID for Read/Clear Request
   uint8_t const                       m_ProtocolID                            = DEFAULT_EV_MEMORY_PROTOCOL_ID_VALUE;                            //!< Report Protocol ID
   uint8_t const                       m_StatusAvailabilityMask                = DEFAULT_EV_MEMORY_STATUS_AVAILABILITY_MASK_VALUE;               //!< Status Flags which have to be supported
   std::vector<EventRecordData>        m_EventRecordData                       = { };                                                            //!< EventRecordData Struct vector
   std::string                         m_FileName                              = DEFAULT_EV_MEMORY_FILENAME_VALUE;                               //!< File destination + name for storing //TODO: unused currently
   uint16_t                            m_MaxNumberOfSnapshotDataPerEventRecord = DEFAULT_EV_MEMROY_MAX_NUMBER_OF_SNAPSHOT_DATA_PER_RECORD_VALUE; //!< Number of Snapshot Data per EventRecord
   eTypeOfSnapshotDataRecordNumeration m_TypeOfSnapshotDataRecordNumeration    = DEFAULT_EV_MEMORY_TYPE_OF_SNAPSHOT_DATA_RECORD_NUMERATION;      //!< Method used to determine the Snapshot Record number (CALCULATED or CONFIGURED)
};

class EventMemoryConfiguration
{
public:
   EventMemoryConfiguration(const std::shared_ptr<EventMemoryConfigurationData> cfgData) : mpData{cfgData} {}
   virtual ~EventMemoryConfiguration() {}

   std::string getName() const { return mpData ? mpData->m_MemoryName : ""; }
   uint16_t    getUdsMemoryID() const { return mpData ? mpData->m_UdsMemoryID : 0xFFFF; }
   uint8_t     getProtocolID() const { return mpData ? mpData->m_ProtocolID : 0xFF; }
   uint8_t     getStatusAvailabilityMask() const { return mpData ? mpData->m_StatusAvailabilityMask : 0xFF; }
   std::string getFileName() const { return mpData ? mpData->m_FileName : ""; }

   const std::shared_ptr<EventMemoryConfigurationData> mpData{ nullptr };
};

} // namespace dem
} // namespace dia

#endif
