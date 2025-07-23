/*!
 * \file
 *
 * \brief      Configuration Item Data Element Part
 *
 * \details
 *
 * \component  UT
 *
 * \ingroup    dia_ukernel
 *
 * \copyright  (c) 2019 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef DIA_UKERNEL_CONFIGURATION_ITEM_DATA_H_INCLUDED
#define DIA_UKERNEL_CONFIGURATION_ITEM_DATA_H_INCLUDED

#include "dia_core.h"
#include "gmock/gmock.h"
#include "flatcfg/aradiagd_flatcfg_generated.h"
namespace dia {

namespace ukernel {

//! Data part of the configuration item object. This object can hold any data type and any number of attributes.
//!
//!
//template<typename T>
class ConfigurationItemDataMock
   : public MockDelegatee<ConfigurationItemDataMock>
{
public:
   static inline const char* GetMockName()
   {
      return "ConfigurationItemDataMock";
   }

   static ConfigurationItemDataMock& GetDelegatee()
   {
      return MockDelegatee<ConfigurationItemDataMock>::GetDelegatee();
   }

   MOCK_METHOD( tDiaResult, setAttributeByID, ( std::string const& ) );
};


class ConfigurationItemData
{
public:
   //! constructor
   ConfigurationItemData( std::string const& )
   {
   }

   ConfigurationItemData()
   {
   }

   ConfigurationItemData( const ConfigurationItemData& )
   {
   }

   //! destructor
   virtual ~ConfigurationItemData()
   {
   }

   // cannot mock template functions
   template<class T>
   tDiaResult setAttributeByID( UID const& f_AttrID, T f_AttrValue )
   {
      return DIA_SUCCESS;
   }

   // To expect calls on the template
   MOCK_CONST_METHOD2( getAttributeByIDint32, tDiaResult( std::string const& f_AttrIDString, uint32_t & f_AttrValue ) );
   MOCK_CONST_METHOD2( getAttributeByIDint16, tDiaResult( std::string const& f_AttrIDString, uint16_t & f_AttrValue ) );
   MOCK_CONST_METHOD2( getAttributeByIDint8, tDiaResult( std::string const& f_AttrIDString, uint8_t & f_AttrValue ) );
   MOCK_CONST_METHOD2( getAttributeByIDsint8, tDiaResult( std::string const& f_AttrIDString, int8_t & f_AttrValue ) );
   MOCK_CONST_METHOD2( getAttributeByIDbool, tDiaResult( std::string const& f_AttrIDString, bool& f_AttrValue ) );
   MOCK_CONST_METHOD2( getAttributeByIDString, tDiaResult( std::string const& f_AttrIDString, std::string& f_AttrValue ) );
   MOCK_CONST_METHOD2( getAttributeByIDvectorint8, tDiaResult( std::string const& f_AttrIDString, std::vector<uint8_t>& f_AttrValue ) );
   MOCK_CONST_METHOD2( getAttributeByIDvectorint16, tDiaResult( std::string const& f_AttrIDString, std::vector<uint16_t>& f_AttrValue ) );
   MOCK_CONST_METHOD2( getAttributeByIDvectorint32, tDiaResult( std::string const& f_AttrIDString, std::vector<uint32_t>& f_AttrValue ) );
   MOCK_CONST_METHOD2( getAttributeByIDvectorPairofStrings, tDiaResult( std::string const& f_AttrIDString, std::vector<std::pair<std::string, std::string>>& f_AttrValue ) );
   MOCK_CONST_METHOD2( getAttributeByIDmap, tDiaResult( std::string const& f_AttrIDString, std::map<uint16_t, std::pair<uint32_t, uint32_t>>& f_AttrValue ) );
   MOCK_CONST_METHOD2( getAttributeByIDmapString, tDiaResult( std::string const& f_AttrIDString, std::map<std::string, std::pair<uint32_t, uint32_t>>& f_AttrValue ) );
   MOCK_CONST_METHOD2( getAttributeByIDDiaDaemonPointer, tDiaResult( std::string const& f_AttrIDString, std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>& f_AttrValue ) );

   template<class T>
   tDiaResult getAttributeByID( std::string const&, T& ) const
   {
      return DIA_SUCCESS;
   }

   MOCK_CONST_METHOD0( getName, const std::string& ( void ) );

   template<typename T>
   tDiaResult setAttributeByID( std::string const& f_AttrIDString, T const& )
   {
      return ConfigurationItemDataMock::GetDelegatee().setAttributeByID( f_AttrIDString );
   }

protected:
//   //! Map for search UID -- Name (std::string)
//   std::map<UID, std::string> m_UIDmap;
//   //! Reverse Map Name (std::string) -- UID
//   std::map<std::string, UID> m_UIDmapRev;
//
//   //! Attribute map -- can hold Data from Type Any, identified via UID
//   std::map<UID, std::unique_ptr<AnyBase>> m_AnyMap;
};

template< >
inline tDiaResult ConfigurationItemData::getAttributeByID( std::string const& f_AttrIDString, uint32_t& f_AttrValue ) const
{
   return getAttributeByIDint32( f_AttrIDString, f_AttrValue );
}

template< >
inline tDiaResult ConfigurationItemData::getAttributeByID( std::string const& f_AttrIDString, uint16_t& f_AttrValue ) const
{
   return getAttributeByIDint16( f_AttrIDString, f_AttrValue );
}

template< >
inline tDiaResult ConfigurationItemData::getAttributeByID( std::string const& f_AttrIDString, uint8_t& f_AttrValue ) const
{
   return getAttributeByIDint8( f_AttrIDString, f_AttrValue );
}

template< >
inline tDiaResult ConfigurationItemData::getAttributeByID( std::string const& f_AttrIDString, int8_t& f_AttrValue ) const
{
   return getAttributeByIDsint8( f_AttrIDString, f_AttrValue );
}

template< >
inline tDiaResult ConfigurationItemData::getAttributeByID( std::string const& f_AttrIDString, std::string& f_AttrValue ) const
{
   return getAttributeByIDString( f_AttrIDString, f_AttrValue );
}

template< >
inline tDiaResult ConfigurationItemData::getAttributeByID( std::string const& f_AttrIDString, bool& f_AttrValue ) const
{
   return getAttributeByIDbool( f_AttrIDString, f_AttrValue );
}

template< >
inline tDiaResult ConfigurationItemData::getAttributeByID( std::string const& f_AttrIDString, std::vector<uint8_t>& f_AttrValue ) const
{
   return getAttributeByIDvectorint8( f_AttrIDString, f_AttrValue );
}

template< >
inline tDiaResult ConfigurationItemData::getAttributeByID( std::string const& f_AttrIDString, std::vector<uint32_t>& f_AttrValue ) const
{
   return getAttributeByIDvectorint32( f_AttrIDString, f_AttrValue );
}

template< >
inline tDiaResult ConfigurationItemData::getAttributeByID( std::string const& f_AttrIDString, std::vector<std::pair<std::string, std::string>>& f_AttrValue ) const
{
   return getAttributeByIDvectorPairofStrings( f_AttrIDString, f_AttrValue );
}

template< >
inline tDiaResult ConfigurationItemData::getAttributeByID( std::string const& f_AttrIDString, std::map<uint16_t, std::pair<uint32_t, uint32_t>>& f_AttrValue ) const
{
   return getAttributeByIDmap( f_AttrIDString, f_AttrValue );
}

template< >
inline tDiaResult ConfigurationItemData::getAttributeByID( std::string const& f_AttrIDString, std::map<std::string, std::pair<uint32_t, uint32_t>>& f_AttrValue ) const
{
   return getAttributeByIDmapString( f_AttrIDString, f_AttrValue );
}

template< >
inline tDiaResult ConfigurationItemData::getAttributeByID( std::string const& f_AttrIDString, std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>& f_AttrValue ) const
{
   return getAttributeByIDDiaDaemonPointer( f_AttrIDString, f_AttrValue );
}

} // namespace ukernel

} // namespace dia

#endif // DIA_UKERNEL_CONFIGURATION_ITEM_DATA_H_INCLUDED
