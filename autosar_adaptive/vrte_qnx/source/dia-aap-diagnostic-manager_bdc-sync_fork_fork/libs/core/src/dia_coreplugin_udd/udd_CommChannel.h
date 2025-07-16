/*!
 * \file
 *
 * \brief      Unified Diagnostics Driver / Universal Diagnostic Driver (complex device driver) wrapper
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_udd
 *
 * \copyright  (c) 2011-2020 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_CORPLUGIN_UDD_UDD_COMMUNICATION_CHANNEL_H_INCLUDED
#define DIA_CORPLUGIN_UDD_UDD_COMMUNICATION_CHANNEL_H_INCLUDED

#include <dia_core.h>

#include "udd.h"
#include "udd_IDriver.h"
#include <list>
#include <map>

namespace dia {

namespace udd {

class ICommChannelListener;

class CommChannel
   : public ukernel::ObjectWithUID,
     public udd_IDriverImpl
{
   CommChannel() = delete;

public:
   //! return the unique channel identifier
   UID const& getChannelUID() const
   {
      return m_channelUid;
   }

   //! return the unique list identifier
   std::list<UID> const& getObservedUids() const
   {
      return m_uidRep;
   }

   //    //! return the type of communication channel
   //    eCommChannelType getType ( void ) const { return mType; }
   //    //! return the protocol for communicating via this channel
   //    eCommProtocol getProtocol ( void ) const { return m_protocol; }

   //!
   //   virtual tDiaResult addServiceProvider ( udd udd_UIDnnelUID, udd_CommChannelListener* pServiceProvider );
   virtual tDiaResult addController( UID const f_channelUid, std::shared_ptr<ICommChannelListener> f_spController );

   //!
   //!
   //! \param[in] f_channelUid -- UID to identify the controller which should be returned if exists.
   virtual std::shared_ptr<ICommChannelListener> const getController( UID const f_channelUid );

protected:
   //! class constructor
   //!
   //! \param[in] f_Name -- Name of the object (used for UID generation)
   //! \param[in] f_channelUid -- UID of this new Channel
   //!
   CommChannel( std::string const& f_Name, UID f_channelUid /*eCommChannelType cid, eCommProtocol pid*/ );

   //! class constructor
   CommChannel( std::string const& f_Name, std::list<UID>& f_UidList /*eCommChannelType cid, eCommProtocol pid*/ );

   //! class destructor
   ~CommChannel() override;

private:
   //    //! class variable used for generating unique channel IDs
   //    static uint32_t mSerial;
   //! unique channel identifier
   UID m_channelUid;

   //! unique identifier Repo
   std::list<UID> m_uidRep;
   //   //! repository of registered listeners
   //   std::map<UID,udd_CommChannelListener*> mServiceProviderRep;
   //   //! repository of registered listeners
   std::map<UID, std::shared_ptr<ICommChannelListener>> m_controllerRep;

   //    //! channel type
   //    eCommChannelType mType;
   //    //! protocol
   //    eCommProtocol m_protocol;
   //    udd_ChannelInfo* mChannelInfo;
};

} // namespace udd

} // namespace dia

#endif // DIA_CORPLUGIN_UDD_UDD_COMMUNICATION_CHANNEL_H_INCLUDED
