/*!
 * \file
 *
 * \brief      Configuration Root Class (Top-Level-Node for Configuration Tree)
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
#ifndef DIA_UCORE_CONFIGURATION_H_INCLUDED
#define DIA_UCORE_CONFIGURATION_H_INCLUDED
// project headers
#include "dia_core.h"
#include "dia_ConfigurationItem.h"

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

class Configuration
   : public ObjectWithUID
{
   Configuration() = delete;

   Configuration( ObjectWithUID const& f_obj ) = delete;

   Configuration& operator=( ObjectWithUID const& f_obj ) = delete;

public:
   //! Constructor
   //!
   //! \param[in] f_name -- name used for UID generation and identification.
   Configuration( std::string const& f_name );

   ~Configuration() override;

   //! Get the main Category of this Configuration (Name of this Configuration, set during construction).
   //!
   //! \return the name of this Configuration
   std::string getCategory() const;

   //! Query for a given Path trough the Configuration Tree
   //!
   //! \param[in] f_queryString    -- Search Path for the configuration item
   //! \param[in] f_queryStringIdx -- Which part of the search vector we are currently processing
   //!
   //! \return std::shared_ptr<ConfigurationItem>
   std::shared_ptr<ConfigurationItem const> const queryConfigItem( std::vector<std::string> const& f_queryString,
                                                                   uint32_t const                  f_queryStringIdx = 0U ) const;

   //! Adding a ConfigurationItem to this Configuration. A ConfigurationItem can be a tree of ConfigurationItem objects. If there is an element with
   //! same id, it  will be overwritten.
   //!
   //! \param[in] f_upConfigItem -- ConfigurationItem which will be added to this Configuration
   //!
   //! \return tDiaResult -- DIA_SUCCESS, if we could add the item
   tDiaResult addConfigItem( std::unique_ptr<ConfigurationItem>& f_configItem_up );

   //! Walk through the complete subtree
   //!
   //! \warning this is a recursive call
   void traverse() const;

   //! Walk through the complete subtree
   //!
   //! \return std::string -- json-like representation
   //! \warning this is a recursive call
   std::string toString() const;

protected:
   //! Map of ConfigurationItem (Root node of different ConfigurationItem trees)
   std::map<std::string, std::shared_ptr<ConfigurationItem>> m_configItems_up;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_CONFIGURATION_H_INCLUDED
