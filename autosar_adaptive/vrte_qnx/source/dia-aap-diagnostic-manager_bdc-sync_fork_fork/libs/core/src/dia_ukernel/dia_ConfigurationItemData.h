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
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_CONFIGURATION_ITEM_DATA_H_INCLUDED
#define DIA_UCORE_CONFIGURATION_ITEM_DATA_H_INCLUDED
// project headers
#include "dia_core.h"
#include "dia_AnyType.h"
#include "dia_Demangle.h"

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
   }

   //! Add a new attribute (UID) with value to our Map
   //!
   //! \param[in] f_attrID    -- ID of the attribute as UID
   //! \param[in] f_attrValue -- Value of the attribute which will be stored
   //! \param[in] f_override  -- If true, existing entry will be overwritten
   //!
   //! \retval DIA_SUCCESS          -- if adding was successful
   //! \retval DIA_FAILED           -- if typeid of attribute is empty
   //! \retval DIA_E_ALREADY_EXISTS -- if entry already exists
   template<class T>
   tDiaResult setAttributeByID( UID const& f_attrID, T const f_attrValue, bool f_override = true )
   {
      tDiaResult const result { setAttributeByID_Temp( f_attrID, std::to_string( f_attrID ), f_attrValue, f_override ) };

      return result;
   }

   //! Add a new attribute (std::string) with value to our Map
   //!
   //! \param[in] f_attrID    -- ID of the attribute as std::string
   //! \param[in] f_attrValue -- Value of the attribute which will be stored
   //! \param[in] f_override  -- If true, existing entry will be overwritten
   //!
   //! \retval DIA_SUCCESS          -- if adding was successful
   //! \retval DIA_FAILED           -- if typeid of attribute is empty
   //! \retval DIA_E_ALREADY_EXISTS -- if entry already exists
   template<class T>
   tDiaResult setAttributeByID( std::string const& f_attrID, T const f_attrValue, bool f_override = true )
   {
      DIA_DBG_TR_VRB( "f_attrID = %s", f_attrID );
      uint32_t const   myUid { getHashCodeFromString( f_attrID ) };
      tDiaResult const result { setAttributeByID_Temp( myUid, f_attrID, f_attrValue, f_override ) };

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
            DIA_TR_MIN( "getAttributeByID did not find a result for attribute %s in m_anyMap", f_attrIDString );
         }
      }
      else
      {
         result = DIA_E_NOT_FOUND;
         DIA_TR_MIN( "getAttributeByID did not find a result for attribute %s in m_uidMapRev", f_attrIDString );
      }

      return result;
   }

   //! Get the number of attribues stored within this ConfigurationItem
   //!
   //! \retval size of the attribute map
   std::size_t getNumberOfAttributes() const;

   //! Vector of all attribute names
   //!
   //! \retval Vector of all attribute names of this ConfigurationItem
   std::vector<std::string> getListOfAttributes() const;

   //! Print data elements of this Item
   //!
   //! \param[in] f_indentation -- Spaces used for intention (optical representation)
   //!
   std::string toString( std::string f_indentation = "" ) const;

   //! Print data elements of this Item
   //!
   //! \param[in] f_intention -- Spaces used for intention (optical representation)
   //!
   void printDataValues( std::string const& f_intention ) const;

private:

   //! Copy all keys of the map into a vector and return the vector
   template<class KEY, class VALUE>
   std::vector<KEY> getKeys( std::map<KEY, VALUE> const& f_map ) const
   {
      std::vector<KEY> keys {};

      keys.reserve( f_map.size() );

      for( auto const& it : f_map )
      {
         keys.push_back( it.first );
      }

      return keys;
   }

   //! This method can change Configuration Tree. If an entry already exists it will be overwritten by the new value.
   //!
   //! \param[in] f_attrID       -- ID of the attribute as UID
   //! \param[in] f_attrIDString -- ID of the attribute as std::string
   //! \param[in] f_attrValue    -- Value of the attribute which will be stored
   //! \param[in] f_override     -- If true, existing entry will be overwritten
   //!
   //! \retval DIA_SUCCESS          -- if adding was successful
   //! \retval DIA_FAILED           -- if typeid of attribute is empty
   //! \retval DIA_E_ALREADY_EXISTS -- if entry already exists
   //!
   template<class T>
   tDiaResult setAttributeByID_Temp( UID const f_attrID, std::string const& f_attrIDString, T const f_attrValue, bool const f_override )
   {
      tDiaResult result { DIA_SUCCESS };

      // Find the element with key 'f_attrID'
      auto const it = m_uidMap.find( f_attrID );
      bool       attributeNewAdded { false };

      if( it == m_uidMap.end() )
      {
         m_uidMap.insert( { f_attrID, f_attrIDString } );
         m_uidMapRev.insert( { f_attrIDString, f_attrID } );
         attributeNewAdded = true;
      }

      if( attributeNewAdded || f_override )
      {
         std::string attributeName { static_cast<std::string>( typeid( f_attrValue ).name() ) };

         if( !attributeName.empty() )
         {
            m_anyMap[f_attrID].reset( new AnyType<T>( f_attrValue ) );
            m_anyMapType[f_attrID] = attributeName;
         }
         else
         {
            result = DIA_FAILED;
            DIA_TR_WRN( "attributeName is empty" );
         }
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
