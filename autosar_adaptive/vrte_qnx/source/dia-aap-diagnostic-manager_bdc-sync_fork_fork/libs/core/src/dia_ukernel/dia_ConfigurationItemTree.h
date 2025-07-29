/*!
 * \file
 *
 * \brief      Configuration Root Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_CONFIGURATION_ITEM_TREE_H_INCLUDED
#define DIA_UCORE_CONFIGURATION_ITEM_TREE_H_INCLUDED
// project headers

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

class ConfigurationItemTree
{
public:
   // \warning we are using recursion
   virtual void traverse() const = 0;

   // //! \brief
   // //!
   // //! \param[in] f_QueryString -- we be used for searching
   // //! \return tDiaResult
   // //!
   // virtual std::shared_ptr<ConfigurationItem> queryConfigItem( std::vector<std::string> f_QueryString ) = 0;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_CONFIGURATION_ITEM_TREE_H_INCLUDED
