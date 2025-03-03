/*!
 * \file
 *
 * \brief      Classes for ContextManager
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_CONTEXT_MANAGER_TYPES_H_INCLUDED
#define DIA_UCORE_CONTEXT_MANAGER_TYPES_H_INCLUDED
// project headers
#include <dia_ObjectWithUID.h>
#include <dia_error.h>
#include <dia_Configuration.h>

// 3rd library headers

// C++ standard library headers
#include <map>
#include <list>
#include <functional>

namespace dia {

namespace ukernel {

using loadFunctionReturnType_t = std::shared_ptr<Configuration>;
using loadFunction_t           = std::function<loadFunctionReturnType_t ( )>;
constexpr auto loadFunctionName = "contributionLoad";

using removeFunctionReturnType_t = tDiaResult;
using removeFunction_t           = std::function<removeFunctionReturnType_t ( )>;
constexpr auto removeFunctionName = "contributionRemove";

/**
 * @brief Keeps information about central instances associated with a certain context in a transparent
 *        way. For example CommChannels, Conversations, Engines, EventMemories and ServiceHandlers.
 *        The ContextItem provides information how the associated object can be destroyed.
 *        Please note: We don't want to track all objects of the applications, but only central ones
 *        having the ownership for other objects.
 */
class ContextItem
{
public:
   //! constructor
   ContextItem( std::string const& f_itemName, removeFunction_t const& f_removeFunction_fp );

   //! destructor
   virtual ~ContextItem();

   //! calls the stored remove function
   tDiaResult clear() const;

   //! getter for the item name
   std::string getItemName() const;

private:
   //! stores the item name
   std::string m_itemName { "" };

   // stores the function pointer for the remove function
   removeFunction_t m_removeFunction_fp { nullptr };
};

/**
 * @brief Encapsulates information about the diagnostic specification for the given context.
 *        A diagnostic specification typically is provided as ODX or DEXT file and describes
 *        the diagnostic capabilities of the diagnostic context.
 */
class ContextConfiguration
{
public:
   //! constructor
   ContextConfiguration();

   //! destructor
   virtual ~ContextConfiguration();

   //! setter for the configuration loader
   void setConfigurationLoader( loadFunction_t const& f_loadFunction_fp );

   // call the stored load function
   tDiaResult load();

   // getter for the configuration
   std::shared_ptr<Configuration> const getConfiguration() const
   {
      return m_configTree_sp;
   }

private:
   // stores the configuration
   std::shared_ptr<Configuration> m_configTree_sp { nullptr };

   // stores a function pointer for the configuration loader
   loadFunction_t m_loadFunction_fp { nullptr };
};

/**
 * @brief A context is associated with different kinds of objects, like a specification of the
 *        diagnostic services, a UDS engine, diagnostic conversations, service handler instances,
 *        a communication channel to the DoIP stack and event memory destination.
 *        In order to support an incremental startup of a diagnostic context only UIDs are used
 *        and no concrete data types.
 *        When objects associated with a certain context are created they add a ContextItem to the
 *        Context. As ContextItems need to be destroyed when a Context is removed the order is
 *        important. Therefore a list will be used and for removal the list is traversed in reverse
 *        order for destroying the ContextItems.
 */
class Context
   : public ObjectWithUID
{
public:
   //! constructor
   Context( std::string const& f_name, std::shared_ptr<ContextConfiguration> const& f_config_sp );

   //! destructor
   ~Context() override;

   //! add a context item
   void addContextItem( ContextItem& f_item );

   //! call load function of stored context configuration
   tDiaResult load() const;

   //! traverse backwards through item repo and call clear() for each element
   tDiaResult clear();

private:
   //! stores the context configuration
   std::shared_ptr<ContextConfiguration> const& m_config_sp;

   //! repository of context items
   std::list<ContextItem> m_itemRepo {};
};

} // ukernel

} // namespace
#endif // DIA_UCORE_CONTEXT_MANAGER_TYPES_H_INCLUDED
