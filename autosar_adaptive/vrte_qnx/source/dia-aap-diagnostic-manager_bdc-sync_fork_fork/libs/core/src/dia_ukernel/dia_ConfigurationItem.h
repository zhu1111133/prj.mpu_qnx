/*!
 * \file
 *
 * \brief      Configuration Item Class
 *
 * \details    An case insensitive configuration element, can have children (ConfigurationItem's and/or attributes)
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_CONFIGURATION_ITEM_H_INCLUDED
#define DIA_UCORE_CONFIGURATION_ITEM_H_INCLUDED
// project headers
#include "dia_ConfigurationItemData.h"
#include "dia_ConfigurationItemTree.h"

// 3rd library headers

// C++ standard library headers
#include <algorithm>
#include <queue>
#include <memory> // for shared pointer


namespace dia {

namespace ukernel {

class ConfigurationItem
   : public ConfigurationItemData,
     public ConfigurationItemTree,
     public std::enable_shared_from_this<ConfigurationItem>
{
   ConfigurationItem() = delete;

   ConfigurationItem( ObjectWithUID const& f_obj ) = delete;

   ConfigurationItem& operator=( ObjectWithUID const& f_obj ) = delete;

public:
   //! constructor
   ConfigurationItem( std::string const& f_name );

   //! destructor
   ~ConfigurationItem() override
   {
   }

   //! Get a configuration node (Readonly) via search path.
   //!
   //! \param[in] f_queryString    -- Search Path for the configuration item
   //! \param[in] f_queryStringIdx -- Which part of the search vector we are currently processing
   //!
   //! \retval ConfigurationItem -- if string points to an entry
   //! \retval nullptr -- if config item with f_queryString does not exist
   //!
   virtual std::shared_ptr<ConfigurationItem const> const queryConfigItem( std::vector<std::string> const& f_queryString,
                                                                           size_t const                    f_queryStringIdx = 0U ) const;

   //! Add new ConfigurationItem as child to this Node.
   //!
   //! \param[in] f_configItem_up -- new child which will be added to this Node
   //!
   //! \retval DIA_SUCCESS -- if a valid pointer is provided
   //! \retval DIA_E_INVALID_POINTER -- if f_configItem_up is a nullptr
   virtual tDiaResult addChild( std::unique_ptr<ukernel::ConfigurationItem>& f_configItem_up );

   //! Add a child to the subtree identified via search string f_queryString
   //!
   //! \param[in] f_queryString  -- Search string to identify the subtree to which we want to add a child
   //! \param[in] f_configItem_up -- Child shall be added
   //!
   //! \retval DIA_SUCCESS -- if a valid pointer is provided
   //! \retval DIA_FAILED -- if f_queryString is empty
   //! \retval DIA_E_INVALID_POINTER -- if f_configItem_up is a nullptr
   virtual tDiaResult addChildToChild( std::vector<std::string> const& f_queryString, std::unique_ptr<ukernel::ConfigurationItem>& f_configItem_up );

   //! Get the number of children for this Node
   //!
   //! \return std::size_t -- Number of children for this Node
   //!
   virtual std::size_t getNumberOfChildren() const;

   //! Get the Children object identified by Index.
   //!
   //! \param[in] f_index -- Index of child which will be returned (if available)
   //!
   //! \return Node matching the index, otherwise nullptr
   //!
   virtual std::shared_ptr<ConfigurationItem const> const getChildren( size_t const f_index ) const;

   //! Get the Children object identified by Node-Name.
   //!
   //! \param[in] f_childName -- Name of the child
   //!
   //! \return Node matching the name, otherwise nullptr
   //!
   virtual std::shared_ptr<ConfigurationItem const> const getChildren( std::string const& f_childName ) const;

   //! Just for Debugging. Convert node to json-like string (will walk through the complete tree)
   //!
   //! \param[in] f_indentation -- indentation to be used
   //!
   //! \return This config node as a string
   //! \note need to be compiled with DIA_ENABLE_DBG_TRACE defined.
   std::string toString( std::string f_indentation = "" ) const
   {
#if defined( DIA_ENABLE_DBG_TRACE )
      std::string res;
      std::string ind;
      res += "{\n";

      for(auto const& nameChildPair : m_children)
      {
         res += ( f_indentation + "   " + nameChildPair.first + ":" + nameChildPair.second->toString( f_indentation + "   " ) + ",\n" );
      }
      res += ConfigurationItemData::toString( f_indentation + "   " );
      res += ( f_indentation + "}" );

      return res;
#else
      (void) f_indentation;

      return "";
#endif
   }

   //! Just for Debugging. Print information for this node and all its childrens (will walk throught the complete tree)
   //!
   //! \param[in] f_Depth -- Value is used for intention during output
   //!
   //! \note need to be compiled with DIA_ENABLE_DBG_TRACE defined.
   void traverse() const override
   {
#if defined( DIA_ENABLE_DBG_TRACE )
      // handle all children using a queue
      std::queue<std::pair<std::shared_ptr<ukernel::ConfigurationItem const>, uint32_t>> q;

      q.push( std::make_pair( shared_from_this(), 0 ) );

      while( !q.empty() )
      {
         std::shared_ptr<ukernel::ConfigurationItem const> node  = q.front().first;
         uint32_t const                                    depth = q.front().second;

         q.pop();

         std::string q_intention;
         q_intention.append( depth, ' ' );

         DIA_DBG_TR_INF( "%s###", q_intention );
         DIA_DBG_TR_INF( "%sLevel: %u: Node-name: %s ( UID = %u )", q_intention, depth, node->getName(), node->getUID() );
         DIA_DBG_TR_INF( "%s  Node data values", q_intention );

         std::string q_intentionData;
         q_intentionData.append( depth + 1, ' ' );
         node->printDataValues( q_intention + " " );

         DIA_DBG_TR_INF( "%s###", q_intention );

         for( auto const& child : node->m_children )
         {
            DIA_DBG_TR_INF( "%s--------", q_intention );

            // since we can have a leaf, check for nullptr ...
            if( nullptr != child.second )
            {
               q.push( std::make_pair( child.second, depth + 1 ) );
            }
         }
      }
#endif // #if defined (DIA_ENABLE_DBG_TRACE)
   }

protected:
   //! Get an edible access to our configuration node item. (Therefore, this method should stay private)
   //!
   //! \param[in/out] f_queryString    -- Search string to identify the subtree to which we want to add a child
   //! \param[in/out] f_queryStringIdx -- Which part of the search vector we are currently processing
   //!
   //! \return changeable ConfigurationItem pointer, but if config item with f_queryString does not exist, returning a nullptr
   //!
   virtual std::shared_ptr<ConfigurationItem> const queryConfigItem_Editable( std::vector<std::string> const& f_queryString,
                                                                              size_t const                    f_queryStringIdx = 0U );

   //! Get the map with all children
   //!
   //! \return map with all children of this ConfigurationItem
   std::map<std::string, std::shared_ptr<ukernel::ConfigurationItem>>& getUpChildren()
   {
      return m_children;
   }

   //! Map with all children of this Node
   std::map<std::string, std::shared_ptr<ukernel::ConfigurationItem>> m_children;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_CONFIGURATION_ITEM_H_INCLUDED
