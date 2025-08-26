/*!
 * \file
 *
 * \brief      Configuration Class for EventMemory
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DEM_EVENT_MEMORY_CONFIGURATION_H_INCLUDED
#define DIA_PLUGIN_DEM_EVENT_MEMORY_CONFIGURATION_H_INCLUDED

// C++ standard library headers
#include <vector>
#include <memory>
#include <string>

// 3rd library headers

// project headers
#include <dia_core.h>
#include <dia_DemEventRecordData.h>


namespace dia {

namespace dem {

class EventRecordConfiguration;

// Default EventMemory initialization values
constexpr char     DEFAULT_EV_MEMORY_NAME_VALUE[]                   = "";                                                                                       //!< Default Name of the EventMemory
constexpr uint16_t DEFAULT_EV_MEMORY_UDS_MEMORY_ID_VALUE            = 0xFFFFU;                                                                                  //!< Default Unique Memory ID
constexpr uint8_t  DEFAULT_EV_MEMORY_PROTOCOL_ID_VALUE              = 0xFFU;                                                                                    //!< Default Report Protocol ID
constexpr uint8_t  DEFAULT_EV_MEMORY_STATUS_AVAILABILITY_MASK_VALUE = 0xFFU;                                                                                    //!< Default Status Flags which have to be supported
constexpr char     DEFAULT_EV_MEMORY_FILENAME_VALUE[]               = "";                                                                                       //!< Default File destination + name for storing


class IEventMemoryConfigurationData
{
public:
   virtual std::string getMemoryName() const                              = 0;
   virtual uint16_t getUdsMemoryID() const                                = 0;
   virtual uint8_t getProtocolID() const                                  = 0;
   virtual uint8_t getStatusAvailabilityMask() const                      = 0;
   virtual std::vector<EventRecordData> const& getEventRecordData() const = 0;
   virtual std::string getFileName() const                                = 0;
};

//! Configuration Layout for Event Memory
//!
struct EventMemoryConfigurationData
   : public IEventMemoryConfigurationData
{
   //! Constructor
   EventMemoryConfigurationData( std::string f_MemoryName, uint16_t f_UdsMemoryID, uint8_t f_ProtocolID, uint8_t f_StatusAvailabilityMask,
                                 std::vector<EventRecordData> const& f_pEventRecordData,
                                 std::string f_FileName = DEFAULT_EV_MEMORY_FILENAME_VALUE )
      : IEventMemoryConfigurationData(),
        m_MemoryName( f_MemoryName ),
        m_UdsMemoryID( f_UdsMemoryID ),
        m_ProtocolID( f_ProtocolID ),
        m_StatusAvailabilityMask( f_StatusAvailabilityMask ),
        m_EventRecordData( f_pEventRecordData ),
        m_FileName( f_FileName )
   {
   }

   std::string const            m_MemoryName             = DEFAULT_EV_MEMORY_NAME_VALUE;                                                         //!< Name of the Memory
   uint16_t const               m_UdsMemoryID            = DEFAULT_EV_MEMORY_UDS_MEMORY_ID_VALUE;                                                //!< Unique Memory ID
   uint8_t const                m_ProtocolID             = DEFAULT_EV_MEMORY_PROTOCOL_ID_VALUE;                                                  //!< Report Protocol ID
   uint8_t const                m_StatusAvailabilityMask = DEFAULT_EV_MEMORY_STATUS_AVAILABILITY_MASK_VALUE;                                     //!< Status Flags which have to be supported
   std::vector<EventRecordData> m_EventRecordData        = {};                                                                                   //!< EventRecordData Struct vector
   std::string                  m_FileName               = DEFAULT_EV_MEMORY_FILENAME_VALUE;                                                     //!< File destination + name for storing //TODO: unused currently


   std::string getMemoryName() const override
   {
      return m_MemoryName;
   }

   uint16_t getUdsMemoryID() const override
   {
      return m_UdsMemoryID;
   }

   uint8_t getProtocolID() const override
   {
      return m_ProtocolID;
   }

   uint8_t getStatusAvailabilityMask() const override
   {
      return m_StatusAvailabilityMask;
   }

   std::vector<EventRecordData> const& getEventRecordData() const override
   {
      return m_EventRecordData;
   }

   std::string getFileName() const override
   {
      return m_FileName;
   }
};

//! Event Memory Configuration Base
//!
class EventMemoryConfiguration
{
public:
   EventMemoryConfiguration() = delete;

   //! Constructor
   //!
   //! \param[in] f_CfgData -- EventMemoryConfigurationData used for initialization
   EventMemoryConfiguration( const std::shared_ptr<EventMemoryConfigurationData> f_CfgData );

   virtual ~EventMemoryConfiguration()
   {
   }

   //! Get Name of EventMemoryConfiguration
   //!
   //! \return Name
   std::string getName() const;

   //! Get UDS Memory ID
   //!
   //! \return UDS Memory ID
   uint16_t getUdsMemoryID() const;

   //! Get Protocol ID
   //!
   //! \return Protocol ID
   uint8_t getProtocolID() const;

   //! Get Status Availability Mask
   //!
   //! \return Status Availability Mask
   uint8_t getStatusAvailabilityMask() const;

   //! Get Name of File for Configuration (currently not used)
   //!
   //! \return File for Configuration
   std::string getFileName() const;

   //! Get EventRecordConfig
   //!
   //! \return EventRecordConfiguration
   std::shared_ptr<std::vector<std::shared_ptr<dem::EventRecordConfiguration>>> getEventRecordConfiguration()
   {
      return m_spEventRecordConfig;
   }

protected:
   //! dem::EventRecordConfiguration data, will be filled with data inside constructor
   std::shared_ptr<std::vector<std::shared_ptr<dem::EventRecordConfiguration>>> m_spEventRecordConfig { nullptr };

private:
   std::string const            m_MemoryName             = DEFAULT_EV_MEMORY_NAME_VALUE;                                                         //!< Name of the Memory
   uint16_t const               m_UdsMemoryID            = DEFAULT_EV_MEMORY_UDS_MEMORY_ID_VALUE;                                                //!< Unique Memory ID for Read/Clear Request
   uint8_t const                m_ProtocolID             = DEFAULT_EV_MEMORY_PROTOCOL_ID_VALUE;                                                  //!< Report Protocol ID
   uint8_t const                m_StatusAvailabilityMask = DEFAULT_EV_MEMORY_STATUS_AVAILABILITY_MASK_VALUE;                                     //!< Status Flags which have to be supported
   std::vector<EventRecordData> m_EventRecordData        = {};                                                                                   //!< EventRecordData Struct vector
   std::string                  m_FileName               = DEFAULT_EV_MEMORY_FILENAME_VALUE;                                                     //!< File destination + name for storing //TODO: unused currently
};

} // namespace dem

} // namespace dia

#endif // DIA_PLUGIN_DEM_EVENT_MEMORY_CONFIGURATION_H_INCLUDED
