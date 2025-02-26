/*!
 * \file       dia_ROECollectionStrategyDID.h
 *
 * \brief      Base class for all ROE DID collection strategies
 *
 * \details    Base class for all ROE DID collection strategies
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_ROE_COLLECTION_STRATEGY_DID_H_INCLUDED
#define DIA_COREPLUGIN_ROE_COLLECTION_STRATEGY_DID_H_INCLUDED

#include <functional>

#include <dia_core.h>

namespace dia {

namespace roe {

class ROECollectionStrategyDID
{
public:
   class ROECollectionStrategyDIDItem
   {
public:
      ROECollectionStrategyDIDItem()
         : m_did{ 0U },
           m_didData{}
      {
      }

      ROECollectionStrategyDIDItem( uint16_t f_did, std::vector<uint8_t>&& f_data )
         : m_did{ f_did },
           m_didData{ std::move( f_data ) }
      {
      }

      //! get the did
      uint16_t getDID() const
      {
         return m_did;
      }

      //! set the did
      void setDID( uint16_t f_did )
      {
         m_did = f_did;
      }

      //! set the data of the did
      void setDIDData( std::vector<uint8_t>&& f_data )
      {
         m_didData = std::move( f_data );
      }

      //! get rvalue-ref to the did data
      std::vector<uint8_t> && releaseData()
      {
         return std::move( m_didData );
      }

      //! preallocate space for the did data
      void reserveData( size_t f_reserveSize )
      {
         m_didData.reserve( f_reserveSize );
      }

      //! add one byte to the did data
      void addDataByte( uint8_t f_byte )
      {
         m_didData.push_back( f_byte );
      }

private:
      uint16_t             m_did;     //!< DID (DataIdentifier)
      std::vector<uint8_t> m_didData; //!< byte array (data of the DID)
   };

   ROECollectionStrategyDID() = default;

   virtual ~ROECollectionStrategyDID() = default;

   //! copy constructor no implementation
   ROECollectionStrategyDID( const ROECollectionStrategyDID& ) = delete;

   //! assignment operator no implementation
   ROECollectionStrategyDID& operator=( const ROECollectionStrategyDID& ) = delete;

   //! move constructor no implementation
   ROECollectionStrategyDID( ROECollectionStrategyDID&& ) = delete;

   //! move assignment operator no implementation
   ROECollectionStrategyDID& operator=( ROECollectionStrategyDID&& ) = delete;

   //! setup the strategy
   virtual tDiaResult setup() = 0;

   //! tearDown the strategy
   virtual tDiaResult tearDown() = 0;

   //! start the collection process of DIDs data async
   virtual tDiaResult collectDIDsAsync( std::vector<uint16_t>&& f_didsToQuery ) = 0;

protected:
   //! called by the concreet strategy to forward the result
   static void onResponseReady( std::vector<ROECollectionStrategyDIDItem>&& f_items );
};

} //roe

} //dia

#endif
