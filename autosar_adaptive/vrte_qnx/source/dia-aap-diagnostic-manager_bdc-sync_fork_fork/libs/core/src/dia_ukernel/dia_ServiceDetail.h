/*!
 * \file
 *
 * \brief     contains helper classes for debugging UDS message
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_SERVICE_DETAIL_H_INCLUDED
#define DIA_UCORE_SERVICE_DETAIL_H_INCLUDED
// project headers
#include <dia_core.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

struct ServiceDetailItem
{
   bool        hasSubFunction { false };
   std::string Mnemonic { "---" };
};

class ServiceDetail
{
public:
   ServiceDetail()
   {
   }

   ~ServiceDetail() = default;

   /// @brief This function returns Mnemonic of NRC if f_NRC is found, else returns m_MnemonicNotFound
   /// @param[in] f_NRC is an identifier for negative response code 
   std::string const& getNRCMnemonic( uint8_t const f_NRC ) const
   {
      auto const itFoundItem = m_MnemonicMap_NRC.find( f_NRC );

      if( m_MnemonicMap_NRC.end() != itFoundItem )
      {
         return itFoundItem->second;
      }

      return m_MnemonicNotFound;
   }
 
   /// @brief This function returns Mnemonic of SID if f_SID is found, else returns m_MnemonicNotFound.
   /// @param[in] f_SID is an identifier for a particular service 
   std::string const& getSIDMnemonic( uint8_t const f_SID ) const
   {
      auto const itFoundItem = m_ServiceDetailMap_Svc.find( f_SID );

      if( m_ServiceDetailMap_Svc.end() != itFoundItem )
      {
         return itFoundItem->second.Mnemonic;
      }

      return m_MnemonicNotFound;
   }

   /// @brief This function returns Service detail item with SID if f_SID is found else returns m_ServiceDetailItemNotFound
   /// @param[in] f_SID is an identifier for a particular service 
   ServiceDetailItem const& getServiceDetailItem( uint8_t const f_SID ) const
   {
      auto const itFoundItem = m_ServiceDetailMap_Svc.find( f_SID );

      if( m_ServiceDetailMap_Svc.end() != itFoundItem )
      {
         return itFoundItem->second;
      }

      return m_ServiceDetailItemNotFound;
   }

private:
   //! stores service details based on SIDs
   static std::map<uint8_t, ServiceDetailItem> m_ServiceDetailMap_Svc; 
   //! stores mnemonic string that describes the NRCs
   static std::map<uint8_t, std::string>       m_MnemonicMap_NRC;
   //! string which is used when mnemonic is not found in the m_MnemonicMap_NRC or m_ServiceDetailMap_Svc
   static std::string                          m_MnemonicNotFound;
   //! provides service detail item when the item is not found in the m_ServiceDetailMap_Svc
   static ServiceDetailItem                    m_ServiceDetailItemNotFound;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_SERVICE_DETAIL_H_INCLUDED
