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
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_SERVICE_DETAIL_H_INCLUDED
#define DIA_UCORE_SERVICE_DETAIL_H_INCLUDED

#include <dia_core.h>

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

   std::string const& getNRCMnemonic( uint8_t const f_NRC ) const
   {
      auto const itFoundItem = m_MnemonicMap_NRC.find( f_NRC );

      if( m_MnemonicMap_NRC.end() != itFoundItem )
      {
         return itFoundItem->second;
      }

      return m_MnemonicNotFound;
   }

   std::string const& getSIDMnemonic( uint8_t const f_SID ) const
   {
      auto const itFoundItem = m_ServiceDetailMap_Svc.find( f_SID );

      if( m_ServiceDetailMap_Svc.end() != itFoundItem )
      {
         return itFoundItem->second.Mnemonic;
      }

      return m_MnemonicNotFound;
   }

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
   //!
   static std::map<uint8_t, ServiceDetailItem> m_ServiceDetailMap_Svc;
   static std::map<uint8_t, std::string>       m_MnemonicMap_NRC;
   static std::string                          m_MnemonicNotFound;
   static ServiceDetailItem                    m_ServiceDetailItemNotFound;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_SERVICE_DETAIL_H_INCLUDED
