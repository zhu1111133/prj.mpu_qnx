/*!
 * \file
 *
 * \brief      Configuration Item Data Element Part
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2019-2020 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_CONFIGURATION_ITEM_DATA_H_INCLUDED
#define DIA_UCORE_CONFIGURATION_ITEM_DATA_H_INCLUDED
// project headers
#include "dia_core.h"
#include <dia_AnyType.h>

// 3rd library headers

// C++ standard library headers
#include <typeinfo>


namespace dia {

namespace ukernel {

//! Data part of the configuration item object. This object can hold any data type and any number of attributes.
//!
//!
class ConfigurationItemData
   : public ObjectWithUID
{
   ConfigurationItemData() = delete;

   ConfigurationItemData( ObjectWithUID const& f_obj ) = delete;

   ConfigurationItemData& operator=( ObjectWithUID const& f_obj ) = delete;

public:
   //! constructor
   //!
   //! \param[in] f_name -- Name used for ObjectWithUID
   ConfigurationItemData( std::string const& f_name );

   //! destructor
   ~ConfigurationItemData() override
   {
   };

   //! Add a new attribute (UID) with value to our Map
   //!
   //! \param[in] f_attrID    -- ID of the attribute as UID
   //! \param[in] f_attrValue -- Value of the attribute which will be stored
   //!
   //! \return tDiaResult
   //!
   template<class T>
   tDiaResult setAttributeByID( UID const& f_attrID, T const f_attrValue )
   {
      tDiaResult const result { setAttributeByID_Temp( f_attrID, std::to_string( f_attrID ), f_attrValue ) };

      return result;
   }

   //! Add a new attribute (std::string) with value to our Map
   //!
   //! \param[in] f_attrID    -- ID of the attribute as std::string
   //! \param[in] f_attrValue -- Value of the attribute which will be stored
   //!
   //! \return tDiaResult
   //!
   template<class T>
   tDiaResult setAttributeByID( std::string const& f_attrID, T const f_attrValue )
   {
      DIA_DBG_TR_VRB( "f_attrID = %s", f_attrID );
      uint32_t const   myUid { getHashCodeFromString( f_attrID ) };
      tDiaResult const result { setAttributeByID_Temp( myUid, f_attrID, f_attrValue ) };

      return result;
   }

   //! Get value of the attribute identified via UID
   //!
   //! \param[in] f_attrID      -- ID of the attribute as UID
   //! \param[out] f_attrValue  -- Output value of the attribute stored in our map
   //!
   //! \return tDiaResult
   //!
   template<class T>
   tDiaResult getAttributeByID( UID const& f_attrID, T& f_attrValue ) const
   {
      tDiaResult result { DIA_SUCCESS };
      auto const it = m_uidMap.find( f_attrID );

      if( it != m_uidMap.end() )
      {
         result = getAttributeByID( it->second, f_attrValue );
      }
      else
      {
         result = DIA_E_NOT_FOUND;
         DIA_TR_MIN( "getAttributeByID did not find a result for UID %d", f_attrID );
      }

      return result;
   }

   //! Get value of the attribute identified via std::string
   //!
   //! \param[in] f_attrIDString -- ID of the attribute as std::string
   //! \param[out] f_attrValue   -- Output value of the attribute stored in our map
   //!
   //! \return tDiaResult
   //!
   template<class T>
   tDiaResult getAttributeByID( std::string const& f_attrIDString, T& f_attrValue ) const
   {
      DIA_DBG_TR_VRB( "f_attrIDString = %s", f_attrIDString );
      tDiaResult result { DIA_SUCCESS };
      auto const it = m_uidMapRev.find( f_attrIDString );

      if( it != m_uidMapRev.end() )
      {
         auto const search = m_anyMap.find( it->second );

         if( search != m_anyMap.end() )
         {
            // cast back to our type
            try
            {
               f_attrValue = dynamic_cast<AnyType<T>&>( *search->second ).m_typeData;
            }
            catch( const std::bad_cast& /*e*/ )
            {
               std::string requested = typeid( f_attrValue ).name();

               auto const itType = m_anyMapType.find( it->second );
               DIA_TR_FAT( "ERROR: For attribute %s Requested Type = %s but we have in our map Type = %s", f_attrIDString, requested,
                           itType->second );

               result = DIA_FAILED;
            }
         }
         else
         {
            result = DIA_E_NOT_FOUND;
            DIA_TR_MIN( "getAttributeByID did not find a result for attribute %s", f_attrIDString );
         }
      }
      else
      {
         result = DIA_E_NOT_FOUND;
         DIA_TR_MIN( "getAttributeByID did not find a result for attribute %s", f_attrIDString );
      }

      return result;
   }

   //! Print data elements of this Item
   //!
   //! \param[in] f_intention -- Spaces used for intention (optical representation)
   //!
   void printDataValues( std::string const& f_intention ) const
   {
      for( auto const& element : m_uidMap )
      {
         auto const it_type { m_anyMapType.find( element.first ) };

         if( m_anyMapType.end() != it_type )
         {
            DIA_TR_INF( "%s Name: %s with Type: %s", f_intention, element.second, it_type->second );
         }
         else
         {
            DIA_TR_INF( "%s Name: %s with Type: NO_MAP_ENTRY", f_intention, element.second );
         }
      }
   }

private:

   //! This method can change Configuration Tree. If an entry already exists it will be overwritten by the new value.
   //!
   //! \param[in] f_attrID       -- ID of the attribute as UID
   //! \param[in] f_attrIDString -- ID of the attribute as std::string
   //! \param[in] f_attrValue    -- Value of the attribute which will be stored
   //!
   //! \return tDiaResult
   //!
   template<class T>
   tDiaResult setAttributeByID_Temp( UID const f_attrID, std::string const& f_attrIDString, T const f_attrValue )
   {
      tDiaResult result { DIA_SUCCESS };

      // Find the element with key 'f_attrID'
      auto const it = m_uidMap.find( f_attrID );

      if( it == m_uidMap.end() )
      {
         m_uidMap.insert( { f_attrID, f_attrIDString } );
         m_uidMapRev.insert( { f_attrIDString, f_attrID } );

         // TODO: handle if already an attribute exists
         m_anyMap[f_attrID].reset( new AnyType<T>( f_attrValue ) );
         m_anyMapType[f_attrID] = typeid( f_attrValue ).name();
      }
      else
      {
         result = DIA_E_ALREADY_EXISTS;
      }

      return result;
   }

protected:
   std::map<UID, std::string>                  m_uidMap;     //!< Map for search UID -- Name (std::string)
   std::map<std::string, UID>                  m_uidMapRev;  //!< Reverse Map Name (std::string) -- UID
   std::map<UID, std::unique_ptr<AnyTypeBase>> m_anyMap;     //!< Attribute map -- can hold Data from Type Any, identified via UID
   std::map<UID, std::string>                  m_anyMapType; //!< Mapping between UID and type stored in our Any data structure
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_CONFIGURATION_ITEM_DATA_H_INCLUDED
