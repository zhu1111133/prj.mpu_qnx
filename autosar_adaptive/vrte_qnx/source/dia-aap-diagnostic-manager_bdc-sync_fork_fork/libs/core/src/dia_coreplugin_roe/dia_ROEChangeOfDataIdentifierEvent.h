/*!
 * \file       dia_ROEChangeOfDataIdentifierEvent.h
 *
 * \brief      ROEChangeOfDataIdentifierEvent class
 *
 * \details    class defining what is stored in the ROE internal cache/persistent object
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_ROE_CHANGE_OF_DATA_IDENTIFIER_EVENT_H_INCLUDED
#define DIA_COREPLUGIN_ROE_CHANGE_OF_DATA_IDENTIFIER_EVENT_H_INCLUDED

#include <dia_IPersistentObject.h>

#include <unordered_map>

#include "dia_ResponseOnEventTypes.h"

namespace dia {

namespace roe {

class ChangeOfDataIdentifierEvent
   : public persistence::IPersistentObject
{
public:
   ChangeOfDataIdentifierEvent()
      : persistence::IPersistentObject(),
        m_isEmpty( false ),
        m_did{ 0U },
        m_didData{},
        m_serviceToRespondToRecord{}
   {
   }

   ChangeOfDataIdentifierEvent( uint16_t f_did, uint8_t f_sid, std::vector<uint8_t>&& f_parameters )
      : persistence::IPersistentObject(),
        m_isEmpty( false ),
        m_did{ f_did },
        m_didData{},
        m_serviceToRespondToRecord{}
   {
      ResponseOnEventServiceToRespondToRecord record { f_sid, std::move( f_parameters ) };

      m_serviceToRespondToRecord = std::move( record );
   }

   virtual ~ChangeOfDataIdentifierEvent() = default;

   ChangeOfDataIdentifierEvent( const ChangeOfDataIdentifierEvent& f_other )
      : persistence::IPersistentObject(),
        m_isEmpty( f_other.m_isEmpty ),
        m_did{ f_other.m_did },
        m_didData{ f_other.m_didData },
        m_serviceToRespondToRecord{ f_other.m_serviceToRespondToRecord }
   {
   }

   ChangeOfDataIdentifierEvent& operator=( const ChangeOfDataIdentifierEvent& ) = default;

   ChangeOfDataIdentifierEvent( ChangeOfDataIdentifierEvent&& f_other ) noexcept
      : persistence::IPersistentObject(),
        m_isEmpty( f_other.m_isEmpty ),
        m_did{ f_other.m_did },
        m_didData{ std::move( f_other.m_didData ) },
        m_serviceToRespondToRecord{ std::move( f_other.m_serviceToRespondToRecord ) }
   {
   }

   ChangeOfDataIdentifierEvent& operator=( ChangeOfDataIdentifierEvent&& f_other ) noexcept
   {
      if( this == &f_other )
      {
         return *this;
      }

      m_isEmpty                  = f_other.m_isEmpty;
      m_did                      = f_other.m_did;
      m_didData                  = std::move( f_other.m_didData );
      m_serviceToRespondToRecord = std::move( f_other.m_serviceToRespondToRecord );

      return *this;
   }

   //! clear the STRT parameters
   void reset()
   {
      DIA_TR_SCOPE();
      m_serviceToRespondToRecord.reset();
   }

   //! is the event empty(has no cached data)
   bool isEmpty() const
   {
      return m_isEmpty;
   }

   //! set the empty flag
   void setIsEmpty( bool f_isEmpty )
   {
      m_isEmpty = f_isEmpty;
   }

   //! get the DID of the event
   uint16_t getDID() const
   {
      return m_did;
   }

   //! get the cached data of the event
   const std::vector<uint8_t>& getData() const
   {
      return m_didData;
   }

   //! set the cached data of the event
   void setData( std::vector<uint8_t>&& f_data )
   {
      m_didData = std::move( f_data );
   }

   //! get the STRT(serviceToRespondTo) of the event
   const ResponseOnEventServiceToRespondToRecord& getSTRT() const
   {
      return m_serviceToRespondToRecord;
   }

   // Deserialize the persistent data
   std::vector<uint8_t>::iterator load( std::vector<uint8_t>& f_source, std::vector<uint8_t>::iterator f_it ) override;

   // Serialize the persistent data
   void save( std::vector<uint8_t>& f_db ) override;

private:
   bool                                    m_isEmpty;                   //!< is this event empty(has no cached data)
   uint16_t                                m_did;                       //!< did of the event(monitored did)
   std::vector<uint8_t>                    m_didData;                   //!< cached data of the did
   ResponseOnEventServiceToRespondToRecord m_serviceToRespondToRecord;  //!< STRT(service to respond to)
};

class PostponedOnChangeDIDEvent final
{
public:
   static constexpr uint16_t CMaxAcceptedFailCountBeforeRemove = 3U;

   PostponedOnChangeDIDEvent()
      : m_DID{ 0U },
        m_TriggerFailCount{ 0U },
        m_STRT{}
   {
   }

   PostponedOnChangeDIDEvent( uint16_t f_did, ResponseOnEventServiceToRespondToRecord&& f_STRT )
      : m_DID{ f_did },
        m_TriggerFailCount{ 0U },
        m_STRT{ std::move( f_STRT ) }
   {
   }

   ~PostponedOnChangeDIDEvent() = default;

   PostponedOnChangeDIDEvent( const PostponedOnChangeDIDEvent& f_other )
      : m_DID{ f_other.m_DID },
        m_TriggerFailCount{ f_other.m_TriggerFailCount },
        m_STRT{ f_other.m_STRT }
   {
   }

   PostponedOnChangeDIDEvent& operator=( const PostponedOnChangeDIDEvent& ) = default;

   PostponedOnChangeDIDEvent( PostponedOnChangeDIDEvent&& f_other ) noexcept
      : m_DID{ f_other.m_DID },
        m_TriggerFailCount{ f_other.m_TriggerFailCount },
        m_STRT{ std::move( f_other.m_STRT ) }
   {
   }

   PostponedOnChangeDIDEvent& operator=( PostponedOnChangeDIDEvent&& f_other ) noexcept
   {
      if( this == &f_other )
      {
         return *this;
      }

      m_DID              = f_other.m_DID;
      m_TriggerFailCount = f_other.m_TriggerFailCount;
      m_STRT             = std::move( f_other.m_STRT );

      return *this;
   }

   //! get the did of this postponed event
   uint16_t getDID() const
   {
      return m_DID;
   }

   //! get the number of fail attempts at triggering the STRT of this postponed event
   uint16_t getTriggerFailCount() const
   {
      return m_TriggerFailCount;
   }

   //! get the STRT(service to respond to) of this postponed event
   ResponseOnEventServiceToRespondToRecord const& getSTRT() const
   {
      return m_STRT;
   }

   //! increment the fail counter
   //! \returns true if the fail counter >= CMaxAcceptedFailCountBeforeRemove false otherwise
   bool onTriggerOfSTRTFailed()
   {
      ++m_TriggerFailCount;

      return m_TriggerFailCount >= CMaxAcceptedFailCountBeforeRemove;
   }

private:
   uint16_t                                m_DID;              //!< did of the postponed event
   uint16_t                                m_TriggerFailCount; //!< number of fail attempts at triggering the STRT
   ResponseOnEventServiceToRespondToRecord m_STRT;             //!< the STRT(service to respond to) data
};

using ChangeOfDataIdentifierEventRepository = std::vector<ChangeOfDataIdentifierEvent>;
using ChangeOfDataIdentifierEventLookup     = std::unordered_map<uint16_t, size_t>;

} // namespace roe

} // namespace dia

#endif
