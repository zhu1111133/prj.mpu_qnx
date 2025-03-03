/*!
 * \file
 *
 * \brief      Snapshot Data Collection Strategy -- concrete implementation VRTE
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    src
 *
 * \copyright  (c) 2020-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_DEM_SNAPSHOT_DATA_COLLECTION_STRATEGY_VRTE_H_INCLUDED
#define DIA_DEM_SNAPSHOT_DATA_COLLECTION_STRATEGY_VRTE_H_INCLUDED

// C++ standard library headers
#include <condition_variable>
#include <map>
#include <memory>
#include <queue>
#include <set>

// project headers
#include <dia_core.h>
#include <dia_DemSnapshotDataCollectionStrategy.h>
#include <dia_Message.h>
#include <dia_MessageBuffer.h>
#include <dia_MultipleReadDataByIDHandler.h>


namespace dia {

namespace dem {

class EventRecord;
class ServiceAccessInfo;

//! Singleton Class will be part of uCore soon ( \todo remove afterwards)
//! Ensure we have only a single instance of the object. Lifetime is tracked via c++ memory management.
template<typename T>
class Singleton
{
public:
   //! Get pointer to the object, if it does not exist we will create an object.
   static T* getInstance()
   {
      DIA_DBG_TR_INF( "Singleton: getInstance" );
      static auto& instance = []( ) -> T&
                              {
                                 m_instance = std::make_unique<T>();
                                 DIA_DBG_TR_INF( "Singleton: getInstance new created." );
                                 m_instance->setup();

                                 return *m_instance;
                              }
                                 ();

      return &( instance );
   }

   //! Delete the old object and create a new one.
   static void resetInstance() noexcept
   {
      m_instance->tearDown();
      m_instance.reset( nullptr );
      DIA_DBG_TR_INF( "Singleton: reset to nullptr" );
      m_instance = std::make_unique<T>();
      m_instance->setup();
      DIA_DBG_TR_INF( "Singleton: new created" );
   }

   //! Shall not be used. Only to be backward compatible
   static void deleteInstance() noexcept
   {
      DIA_TR_INF( "Singleton deleted ... shall not be called by the user." );
   }

private:
   static std::unique_ptr<T> m_instance;  //!< Instance of this object
};
template<typename T>
std::unique_ptr<T> Singleton<T>::m_instance;


// ----------------------------------------------------------------------------


class SnapshotDataCollectionStrategyVRTE
   : public SnapshotDataCollectionStrategy,
     public Singleton<SnapshotDataCollectionStrategyVRTE>
{
   //! Singleton can create this Manager
   friend Singleton;

public:
   ~SnapshotDataCollectionStrategyVRTE() noexcept override;

   //! Prevent copy and assign operation
   SnapshotDataCollectionStrategyVRTE( const SnapshotDataCollectionStrategyVRTE& ) = delete;

   SnapshotDataCollectionStrategyVRTE& operator=( const SnapshotDataCollectionStrategyVRTE ) = delete;

   //! Will be called if we shall collect all information. What happends if several triggers occurs before response is handled.
   //!
   //! \param[in] f_EventRecord
   //! \param[in,out] f_pRecords
   tDiaResult collectSnapshotData( EventRecord const& f_EventRecord, std::list<std::shared_ptr<SnapshotDataRecord>>& f_pRecords ) override;

private:

   //! Add callback function which will be called from this Strategy if all data are available (provided by MultipleDidHandler).
   tDiaResult setup();

   //! Clear all members (especially static ones) of this object.
   tDiaResult tearDown();

   //! Check if we have an element in the queue and process if we are not busy.
   tDiaResult handleQueue();

   //! Callback method which will be called as a response method.
   //! Currently we will store all information we got back from DID handler even if their is information missing.
   //! Q: How to handle timeouts on collecting information for a snapshot?
   //!      --> Trigger occurred like an error
   //!      --> Request via MultiDidHandler
   //!      --> Not all Did values are received
   //!      --> Store parts or only store if ALL information is received
   //!
   //! \TODO: Since this is project specific this MUST be checked before moving into business.
   static tDiaResult onMultipleDidResponseMethod( engine::MultipleReadDataByIDHandler& f_Handler, std::shared_ptr<ukernel::Message>& f_spMsg );

   //! Create a set of DIDs used within the MultipleDidHandler.
   //!
   //! \param[in] f_pRecords
   //! \param[out] f_DidSet -- set will be cleared before we add new values inside
   tDiaResult fillDidsIntoSet( std::list<std::shared_ptr<SnapshotDataRecord>> const& f_pRecords, std::set<uint16_t>& f_DidSet );

   //! Create a message for the DID request via MultipleDidHandler
   //!
   //! \param[in] f_DidSet -- DIDs we want the values for
   tDiaResult createAndHandleMsgFromDIDs( std::set<uint16_t> const& f_DidSet ) const;

   //! Load response lengths of all DIDs referenced by snapshot data
   static tDiaResult loadDidLengths();

   static void fillPaddingValue( std::unique_ptr<SnapshotData>& );

public:
   //! Constructor
   SnapshotDataCollectionStrategyVRTE();

private:
   std::string const                                                                                m_CustomResponseMethodName { "SnapshotDataCollectionStrategyVRTE_ResponseMethod" }; //!< Name of the response method used for callback
   static std::unique_ptr<engine::MultipleReadDataByIDHandler>                                      m_upMultipleReadDataByIDHandler;                                                    //!< Pointer to MultiDidHandler
   static size_t                                                                                    m_DidListSize;                                                                      //!< Size of the did set passed to request
   static bool                                                                                      m_SetupIsDone;                                                                      //!< Used to check if we need to call setup
   static bool                                                                                      m_Processing;                                                                       //!< Used to check if we currently processing a request
   static std::queue<std::pair<EventRecord const&, std::list<std::shared_ptr<SnapshotDataRecord>>>> m_Queue;                                                                            //!< Queue where we hold new request
   static std::map<uint16_t, uint32_t>                                                              m_didResponseLengths;                                                               //!< Response lengths of dids
   static bool                                                                                      m_isDidLengthLoaded;                                                                //!< Used to check if lengths of dids are loaded
};

/*std::shared_ptr<SnapshotDataCollectionStrategyVRTE>*/ SnapshotDataCollectionStrategyVRTE* getInstanceOfSnapshotDataCollectionStrategyVRTE();
void releaseInstanceOfSnapshotDataCollectionStrategyVRTE();

} // namespace dem

} // namespace dia

#endif // DIA_DEM_SNAPSHOT_DATA_COLLECTION_STRATEGY_VRTE_H_INCLUDED
