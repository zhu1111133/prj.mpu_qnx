/*!
 * \file       dia_ResponseOnEventTypes.h
 *
 * \brief      ROE Enums and shared types
 *
 * \details    ROE Enums and shared types
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_RESPONSE_ON_EVENT_TYPES_H_INCLUDED
#define DIA_COREPLUGIN_RESPONSE_ON_EVENT_TYPES_H_INCLUDED

#include <shared_mutex>

#include <dia_types.h>

namespace std {

//! TODO: remove this alias when migrating to c++17
// using shared_mutex = std::shared_timed_mutex;

}

namespace dia {

namespace roe {

using TesterSA       = uint16_t;
using TesterPriority = uint8_t;

enum class ESchedulerType : uint16_t
{
   DIDScheduler
   , DTCScheduler

   , Max
};

enum class EventWindowType : uint8_t
{
   // According to the "4.1 Known Limitations" section from Autosar_SWS_Diagnostics_specification.pdf:
   // the only values supported are infiniteTimeToResponse and powerWindowTime
   unknownWindowTime                  = 0x01U,
   infiniteTimeToResponse             = 0x02U,
   shortEventWindowTime               = 0x03U,
   mediumEventWindowTime              = 0x04U,
   longEventWindowTime                = 0x05U,
   powerWindowTime                    = 0x06U,
   ignitionWindowTime                 = 0x07U,
   manufacturerTriggerEventWindowTime = 0x08U,
};

enum class ResponseOnEventType: uint8_t // ISO 14229-1:2020 Table 140
{
   stopResponseOnEvent                         = 0x00U,
   onDTCStatusChange                           = 0x01U,
   ISOSAEReserved                              = 0x02U,
   onChangeOfDataIdentifier                    = 0x03U,
   reportActivatedEvents                       = 0x04U,
   startResponseOnEvent                        = 0x05U,
   clearResponseOnEvent                        = 0x06U,
   onComparisonOfValues                        = 0x07U,
   reportMostRecentDtcOnStatusChange           = 0x08U,
   reportDTCRecordInformationOnDtcStatusChange = 0x09U,
   //0A16 to 3F16 - ISOSAEReserved
};

class ResponseOnEventTypeWrapper
{
public:
   static constexpr uint8_t CTypeMask { 0b00111111U };
   static constexpr uint8_t CStorageStateMask { 0b01000000U };
   static constexpr uint8_t CSuppressPosRspMsgIndicationMask { 0b10000000U };

   ResponseOnEventTypeWrapper()
      : m_type( 0U )
   {
   }

   explicit ResponseOnEventTypeWrapper( uint8_t f_eventType )
      : m_type( f_eventType )
   {
   }

   ResponseOnEventType getType() const
   {
      return static_cast<ResponseOnEventType>( m_type & CTypeMask );
   }

   uint8_t getAsSubfunctionID() const
   {
      return m_type;
   }

   void setFromSubfunctionID( uint8_t f_type )
   {
      m_type = f_type;
   }

   bool getStorageState() const
   {
      return CStorageStateMask == ( m_type & CStorageStateMask );
   }

   bool getSuppressPosRspMsgIndicationBit() const
   {
      return CSuppressPosRspMsgIndicationMask == ( m_type & CSuppressPosRspMsgIndicationMask );
   }

private:
   uint8_t m_type; //!< subfunction byte
};

class ResponseOnEventServiceToRespondToRecord // ISO 14229-1:2020 Table 138
{
public:
   ResponseOnEventServiceToRespondToRecord()
      : m_sid{ 0U },
        m_parameters{}
   {
   }

   ResponseOnEventServiceToRespondToRecord( uint8_t f_sid, std::vector<uint8_t>&& f_parameters )
      : m_sid{ f_sid },
        m_parameters{ std::move( f_parameters ) }
   {
   }

   uint8_t getSID() const
   {
      return m_sid;
   }

   uint8_t getParameter( size_t f_index ) const
   {
      return m_parameters[f_index];
   }

   void setSID( uint8_t f_sid )
   {
      m_sid = f_sid;
   }

   void addParameter( uint8_t f_parameter )
   {
      m_parameters.push_back( f_parameter );
   }

   size_t getParametersCount() const
   {
      return m_parameters.size();
   }

   const std::vector<uint8_t>& getParameters() const
   {
      return m_parameters;
   }

   // set the cached STRT parameters
   void setParameters( std::vector<uint8_t>&& f_parameters )
   {
      m_parameters = std::move( f_parameters );
   }

   std::vector<uint8_t> && releaseParameters()
   {
      return std::move( m_parameters );
   }

   // clear the cached STRT parameters
   void reset()
   {
      m_parameters.clear();
   }

private:
   uint8_t              m_sid;        //!< service id
   std::vector<uint8_t> m_parameters; //!< cached parameters for the service
};

using TServiceToRespondToRecord = ResponseOnEventServiceToRespondToRecord;
using TEventTypeParameters      = std::vector<uint8_t>;
using TEventWindowTime          = uint8_t;

class ResponseOnEventEventRequest // ISO 14229-1:2020 Table 138
{
public:
   //! get the subfunction id
   uint8_t getSubfunctionID() const
   {
      return m_eventType.getAsSubfunctionID();
   }

   //! get the subfunction info for this request
   ResponseOnEventType getType() const
   {
      return m_eventType.getType();
   }

   //! get the storage state for this request
   bool getStorageState() const
   {
      return m_eventType.getStorageState();
   }

   //! get SPR bit for this request
   bool getSuppressPosRspMsgIndicationBit() const
   {
      return m_eventType.getSuppressPosRspMsgIndicationBit();
   }

   //! get the event time window for this request
   EventWindowType getEventWindowTime() const
   {
      return static_cast<EventWindowType>( m_eventWindowTime );
   }

   //! get the parameters bytes for this request
   const TEventTypeParameters& getEventTypeParameters() const
   {
      return m_eventTypeParameters;
   }

   //! get a parameter byte from this request at a given index
   uint8_t getEventTypeParameter( size_t f_index ) const
   {
      return m_eventTypeParameters[f_index];
   }

   //! get the service to respond to record for this request
   const TServiceToRespondToRecord& getSTRT() const
   {
      return m_serviceToRespondToRecord;
   }

   //! get the service to respond to record for this request
   TServiceToRespondToRecord& getSTRT()
   {
      return m_serviceToRespondToRecord;
   }

   //! get the source address of the reuester (client)
   TesterSA getRequesterTesterSA() const
   {
      return m_requestedBy;
   }

   //! get the priority of the reuester (client)
   TesterPriority getRequesterPriority() const
   {
      return m_requesterPriority;
   }

   //! set the source address of the reuester (client)
   void setRequesterTesterSA( TesterSA f_testerSA )
   {
      m_requestedBy = f_testerSA;
   }

   //! set the priority of the reuester (client)
   void setRequesterPriority( TesterPriority f_testerPriority )
   {
      m_requesterPriority = f_testerPriority;
   }

   //! set subfunction id
   void setSubfunctionID( uint8_t f_subfunctionID )
   {
      m_eventType.setFromSubfunctionID( f_subfunctionID );
   }

   //! set the event time window for this request
   void setEventWindowTime( TEventWindowTime f_eventWindowTime )
   {
      m_eventWindowTime = f_eventWindowTime;
   }

   //! add new event parameter byte for this request
   void addNewEventParameter( uint8_t f_parameter )
   {
      m_eventTypeParameters.push_back( f_parameter );
   }

   //! set the service to respond to record for this request
   void setSTRT( TServiceToRespondToRecord&& f_STRT )
   {
      m_serviceToRespondToRecord = std::move( f_STRT );
   }

private:
   TesterSA                   m_requestedBy { 0U };             //!< source address of the requester(client)
   TesterPriority             m_requesterPriority { 0U };       //!< priority of the requester(client)
   TEventWindowTime           m_eventWindowTime { 0U };         //!< event time window
   ResponseOnEventTypeWrapper m_eventType {};                   //!< subfunction
   TEventTypeParameters       m_eventTypeParameters {};         //!< parameters bytes
   TServiceToRespondToRecord  m_serviceToRespondToRecord {};    //!< service + parameters to be triggered when the event is riesed
};

} //roe

} //dia

#endif
