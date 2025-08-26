/*!
 * \file
 *
 * \brief      mock for ContextManager Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_CONTEXT_MANAGER_H_INCLUDED
#define DIA_UCORE_CONTEXT_MANAGER_H_INCLUDED

#include <dia_error.h>
#include <functional>
#include <string>

namespace dia {

namespace ukernel {

class ContextManager
{
public:
   ContextManager()
   {
   }

   ~ContextManager()
   {
   }

   //! register factory method (install) for specified uid which will be derived from the plugin/adapter name (f_name)
   //! inside this method
   tDiaResult registerFactoryMethodInstall( std::string const& f_name, std::function<tDiaResult (UID f_uid)> f_factoryMethod_fp );

   //! register factory method (activate) for specified uid which will be derived from the plugin/adapter name (f_name)
   //! inside this method
   tDiaResult registerFactoryMethodActivate( std::string const& f_name, std::function<tDiaResult (UID f_uid)> f_factoryMethod_fp );

   static ContextManager* s_mock_p;
};

extern ContextManager* getInstanceOfContextManager();
extern void releaseInstanceOfContextManager();

} // ukernel

} // namespace
#endif // DIA_UCORE_CONTEXT_MANAGER_H_INCLUDED
